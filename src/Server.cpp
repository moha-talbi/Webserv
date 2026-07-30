#include "Server.hpp" 
#include <ctime>
#include <iostream>
#include "../http_handle/Request.hpp"
#include "../http_handle/Response.hpp"
#include <cstdio> // Required for remove()
#include <unistd.h> // For unlink()

Server::Server()
{
}

void Server::close_client_connection(int socket_fd)
{
	close(socket_fd);
	for (std::vector<struct pollfd>::iterator it = this->polls_fd.begin(); it != this->polls_fd.end(); ++it)
	{
		if (it->fd == socket_fd)
		{
			this->polls_fd.erase(it);
			break;
		}
	}
}

void Server::add_poll_data(int socket_fd, int event)
{
	struct pollfd fd;
	fd.events = event;
	fd.fd = socket_fd;
	fd.revents = 0;
	this->polls_fd.push_back(fd);
}

bool Server::init_poll_fd()
{
    for (size_t i = 0; i < this->hosts.size(); i++)
    {
        this->hosts[i].setup_listner_socket();
        int socket_fd = this->hosts[i].get_socket_fd();
        if (socket_fd != -1)
        {
            // set socket non blocking
            fcntl(socket_fd, F_SETFL, O_NONBLOCK);
            pollfd fd;
            fd.fd = socket_fd;
            fd.events = POLLIN;
            fd.revents = 0;
            this->polls_fd.push_back(fd);
            this->sockets.push_back(socket_fd);
        }
    }
    return (this->polls_fd.size());
}

int is_socket_ready(std::vector <int> &sockets, int polls_fd)
{
	for(unsigned long i = 0; i < sockets.size();i++)
	{
		if (polls_fd == sockets[i])
			return (sockets[i]);
	}
	return -1;
}

