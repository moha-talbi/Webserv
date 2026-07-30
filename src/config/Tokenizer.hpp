#pragma once
#include "Token.hpp"
#include <vector>
#include <string>

class Tokenizer
{
    std::vector<std::string>tokens;
    public:
        Tokenizer();
	std::vector<std::string> get_tokens(void);
	void extract_tokens(std::string& line, size_t line_count);
	std::vector<Token> join_tokens(void);
        ~Tokenizer();
};
