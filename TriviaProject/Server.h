#pragma once
#include "Communicator.h"
#include "thread"

class Server
{
public:
	// this will initialize the server for listening for new users and for user input
	void run();

private:
	// the communicator will interact with the user
	Communicator communicator;
};