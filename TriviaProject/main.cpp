#include <iostream>
#include "Server.h"
#include "WSAInitializer.h"

#pragma comment (lib, "ws2_32.lib")

int main()
{
	WSAInitializer wsa;
	Server server;
	server.run();

	return 0;
}