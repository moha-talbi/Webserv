#pragma  once
#include <vector>
#include "../ServerHost.hpp"
#include "Token.hpp"

class ServerHostFactory
{
	public:
		std::vector<ServerHost>servers_hosts(std::vector<Token>tokens);
};
