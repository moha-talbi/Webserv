#include "Cgi_handler.hpp"
#include <cstring>
#include <cstdlib>
#include "Cgi_handler.hpp"
#include "../src/utils/utils.hpp"

#include <cstdlib>
#include <sys/types.h>
#include <sys/unistd.h>
#include <sys/wait.h>
#include "Cgi_handler.hpp"
#include "Request.hpp"

#include <iostream>
#include <cstdlib>     // for realpath, free
#include <cstring>     // for strerror
#include "Errors_code.hpp"
#include <unistd.h>
#include <signal.h>
#include <netdb.h>
#include <stdexcept> 

void Cgi_handler::set_cgi_path(std::string& cgi_path) 
{
    this->cgi_path = cgi_path;
}

char* get_absolute_path(const char* relative_path) 
{
    return realpath(relative_path, NULL); 
}

void Cgi_handler::set_cgi_headers(Request &request, std::string &relative_path) 
{
    std::string query_strings;
	this->cgi_headers_char = NULL;
    // extract query params
    std::map<std::string, std::string>::iterator it = request.get_query().begin();
    while (it != request.get_query().end())
    {
	    query_strings += it->first + "=" + it->second;
	    ++it;
	    if (it != request.get_query().end())
	    {
		query_strings += "&";
	    }
    }
    // extract the host
    std::string Host = request.get_header("Host"); 
    std::string host = Host; 
    std::string port = "80"; 
    size_t host_pos = Host.find(":"); 
    if (host_pos != std::string::npos)
    {
	    host = Host.substr(0, host_pos);
	    port = Host.substr(host_pos + 1);
    }

    std::map<std::string, std::string> cgi_env;

    char* file_path = get_absolute_path(relative_path.c_str());
    if (file_path == NULL)
    {
		return ;
	    // throw std::runtime_error("memory execusion\n");
    }
    std::string root = file_path;
    // get the absolute path of the file:
    cgi_env["REDIRECT_STATUS"] = "200";
    cgi_env["REQUEST_METHOD"]   = request.get_method();
    cgi_env["QUERY_STRING"]     = query_strings;
    // content for POST request body
    
	cgi_env["CONTENT_LENGTH"]   = request.get_header("Content-Length");
	if (cgi_env["CONTENT_LENGTH"] == "")
	    cgi_env["CONTENT_LENGTH"]   = "0";
    
	cgi_env["CONTENT_TYPE"]     = request.get_header("Content-Type");
	cgi_env["HTTP_COOKIE"]  = request.get_header("Cookie"); 

    cgi_env["REMOTE_ADDR"]       = "127.0.0.1";
    cgi_env["REMOTE_HOST"]       = host;
    cgi_env["GATEWAY_INTERFACE"] = "CGI/1.1";
    cgi_env["SERVER_NAME"]       = host;
    cgi_env["SERVER_PORT"]       = port;
    cgi_env["HTTP_HOST"]         = Host;
    cgi_env["SERVER_SOFTWARE"]   = "Webserv42";
    cgi_env["SERVER_PROTOCOL"]   = "HTTP/1.1";

    cgi_env["SCRIPT_NAME"]       = request.get_requested_path(); // URL path
    cgi_env["SCRIPT_FILENAME"]   = file_path;                    // FS path
    cgi_env["PATH_INFO"]         = "";                           // URL path data after script name
    cgi_env["DOCUMENT_ROOT"]     = root.substr(0, root.rfind("/"));
    cgi_env["PATH_TRANSLATED"]   = file_path;                    // Filesystem path derived from PATH_INFO

    it = cgi_env.begin();
    size_t j = 0;
    // to free
    cgi_headers_char = new(std::nothrow) char*[cgi_env.size() + 1];
	if (!cgi_headers_char)
		return ;
    for (;it != cgi_env.end();++it,++j)
    {
        std::string env_pair = it->first + "=" + it->second;
        cgi_headers_char[j] = convert_string_to_char(env_pair); 
		// cleanup if one those allocation failed
		if (cgi_headers_char[j] == NULL)
		{
			size_t i = 0;
			while (cgi_headers_char[i] != NULL)
			{
				delete [] (cgi_headers_char[i]);
				i++;
			}
			delete[] cgi_headers_char; 
			cgi_headers_char = NULL;
			free(file_path);
			return;
		}
    }
    free(file_path);
    this->cgi_headers_char[j] = NULL; 
}

