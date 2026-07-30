#include "Request.hpp"
#include "../src/HttpStatusEnum.hpp"

bool Request::try_open(std::string path, int& fd)
{
    if(get_response_code() != 200)  
        return false;

    if(access(path.c_str(), R_OK) == -1)
    {
        if(errno == ENOENT){
            set_response_code(404);
            set_response_msg("Not Found");
            return false;
        }
        else if (errno == EACCES) {
            set_response_code(403);
            set_response_msg("Forbidden");
            return false;
        }
        else{
            set_response_code(500);
            set_response_msg("Internal Server Error");
            return false;
        }
    }

    fd = open(path.c_str(), O_RDONLY);
    if(fd == -1){
            set_response_code(500);
            set_response_msg("Internal Server Error");
            return false;
    }
    return true;
}

std::string Request::find_directory_index(std::string path, int is_php_index)
{
    const char* indexs[2] = {"index.html", "index.htm"};
    std::string php_index = "index.php";

    DIR* dir = opendir(path.c_str());
    if(!dir){
        fill_err_request(500, "Internal Server Error");
        return "";
    }

    struct dirent* entry;
    while((entry = readdir(dir)))
    {
        for(unsigned int i = 0; i < sizeof(indexs) / sizeof(indexs[0]); i++){
            if(!is_php_index && !strcmp(entry->d_name, indexs[i])){
                closedir(dir);
                return indexs[i];
            }
        }
        if(is_php_index && !strcmp(entry->d_name, "index.php"))
            return php_index;
    }
    closedir(dir);
    return "";
}

bool Request::join_to_index(void)
{
    if(requested_path[requested_path.length() - 1] != '/'){  // && requested_path != "./"){
        std::string location_path = "http://" + get_header("Host") + "/" + requested_path + "/";
        set_response_code(301);
        set_response_msg("Moved Permanently");
        requested_path = location_path;
        return true;
    }

    std::string index;
    std::vector<std::string> conf_indexs;
    if (isLocation && location.getIndexes().size())
    {
        conf_indexs = location.getIndexes();
    }
    else if (!isLocation && config.get_indexes_files().size())
    {
        conf_indexs = config.get_indexes_files();
    }

    if(!conf_indexs.empty()){
        for(size_t i = 0; i < conf_indexs.size(); i++){
            if(try_open(requested_path + conf_indexs[i], path_fd)){
                requested_path += conf_indexs[i];
                return true;
            }
        }
    }
    if(requested_path.empty())
    {
        index = find_directory_index(requested_path, 0);
        if(index.empty() && get_response_code() == 500)
            return false;
        if(!index.empty() && try_open(requested_path + index, path_fd)){
            requested_path += index;
            return true;
        }
    }

    bool auto_index = (isLocation ? location.getAutoIndex() : config.get_autoindex());
    if(auto_index)
    {
        fill_err_request(HTTP_OK, "OK");
        path_fd = -3; 
        return false;
    }
    else
    {
        fill_err_request(HTTP_FORBIDDEN, "Forbiden");
        return false;
    }
    return true;
}

bool Request::get_request(void)
{
    if(check_path_type(requested_path.c_str()) == 1){
        if(try_open(requested_path, path_fd))
            return true;
    }
    else if(check_path_type(requested_path.c_str()) == 0){
        if(join_to_index())
            return true;
    }
    else{
        fill_err_request(HTTP_NOT_FOUND, "Not Found");
        return false;
    }
    return true;
}

bool Request::delete_request(void)
{
    std::string file_path = this->get_requested_path();
    int path_type = check_path_type(file_path.c_str());
    switch(path_type)
    {
        case -1 :
            this->fill_err_request(HTTP_NOT_FOUND, "Page not found");
            break;
        case 0 :
            this->fill_err_request(HTTP_FORBIDDEN, "Forbidden");
            break;
        case 1:
            if (access(file_path.c_str(), W_OK) == -1)
            {
                if (errno == EACCES)
                    this->fill_err_request(HTTP_FORBIDDEN, "Forbidden");
                else
                    this->fill_err_request(500, "Internal error");
            }
            this->fill_err_request(HTTP_NO_CONTENT, "No content");
    }
    return true;
}

int directory_exists(const char *path) // move this to utils
{
    struct stat sb;
    if (stat(path, &sb) == 0 && S_ISDIR(sb.st_mode)) {
        return 1; // Directory exists
    }
    return 0;     // Directory does not exist or is not a directory
}

bool Request::open_temp_file(void)
{
    std::string dir_path = "/tmp/webserv42";
    if(check_path_type(dir_path.c_str()) != 0)
    {
        fill_err_request(HTTP_INTERNAL_SERVER_ERROR, "Internal Server Error");
        return false;
    }
    std::string base_name("/tmp/webserv42/webserv_temp_"); // should be this but i will create in root project for now
    for(int i = 0; ; i++){
        temp_file = base_name + int_to_string(i);
        if((temp_fd = open(temp_file.c_str(), O_CREAT | O_RDWR | O_EXCL, 0600)) >= 0)
            break;
    }
    return true;
    // unlink(file_name.c_str());
}

void write_chars(std::string name, std::string s)
{
    (void)name;
    for(size_t i = 0; i < s.length(); i++){
        if (s[i] == '\r') std::cerr << "/r";
        else if (s[i] == '\n') std::cerr << "/n\n";
        else std::cerr << s[i];
    }
}

