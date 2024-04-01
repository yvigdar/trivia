#pragma once

#include <WinSock2.h>
#include <Windows.h>
#include "LoginRequestHandler.h"
#include <map>
#include <exception>
#include <iostream>
#include <thread>
#include <fstream>
#include <sstream>

const int PORT = 40000;

class Communicator
{
public:
	//constructor
	Communicator() = default;

	//destructor
	~Communicator();

	//the function sets up the server
	//input : void
	//output : void
	void bindAndListen();


private:
	//the function creates a thread for every client that connects 
	//input : void
	//output : void
	void startHandleRequests();

	//the function handles new clients
	//input : void
	//output : void
	void handleNewClient(SOCKET clientSocket);

	SOCKET m_serverSocket;

	std::map<SOCKET, LoginRequestHandler> m_clients;
};

