#ifndef CGI_HANDLER_HPP
#define CGI_HANDLER_HPP

#include <string>
#include <map>
#include <iostream>
#include "Request.hpp"
#include "Response.hpp"

class Cgi_handler 
{
    public:
        ~Cgi_handler ();

        void set_cgi_path(std::string& cgi_path);
        void set_cgi_headers(Request &request, std::string &relative_path);
        char** get_cgi_headers();
        void run_http_request(Request &request, Response &response, std::string &cgi_path, std::string &file_path);
        std::string& get_cgi_response();

    private:
        std::string cgi_path;
        std::map<std::string, std::string> query_headers;
        char **cgi_headers_char;
        std::string response;
};

#endif 
