#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <map>


#include <string>
#include <vector>
#include <map>

class CgiConfig
{
	public:
		// Constructor
		CgiConfig();

		// Getters
		const std::map<std::string, std::string>& getCgi() const;
		const std::vector<std::string>& getAllowedMethods() const;

		// Setters
		void setCgi(const std::map<std::string, std::string>& cgi_map);
		void setAllowedMethods(const std::vector<std::string>& methods);

		void addCgiInterpreter(const std::string& ext, const std::string& path);
		void addAllowedMethod(const std::string& method);

	private:
		std::map<std::string, std::string> cgi;
		std::vector<std::string> allowed_methods;
};
