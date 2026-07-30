#pragma once
#include <string>
#include <vector>
#include <sys/stat.h>

bool is_stop_word(const std::string& token);
void right_trim(std::string& token);
std::vector<std::string>split(std::string text);
std::vector<std::string> split(std::string text, char a);
bool has_illegal_chars(const std::string &url);
// bool is_valid_subdomain(const std::string &url);
bool is_valid_protocol(const std::string &url);
bool extract_and_validate_protocol(const std::string &url, size_t i);
bool is_string_alnum(const std::string &param);
int	string_to_int(const std::string &param);
std::string int_to_string(int value);


bool is_valid_http_status(int status);

bool is_valid_http_error_status(int status);

int check_path(const char* path);
bool is_valid_directory_or_file(const std::string &path);

bool is_valid_url(const std::string &path);


bool is_valid_url_path(const std::string &path);
bool is_valid_host(const std::string &path);
int check_path_type(const char* path);
bool is_redirect_code(int);


char *convert_string_to_char(const std::string &str);
std::string capitalize_header(const std::string& header) ;

bool is_valid_page(const std::string &path, bool is_last_section);

bool is_valid_subdomain(std::string &path) ;