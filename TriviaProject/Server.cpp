#include "Server.h"

void Server::run()
{
	Communicator com;
	
	// thread for accepting clients
	std::thread t_connector(&Communicator::bindAndListen, &com);
	t_connector.detach(); // detaching the thread so it runs in the background

	std::string userInput = "";

	// closing everything if the user input EXIT
	while (userInput != "EXIT")
	{
		std::getline(std::cin, userInput);
	}
}
