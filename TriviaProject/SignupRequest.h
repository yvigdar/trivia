#pragma once

#include <string>

// this struct will be used as a signup request
typedef struct SignupRequest
{
	std::string username;
	std::string password;
	std::string email;
} SignupRequest;