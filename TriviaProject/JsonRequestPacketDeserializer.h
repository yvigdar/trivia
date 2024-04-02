#pragma once

#include "DeserializerStructs.h"
#include <vector>
#include "json.hpp"

class JsonRequestPacketDeserializer
{
public:
	static LoginRequest deserializeLoginRequest(const std::vector<unsigned char>& buffer);
	static SignupRequest deserializeSignupRequest(const std::vector<unsigned char>& buffer);

private:
	static std::vector<unsigned char> extractJsonData(const std::vector<unsigned char>& buffer);
};