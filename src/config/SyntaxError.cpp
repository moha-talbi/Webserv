/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SyntaxError.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:45:05 by aoukouho          #+#    #+#             */
/*   Updated: 2025/09/03 15:06:15 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "SyntaxError.hpp"
#include "../utils/utils.hpp"
#include <cctype>
#include <cstddef>
#include <cstdlib> // for strtol
#include <errno.h>
#include <iostream>
#include <limits.h>
#include <set>
#include <sstream>
#include <string>
#include <vector>

SyntaxError::SyntaxError() {}

bool SyntaxError::checkSyntax(const std::vector<Token> &tokens) {
  size_t brace_count = 0;
  if (tokens.empty())
    return true;

  std::string curr;
  std::string prev;
  for (size_t i = 0; i < tokens.size(); i++) {
    curr = tokens[i].get_directive();
    prev = i ? tokens[i - 1].get_directive() : "";
    if (curr == "{")
      ++brace_count;
    else if (curr == "}")
      --brace_count;
    if ((curr == ";" && prev == "{") || (prev == ";" && curr == "{") ||
        (prev == "{" && curr == "{") || (prev == "}" && curr == "{") ||
        (prev == "{" && curr == "}")) {
      std::cerr << "[ERROR] Syntax error: unexpected sequence " << prev << " "
                << curr << "\n";
      return true;
    }
  }
  if (brace_count != 0) {
    std::cerr << "[ERROR] Syntax error: unmatched braces, check for missing "
                 "'{' or '}'\n";
    return true;
  }
  return false;
}

bool SyntaxError::is_valid_level_one_directive(const Token &token) {
  std::string level_one_directives[] = {
      "listen", "host",  "server_name", "error_page", "client_max_body_size",
      "root",   "index", "location",    "autoindex",  "allow_methods"};
  size_t i = 0;
  size_t directives_length = sizeof(level_one_directives) / sizeof(std::string);
  for (; i < directives_length; i++) {
    if (token.get_directive() == level_one_directives[i])
      return true;
  }
  std::cerr << "[ERROR] Invalid directive " << token.get_directive() << "\n";
  return false;
}

bool SyntaxError::is_valid_level_two_directive(const Token &token, bool is_cgi_location) 
{
  const std::string file_location_tokens[] = {
      "root",   "autoindex", "allow_methods", "index",
      "return", "alias",     "error_page",    "upload_path"};
  const std::string cgi_tokens[] = {"cgi_path", "cgi_ext"};

  const std::string *tokens = NULL;
  size_t token_count = 0;

  if (is_cgi_location) {
    tokens = cgi_tokens;
    token_count = sizeof(cgi_tokens) / sizeof(cgi_tokens[0]);
  } else {
    tokens = file_location_tokens;
    token_count =
        sizeof(file_location_tokens) / sizeof(file_location_tokens[0]);
  }
  // check if directive exist in the block
  std::string directive = token.get_directive();
  size_t i = 0;
  for (; i < token_count; i++) 
  {
    if (tokens[i] == directive)
      break;
  }
  if (i == token_count) 
  {
    std::cerr << "[ERROR] Invalid directive " << directive << (is_cgi_location ? "inside cgi location" : "inside regular location") << "\n";
    return false;
  }
  return true;
}

bool SyntaxError::check_if_port_is_valid(const std::string &param) {
  int port;
  const int MAX_PORT_NUMBER = 65535;
  if (!is_string_alnum(param))
    return false;
  std::stringstream ss(param);
  ss >> port;
  return !ss.fail() && port >= 0 && port <= MAX_PORT_NUMBER;
}

bool SyntaxError::validateLevelZeroDirective(const Token &token) {
  if (token.get_directive() != "server") {
    std::cerr << "[ERROR] Exepect 'server' directive, got"
              << token.get_directive() << "\n";
    return true;
  }
  if (token.get_params_length()) {
    std::cerr << "[ERROR] directive server does not accept parameters\n";
    return true;
  }
  return false;
}

bool SyntaxError::validateLevelOneDirective(const Token &token) {
  std::string directive = token.get_directive();
  std::vector<std::string> params = token.get_params();
  if (directive == "listen") {
    if (params.size() != 1) {
      std::cerr << "[ERROR] 'listen' directive requires exactly one parameter.\n";
      return true;
    }
    if (!check_if_port_is_valid(params[0])) {
      std::cerr << "[ERROR] 'server_name' directive has invalid URL: " << params[0] << "\n";
      return true;
    }
  } else if (directive == "host") {
    if (params.size() != 1) {
      std::cerr << "[ERROR] 'host' directive requires exactly one parameter.\n";
      return true;
    }
    if (!is_valid_ip(params[0])) {
      std::cerr << "[ERROR] 'host' directive has invalid IP address: " << params[0] << "\n";
      return true;
    }
  } else if (directive == "server_name") {
    if (params.size() != 1) {
      std::cerr << "[ERROR] 'server_name' directive requires at least two " "parameters.\n";
      return true;
    }
    if (!is_valid_url(params[0])) {
      std::cerr << "[ERROR] 'server_name' directive has invalid URL: " << params[0] << "\n";
      return true;
    }
  } 
  else if (directive == "error_page") {
      if (params.size() < 2) {
        std::cerr << "[ERROR] 'error_page' directive requires at least two parameters.\n";
        return true;
      }
      size_t i = 0;
      while (i < params.size() - 1) 
      {
        if (params[i][0] == '/' ||  !is_string_alnum(params[i]) ) {
          std::cerr << "[ERROR] 'error_page' status code must be alphanumeric: " << params[i] << "\n";
          return true;
        }
        int page;
        std::stringstream ss(params[i]);
        ss >> page;
        if (ss.fail() || !is_valid_http_error_status(page)) 
        {
          std::cerr << "[ERROR] Invalid HTTP error code in 'error_page': " << params[i] << "\n";
          return true;
        }
        i++;
      }
      if (!this->is_valid_directory_path(params[i], false))
      {
          std::cerr << "[ERROR] Invalid path in 'error_page': " << params[i] << "\n";
          return true;
      }
  }
  else if (directive == "location") {
    if (params.size() != 1) 
    {
      std::cerr << "[ERROR] 'location' directive requires one params\n";
      return true;
    }
    if (params[0] != "cgi-bin" && (!is_valid_subdomain(params[0])))
    {
      std::cerr << "[ERROR] Invalid 'location' directive paramter\n";
      return true;
    }
  }
  else if (directive == "client_max_body_size") {
    if (params.size() != 1) {
      std::cerr << "[ERROR] 'client_max_body_size' directive requires exactly "
                   "one parameter.\n";
      return true;
    }
    if (!is_string_alnum(params[0])) {
      std::cerr << "[ERROR] Invalid value for 'client_max_body_size': " << params[0] << "\n";
      return true;
    }
    std::stringstream ss(params[0]);
    int result;
    ss >> result;
    if (ss.fail()) {
      std::cerr << "[ERROR] Failed to parse 'client_max_body_size' value: " << params[0] << "\n";
      return true;
    }
  } else if (directive == "root") {
    if (params.size() != 1) {
      std::cerr << "[ERROR] 'root' directive requires exactly one parameter.\n";
      return true;
    }
    if (!this->is_valid_directory_path(params[0], false))
    {
        std::cerr << "[ERROR] Invalid path in 'root': " << params[0] << "\n";
        return true;
    }
  } 
  else if (directive == "index") {
    if (params.size() == 0) {
      std::cerr << "[ERROR] 'index' directive requires at least one parameter.\n";
      return true;
    }
    else if (!is_valid_directory_or_file(params[0]))
    {
      std::cerr << "[ERROR] 'root' directive requires a valid path.\n";
      return true;
    }

  } else if (directive == "allow_methods") {
    std::set<std::string> methods;

    methods.insert("POST");
    methods.insert("GET");
    methods.insert("DELETE");
    std::set<std::string> found_methods;
    for (size_t i = 0; i < params.size(); ++i) {
      if (methods.find(params[i]) == methods.end()) {
        std::cerr << "[ERROR] Invalid HTTP method in 'allow_methods': "
                  << params[i] << "\n";
        return true;
      }
      if (found_methods.find(params[i]) != found_methods.end()) {
        std::cerr << "[ERROR] Duplicate method in 'allow_methods': "
                  << params[i] << "\n";
        return true;
      }
      found_methods.insert(params[i]);
    }
  } else if (directive == "autoindex") {
    if (params.size() != 1 || (params[0] != "on" && params[0] != "off")) {
      std::cerr
          << "[ERROR] 'autoindex' expects a single parameter: 'on' or 'off'";
      return true;
    }
  }
  return false;
}


bool SyntaxError::is_valid_directory_path(const std::string &path, bool is_relative_path) 
{
  if (path.empty())
    return false;
  if (!is_relative_path &&  (path.compare(0,1,"/") && path.compare(0,2,"./")  ))
    return false;
  if (path.find("//") != std::string::npos)
    return false;
  std::string valid_chars = "-_./";
  for (size_t i = 0; i < path.size(); i++) {
    if (!std::isalnum(path[i]) && valid_chars.find(path[i]) == std::string::npos)
      return false;
  }
  return true;
}

bool SyntaxError::validateLevelTwoDirective(const Token &token) 
{
  std::string directive = token.get_directive();
  std::vector<std::string> params = token.get_params();

  if (params.empty())
    return true;

  if (directive == "autoindex") {
    if (params.size() != 1 || (params[0] != "on" && params[0] != "off")) {
      std::cerr << "[ERROR] 'autoindex' expects a single parameter: 'on' or "
                   "'off'. Got: ";
      for (size_t i = 0; i < params.size(); ++i)
        std::cerr << params[i] << " ";
      std::cerr << "\n";
      return true;
    }
  } 
  else if (directive == "alias") {
    if (params.size() != 1) {
      std::cerr << "alias require one parameter\n";
      return true;
    }
    if (!is_valid_subdomain(params[0])) 
    {
      std::cerr << "Invalid path paramter in alias\n";
      return true;
    }
  }
  else if (directive == "upload_path") {
    if (params.size() != 1) {
      std::cerr << "upload_path require one parameter\n";
      return true;
    }
    if (!this->is_valid_directory_path(params[0], true)) {
      std::cerr << "Invalid directory paramter in upload path\n";
      return true;
    }
    // if (params[0][0] == '.')
  } else if (directive == "allow_methods") {
    std::set<std::string> methods;

    methods.insert("POST");
    methods.insert("GET");
    methods.insert("DELETE");
    methods.insert("PUT");
    methods.insert("OPTIONS");
    std::set<std::string> found_methods;
    for (size_t i = 0; i < params.size(); ++i) {
      if (methods.find(params[i]) == methods.end()) {
        std::cerr << "[ERROR] Invalid HTTP method in 'allow_methods': "
                  << params[i] << "\n";
        return true;
      }
      if (found_methods.find(params[i]) != found_methods.end()) {
        std::cerr << "[ERROR] Duplicate method in 'allow_methods': "
                  << params[i] << "\n";
        return true;
      }
      found_methods.insert(params[i]);
    }
  } 
  else if (directive == "return") 
  {
    if (params.size() == 1 || !is_string_alnum(params[0])) {
      std::cerr << "[ERROR] Invalid HTTP status code in 'return': " << params[0] << "\n";
      return true;
    }
    std::stringstream ss(params[0]);
    int httpstatus;
    ss >> httpstatus;
    if (ss.fail() || !is_valid_http_status(httpstatus)) {
      std::cerr << "[ERROR] HTTP status code in 'return' must be a valid http status code. Got: " << params[0] << "\n";
      return true;
    }
    std::string redirect_to = params[1];
    if (redirect_to.find("/") != 0 && redirect_to.find("http://") != 0 &&
        redirect_to.find("https://") != 0) {
      std::cerr << "[ERROR] Invalid redirect path in 'return': " << redirect_to
                << "\n";
      return true;
    }
  } else if (directive == "error_page") {
    if (params.size() < 2) {
      std::cerr << "[ERROR] 'error_page' directive requires at least two " "parameters.\n";
      return true;
    }
    size_t i = 0;
    while (i < params.size() - 1) {
      if (params[i][0] == '/' ||  !is_string_alnum(params[i]) ) {
        std::cerr << "[ERROR] 'error_page' status code must be alphanumeric: "
                  << params[i] << "\n";
        return true;
      }
      int page;
      std::stringstream ss(params[i]);
      ss >> page;
      if (ss.fail() || !is_valid_http_error_status(page)) {
        std::cerr << "[ERROR] Invalid HTTP error code in 'error_page': " << params[i] << "\n";
        return true;
      }
      i++;
    }
    if (!this->is_valid_directory_path(token.get_params()[i], false)) 
    {
        std::cerr << "[ERROR] Invalid path in 'error_page'\n";
        return true;

    }
  } 
  else if (directive == "cgi_path") {
    for (size_t i = 0; i < token.get_params_length(); i++) {
      if (!this->is_valid_directory_path(token.get_params()[i], false)) {
        std::cerr << "[ERROR] Invalid directory path in 'cgi_path': "
                  << token.get_params()[i] << "\n";
        return true;
      }
    }
  } else if (directive == "cgi_ext") {
    for (size_t i = 0; i < token.get_params_length(); i++) {
      if (!this->is_valid_extention(token.get_params()[i])) {
        std::cerr << "[ERROR] Invalid file extension in 'cgi_ext': " << token.get_params()[i] << "\n";
        return true;
      }
    }
  }
  else if (directive == "root") {
    if (params.size() != 1) {
      std::cerr << "[ERROR] 'root' directive requires exactly one parameter.\n";
      return true;
    }
    if (!this->is_valid_directory_path(params[0],false))
    {
        std::cerr << "[ERROR] Invalid path in 'root': " << params[0] << "\n";
        return true;
    }
  }
  return false;
}

bool SyntaxError::is_valid_extention(const std::string &extention) {
  if (extention.empty() || extention[0] != '.')
    return false;
  std::string allowed_strs = "_.-";
  for (size_t i = 1; i < extention.size(); i++) {
    if (!std::isalnum(extention[i]) &&
        allowed_strs.find(extention[i]) == std::string::npos)
      return false;
  }
  return true;
}

bool SyntaxError::is_valid_ip(const std::string &ip) {
  if (ip.empty())
    return false;
  std::string expression;
  std::stringstream ss(ip);
  int expresion_size = 0;
  char *endptr;
  while (std::getline(ss, expression, '.')) {
    if (expression.empty())
      return false;
    const char *cstr = expression.c_str();
    long val = strtol(cstr, &endptr, 10);
    if (endptr == cstr || *endptr != '\0' || val > INT_MAX || val < INT_MIN ||
        errno == ERANGE)
      return false;
    expresion_size++;
  }
  return expresion_size == 4;
}

bool SyntaxError::is_duplicate(const std::vector<Token> &token) {
  size_t i = 0;

  for (i = 0; i < token.size(); ++i) {
    std::string directive = token[i].get_directive();
    // allowed directive that can be duplicated in a server config
    if (is_stop_word(directive) || directive == "error_page" ||
        directive == "location")
      continue;
    for (size_t j = 0; j < token.size(); ++j) {
      if (i != j && directive == token[j].get_directive() &&
          token[j].get_level() == token[i].get_level() &&
          token[j].get_location_counter() == token[i].get_location_counter()) {
        std::cerr << "duplicate directive  " << directive << "\n";
        return true;
      }
    }
  }
  return false;
}

bool SyntaxError::find_duplicate_directives(const std::vector<Token> &token) {
  size_t end = token.size();
  std::vector<Token> directives;
  size_t i = 0;
  for (i = 0; i < token.size(); ++i) {
    size_t j = i + 1;
    for (; j < token.size(); ++j) {
      if (token[j].get_directive() == "server") {
        std::vector<Token> tokens(token.begin() + i, token.begin() + j - 1);
        if (this->is_duplicate(tokens)) {
          std::cerr << "[ERROR] dulicate directive " << token[j].get_directive()
                    << "\n";
          return true;
        }
        i = j;
        end = j - 1;
      }
    }
  }
  return end == token.size() && is_duplicate(token);
}

bool is_missing(const std::vector<Token> &tokens) {
  size_t i = 0;
  size_t level = 0;
  std::string directive;
  std::vector<std::pair<std::string, int> > found_tokens;

  // Collect top-level directives
  while (i < tokens.size()) {
    directive = tokens[i].get_directive();
    if (is_stop_word(directive))
      level += (directive == "{") + (-1 * (directive == "}"));
    found_tokens.push_back(std::make_pair(directive, level));
    i++;
  }

  // Mandatory server-level directives
  std::vector<std::pair<std::string, int> > directives;
  directives.push_back(std::make_pair(std::string("listen"), 1));
  directives.push_back(std::make_pair(std::string("host"), 1));
  directives.push_back(std::make_pair(std::string("root"), 1));
  for (size_t j = 0; j < directives.size(); j++) 
  {
        size_t i=0;
        size_t found_tokens_size=found_tokens.size();
	for (; i < found_tokens_size; ++i) 
	{
	    if (found_tokens[i].first == directives[j].first && found_tokens[i].second == directives[j].second)
		break;
	}
	if (i == found_tokens_size)
	{
		std::cerr << "[ERROR] missing directive in the config file: " << directives[j].first << "\n";
		return true;
	}
  }
  // Reset for per-location checks
  found_tokens.clear();
  i = 0;

  while (i < tokens.size()) {
    directive = tokens[i].get_directive();
    if (directive == "location") {
      bool is_cgi_config = tokens[i].get_params()[0] == "cgi-bin";
      bool hasRoot = false;
      bool hasAlias = false;
      bool hasReturn = false;
      bool hasCgiPath = false;
      bool hasCgiExt = false;

      i++;
      while (i < tokens.size() && tokens[i].get_directive() != "}") {
        directive = tokens[i].get_directive();

        if (!is_cgi_config) {
          if (directive == "root")
            hasRoot = true;
          if (directive == "alias")
            hasAlias = true;
          if (directive == "return")
            hasReturn = true;
        } else {
          if (directive == "cgi_path")
            hasCgiPath = true;
          if (directive == "cgi_ext")
            hasCgiExt = true;
        }
        i++;
      }

      // Checks for normal location (must have at least one of root, alias,
      // return)
      if (!is_cgi_config) {
        if (!(hasRoot || hasAlias || hasReturn)) {
          std::cerr << "[ERROR] missing directive: need at least one of {root, "
                       "alias, return} inside location\n";
          return true;
        }
      }

      // Checks for cgi-bin location
      if (is_cgi_config) {
        if (!hasCgiPath) {
          std::cerr << "[ERROR] missing directive cgi_path inside cgi-bin\n";
          return true;
        }
        if (!hasCgiExt) {
          std::cerr << "[ERROR] missing directive cgi_ext inside cgi-bin\n";
          return true;
        }
      }
    }
    i++;
  }

  return false; // everything OK
}

bool find_missing_directives(const std::vector<Token> &tokens) {
  // return true;
  if (tokens.empty())
    return true;
  size_t end = tokens.size();
  std::vector<Token> directives;
  size_t i = 0;
  for (i = 0; i < tokens.size(); ++i) {
    size_t j = i + 1;
    for (; j < tokens.size(); ++j) {
      if (tokens[j].get_directive() == "server") {
        std::vector<Token> config_tokens(tokens.begin() + i,
                                         tokens.begin() + j - 1);
        if (is_missing(tokens))
          return true;
        i = j;
        end = j - 1;
      }
    }
  }
  return end == tokens.size() && is_missing(tokens);
}

bool SyntaxError::checkSimenticError(std::vector<Token> &tokens, int &level) {
  size_t i = 0;
  size_t tokens_size = tokens.size();
  std::string directive;
  bool is_cgi_location = false;

  size_t cgi_paths = 0;
  size_t cgi_extentions = 0;

  if (tokens.empty()) {
    std::cerr << "[ERROR] The config file is empty\n";
    return true;
  }

  std::vector<std::pair<std::string, int> > mandatory_directives;
  size_t locations_counter = 0;

  while (i < tokens_size) {
    directive = tokens[i].get_directive();
    // update the level of each token
    if (is_stop_word(directive)) {
      level += (directive == "{") + (-1 * (directive == "}"));
      // locations_counter = (level == 0) ? locations_counter : 0;
      i++;
      continue;
    }
    if (directive == "server")
      locations_counter = (level == 0) ? locations_counter : 0;
    if (directive == "location" && tokens[i].get_params()[0] != "cgi-bin")
      ++locations_counter;
    tokens[i].set_level(level);
    directive = tokens[i].get_directive();

    if (directive == "location") {
      if (tokens[i].get_params().size() != 1) {
        std::cerr << "[ERROR] Invalid number of paramters in location directive\n";
        return true;
      }
      if (!tokens[i].get_params().empty() &&
          tokens[i].get_params()[0] == "cgi-bin") {
        std::pair<std::string, int> p(tokens[i].get_params()[0], level);
        mandatory_directives.push_back(p);
        is_cgi_location = true;
      } else {
        is_cgi_location = false;
      }
    }

    switch (level) {
    case 0:
      // if (find_missing_directives(mandatory_directives))
      // {
      //     std::cerr << "[ERROR] Missing server directory\n";
      //     return true;
      // }
      mandatory_directives.clear();
      cgi_paths = 0;
      cgi_extentions = 0;
      if (this->validateLevelZeroDirective(tokens[i])) {
        std::cerr << "[ERROR] Invalid level 0 directive: " << directive << "\n";
        return true;
      }
      break;

    case 1:
      if (!this->is_valid_level_one_directive(tokens[i])) {
        std::cerr << "[ERROR] Invalid directive at level 1: " << tokens[i].get_directive() << "\n";
        return true;
      }
      if (this->validateLevelOneDirective(tokens[i])) {
        // std::cerr << "[ERROR] Failed validation for level 1 directive: " << directive << "\n";
        return true;
      }
      if (directive == "listen" || directive == "host" || directive == "root") {
        std::pair<std::string, int> p(directive, level);
        mandatory_directives.push_back(p);
      }
      break;

    case 2:
      if (!this->is_valid_level_two_directive(tokens[i], is_cgi_location)) {
        // std::cerr << "[ERROR] Invalid directive at level 2: " << tokens[i].get_directive() << "\n";
        return true;
      }
      if (this->validateLevelTwoDirective(tokens[i])) {
        // std::cerr << "[ERROR] Failed validation for level 2 directive: " << directive << "\n";
        return true;
      }
      if (directive == "root") {
        std::pair<std::string, int> p(directive, level);
        mandatory_directives.push_back(p);
      }
      if (is_cgi_location) {
        if (directive == "cgi_ext") {
          std::pair<std::string, int> p(directive, level);
          mandatory_directives.push_back(p);
          cgi_extentions = i;
        } else if (directive == "cgi_path") {
          std::pair<std::string, int> p(directive, level);
          mandatory_directives.push_back(p);
          cgi_paths = i;
        }
        if (cgi_paths && cgi_extentions) {
          size_t paths_count = tokens[cgi_paths].get_params().size();
          size_t exts_count = tokens[cgi_extentions].get_params().size();
          if (paths_count != exts_count) {
            std::cerr << "[ERROR] Mismatched number of parameters in " "'cgi_path' and 'cgi_ext': " << paths_count << " vs " << exts_count << "\n";
            return true;
          }
        }
      } else {
        tokens[i].set_location_counter(++locations_counter);
      }
      break;

    default:
      std::cerr << "[ERROR] Invalid directive nesting level: " << level << "\n";
      return true;
    }
    i++;
  }

  return (this->find_duplicate_directives(tokens) || find_missing_directives(tokens)) ;
}

SyntaxError::~SyntaxError() {}
