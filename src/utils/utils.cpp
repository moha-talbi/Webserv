#include "utils.hpp"
#include <cctype>
#include <iostream>
#include <sstream>
#include "../HttpStatusEnum.hpp"
#include <sys/stat.h>
#include <cstring>

bool is_stop_word(const std::string& token)
{
	return (token == "{" || token == "}" || token == ";");
}

void right_trim(std::string& token)
{
	if (token.empty())
		return ;
	size_t i = token.size() - 1;
	while (i != 0 && std::isspace(token[i]))
	{
		i--;
	}
	token = token.substr(0, i + 1);
}

std::vector<std::string> split(std::string text)
{
	std::vector<std::string> result;
	size_t start = 0;
	size_t end = 0;
	while (start < text.size())
	{
		while (start < text.size() && std::isspace(text[start]))
			start++;
		end = start;
		while (end < text.size() && !std::isspace(text[end]))
			end++;
		result.push_back(text.substr(start, end - start));
		start = end;
	}
	return result;
}

bool has_illegal_chars(const std::string &url)
{
	char illegal_domain_chars[] = {
		' ', '!', '"', '#', '$', '%', '&', '\'', '(', ')',
		'*', ',', ';', '<', '=', '>', '?',
		'[', '\\', ']', '^', '`', '{', '|', '}', '~', 0
	};
	size_t i = 0;
	size_t j = 0;

	while (url[i])
	{
		j = 0;
		while (illegal_domain_chars[j])
		{
			if (url[i] == illegal_domain_chars[j])
			{
				return true;
			}
			j++;
		}
		i++;
	}
	return false;
}

bool is_valid_protocol(const std::string &url)
{
	return url == "http" || url == "https";
}

bool is_string_alnum(const std::string &param)
{
	if(param.empty()) return false;

	for (size_t i = 0; i < param.size(); i++)
	{
		if (!std::isdigit(param[i]))
			return false;
	}
	return true;
}

int string_to_int(const std::string &param)
{
	int result;
	std::stringstream ss(param);
	ss >> result;
	return result;
}

std::string int_to_string(int value)
{
	std::stringstream ss;
	ss << value;
	return ss.str();
}

bool is_valid_http_status(int status)
{
	const HttpStatus all_http_statuses[] = {
		// 1xx
		HTTP_CONTINUE,
		HTTP_SWITCHING_PROTOCOLS,
		HTTP_PROCESSING,
		HTTP_EARLY_HINTS,
		// 2xx
		HTTP_OK,
		HTTP_CREATED,
		HTTP_ACCEPTED,
		HTTP_NON_AUTHORITATIVE_INFORMATION,
		HTTP_NO_CONTENT,
		HTTP_RESET_CONTENT,
		HTTP_PARTIAL_CONTENT,
		HTTP_MULTI_STATUS,
		HTTP_ALREADY_REPORTED,
		HTTP_IM_USED,
		// 3xx
		HTTP_MULTIPLE_CHOICES,
		HTTP_MOVED_PERMANENTLY,
		HTTP_FOUND,
		HTTP_SEE_OTHER,
		HTTP_NOT_MODIFIED,
		HTTP_USE_PROXY,
		HTTP_TEMPORARY_REDIRECT,
		HTTP_PERMANENT_REDIRECT,
		// 4xx
		HTTP_BAD_REQUEST,
		HTTP_UNAUTHORIZED,
		HTTP_PAYMENT_REQUIRED,
		HTTP_FORBIDDEN,
		HTTP_NOT_FOUND,
		HTTP_METHOD_NOT_ALLOWED,
		HTTP_NOT_ACCEPTABLE,
		HTTP_PROXY_AUTH_REQUIRED,
		HTTP_REQUEST_TIMEOUT,
		HTTP_CONFLICT,
		HTTP_GONE,
		HTTP_LENGTH_REQUIRED,
		HTTP_PRECONDITION_FAILED,
		HTTP_PAYLOAD_TOO_LARGE,
		HTTP_URI_TOO_LONG,
		HTTP_UNSUPPORTED_MEDIA_TYPE,
		HTTP_RANGE_NOT_SATISFIABLE,
		HTTP_EXPECTATION_FAILED,
		HTTP_IM_A_TEAPOT,
		HTTP_MISDIRECTED_REQUEST,
		HTTP_UNPROCESSABLE_ENTITY,
		HTTP_LOCKED,
		HTTP_FAILED_DEPENDENCY,
		HTTP_TOO_EARLY,
		HTTP_UPGRADE_REQUIRED,
		HTTP_PRECONDITION_REQUIRED,
		HTTP_TOO_MANY_REQUESTS,
		HTTP_REQUEST_HEADER_FIELDS_TOO_LARGE,
		HTTP_UNAVAILABLE_FOR_LEGAL_REASONS,
		// 5xx
		HTTP_INTERNAL_SERVER_ERROR,
		HTTP_NOT_IMPLEMENTED,
		HTTP_BAD_GATEWAY,
		HTTP_SERVICE_UNAVAILABLE,
		HTTP_GATEWAY_TIMEOUT,
		HTTP_VERSION_NOT_SUPPORTED,
		HTTP_VARIANT_ALSO_NEGOTIATES,
		HTTP_INSUFFICIENT_STORAGE,
		HTTP_LOOP_DETECTED,
		HTTP_NOT_EXTENDED,
		HTTP_NETWORK_AUTHENTICATION_REQUIRED
	};
	const size_t count = sizeof(all_http_statuses) / sizeof(HttpStatus);
	for (size_t i = 0; i < count; ++i)
	{
		if (all_http_statuses[i] == status)
			return true;
	}
	return false;
}

