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
    try
    {
        std::vector<unsigned char> requestBuffer;
        char buffer[1024];
        int bytesReceived;
		
		// get the request from the user
        do
        {
            bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
            if (bytesReceived > 0) // if we recieved bytes then add it into the vector
            {
                requestBuffer.insert(requestBuffer.end(), buffer, buffer + bytesReceived);
            }
			// continue looping as long as there are more bytes to read
        } while (bytesReceived == sizeof(buffer));

        LoginRequest loginRequest;
        SignupRequest signupRequest;

		LoginResponse loginResponse;
		SignupResponse signupResponse;
		ErrorResponse errorResponse;

		std::vector<unsigned char> responseBuffer;
		
		// check what request type it was so we can know what to expect and how to deserialize it
		switch (requestBuffer[0])
		{
		case 1:
			loginRequest = JsonRequestPacketDeserializer::deserializeLoginRequest(requestBuffer);
			loginResponse.status = 1;
			responseBuffer = JsonResponsePacketSerializer::serializeResponse(loginResponse);
			break;
		case 2:
			signupRequest = JsonRequestPacketDeserializer::deserializeSignupRequest(requestBuffer);
			signupResponse.status = 1;
			responseBuffer = JsonResponsePacketSerializer::serializeResponse(signupResponse);
			break;
		default:
			// if the operation type is invalid we respond with an error
			errorResponse.message = "Invalid operation type";
			responseBuffer = JsonResponsePacketSerializer::serializeResponse(errorResponse);
			break;
		}

		// we send the reponse that we made
        send(clientSocket, reinterpret_cast<const char*>(responseBuffer.data()), responseBuffer.size(), 0);
        closesocket(clientSocket); // closing the user socket
    }
    catch (const std::exception& e)
    {
		// incase there is an error we close the socket
        std::cout << "Error: " << e.what() << std::endl;
        closesocket(clientSocket);
    }
}