void Server::run_server()
{
    if (!this->init_poll_fd())
    {
        std::cerr << "[ERROR] Cannot listen to any host\n";
        return;
    }

    char buff[4096];
    std::map<int, Request*> client;
    std::map<int, Response*> client_response;
    std::map<int, time_t> last_activity; // track last activity
    struct sockaddr_storage remoteaddr;  // Client address
    std::vector<char> req;

    for (;;)
    {
        int status = poll(&this->polls_fd[0], this->polls_fd.size(), 2000);
        if (status < 0)
        {
            continue;
        }

        time_t now = std::time(NULL);

        for (size_t i = 0; i < this->polls_fd.size(); ++i)
        {
            int fd = this->polls_fd[i].fd;
            std::map<int, time_t>::iterator it = last_activity.find(fd);
            const int CLIENT_TIMEOUT_SECOND = 60;
            if (it != last_activity.end())
            {
                if (now - it->second >= CLIENT_TIMEOUT_SECOND)
                {
                    std::cout << "[INFO] Idle timeout, closing connection with client\n";
                    // close and cleanup safely
                    Response my_response(*client[fd]);
                    std::string response = my_response.error_page_generate(408);
                    ssize_t bytes_sent = send(fd, response.c_str(), response.length(), 0);
                    if (bytes_sent == -1)
                    {
                        std::perror("[ERROR] send failed");
                    }
                    else if (bytes_sent == 0)
                    {
                        std::cout << "[INFO] send returned 0 bytes for client\n";
                    }
                    close(fd);
                    if (client.count(fd))
                    {
                        int bfd = client[fd]->get_body_fd();
                        if (bfd != -1) close(bfd);
                        std::string temp_file = client[fd]->get_temp_file();
                        if(!temp_file.empty())
                            unlink(temp_file.c_str());
                        delete client[fd];
                        client.erase(fd);
                    }
                    if (client_response.count(fd))
                    {
                        delete client_response[fd];
                        client_response.erase(fd);
                    }
                    last_activity.erase(fd);
                    this->polls_fd.erase(this->polls_fd.begin() + i);
                    continue; // do not increment i
                }
            }
            
            if (this->polls_fd[i].revents & (POLLIN | POLLOUT))
            {
                int listner_socket = is_socket_ready(this->sockets, this->polls_fd[i].fd);
                if (listner_socket != -1)
                {
                    // accept new connection from a client
                    socklen_t addrlen = sizeof remoteaddr;
                    int client_fd = accept(listner_socket, (struct sockaddr *)&remoteaddr, &addrlen);
                    if (client_fd == -1)
                    {
                        std::perror("[ERROR] accept failed ");
                        continue;
                    }
                    std::cout << "[INFO] accept new connection\n";
                    Request *my_request = new(std::nothrow) Request(hosts);
                    if(!my_request){ 
                        std::perror("[ERROR] ");
                        close(client_fd);
                        continue;
                    }
                    Response *_response = new(std::nothrow) Response(*my_request);
                    if (!_response)
                    {
                        std::perror("[ERROR] ");
                        close(client_fd);
                        delete my_request;
                        continue;
                    }
                    client[client_fd] = my_request;
                    client_response[client_fd] = _response;
                    fcntl(client_fd, F_SETFL, O_NONBLOCK);
                    this->add_poll_data(client_fd, POLLIN);
                    last_activity[client_fd] = now; // start timeout
                }
                else
                {
                    // receive or send on an established connection
                    int sender_fd = this->polls_fd[i].fd;

                    // Always try to read when POLLIN is set
                    ssize_t bytes = 0;
                    if (this->polls_fd[i].revents & POLLIN)
                    {
                        bytes = recv(sender_fd, buff, sizeof(buff) - 1, 0);

                        // Explicitly handle both 0 (orderly close) and -1 (error)
                        if (bytes == 0)
                        {
                            close(sender_fd);
                            if (client.count(sender_fd))
                            {
                                int bfd = client[sender_fd]->get_body_fd();
                                if (bfd != -1) close(bfd);
                                delete client[sender_fd];
                                client.erase(sender_fd);
                            }
                            if (client_response.count(sender_fd))
                            {
                                delete client_response[sender_fd];
                                client_response.erase(sender_fd);
                            }
                            last_activity.erase(sender_fd);
                            this->polls_fd.erase(this->polls_fd.begin() + i);
                            --i;
                            continue;
                        }
                        if (bytes == -1)
                        {
                            std::perror("[ERORR] recv error ");
                            close(sender_fd);
                            if (client.count(sender_fd))
                            {
                                int bfd = client[sender_fd]->get_body_fd();
                                if (bfd != -1) close(bfd);
                                delete client[sender_fd];
                                client.erase(sender_fd);
                            }
                            if (client_response.count(sender_fd))
                            {
                                delete client_response[sender_fd];
                                client_response.erase(sender_fd);
                            }
                            last_activity.erase(sender_fd);
                            this->polls_fd.erase(this->polls_fd.begin() + i);
                            --i;
                            continue;
                        }

                        // bytes > 0: process input
                        buff[bytes] = 0;
                        req.clear();
                        for (ssize_t j = 0; j < bytes; j++)
                        {
                            req.push_back(buff[j]);
                        }
                        int request_finished = client[sender_fd]->request_handle(req);
                        last_activity[sender_fd] = now; // update activity

                        if (request_finished)
                        {
                            // Prepare to send response

                            this->polls_fd[i].events = POLLOUT;
                        }
                    }

                    // If write-ready or we already set POLLOUT above, try sending
                    if (this->polls_fd[i].revents & POLLOUT)
                    {
                        bool response_finished;
                        std::string response;

                        response_finished = (client_response[sender_fd])->get_response(response);

                        // Explicitly handle both 0 and -1 from send()
                        ssize_t sent = send(sender_fd, response.c_str(), response.length(), 0);
                        if (sent == -1 || sent == 0)
                        {
                            if (sent == -1)
                                std::perror("[ERORR] send error");
                            close(sender_fd);
                            std::cout << "[INFO] close connection with client\n";
                            if (client.count(sender_fd))
                            {
                                int bfd = client[sender_fd]->get_body_fd();
                                if (bfd != -1) close(bfd);
                                delete client[sender_fd];
                                client.erase(sender_fd);
                            }
                            if (client_response.count(sender_fd))
                            {
                                delete client_response[sender_fd];
                                client_response.erase(sender_fd);
                            }
                            last_activity.erase(sender_fd);
                            this->polls_fd.erase(this->polls_fd.begin() + i);
                            --i;
                            continue;
                        }

                        response.clear();
                        if (response_finished)
                        {
                            std::cout << "[INFO] close connection with client\n";
                            // Done with this client
                            close(sender_fd);
                            if (client.count(sender_fd))
                            {
                                int bfd = client[sender_fd]->get_body_fd();
                                if (bfd != -1) close(bfd);
                                delete client[sender_fd];
                                client.erase(sender_fd);
                            }
                            if (client_response.count(sender_fd))
                            {
                                delete client_response[sender_fd];
                                client_response.erase(sender_fd);
                            }
                            last_activity.erase(sender_fd);
                            this->polls_fd.erase(this->polls_fd.begin() + i);
                            --i;
                            continue;
                        }
                        else
                        {
                            // Keep writing on next wake
                            this->polls_fd[i].events = POLLOUT;
                            continue;
                        }
                    }
                }
            }
            else if (polls_fd[i].revents & (POLLERR | POLLHUP | POLLNVAL))
            {
                int client_fd = polls_fd[i].fd;
                std::cerr << "[ERROR] Closing fd due to error/hup \n";
                close(client_fd);
                if (client.count(client_fd))
                {
                    int bfd = client[client_fd]->get_body_fd();
                    if (bfd != -1) close(bfd);
                    delete client[client_fd];
                    client.erase(client_fd);
                }
                if (client_response.count(client_fd))
                {
                    delete client_response[client_fd];
                    client_response.erase(client_fd);
                }
                last_activity.erase(client_fd);
                this->polls_fd.erase(this->polls_fd.begin() + i);
                --i;
            }
        }
    }
}


void Server::add_new_host(ServerHost &host)
{
	this->hosts.push_back(host);
}

Server::~Server()
{
	for(unsigned long i = 0; i < this->sockets.size();i++)
	{
		close(this->sockets[i]);
	}
}

void Server::set_servers_hosts(std::vector<ServerHost> &hosts)
{
	this->hosts = hosts;
}
