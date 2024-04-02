#pragma once
#include "LoginResponse.h"
#include "SignupResponse.h"
#include "ErrorResponse.h"
#include "json.hpp"
#include <vector>

class JsonResponsePacketSerializer
{
public:
	static std::vector<unsigned char> serializeResponse(const LoginResponse& lr);
	static std::vector<unsigned char> serializeResponse(const SignupResponse& lr);
	static std::vector<unsigned char> serializeResponse(const ErrorResponse& lr);

private:
	static std::vector<unsigned char> serializeResponse(const std::string& jsonResponse, int code);
};