bool is_valid_http_error_status(int status)
{
	const HttpStatus error_http_statuses[] =
	{
		// 4xx
		HTTP_BAD_REQUEST,
		HTTP_UNAUTHORIZED,
		HTTP_PAYMENT_REQUIRED,
		HTTP_FORBIDDEN,
		HTTP_NOT_FOUND,
		HTTP_METHOD_NOT_ALLOWED,
		HTTP_NOT_ACCEPTABLE,
		HTTP_PROXY_AUTH_REQUIRED,
		HTTP_REQUEST_TIMEOUT,
		HTTP_CONFLICT,
		HTTP_GONE,
		HTTP_LENGTH_REQUIRED,
		HTTP_PRECONDITION_FAILED,
		HTTP_PAYLOAD_TOO_LARGE,
		HTTP_URI_TOO_LONG,
		HTTP_UNSUPPORTED_MEDIA_TYPE,
		HTTP_RANGE_NOT_SATISFIABLE,
		HTTP_EXPECTATION_FAILED,
		HTTP_IM_A_TEAPOT,
		HTTP_MISDIRECTED_REQUEST,
		HTTP_UNPROCESSABLE_ENTITY,
		HTTP_LOCKED,
		HTTP_FAILED_DEPENDENCY,
		HTTP_TOO_EARLY,
		HTTP_UPGRADE_REQUIRED,
		HTTP_PRECONDITION_REQUIRED,
		HTTP_TOO_MANY_REQUESTS,
		HTTP_REQUEST_HEADER_FIELDS_TOO_LARGE,
		HTTP_UNAVAILABLE_FOR_LEGAL_REASONS,
		// 5xx
		HTTP_INTERNAL_SERVER_ERROR,
		HTTP_NOT_IMPLEMENTED,
		HTTP_BAD_GATEWAY,
		HTTP_SERVICE_UNAVAILABLE,
		HTTP_GATEWAY_TIMEOUT,
		HTTP_VERSION_NOT_SUPPORTED,
		HTTP_VARIANT_ALSO_NEGOTIATES,
		HTTP_INSUFFICIENT_STORAGE,
		HTTP_LOOP_DETECTED,
		HTTP_NOT_EXTENDED,
		HTTP_NETWORK_AUTHENTICATION_REQUIRED
	};
	const size_t count = sizeof(error_http_statuses) / sizeof(HttpStatus);
	for (size_t i = 0; i < count; ++i)
	{
		if (error_http_statuses[i] == status)
			return true;
	}
	return false;
}

int check_path(const char* path) 
{
	struct stat path_stat;
	if (stat(path, &path_stat) != 0)
		return -1;
	if (S_ISDIR(path_stat.st_mode))
		return 0;
	if (S_ISREG(path_stat.st_mode))
		return 1;
	return -1;
}

bool is_valid_directory(const std::string &directory)
{
	return  (directory.size() <= 256 && directory.size() && directory.find("\\0") == std::string::npos);
}

bool is_valid_directory_or_file(const std::string &path)
{
	const int MAX_PATH_LENGTH_IN_LINUX = 4096;
	if ( path.size() > MAX_PATH_LENGTH_IN_LINUX || path.empty())
	{
		return false;
	}
	if (path.find("//") != std::string::npos)
	{
		return false;
	}
	size_t pos = 0;
	size_t current_pos = 0;
	while ((current_pos = path.find("/", pos + 1)) != std::string::npos)
	{
		if (!is_valid_directory(path.substr(pos, current_pos - pos)))
			return false;
		pos = current_pos;
	}
	if (pos != std::string::npos)
		return is_valid_directory(path.substr(pos));
	return true;
}

int check_path_type(const char* path)
{
	struct stat path_stat;
	if(stat(path, &path_stat) != 0){
		return -1;
	}
	
	if(S_ISDIR(path_stat.st_mode))
		return 0; // define is_directory as 0
	if(S_ISREG(path_stat.st_mode))
		return 1;  // is file --> 1

	return -1;
}

bool is_redirect_code(int code)
{
	return code == 301 || code == 302 || code == 307 || code == 308;
}

char *convert_string_to_char(const std::string &str)
{
	char *result =  new(std::nothrow) char[str.length() + 1];
	if (!result)
		return NULL;
	// Copy contents
	std::strcpy(result, str.c_str());
	return result;
}

std::string capitalize_header(const std::string& header) 
{
    std::string result = header;
    bool capitalizeNext = true;

    for (std::string::size_type i = 0; i < result.length(); ++i) {
        if (capitalizeNext && std::islower(static_cast<unsigned char>(result[i]))) {
            result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
        }

        capitalizeNext = (result[i] == '-');  // Capitalize next character after hyphen
    }

    return result;
}
