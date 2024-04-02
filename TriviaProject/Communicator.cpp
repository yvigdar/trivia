#include "Communicator.h"


Communicator::~Communicator()
{
	closesocket(m_serverSocket);
}

void Communicator::bindAndListen()
{
	try
	{
		m_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);


		if (m_serverSocket == INVALID_SOCKET)
		{
			throw std::exception("[ERROR] Could not start up socket");
		}
		struct sockaddr_in sa = { 0 };

		sa.sin_port = htons(PORT); // port that server will listen for
		sa.sin_family = AF_INET;   // must be AF_INET
		sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

		// Connects between the socket and the configuration (port and etc..)
		if (bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		{
			throw std::exception("[ERROR] could not bind the server");
		}

		// Start listening for incoming requests of clients
		if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		{
			throw std::exception("[ERROR] server listening failed");
		}

		// std::cout << "Listening on port " << PORT << std::endl;

		while (true)
		{
			// the thread is only accepting clients 
			// and add then to the list of handlers
			//std::cout << "Waiting for client connection request" << std::endl;
			startHandleRequests();
		}
	}
	catch (std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
}

void Communicator::startHandleRequests()
{
	// this accepts the client and create a specific socket from server to this client
	// the process will not continue until a client connects to the server
	SOCKET clientSocket = accept(m_serverSocket, NULL, NULL);

	if (clientSocket == INVALID_SOCKET)
	{
		throw std::exception("[ERROR] client cannot be accepted");
	}

	//std::cout << "Client accepted. Server and client can speak" << std::endl;

	// add the client to the map
	auto result = m_clients.insert(std::make_pair(clientSocket, LoginRequestHandler()));
	if (!result.second)
	{
		throw std::exception("[ERROR] cannot insert to the map");
	}
	
	// create a thread to handle the conversation with the client
	std::thread(&Communicator::handleNewClient, this, clientSocket).detach();
}

void Communicator::handleNewClient(SOCKET clientSocket)
{
	std::string message = "Hello";
	try
	{
		// sending the message
		int bytesSent = send(clientSocket, const_cast<const char*>(message.c_str()), message.size(), 0);
		if (bytesSent == -1)
		{
			throw std::exception("[ERROR] Message could not be sent");
		}

		// waiting for a response
		char buffer[6] = { };
		int bytesReceived = recv(clientSocket, buffer, 5, 0);
		if (bytesReceived == -1)
		{
			throw std::exception("[ERROR] Message could not be recieved.");
		}

		// printing the message
		std::cout << buffer << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	// removing the socket from the map
	if (!m_clients.erase(clientSocket))
	{
		throw std::exception("[ERROR] failed to erase client socket from map\n");
	}

	// closing the socket
	if (closesocket(clientSocket) == SOCKET_ERROR)
	{
		throw std::exception("[ERROR] failed to close socket");
	}

}
