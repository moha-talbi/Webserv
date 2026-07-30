/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerHost.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 17:25:28 by aoukouho          #+#    #+#             */
/*   Updated: 2025/04/07 17:26:36 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// ServerHost.cpp

#include "ServerHost.hpp"
#include "LocationConfig.hpp"
#include <cstring> // for memset
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>


ServerHost::ServerHost(): host("127.0.0.1"), port("80"), client_max_body_size(-1), autoindex(false), listener_socket(-1)
{
}


ServerHost::~ServerHost()
{
}

ServerHost::ServerHost(const char *hostname, const char *port)
{
   this->host = (hostname == NULL) ? "localhost" : hostname;
   this->port = port;
}

bool ServerHost::operator<(const ServerHost &other) const
{
	if (host < other.host)
		return true;
	if (host > other.host)
		return false;
	return port < other.port;}

std::string& ServerHost::get_hostname()
{
	return this->host;
}

std::string& ServerHost::get_port()
{
	return this->port;
}
void ServerHost::setup_listner_socket() 
{
	struct addrinfo hints, *res;
    std::memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;       // IPv4 only
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    int err = getaddrinfo(this->host.c_str(), this->port.c_str(), &hints, &res);
    if (err != 0 || !res) 
    {
        std::cerr << "[ERROR] getaddrinfo: " << gai_strerror(err) << "\n";
	return ;
    }

    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sockfd == -1) 
	{
        std::perror("socket");
        freeaddrinfo(res);
		return ;
    }

    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(sockfd, res->ai_addr, res->ai_addrlen) == -1) 
    {
        std::perror("bind");
        close(sockfd);
        freeaddrinfo(res);
		return ; 
    }
    if (listen(sockfd, SOMAXCONN) == -1) 
    {
		std::cerr << "[ERROR] listen() failed\n";
		freeaddrinfo(res);
		close(sockfd);
		return ;
    }
    freeaddrinfo(res);
    fcntl(sockfd, F_SETFL, O_NONBLOCK);
    this->listener_socket = sockfd;
    std::cout << "[INFO] listening on " << this->host << ":" << this->port << "\n";
}

int ServerHost::get_socket_fd() 
{
    // Return socket fd
    return this->listener_socket;
}

std::string& ServerHost::get_server_name() {
	return server_name;
}

std::vector<std::string>& ServerHost::get_indexes_files() {
	return indexes_files;
}

std::string& ServerHost::get_root_folder() {
	return root_folder;
}

std::map<int, std::string> ServerHost::get_error_pages() {
	return error_pages;
}

int ServerHost::get_client_max_body_size() const {
	return client_max_body_size;
}

// Setters
void ServerHost::set_hostname(const std::string& hostname) {
	host = hostname;
}

void ServerHost::set_port(const std::string& p) 
{
	this->port = p;
}

void ServerHost::set_server_name(const std::string& name) {
	this->server_name = name;
}

void ServerHost::set_index_file(const std::string& file) {
	indexes_files.push_back(file);
}

void ServerHost::set_root_folder(const std::string& folder) {
	this->root_folder = folder;
}

void ServerHost::set_error_pages(const std::map<int, std::string>& pages) 
{
	this->error_pages = pages;
}

void ServerHost::set_error_page(int error, const std::string& page)
{
	this->error_pages[error] = page;
}

void ServerHost::set_client_max_body_size(int size) {
	this->client_max_body_size = size;
}

void ServerHost::set_autoindex(bool autoindex)
{
	this->autoindex = autoindex;
}

void ServerHost::set_socket_fd(int fd) {
	this->listener_socket = fd;
}

void ServerHost::add_new_location_config()
{
	this->location_config.push_back(LocationConfig());
}

LocationConfig* ServerHost::get_last_location_config()
{
	if (this->location_config.size() == 0) return NULL;
	return &this->location_config.back();
}

std::vector<LocationConfig> ServerHost::get_locations_config()
{
	return location_config;
}

CgiConfig& ServerHost::get_cgi_config()
{
	return this->cgi_config;
}

const std::vector<std::string>& ServerHost::getAllowedMethods() const 
{
	return allowed_methods;
}

void ServerHost::addAllowedMethod(const std::string& method )
{
	this->allowed_methods.push_back(method);
}

bool ServerHost::get_autoindex() 
{
	return this->autoindex;
} 
