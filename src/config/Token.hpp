#pragma once

#include <string>
#include <vector>

class Token
{
	private:
		std::string directive;
		std::vector<std::string> params;
		int level;
		int locations_counter;
	public:
		Token();
		Token(std::string const &directive);

		// Getters
		size_t get_directive_length() const;
		size_t get_params_length() const;
		int get_level() const;
		const std::string& get_directive() const;
		const std::vector<std::string>& get_params() const;
		void set_level(int level);
		void set_location_counter(int counter);
		int get_location_counter() const;

		// Setters
		void set_directive(const std::string& dir);
		void set_params(const std::vector<std::string>& prms);
		void add_param(const std::string& param);
		void clear_params();
		~Token();
};

