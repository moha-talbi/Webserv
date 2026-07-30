#include "Response.hpp"
#include "Cgi_handler.hpp"
#include "../src/HttpStatusEnum.hpp"
#include <string>
#include <unistd.h>
// #include "../src/utils/utils.cpp"

Response::Response(Request& req)
    : request(req)
{
    response_stat = RESPONSE_START;
    is_chunked = 0;
}

bool ends_with(const std::string& path, std::string extention)
{
    int pos = path.length() - extention.length();
    if(pos < 0)
        return false;

    std::string path_ex = path.substr(pos);

    if(path_ex == extention)
        return true;

    return false;
}

std::string get_mime_type(const std::string &path) {
    if (ends_with(path, ".html") || ends_with(path, ".htm")) return "text/html";
    if (ends_with(path, ".css")) return "text/css";
    if (ends_with(path, ".js")) return "application/javascript";
    if (ends_with(path, ".json")) return "application/json";
    if (ends_with(path, ".png")) return "image/png";
    if (ends_with(path, ".jpg") || ends_with(path, ".jpeg")) return "image/jpeg";
    if (ends_with(path, ".txt")) return "text/plain";
    return "application/octet-stream"; // default fallback
}

std::string generate_autoindex_page(const std::string& dir_path, const std::string& request_path)
{
    DIR* dir = opendir(dir_path.c_str());
    std::ostringstream html;

    html << "<!DOCTYPE html>\n<html>\n<head><title>Index of " << request_path << "</title></head>\n";
    html << "<body>\n<h1>Index of " << request_path << "</h1>\n<hr>\n<ul>\n";

    if (!dir) {
        html << "<p>Unable to open directory: " << strerror(errno) << "</p>\n";
        html << "</ul>\n<hr>\n<address>mginx server</address>\n</body>\n</html>";
        return html.str();
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        std::string name = entry->d_name;

        // Skip "." and ".."
        if (name == "." || name == "..") continue;

        std::string full_path = dir_path + "/" + name;
        struct stat file_stat;

        if (stat(full_path.c_str(), &file_stat) == 0) {
            std::string display_name = name;
            std::string href = request_path;

            if (href.empty() || href[href.size() - 1] != '/') {
                href += "/";
            }
            href += name;

            if (S_ISDIR(file_stat.st_mode)) {
                display_name += "/";
                href += "/";
            }

            html << "<li><a href=\"" << href << "\">" << display_name << "</a></li>\n";
        }
    }

    closedir(dir);
    html << "</ul>\n<hr>\n<address>mginx server</address>\n</body>\n</html>";
    return html.str();
}


bool Response::read_and_fill(int fd, std::string& file_data)
{
    // if(fd == -2) // in case of the index of the webserve not exit
    // {
    //     file_data.append(INDEX_MGINX);
    //     return true;
    // }

    if(fd == -3) // auto index case, should generate a page html with the correct file system content
    {
        file_data.append(generate_autoindex_page(request.get_requested_path(), request.get_path()));
        return true;
    }

    char buffer[4096];
    ssize_t bytes;

    // TODO : handle the chunked response

    bytes = read(fd, buffer, sizeof(buffer));

    if(bytes <= 0) return false;

    file_data.append(buffer, bytes);

    return true;
}



std::string  Response::generate_cgi_output(std::string &file_path)
{
	std::string file_extention = file_path.substr(file_path.rfind("."));
        std::map<std::string, std::string> cgi_config = request.get_config().get_cgi_config().getCgi(); 
        if (cgi_config[file_extention] == "")
        {
            error_page_generate(HTTP_UNSUPPORTED_MEDIA_TYPE);
            return this->_response;
        }
        else
        {
            if (access(file_path.c_str(), F_OK) == -1)
            {
                error_page_generate(HTTP_NOT_FOUND);
                return this->_response;
            }
            else if (access(file_path.c_str(), R_OK) == -1)
            {
                error_page_generate(HTTP_FORBIDDEN);
                return this->_response;
            }
            else
            {
                Cgi_handler cgi;
                cgi.set_cgi_headers(request, file_path);
                cgi.run_http_request(request, *this, cgi_config[file_extention], file_path);
                this->_response =  cgi.get_cgi_response();

                return this->_response;
            }
        }
}

