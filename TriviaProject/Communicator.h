#pragma once

#include <WinSock2.h>
#include <Windows.h>
#include <queue>
#include <map>
#include <exception>
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <fstream>
#include <sstream>

const int PORT = 40000;

class Communicator
{
public:
	//constructor
	Communicator() = default;

	//destructor
	~Communicator() = default;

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

	SOCKET _serverSocket;

	std::map<std::string, SOCKET> usernames;
	std::queue<std::string> messages;
	std::string allUsers;
	std::mutex m1;
	std::mutex m2;
	std::mutex m3;
	std::condition_variable c;
};

