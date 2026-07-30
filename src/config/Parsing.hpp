#include "Token.hpp"
#include <string>
#include <iostream>
#include <vector>

class Parsing
{
    private:
        std::vector<Token>tokens;
    public:
	bool parse_config_file(std::string const &file_path);
	std::vector<Token>&get_tokens();
};
