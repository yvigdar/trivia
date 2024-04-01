#include "Communicator.h"


Communicator::~Communicator()
{
	closesocket(m_serverSocket);
}

void Communicator::bindAndListen()
{
	m_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (m_serverSocket == INVALID_SOCKET)
		throw std::exception(__FUNCTION__ " - socket");
	struct sockaddr_in sa = { 0 };

	sa.sin_port = htons(PORT); // port that server will listen for
	sa.sin_family = AF_INET;   // must be AF_INET
	sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

	// Connects between the socket and the configuration (port and etc..)
	if (bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - bind");

	// Start listening for incoming requests of clients
	if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - listen");
	std::cout << "Listening on port " << PORT << std::endl;

	while (true)
	{
		// the main thread is only accepting clients 
		// and add then to the list of handlers
		std::cout << "Waiting for client connection request" << std::endl;
		startHandleRequests();
	}
}

void Communicator::startHandleRequests()
{
	// this accepts the client and create a specific socket from server to this client
	// the process will not continue until a client connects to the server
	SOCKET client_socket = accept(m_serverSocket, NULL, NULL);

	if (client_socket == INVALID_SOCKET) {
		throw std::exception(__FUNCTION__);
	}
	std::cout << "Client accepted. Server and client can speak" << std::endl;

	// create a thread to handle the conversation with the client
	std::thread(&Communicator::handleNewClient, this, client_socket).detach();
}

void Communicator::handleNewClient(SOCKET clientSocket)
{
	try
	{
		m_clients.insert(std::make_pair(clientSocket, LoginRequestHandler()));
		const char* message = "Hello";
		int bytesSent = send(clientSocket, message, strlen(message), 0);
		if (bytesSent == -1) {
			throw std::exception(__FUNCTION__ " - send");
		}


		char buffer[6] = { 0 };
		int bytesReceived = recv(clientSocket, buffer, 5, 0);
		if (bytesReceived == -1) {
			throw std::exception(__FUNCTION__ " - recv");
		}
	}
	catch (const std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
}