int Request::get_chunk_lenght(void)
{
    size_t pos;
    size_t sep;
    size_t _chunk_lenght;

    pos = chunked_body.find("\r\n");
    if(pos == std::string::npos)
        return -1;
    sep = chunked_body.find(";");
    if(sep == std::string::npos || sep > pos) sep = pos;

    _chunk_lenght = hexToDecimal(chunked_body.substr(0, sep)); // should use the other one that return -1 to check if 0 not from an error
    chunked_body.erase(0, pos + 2); // for "\r\n"

    // check if still not received that lenght in the chunk

    return _chunk_lenght;
}

bool Request::chunked_handle(void)
{
    // check if it is above the max_body_size
    if(config.get_client_max_body_size() >= 0 && file_counter > config.get_client_max_body_size()){
        fill_err_request(413, "Content Too Large");
        return true;
    }

    if(chunk_wait == false){
        chunk_lenght = get_chunk_lenght();
        if(chunk_lenght == -1){
            return false;
        }
        chunk_wait = true;
    }

    if(chunk_lenght == 0){
        if (chunked_body.substr(0, 2) == "\r\n")
            chunked_body.erase(0, 2);
        return true;
    }
    if(chunked_body.length() < static_cast<size_t>(chunk_lenght + 2)) return false;

    body = chunked_body.substr(0, chunk_lenght);
    chunked_body.erase(0, chunk_lenght + 2); // there is "\r\n" at the end but not sure in case of chunk merged with other

    write(temp_fd, body.c_str(), body.length());
    file_counter += body.length();
    body.clear();

    chunk_wait = false; // now chunk is finish, should start with the next one

    // check that the final "0\r\n\r\n" is reached
    if(chunked_body == "0\r\n\r\n")
        return true;

    return false;

}

bool Request::upload(void)
{
    std::string boundary = "--" + get_boundary();
    std::string last_boundary = boundary + "--";

    while (true)
    {
        if (is_uploading && filename_fd != -1) {
            size_t boundary_pos = multipart_body.find(boundary);
            if (boundary_pos == std::string::npos)
            {
                write(filename_fd, multipart_body.c_str(), multipart_body.size());
                multipart_body.clear();
                return true; // wait for next chunk
            }
            else
            {
                write(filename_fd, multipart_body.c_str(), boundary_pos);

                close(filename_fd);
                filename_fd = -1;
                is_uploading = false;

                multipart_body.erase(0, boundary_pos);
                continue;
            }
        }

        size_t start = multipart_body.find(boundary);
        if (start == std::string::npos)
            break; // incomplete wait for more

        start += boundary.length();

        if (multipart_body.compare(start, 2, "--") == 0)
        {
            multipart_body.clear(); // last boundary
            return true;
        }
        if (multipart_body.compare(start, 2, "\r\n") == 0)
            start += 2;

        // Find headers
        size_t headers_end = multipart_body.find("\r\n\r\n", start);
        if (headers_end == std::string::npos)
            break; // incomplete headers

        std::string headers = multipart_body.substr(start, headers_end - start);
        multipart_body.erase(0, headers_end + 4);

        size_t filename_pos = headers.find("filename");
        if (filename_pos != std::string::npos) {
            size_t first_quote = headers.find("\"", filename_pos);
            size_t second_quote = headers.find("\"", first_quote + 1);
            if (first_quote != std::string::npos && second_quote != std::string::npos) {
                filename = headers.substr(first_quote + 1, second_quote - first_quote - 1);
                std::string base_path = location.get_upload_path() + filename;
                filename_fd = open(base_path.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if(filename_fd == -1) continue;
                is_uploading = true;
            }
        }

    }

    return true;
}

bool Request::appendBodyToFile(const std::string& body_part)
{
    if(get_header("Transfer-Encoding") == "chunked")
    {
        chunked_body += body_part;
        if(!chunked_handle())
            return false;
        return true;
    }
    else if(get_header("Content-Type").find("multipart/form-data") != std::string::npos)
    {
        multipart_body += body_part;

        // write on temp file
        write(temp_fd, body_part.c_str(), body_part.length());
        file_counter += body_part.length();

        if(!location.get_upload_path().empty() && !upload())
            return false;
        return true;
    }

    write(temp_fd, body_part.c_str(), body_part.length());
    file_counter += body_part.length();

    return true;
}

bool Request::post_path_valid(void)
{
    std::string path = requested_path;
    std::string index;
    char last_slash = path[path.length() - 1];

    if(check_path_type(requested_path.c_str()) == 0) // case of post to a dirctory
    {
        if(last_slash != '/')
        {
            fill_err_request(HTTP_NOT_FOUND, "Not Found");
            return false;
        }
        index = find_directory_index(requested_path, 1);
        path = requested_path + index;
        if(!index.empty() && !access(path.c_str(), R_OK)){
            requested_path += index;
            return true;
        }
        fill_err_request(HTTP_NOT_FOUND, "Not Found");
        return false;
    }
    return true;
}

bool Request::post_request(std::string &req)
{
    if(!post_path_valid())
    {
        portion_step = REQUEST_FINISH;
        return true;
    }

    if(portion_step == BODY_LEV_OPEN_FILE){
        if(!open_temp_file())
        {
            portion_step = REQUEST_FINISH;
            return true;
        }
        portion_step = BODY_COLLECT;
    }

    if(!appendBodyToFile(req))
        return false;

    if(file_counter == string_to_int(get_header("Content-Length"))  || get_header("Transfer-Encoding") == "chunked")
    {
        portion_step = REQUEST_FINISH;
        close(temp_fd);
        return true;
    }
    return false;
}
