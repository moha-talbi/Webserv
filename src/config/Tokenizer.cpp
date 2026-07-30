#include "Tokenizer.hpp"
#include "../utils/utils.hpp"
#include "Token.hpp"

Tokenizer::Tokenizer()
{
}

void Tokenizer::extract_tokens(std::string& line, size_t line_count)
{
    (void)line_count;
    size_t start = 0;
    size_t end = 0;
    std::string token;
    while (start < line.size())
    {
        while (start < line.size() && std::isspace(line[start]))
            start++;
        end = start + 1;
        while (end < line.size() && !std::isspace(line[end]) && line[end]!='}' && line[end]!='{' && line[end]!=';')
            end++;
        token = line.substr(start, end - start);
	right_trim(token);
	if (!token.empty())
		this->tokens.push_back(token);
	start = end;
    }
}

std::vector<Token> Tokenizer::join_tokens(void)
{
	std::vector<Token>tokens;

	size_t i = 0;
	while (i < this->tokens.size())
	{
		Token token;
		while (i < this->tokens.size() && !is_stop_word(this->tokens[i]))
		{
			if (token.get_directive_length() == 0)
				token.set_directive(this->tokens[i]);
			else
				token.add_param(this->tokens[i]);
			i++;
		}
		if (token.get_directive_length())
			tokens.push_back(token);
		if (is_stop_word(this->tokens[i]))
		{
			token.set_directive(this->tokens[i]);
			token.clear_params();
			tokens.push_back(token);
		}
		i++;
	}
	return tokens;
}

std::vector<std::string> Tokenizer::get_tokens(void)
{
	return (this->tokens);
}

Tokenizer::~Tokenizer()
{
}
