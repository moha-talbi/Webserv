#include "Request_parse.hpp"

Request_parse::Request_parse(std::vector<ServerHost>& hosts_conf, ServerHost& config)
    : response_status(200, "OK")
    , config(config)
    , hosts_conf(hosts_conf)
    , isLocation(0)
{}

const std::string& Request_parse::get_method(void) const
{
    return method;
}

const std::string& Request_parse::get_path(void) const
{
    return path;
}

std::string& Request_parse::get_full_path(void)
{
    return full_path;
}

std::map<std::string, std::string>& Request_parse::get_query(void)
{
    return query;
}

const std::string& Request_parse::get_http_v(void) const
{
    return http_v;
}

const std::string& Request_parse::get_header(const std::string& key) const
{
    // return headers.at(key);
    static const std::string empty = ""; // must be static so reference stays valid
    std::map<std::string, std::string>::const_iterator it = headers.find(key);
    if (it != headers.end())
        return it->second;
    return empty;
}

const std::string& Request_parse::get_body(void) const
{
    return body;
}

LocationConfig& Request_parse::get_location(void)
{
    return location;
}

ServerHost& Request_parse::get_config(void)
{
    return config;
}

bool Request_parse::get_isLocation(void)
{
    return isLocation;
}

void Request_parse::set_full_path(std::string path)
{
    full_path = path;
}

const std::string Request_parse::get_boundary(void)
{
    return boundary;
}

void Request_parse::fill_err_request(int code, std::string err_msg)
{
    set_response_code(code);
    set_response_msg(err_msg);
    return;
}

bool Request_parse::find_host(void)
{
    std::vector<ServerHost>::iterator it;
    std::string::size_type pos;

    std::string host = headers["Host"];
    std::string server_name, port;

    pos = host.find(':');
    if(host.empty()){
        fill_err_request(400, "Bad Request");
        // config = *hosts_conf.end();
        return false;
    }

    server_name = host.substr(0, pos);
    port = (pos != std::string::npos ? host.substr(pos + 1) : "80");

    for(it = hosts_conf.begin(); it != hosts_conf.end(); it++){
        if(server_name == (*it).get_server_name() && port == (*it).get_port()){
            config = (*it);
            return true;
        }
    }

    // should return the default config
    config = *hosts_conf.begin();
    // ---> config  = genereate_default_config_file()
    return true;
}

bool Request_parse::check_headers(std::string header)
{
    if (header.empty())
        return false;

    size_t start = 0;
    while (start < header.size())
    {
        // find end of line
        size_t end = header.find("\r\n", start);
        if (end == std::string::npos)
            break;

        std::string line = header.substr(start, end - start);
        if (line.empty())
            break; // reached blank line = end of headers

        // split into key/value
        size_t sep = line.find(": ");
        if (sep == std::string::npos)
            return false; // malformed

        std::string key = line.substr(0, sep);
        std::string value = line.substr(sep + 2);

        // validate key/value
        if (key.empty() || value.empty() || !headers[key].empty())
            return false;

        headers[key] = value;

        // move to next line
        start = end + 2;
    }

    if(!headers["Content-Length"].empty() && !is_string_alnum(headers["Content-Length"]) )
    {
        fill_err_request(400, "Bad REquest");
        return false;
    }

    return true;
}

bool Request_parse::check_method(const std::string& meth)
{
    std::vector<std::string> alowed_meth;
    if(!isLocation && config.get_last_location_config()) alowed_meth = config.get_last_location_config()->getAllowedMethods();
    else alowed_meth = location.getAllowedMethods();
    std::vector<std::string>::iterator pos = std::find(alowed_meth.begin(), alowed_meth.end(), meth);
    if((meth == "GET" || meth == "DELETE" || meth == "POST") && (pos == alowed_meth.end()) && alowed_meth.size()){
        fill_err_request(405, "Method Not Allowed");
        return false;
    }
    if((meth != "GET" && meth != "DELETE" && meth != "POST")){
        fill_err_request(405, "Method Not Allowed");
        return false;
    }   
    if(meth == "POST" && headers["Transfer-Encoding"].empty() && headers["Content-Length"].empty()){
        fill_err_request(400, "Bad Request");
        return false;
    }
    if(meth == "POST" && (headers["Transfer-Encoding"] != "chunked" && headers["Content-Length"].empty())){
        fill_err_request(411, "Lenght Required");
        return false;
    }
    if(meth == "POST" && !headers["Transfer-Encoding"].empty() && headers["Transfer-Encoding"] != "chunked"){
        fill_err_request(501, "Not Implemented");
        return false;
    }
    if(meth == "POST" && config.get_client_max_body_size() >= 0 && std::atoi(headers["Content-Length"].c_str()) > config.get_client_max_body_size()){
        fill_err_request(413, "Content Too Large");
        return false;
    }

    if(meth == "POST") set_response_code(201); // initial the successful response
    
    method = meth;

    std::string upload_path = location.get_upload_path();
    if(meth == "POST" && isLocation && !upload_path.empty())
    {
        if(upload_path[upload_path.length() - 1] != '/') location.set_upload_path(upload_path + "/");
        if(check_path_type(upload_path.c_str()) != 0)
        {
            fill_err_request(500, "Internal Server Error");
            return false;
        }

    }

    
    return true;
}

