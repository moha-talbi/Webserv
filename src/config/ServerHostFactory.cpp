#include "ServerHostFactory.hpp"
#include "../utils/utils.hpp"
#include "SyntaxError.hpp"
#include <netdb.h>
std::vector<ServerHost> filter_duplicate_servers(std::vector<ServerHost>servers)
{
	size_t servers_size = servers.size() - 1;
	std::set<ServerHost> filtered_servers;
	for (size_t i = servers_size ; i != 0;--i)
	{
		filtered_servers.insert(servers[i]);
	}
	filtered_servers.insert(servers[0]);
	return std::vector<ServerHost>(filtered_servers.begin(),filtered_servers.end());
}


std::vector<ServerHost> ServerHostFactory::servers_hosts(std::vector<Token>tokens)
{
	std::vector<ServerHost>servers;
	if (tokens.empty())
		return servers;
	size_t i = 0;
	std::string directive;
	std::vector<std::string>params;
	bool is_cgi_location = false;
	SyntaxError checker;
	int level = 0;

	size_t cgi_paths = 0; 
	size_t cgi_extentions = 0;
	size_t tokens_size = tokens.size();
	ServerHost *serverhost = NULL;
	while (i < tokens_size)
	{
		directive = tokens[i].get_directive(); 
		if (is_stop_word(directive)) 
		{
			level += (directive == "{") + (-1 * (directive == "}"));
			i++;
			continue;
	 	}
		directive = tokens[i].get_directive(); 
		if (directive == "location")
		{
			if (tokens[i].get_params().size() && tokens[i].get_params()[0] == "cgi-bin")
				is_cgi_location = true;
			else
				is_cgi_location = false;
		}
		params = tokens[i].get_params();
		switch (level)
		{
			case 0:
				cgi_paths = 0; 
				cgi_extentions = 0;
				servers.push_back(ServerHost());
				// std::cerr << "create new server host:"<< servers.size() <<"\n";
				serverhost = &servers.back();
				break;
			case 1:
				if ( checker.validateLevelOneDirective(tokens[i]))
				{
					i++;
					continue;
				}
				if (directive == "host")
				{
					serverhost->set_hostname(params[0]);
				}
				else if (directive == "listen")
				{
					serverhost->set_port(params[0]);
				}
				else if (directive == "server_name")
					serverhost->set_server_name(params[0]);
				else if (directive == "error_page")
				{
					// collect error pages
					std::string page = params[params.size() - 1];
					for (size_t i =0; i < params.size() - 1;++i)
					{
						int code = string_to_int(params[i]);
						serverhost->set_error_page(code, page);
					}
				}
				else if (directive == "allow_methods")
				{
					for (size_t j=0; j< params.size();++j)
						serverhost->addAllowedMethod(params[j]);
				}
				else if (directive == "client_max_body_size")
				{
					int size = string_to_int(params[0]);
					serverhost->set_client_max_body_size(size);
				}
				else if (directive == "index")
				{
					for (size_t j =0; j < params.size(); j++)
						serverhost->set_index_file(params[j]);
				}
				else if (directive == "root")
					serverhost->set_root_folder(params[0]);
				else if (directive == "autoindex")
				{
					bool autoindex = params[0] == "on" ? 1 : 0;
					serverhost->set_autoindex(autoindex);
				}
				else if (directive == "location" && !is_cgi_location)
				{						
					serverhost->add_new_location_config();
					serverhost->get_last_location_config()->setUrl(params[0]);
				}

				break;
			case 2:
				if (checker.validateLevelTwoDirective(tokens[i]))
				{
					i++;
					continue;
				}
				if (is_cgi_location)
				{
					if (directive == "cgi_ext")
					{
						cgi_extentions = i;
					}
					else if (directive == "cgi_path")
					{
						cgi_paths = i;
					}
					if (cgi_extentions != cgi_paths)
					{
						if (tokens[cgi_paths].get_params().size() != tokens[cgi_extentions].get_params().size())
						{
							i++;
							continue;
						}
						for (size_t i = 0; i <tokens[cgi_paths].get_params().size(); ++i)
						{
							std::string path = tokens[cgi_paths].get_params()[i];
							std::string extention = tokens[cgi_extentions].get_params()[i];
							serverhost->get_cgi_config().addCgiInterpreter(extention, path);
						}
					}
					
				}
				else
					{
						if (directive == "root")
							serverhost->get_last_location_config()->setRoot(params[0]);
						else if (directive == "autoindex")
						{
							bool autoindex = params[0] == "on" ? 1 : 0;
							serverhost->get_last_location_config()->setAutoIndex(autoindex);
						}
						else if (directive == "allow_methods")
						{
							for (size_t j=0; j< params.size();++j)
								serverhost->get_last_location_config()->addAllowedMethod(params[j]);
						}
						else if (directive == "alias")
						{
							serverhost->get_last_location_config()->setAlias(params[0]);
						}
						else if (directive == "return")
						{
							std::string page = params[params.size() - 1];
							for (size_t j=0; j< params.size() - 1;++j)
							{
								serverhost->get_last_location_config()
								->addRedirectionPage(string_to_int(params[j]), page);
							}
						}
						else if (directive == "upload_path")
						{
							serverhost->get_last_location_config()->setUploadpath(params[0]);
						}
						else if (directive == "error_page")
						{
							// collect error pages
							std::string page = params[params.size() - 1];
							for (size_t i =0; i < params.size() - 1;++i)
							{
								int http_code = string_to_int(params[i]);
								serverhost->get_last_location_config()->set_error_page(http_code, page);
							}
						}
						else if (directive == "index")
						{
							for (size_t j =0; j < params.size(); j++)
							{
								serverhost->get_last_location_config()->setIndex(params[j]);
							}
						}
					}
				break;
		}
		i++;
	}
	return filter_duplicate_servers(servers);
}
