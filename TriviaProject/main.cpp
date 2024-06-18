#include <iostream>
#include "Server.h"
#include "WSAInitializer.h"

#pragma comment (lib, "ws2_32.lib")

int main()
{
	// initializing the WSA
	WSAInitializer wsa;

	// running the server
	Server server;
	server.run();

	return 0;
}