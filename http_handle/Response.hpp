#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "Request.hpp"
#include "Errors_code.hpp"

class Response
{
    private:
        Request& request;
        std::string _response;
        std::string file_data;
        std::string headers;
        std::string body;
        int response_stat;
        bool is_chunked;
        long file_size;

    public:
        Response(Request&);
        bool response_generate(std::string&);
        std::string get_default_err_page(int);
        bool get_response(std::string &response);
        bool read_and_fill(int fd, std::string& file_data);
        bool get_static_page(int, std::string&);
	    std::string error_page_generate(int http_status_code);
        bool is_standared_file(const std::string &extention);
	    std::string  generate_cgi_output(std::string &file_path);
        bool cgi_res(void);
        void headers_gen(void);
        bool delete_response(std::string&);

};

enum response_level
{
    RESPONSE_START = 7,
    HEADER_GENERATED = 8,
    // BODY_GEN = 8,
    RESPONSE_FINISH = 9
};

#endif
