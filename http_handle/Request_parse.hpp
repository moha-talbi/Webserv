#ifndef REQUEST_PARSE_HPP
#define REQUEST_PARSE_HPP

// #include "Request.hpp"
#include <algorithm>
#include <sstream>
#include <dirent.h>
#include "../src/ServerHost.hpp"
#include "../src/LocationConfig.hpp"
#include "response_status.hpp"
#include "utils.hpp"
#include "../src/utils/utils.hpp"

class Request_parse : public response_status
{
    protected:
        LocationConfig location;
        
    private:
        ServerHost& config;
        std::vector<ServerHost>& hosts_conf;
        // Error_response& error;
        bool isLocation;

        std::string method;
        std::string path;
        std::string full_path;
        std::map<std::string, std::string> query;
        std::string http_v;
        std::map<std::string, std::string> headers;
        std::string body;

        // for Post
        std::ofstream tmp_file;
        std::string boundary;
        bool is_chunked;
        
    public:
        Request_parse(std::vector<ServerHost>&, ServerHost&);
        typedef std::map<std::string, std::string>::iterator m_it;
        // getters
        const std::string& get_method(void) const;
        const std::string& get_path(void) const;
        std::string& get_full_path(void);
        std::map<std::string, std::string>& get_query(void);
        const std::string& get_http_v(void) const;
        const std::string& get_header(const std::string& key) const;
        const std::string& get_body(void) const;
        const std::string get_boundary(void);

        LocationConfig& get_location(void);
        bool get_isLocation(void);

        void set_full_path(std::string);

        void fill_err_request(int, std::string);

        bool set_data(const std::string&);
        bool check_method(const std::string&);
        bool check_headers(std::string);
        bool find_host(void);
        bool check_is_location(void);
        bool check_path_query(std::string );
        bool check_query(std::string);
        bool check_path(std::string&);
        bool check_http_v(std::string);

        // post edit
        bool find_boundary(void);

        ServerHost& get_config(void);

};

#endif
