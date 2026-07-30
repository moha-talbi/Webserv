#ifndef REQUEST_HPP
#define REQUEST_HPP

#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <string>
#include <sstream>
#include <algorithm>
#include <vector>
#include <map>
#include "../src/ServerHost.hpp"
#include "../src/LocationConfig.hpp"
#include "../src/utils/utils.hpp"
// #include "Error_response.hpp"
#include "Request_parse.hpp"

#include <dirent.h>
#include <cstring>

#define USER_GOINFRE_PATH ""

class Request : public Request_parse
{
    private:
        std::string request;
        std::string body;
        ServerHost config;
        std::vector<ServerHost>& hosts_conf;
        bool isLocation;
        std::string requested_path;

        std::string temp_file;
        int temp_fd;
        int file_counter;
        std::string chunked_body;
        ssize_t chunk_lenght;
        bool chunk_wait;

        std::ifstream data_file;
        std::string multipart_body;
        std::string filename;
        int filename_fd;
        std::string body_content;
        bool is_uploading;
        // std::ostream out_file;
        
        int portion_step;  // 0 first line + headders collection  1 fl and headers parse  2 body handle  3 finish request

        int path_fd;


    public:
        ServerHost& get_config(void);

        Request(std::vector<ServerHost>&);
        ~Request();
        // void parse(void);
        int request_handle(std::vector<char>);
        int get_full_request(std::string&);

        std::string get_requested_path(void);
        int get_path_fd(void);

        bool path_handle(void);

        // routing path
        void routing_path(void);
        // LocationConfig& get_location(void);

        // methods handle
        bool get_request(void);
        bool post_request(std::string&);
        bool delete_request(void);

        // post 
        bool open_temp_file(void);
        bool appendBodyToFile(const std::string&);
        bool chunked_handle(void);
        int get_chunk_lenght(void);
        bool upload(void);
        bool post_path_valid(void);

        std::string get_temp_file(void);
        int get_body_fd(void);

        // for directory, try to find the correct index and check if there auto index there or return a forbiden http error
        bool join_to_index(void);
        std::string find_directory_index(std::string path, int is_php_index); // open directory and try find propriate index{.html, .php}

        // is_?
        // bool is_file_or_dir(std::string&);
        bool try_open(std::string, int&);
};


enum request_level
{
    START = 0,
    LINE_HEADER_LEV = 1,
    L_H_PARSE = 2,
    BODY_LEV_OPEN_FILE = 3,
    BODY_COLLECT = 4,
    REQUEST_FINISH = 5,
};

#endif
