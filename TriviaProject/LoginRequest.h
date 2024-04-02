#pragma once

#include <string>

// this struct will be used as a login request
typedef struct LoginRequest
{
	std::string username;
	std::string password;
} LoginRequest;