char** Cgi_handler::get_cgi_headers() 
{
    return this->cgi_headers_char;
}

std::map<int, std::string> createHttpStatusMap() 
{
    std::map<int, std::string> statusMap;
    
    // 2xx Success
    statusMap[200] = "200 OK\r\n";
    statusMap[201] = "201 Created\r\n";
    statusMap[204] = "204 No Content\r\n";
    
    // 3xx Redirection
    statusMap[301] = "301 Moved Permanently\r\n";
    statusMap[302] = "302 Found\r\n";
    statusMap[307] = "307 Temporary Redirect\r\n";
    
    // 4xx Client Error
    statusMap[400] = "400 Bad Request\r\n";
    statusMap[401] = "401 Unauthorized\r\n";
    statusMap[403] = "403 Forbidden\r\n";
    statusMap[404] = "404 Not Found\r\n";
    statusMap[405] = "405 Method Not Allowed\r\n";
    statusMap[500] = "500 Internal Server Error\r\n";
    statusMap[502] = "502 Bad Gateway\r\n";
    statusMap[503] = "503 Service Unavailable\r\n";
    
    return statusMap;
}

void Cgi_handler::run_http_request(Request &request, Response &response, std::string &cgi_path, std::string &file_path) 
{
	if (this->cgi_headers_char == NULL)
	{
		this->response = response.error_page_generate(500);
	    return ;
	}
	int out_pipes[2]; 
	if (pipe(out_pipes) == -1) 
	{
	    this->response = response.error_page_generate(500);
	    return ;
	}
	if (fcntl(out_pipes[0], F_SETFL, O_NONBLOCK) == -1) 
	{
	    close(out_pipes[0]); close(out_pipes[1]);
	    this->response = response.error_page_generate(500);
	    return ;
	}

	pid_t pid = fork(); 
	if (pid == -1) 
	{
	    close(out_pipes[0]); close(out_pipes[1]);
	    this->response = response.error_page_generate(500);
	    return ;
	}
	else if (pid == 0) 
	{
	    // Child process — setup CGI I/O
	    close(out_pipes[0]); 
	    dup2(out_pipes[1], STDOUT_FILENO);
	    close(out_pipes[1]); 
	    int post_body_fd = -1; 
	
	    if (request.get_method() == "POST")
	    {
			post_body_fd = open(request.get_temp_file().c_str(), O_RDONLY);
 			if (post_body_fd == -1)
			{
				std::perror("[ERORR] perror:");
				exit(255);
			}	
			dup2(post_body_fd, 0);
			unlink(request.get_temp_file().c_str());
			close(post_body_fd);	
	    }
	    char *cgi =  strdup(cgi_path.c_str());
	    if (cgi == NULL)
		{
               std::perror("[ERORR] perror:");exit (255);
		}
			  
	    char *path = get_absolute_path(file_path.c_str());
	    if (path == NULL)
		{
                exit(255);
		}
			
	    char *str[] = {cgi, path, NULL};
	    execve(str[0], str, this->cgi_headers_char);
	    std::perror("[ERORR] perror:"); 
	    free(path);
	    free(cgi);
	    exit(255);
	}

	close(out_pipes[1]); 

	int status = 0;
	time_t start = time(NULL);
	double timeout_time = 8.0; // seconds
	bool timed_out = false;

	while (true)
	{
	    pid_t result = waitpid(pid, &status, WNOHANG);
	    if (result == -1)
	    {

			close(out_pipes[0]);
			this->response = response.error_page_generate(500);
			return ;
	    }
	    else if (result == pid)
			break;
	    double elapsed_time = difftime(time(NULL), start);
	    if (elapsed_time >= timeout_time)
	    {
			// Timeout — kill CGI process
			kill(pid, SIGKILL);
			waitpid(pid, &status, 0);
			timed_out = true;
			break;
	    }
	}

	// Read whatever was produced (if any)
	char buff[4096];
	std::ostringstream oss;
	ssize_t n;
	while ((n = read(out_pipes[0], buff, sizeof(buff))) > 0)
	    oss.write(buff, n);
	close(out_pipes[0]);

	if (timed_out)
	{
	    this->response = response.error_page_generate(504);
	    return ;
	}
	else if (n == -1)
	{
	    this->response = response.error_page_generate(500);
	    return ;
	}
	// Process CGI response
	std::ostringstream response_stream;
	std::string cgi_response = oss.str();
	
	// Parse Status header if present
	size_t status_pos = cgi_response.find("Status:"); // Status: 301
	size_t start_pos = 0;
	// process CGI HEADERS if exists
	if (status_pos != std::string::npos)
	{
	    cgi_response.replace(status_pos, 7, "HTTP/1.1");
	    start_pos = cgi_response.find("\r\n", start_pos) + 2;
	    response_stream << cgi_response.substr(0, start_pos);
	}
	else
	{
		if (WEXITSTATUS(status))
		{
			this->response = response.error_page_generate(500);
			return ;
		}
		else
		response_stream << "HTTP/1.1 "<<createHttpStatusMap()[request.get_response_code()];

		// response_stream << "HTTP/1.1 200 OK\r\n";
	}

	// Extract headers
	std::map<std::string, std::string> headers;
	size_t header_pos = 0;
	size_t end_pos = 0;
	std::string body;

	while (start_pos != cgi_response.size())
	{
	    header_pos = cgi_response.find(":", start_pos);
	    if (header_pos == std::string::npos)
		break;
	    end_pos = cgi_response.find("\r\n", header_pos);
	    if (end_pos == std::string::npos)
		break;
	    if (header_pos == std::string::npos && 
		cgi_response.substr(start_pos, end_pos - start_pos) == "")
		break;
	    std::string header = capitalize_header(cgi_response.substr(start_pos, header_pos - start_pos));
	    std::string value = cgi_response.substr(header_pos + 1, end_pos - header_pos - 1);
	    headers[header] = value;
	    start_pos = end_pos + 2; 
	}

	// Extract body
	size_t body_pos = cgi_response.find("\r\n\r\n");
	if (body_pos != std::string::npos)
	    body = cgi_response.substr(body_pos + 4);
	if (headers.size() == 0)
	    body = cgi_response;

	// Write headers back to client
	for (std::map<std::string, std::string>::iterator it = headers.begin(); it != headers.end(); ++it)
	    response_stream << it->first << ":" << it->second << "\r\n";

	// Add defaults if missing
	if (headers["Content-Length"] == "")
	    response_stream << "Content-Length: " << body.length() << "\r\n";
	if (headers["Content-Type"] == "")
	    response_stream << "Content-Type: text/html\r\n";
	if (headers["Connection"] == "")
	    response_stream << "Connection: close\r\n";
	response_stream << "\r\n" << body;
	this->response = response_stream.str();
	return ;
}


std::string& Cgi_handler::get_cgi_response()
{
	return this->response;
}

Cgi_handler::~Cgi_handler() 
{
   size_t i = 0;
   if (cgi_headers_char)
   {
	while (cgi_headers_char[i] != NULL)
	{
		delete [] (cgi_headers_char[i]);
		cgi_headers_char[i] = NULL;
		i++;
	}
	delete[] cgi_headers_char;
   }
}

