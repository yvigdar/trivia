#pragma once
#include "LoginResponse.h"
#include "SignupResponse.h"
#include "ErrorResponse.h"
#include "json.hpp"
#include <vector>

class JsonResponsePacketSerializer
{
public:
	// these functions are all for responses for a signup/login/error request from the user
	// it turns the errorresponse struct into a vector of bytes
	static std::vector<unsigned char> serializeResponse(const LoginResponse& lr);
	static std::vector<unsigned char> serializeResponse(const SignupResponse& lr);
	static std::vector<unsigned char> serializeResponse(const ErrorResponse& lr);

private:
	// this will take a json string and will add the protocol code and the length in the start
	static std::vector<unsigned char> serializeResponse(const std::string& jsonResponse, int code);
};