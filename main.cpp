#include "src/Server.hpp"
#include "src/ServerHost.hpp"
#include "src/config/Parsing.hpp"
#include "src/config/ServerHostFactory.hpp"
#include <signal.h>

int main(int argc, char **argv) 
{
	  try 
	  {
		   signal(SIGPIPE, SIG_IGN);
		   if (argc > 2)
		   {
			  std::cerr << "Invalid number of arguments. Please provide one argument at most, The server can use the default one if none is provided\n";
			  return 1;
		   }
		   std::string config_file = (argc == 1) ? "./config/default.config" : argv[1];
		   Parsing parse;

		    bool has_error = parse.parse_config_file(config_file);
		    if (has_error)
		      return 1;
		    ServerHostFactory servers_hosts;
		    std::vector<ServerHost> servershosts =
			servers_hosts.servers_hosts(parse.get_tokens());
		    if (servershosts.empty())
		      return 1;
		    Server server;
		    server.set_servers_hosts(servershosts);
		    server.run_server();
	  } 
	  catch (const std::exception &e) 
	  {
	    std::cerr << "Exception: "<<e.what() << "\n";
	    return 1;
	  }
	  return 0;
}