bool Response::get_static_page(int error_code, std::string& body)
{
    if(request.get_response_code() == 201)
    {
        file_data = CREATED_201;
        return true;
    }

    std::map<int, std::string> config_error_page;
    if(request.get_isLocation()) config_error_page = request.get_location().get_error_pages();
    else config_error_page = request.get_config().get_error_pages();

    std::string path_err = config_error_page[error_code];
 
	int err_fd = -1;
		 
	if((err_fd = open(path_err.c_str(), O_RDONLY)) > 0)
        return read_and_fill(err_fd, body);

	

    switch (error_code)
    {
        case HTTP_BAD_REQUEST:
            body = ERROR_400;
            return true;

        case HTTP_FORBIDDEN:
            body = ERROR_403;
            return true;
        
        case HTTP_NOT_FOUND:
            body = ERROR_404;
            return true;

        case HTTP_METHOD_NOT_ALLOWED:
            body = ERROR_405;
            return true;

        case HTTP_LENGTH_REQUIRED:
            body = ERROR_411;
            return true;
        // case HTTP_REQUEST_TIMEOUT:
        case 408:
            body = ERROR_408;
            return true ;

        case HTTP_PAYLOAD_TOO_LARGE:
            body = ERROR_413;
            return true;

        case HTTP_UNSUPPORTED_MEDIA_TYPE:
            body = ERROR_415;
            return true;
        case HTTP_INTERNAL_SERVER_ERROR:
            body = ERROR_500;
            return true;
        case HTTP_NOT_IMPLEMENTED:
            body = ERROR_501;
            return true;
        case HTTP_GATEWAY_TIMEOUT :
            body = ERROR_504;
            return true;
    }
    return true;
}


std::string Response::error_page_generate(int http_status_code)
{
    std::string body;
    get_static_page(http_status_code, body);
    if (_response != "")
	    return _response;
    _response = "HTTP/1.1 " + int_to_string(http_status_code) + " "+ request.get_response_msg() + "\r\n";
    _response += "Content-Length:" +  int_to_string(body.length()) + "\r\n";
    _response += "Connection: close\r\n";
    _response += "\r\n";
    _response += body;
    return _response;
}

bool Response::is_standared_file(const std::string &extention)
{
    std::vector<std::string> extensions;   

    extensions.push_back(".html");
    extensions.push_back(".htm");
    extensions.push_back(".css");
    extensions.push_back(".js");
    extensions.push_back(".json");
    extensions.push_back(".png");
    extensions.push_back(".jpg");
    extensions.push_back(".txt");

    return std::find(extensions.begin(), extensions.end(),extention) != extensions.end();
}

bool Response::cgi_res(void)
{
    std::string file_path;
    if(request.get_response_code() == 200 || request.get_response_code() == 201)
        file_path =  request.get_requested_path();
    else if(!is_redirect_code(request.get_response_code()))
    {
        std::map<int, std::string> config_error_page;
        if(request.get_isLocation()) config_error_page = request.get_location().get_error_pages();
        else config_error_page = request.get_config().get_error_pages();
        file_path = config_error_page[request.get_response_code()];
    }
    std::size_t pos = file_path.rfind(".");
    std::string file_extention = "";
    if(pos != std::string::npos) file_extention = file_path.substr(pos);
    if ((check_path(file_path.c_str()) == 1) && !file_extention.empty() && !this->is_standared_file(file_extention) )
    {
        this->generate_cgi_output(file_path);
	    return true;
    }
    return false;
}



void Response::headers_gen(void)
{
    file_size = getFileSize(request.get_requested_path());
    is_chunked = (file_size > 4096 && request.get_path_fd() >= 0); // check also if the requested file is exist and no error hapened

    std::string status_code = int_to_string(request.get_response_code());
    std::string connection = (is_chunked ? "Keep-Alive" : "close");
    std::string content_type = (request.get_path_fd() >= 0 ? get_mime_type(request.get_requested_path()) : "text/html");
    std::string content_lenght = int_to_string(body.length());

    headers += "HTTP/1.1 " + status_code + " " + request.get_response_msg() + "\r\n";
    headers += "Connection: " + connection + "\r\n";
    headers += "Content-Type: " + content_type + "\r\n";
    headers += (is_redirect_code(request.get_response_code()) ? "Location: " + request.get_requested_path() + "\r\n" : "");
    headers += (!is_chunked ? "Content-Length: " + content_lenght + "\r\n" : "");
    headers += (is_chunked ? "Transfer-Encoding: chunked\r\n" : "");

    headers += "\r\n";
}

bool Response::response_generate(std::string& response)
{
    bool readed;

    // body read
    if(request.get_response_code() == 200)
        readed = read_and_fill(request.get_path_fd(), body);
    else if ((!is_redirect_code(request.get_response_code())))
        get_static_page(request.get_response_code(), body);

    // generate headers
    if(response_stat == RESPONSE_START)
    {
        headers_gen();
        response.append(headers);
        response_stat = HEADER_GENERATED;
    }

    if(is_chunked)
    {
        if(readed)
        {
            std::string lenght = intToHex(static_cast<int>(body.length()));
            response.append(lenght + "\r\n");
            response.append(body);
            response.append("\r\n");
            body.clear();
            return false;
        }
        else
        {
            response.append("0\r\n\r\n");
            return true;
        }
    }

    response.append(body);

    return true;
}

bool Response::delete_response(std::string& response)
{
    response = "HTTP/1.1 " + int_to_string(request.get_response_code()) + " "+ request.get_response_msg() + "\r\n";
    response += "Content-Length: 0\r\n";
    response += "Connection: close\r\n";
    response += "\r\n";
    return true;
}

bool Response::get_response(std::string &response)
{
    if(request.get_method() == "DELETE")
        return delete_response(response);

    if(cgi_res()){
        response.append(_response);
        return true;
    }

    return response_generate(response);
}
