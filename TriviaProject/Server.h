#pragma once
#include "Communicator.h"
#include "thread"

class Server
{
public:
	//constructor
	Server();
	//destructor
	~Server();

	// this will initialize the server for listening for new users and for user input
	void run();

private:

	// the database of the server
	IDatabase* m_database;

	// creates new handlers
	RequestHandleFactory* m_handleFactory;
	
	// the communicator will interact with the user
	Communicator communicator;
};