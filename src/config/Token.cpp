#include "Token.hpp"

// Default constructor
Token::Token():level(0), locations_counter(0) {}

// Constructor with directive
Token::Token(const std::string &directive) : directive(directive), level(0) {}

// Destructor
Token::~Token() {}

// Get the length of the directive string
size_t Token::get_directive_length() const 
{
	return directive.length();
}

// Get the number of parameters
size_t Token::get_params_length() const 
{
	return params.size();
}

void Token::set_level(int level)
{
	this->level = level;
}

int Token::get_level() const
{
	return this->level;
}

// Get the directive
const std::string& Token::get_directive() const 
{
	return directive;
}

// Get the parameters vector
const std::vector<std::string>& Token::get_params() const 
{
	return params;
}

// Set the directive
void Token::set_directive(const std::string& dir) 
{
	directive = dir;
}

// Set the parameters vector
void Token::set_params(const std::vector<std::string>& prms) 
{
	params = prms;
}

// Add a single parameter to the vector
void Token::add_param(const std::string& param) 
{
	params.push_back(param);
}

// Clear all parameters
void Token::clear_params() 
{
	params.clear();
}


void Token::set_location_counter(int counter)
{
	this->locations_counter = counter;
}

int Token::get_location_counter() const
{
	return this->locations_counter;
}