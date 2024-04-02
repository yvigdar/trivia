#pragma once
#include "LoginResponse.h"
#include "SignupResponse.h"
#include "ErrorResponse.h"
#include "json.hpp"
#include <vector>

class JsonRequestPacketSerializer
{
public:
	static std::vector<unsigned char> serializeResponse(LoginResponse lr);
	static std::vector<unsigned char> serializeResponse(SignupResponse lr);
	static std::vector<unsigned char> serializeResponse(ErrorResponse lr);

private:
	static std::vector<unsigned char> jsonToMessage(std::string s, int code);
};