bool Request_parse::check_query(std::string query)
{
    // for now i'm just avoiding the empty or bad queries
    size_t pos;

    pos = query.find('&');
    if(pos != std::string::npos)
        return false;

    // no need to check space the browser does, move " " to "%20"
    // pos = query.find(' ');
    // if(pos != std::string::npos)
    //     return false;
    
    pos = query.find('=');
    if(pos == std::string::npos)
        return false;

    return true;
}

bool Request_parse::check_path(std::string& full_path)
{
    size_t pos;

    while ((pos = full_path.find("//")) != std::string::npos)
    {
        full_path.erase(pos, 1);
    }

    int i = 0;
    while((pos = full_path.find('%', i)) != std::string::npos)
    {
        char c = decode_hex(full_path.substr(pos + 1, 2));
        if(c == 0){
            fill_err_request(400, "Bad Request");
            return false;
        }
        full_path.erase(pos, 2);
        full_path[pos] = c;
    }

    return true;
}

bool Request_parse::check_path_query(std::string full_path)
{
    size_t pos = full_path.find_first_of(' ');
    int n = full_path.find_last_of(' ') - full_path.find_first_of(' ') - 1;
    if(pos == std::string::npos || n < 0)
        return false;
    full_path = full_path.substr(pos + 1, n);

    if(!check_path(full_path))
        return false;

    pos = full_path.find('?');
    if(pos == std::string::npos){
        path = full_path;
        return true;
    }
    path = full_path.substr(0, pos);

    std::string queries = full_path.substr(pos + 1);
    std::string query_portion;
    while(true)
    {
        pos = queries.find_first_of('&');
        query_portion = queries.substr(0, pos);
        
        if(check_query(query_portion))
        query[query_portion.substr(0, query_portion.find_first_of('='))] = query_portion.substr(query_portion.find_first_of('=') + 1);
        
        queries = queries.substr(pos + 1);

        if(pos == std::string::npos)
            break;
    }


    // show the queries seted
    return true;
}

bool Request_parse::check_http_v(std::string first_line)
{
    size_t pos = first_line.find("HTTP");
    if(pos == std::string::npos)
        return false;
    http_v = first_line.substr(pos + sizeof("HTTP/") - 1);

    if(http_v.length() == 3 && (!isdigit(http_v[0]) || !isdigit(http_v[2]) || http_v[1] != '.'))
        return false;
        
    if(http_v.length() == 1 && !isdigit(http_v[0]))
        return false;

    if(http_v != "1.1"){
        fill_err_request(505, "HTTP Version Not Suppoerted");
        return false;
    }
    return true;
}


bool Request_parse::check_is_location(void)
{
    std::vector<LocationConfig>::iterator v_it;
    std::string url;
    std::vector<LocationConfig> locations = config.get_locations_config();
    std::string req_path_portion;
    int count_portions = 0;
    
    for(v_it = locations.begin(); v_it != locations.end(); v_it++){
        count_portions = count_path_portions((*v_it).getUrl());
        req_path_portion = path_portion(path, count_portions);
        if(req_path_portion == (*v_it).getUrl() || req_path_portion == (*v_it).getUrl() + '/'){
            location = *v_it;
            full_path = sub_path(path, location.getUrl());
            // isLocation = true;
            return true;
        }
    }
    full_path = path;
    // isLocation = false;
    return false;
}

bool Request_parse::find_boundary(void)
{
    size_t pos;
    std::string content_type = headers["Content-Type"];

    if(!content_type.empty() && content_type.substr(0, sizeof("multipart/form-data") - 1) == "multipart/form-data"){
        pos = content_type.find("; ");
        if(pos == std::string::npos){
            fill_err_request(400, "Bad Request");
            return false;
        }
        boundary = content_type.substr(pos + sizeof("; "));
        if(pos + sizeof("; boundary=") >= content_type.length()){
            fill_err_request(400, "Bad Request");
            return false;
        }
        boundary = content_type.substr(pos + sizeof("boundary=") + 1);
        return true;
    }
    return true;
    
}

bool Request_parse::set_data(const std::string& req)
{
    if(req.empty())
        return false;

    size_t pos;
    pos = req.find("\r\n");
    if(pos == std::string::npos || !check_headers(req.substr(pos + 2))){
        fill_err_request(400, "Bad Request");
        return false;
    }

    // find the right host config
    if(!find_host()){
        fill_err_request(400, "Bad Request");
        return false;
    }

    pos = req.find("\r\n");
    std::string start_line = req.substr(0, pos);
    if(pos == std::string::npos || !check_path_query(start_line)){
        fill_err_request(400, "Bad Request");
        return false;
    }
    // after geting the config we gonna check is there an apropriate location
    isLocation = check_is_location();

    pos = req.find(' ');
    if(pos == std::string::npos){
        fill_err_request(400, "Bad Request");
        return false;
    }
    if(!check_method(req.substr(0, pos)))
        return false;

    pos = req.find("\r\n");
    if(pos == std::string::npos){
        fill_err_request(400, "Bad Request");
        return false;
    }
    if(!check_http_v(req.substr(0, pos)))
        return false;

    if(method == "POST" && !find_boundary())
        return false;

    is_chunked = (headers["Transfer-Encoding"] == "chunked");

    return true;
}
