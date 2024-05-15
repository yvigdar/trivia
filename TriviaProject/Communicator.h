#pragma once
#include <WinSock2.h>
#include <Windows.h>
#include <map>
#include <exception>
#include <iostream>
#include <thread>
#include <fstream>
#include <sstream>
#include "LoginRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "RequestHandleFactory.h"

const int PORT = 40000;

class Communicator
{
public:
	//constructor
	Communicator(RequestHandleFactory& rhf);

	//destructor
	~Communicator();

	//the function sets up the server
	//input : void
	//output : void
	void bindAndListen();


private:
	// the server socket
	SOCKET m_serverSocket;
	// a map that will connect the socket to the clients login requests
	std::map<SOCKET, IRequestHandler*> m_clients;
	// creating login requests
	RequestHandleFactory& m_handleFactory;

	//the function creates a thread for every client that connects 
	//input : void
	//output : void
	void startHandleRequests();

	//the function handles new clients
	//input : void
	//output : void
	void handleNewClient(SOCKET clientSocket);

};

