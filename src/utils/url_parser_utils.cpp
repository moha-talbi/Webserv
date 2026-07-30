#include <cctype>
#include <iostream>
#include <sys/stat.h>
#include <vector>
#include <sstream>
#include <cmath> 
#include <sstream>
#include "utils.hpp"

std::vector<std::string> split(std::string text, char a)
{
	std::vector<std::string> result;
	size_t start = 0;
	size_t end = 0;
	while (start < text.size())
	{
		while (start < text.size() && text[start] == a)
			start++;
		end = start;
		while (end < text.size() && text[end] != a)
			end++;
		if (text.substr(start, end - start).size())
			result.push_back(text.substr(start, end - start));
		start = end;
	}
	return result;
}

bool is_valid_host(const std::string &path)
{
	for (size_t i =0; i < path.size();++i)
	{
		if (i && path[i] == ':' && path[i+1] == '\0')
			return false;
	}
	std::vector<std::string> s = split(path, ':');

	if (s.empty() || s.size() > 2)
		return false;
        const int MAX_PORT_NUMBER = 65535;
	if (s.size() == 2)
	{
		if (s[1].empty() || !is_string_alnum(s[1]))
			return false;
		int port = string_to_int(s[1]);
		if (!(0 <= port && port <= MAX_PORT_NUMBER))
			return false;
	}
	for (size_t i =0 ; i < s[0].size();++i)
	{
		char c = s[0][i];
		if (c == '-' && i == 0)
			return false;
		if (!std::isalnum(c) && c != '-' && c != '.')
			return false;
		if (c == '.' && s[0][i+1] == '\0')
			return false;
	}
	return true;
}

bool is_controll_characters(char c)
{
	return ((0 <= c && c <= 31) || c == 127);
}

bool is_hex_digit(char c) 
{
    return std::isxdigit(static_cast<unsigned char>(c));
}

int encode_url_string(const std::string &hex)
{
    int value = -1;
    std::istringstream stream(hex); // 0x10
    stream >> std::hex >> value;
    if (stream.fail() || value < 0 || value > 255)
        return -1;
    return value;
}

std::string decode_value(const std::string &path)
{
	size_t url_place = 0;
	std::string result = path;
	while ((url_place = result.find("%", url_place)) != std::string::npos)
	{
		std::string uri_expression = result.substr(url_place + 1, 2);
		if (uri_expression.size() < 2)
		{
			url_place ++;
			continue;
		}
		if (!is_hex_digit(uri_expression[0]) || !is_hex_digit(uri_expression[1]))
		{
			url_place ++;
			continue;
		}
		int replaced_char = encode_url_string(uri_expression);
		if (replaced_char == -1)
		{
			url_place ++;
			continue;
		}
		// return path;
		result.replace(url_place, 3, 1, replaced_char);
		url_place++;
	}
	return result;
}

bool is_valid_page(const std::string &path, bool is_last_section)
{
	size_t question_pos = std::string::npos;
	size_t question_count = 0;
	size_t i = 0;

	size_t hashtag_pos = std::string::npos;
	size_t hashtag_count = 0;
	for (i=0; i < path.size();++i)
	{
		if (path[i] == '?')
		{
			question_pos = i;
			question_count++;
		}
		if (path[i] == '#')
		{
			hashtag_pos = i;
			hashtag_count++;
		}
		if (hashtag_count > 1 || question_count > 1)
			return false;
	}
	if (question_pos != std::string::npos && hashtag_pos < question_pos)
		return false;
	size_t and_pos = path.find('&');
	if (and_pos < question_pos)
		return false;
	size_t equal_pos = path.find('=');
	if (equal_pos < question_pos)
		return false;
	std::string allowed_char =  "-_.~%";
	if (is_last_section)
		allowed_char += "#?&=";
	for (i=0; i < path.size();++i)
	{
		char c=path[i];
		if (i && (path[i] == '?' || path[i] == '&') && path[i] == path[i-1])
			return false;
		if (i && (path[i] == '=' || path[i]=='\0') && (path[i - 1] == '?' || path[i-1] == '&' ))
			return false;
		if (i && path[i] == '&' && path[i - 1] == '?' )
			return false;
		if (!std::isalnum(c) && allowed_char.find(c) == std::string::npos)
			return false;
	}
	if (i && (path[i] == '=' || path[i]=='\0') && (path[i - 1] == '?' || path[i-1] == '&' ))
			return false;
	return true;
}

bool is_valid_url_path(const std::string &path)
{
	if (path.empty())
		return false;
	if (path.find("//") != std::string::npos || path.find("..") != std::string::npos)
		return false;
	std::vector<std::string> s = split(path, '/');
	for (size_t i=0; i < s.size();++i)
	{
		if (i == 0 && !is_valid_host(s[0]))
			return false;
		else if (i!=0 && !is_valid_page(s[i], i == s.size() - 1))
			return false;
		std::string result = decode_value(path);
		if (result.empty())
			return false;
	}
	return true;
}

bool is_valid_url(const std::string &path)
{
	if (path.empty())
		return false;
	size_t  i = 0;
	if (path.find("http://") != std::string::npos)
		i+=7;
	else if (path.find("https://") != std::string::npos)
		i+=8;
	if (path.find("//", i) != std::string::npos || path.find("..") != std::string::npos)
		return false;
	std::vector<std::string> s = split(path.substr(i), '/');
	if (s.empty()) return false;
	for (size_t i=0; i < s.size();++i)
	{
		if (s[i].empty()) return false;
		if (i== 0 && !is_valid_host(s[0]))
			return false;
		else if (i!=0 && !is_valid_page(s[i], i == s.size() - 1))
			return false;
	}
	return true;
}

bool is_valid_subdomain(std::string &path)
{
	if (path.find("//") != std::string::npos || path.find("..") != std::string::npos || path[0] != '/')
		return false;
	if (path.find("#") != std::string::npos || path.find("?") != std::string::npos || path.find("=") != std::string::npos)
		return false;
	std::vector<std::string> s = split(path, '/');
	return s.size();
}