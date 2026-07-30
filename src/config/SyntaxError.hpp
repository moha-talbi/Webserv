#ifndef SYNTAX_ERROR_HPP
#define SYNTAX_ERROR_HPP

#include "Token.hpp"
#include <string>
#include <vector>
#include <set>

class SyntaxError 
{
	public:
	    SyntaxError();
	    ~SyntaxError();

	    // This function is called during parsing to check and possibly  syntax errors.
	    bool checkSyntax(const std::vector<Token>& tokens);
	    bool checkSimenticError(std::vector<Token>& tokens, int &level) ;
	    bool validateLevelZeroDirective(const Token& token);
	    bool validateLevelOneDirective(const Token& token);
	    bool validateLevelTwoDirective(const Token& token);
	    bool find_duplicate_directives(const std::vector<Token>& token);
	    bool is_duplicate(const std::vector<Token>& token);

	    bool is_valid_level_one_directive(const Token &token);
	    bool is_valid_level_two_directive(const Token &token, bool is_cgi_location);
	    // bool is_valid_url(const std::string &url);
	    bool is_valid_extention(const std::string &url);
	    bool is_valid_directory_path(const std::string &path, bool is_redirect_path);
	    bool is_valid_ip(const std::string &ip);
	    bool check_if_port_is_valid(const std::string &param);

};

#endif 
