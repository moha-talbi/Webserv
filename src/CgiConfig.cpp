#include "CgiConfig.hpp"

CgiConfig::CgiConfig() {}

const std::map<std::string, std::string>& CgiConfig::getCgi() const 
{
	return cgi;
}

const std::vector<std::string>& CgiConfig::getAllowedMethods() const 
{
	return allowed_methods;
}

void CgiConfig::setCgi(const std::map<std::string, std::string>& cgi_map) 
{
	cgi = cgi_map;
}

void CgiConfig::setAllowedMethods(const std::vector<std::string>& methods) 
{
	allowed_methods = methods;
}

void CgiConfig::addCgiInterpreter(const std::string& ext, const std::string& path) 
{
	cgi[ext] = path;
}

void CgiConfig::addAllowedMethod(const std::string& method) 
{
	allowed_methods.push_back(method);
}
