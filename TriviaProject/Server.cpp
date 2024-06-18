#include "Server.h"

Server::Server() : m_database(new SqliteDatabase()), m_handleFactory(new RequestHandleFactory(LoginManager(m_database), m_database, StatisticsManager(m_database), GameManager(m_database))), communicator(*m_handleFactory)
{
	m_database->openDatabase();
}

Server::~Server()
{
	// closes the database and removes all instances
	m_database->closeDatabase();
	delete m_database;
	delete m_handleFactory;
}

void Server::run()
{
	// thread for accepting clients
	std::thread t_connector(&Communicator::bindAndListen, &communicator);
	t_connector.detach(); // detaching the thread so it runs in the background

	std::string userInput = "";

	// closing everything if the user input EXIT
	while (userInput != "EXIT")
	{
		std::getline(std::cin, userInput);
	}
}
