#ifndef SERVER_HOST
#define SERVER_HOST

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <vector>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include "LocationConfig.hpp"
#include "CgiConfig.hpp"

class ServerHost
{
	private:
		std::string host;
		std::string port;
		std::string server_name;
		std::vector<std::string> indexes_files;
		std::string root_folder;
		std::vector<std::string>allowed_methods;
		std::map<int, std::string> error_pages;
		int client_max_body_size;
		bool autoindex;
		int listener_socket;
		CgiConfig cgi_config;
		std::vector<LocationConfig> location_config;
	public:
		ServerHost();
		ServerHost(const char *hostname, const char *port);
		void setup_listner_socket();
		void create_socket_fd();

		// Existing getters
		std::string& get_hostname();
		std::string& get_port();
		int get_socket_fd();

		// New Getters
		std::string& get_server_name();
		std::vector<std::string>& get_indexes_files();
		std::string& get_root_folder();
		std::map<int, std::string> get_error_pages();
		int get_client_max_body_size() const;
		void add_new_location_config();
		std::vector<LocationConfig> get_locations_config();
		LocationConfig* get_last_location_config();
		const std::vector<std::string>& getAllowedMethods() const;
		CgiConfig& get_cgi_config();
		bool get_autoindex() ;

		// Setters
		void set_autoindex(bool autoindex);
		void set_hostname(const std::string& hostname);
		void set_port(const std::string& port);
		void set_server_name(const std::string& name);
		void set_root_folder(const std::string& folder);
		void set_error_pages(const std::map<int, std::string>& pages);
		void set_error_page(int error, const std::string& page);
		void set_client_max_body_size(int size);
		void addAllowedMethod(const std::string& method);
		void set_socket_fd(int fd);
		bool operator<(const ServerHost &other) const;
		void set_index_file(const std::string& file);
		~ServerHost();
};

#endif
