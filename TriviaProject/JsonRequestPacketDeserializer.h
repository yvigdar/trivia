#pragma once

#include "LoginRequest.h"
#include "SignupRequest.h"
#include <vector>
#include "json.hpp"

class JsonRequestPacketDeserializer
{
public:
	// this function will take a user request and will return it in the login request struct
	static LoginRequest deserializeLoginRequest(const std::vector<unsigned char>& buffer);

	// this function will take a user request and will return it in the signup request struct 
	static SignupRequest deserializeSignupRequest(const std::vector<unsigned char>& buffer);

private:
	// this function takes json data and turns it into a struct
	static std::vector<unsigned char> extractJsonData(const std::vector<unsigned char>& buffer);
};