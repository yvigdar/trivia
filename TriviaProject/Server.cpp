#include "Server.h"

void Server::run()
{
	Communicator com;
	std::thread t_connector(&Communicator::bindAndListen, &com);
	t_connector.detach();

	std::string userInput = "";

	while (userInput != "EXIT")
	{
		std::getline(std::cin, userInput);
	}
}
