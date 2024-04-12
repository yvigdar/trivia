#pragma once
#include "Communicator.h"
#include "thread"

class Server
{
public:
	Server();
	// this will initialize the server for listening for new users and for user input
	void run();

private:
	IDatabase* m_database;
	RequestHandleFactory* m_handleFactory;
	// the communicator will interact with the user
	Communicator communicator;
};