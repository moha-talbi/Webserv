#ifndef SERVER
#define SERVER

#include "ServerHost.hpp"
#include <fcntl.h>
#include <fstream>
#include <iostream>
#include <netdb.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

#define IDLE_TIMEOUT 15

class Server 
{
	public:
	  Server();
	  void run_server();
	  void set_servers_hosts(std::vector<ServerHost> &hosts);
	  void add_new_host(ServerHost &host);
	  void close_client_connection(int socket_fd);
	  void add_poll_data(int socket_fd, int event);
	  bool init_poll_fd();
	  ~Server();
	private:
	  std::vector<struct pollfd> polls_fd;
	  std::vector<int> sockets;
	  std::vector<ServerHost> hosts;
};
#endif
