#pragma once

#include "DeserializerStructs.h"
#include <vector>
#include "json.hpp"

class JsonRequestPacketDeserializer
{
	LoginRequest deserializeLoginRequest(std::vector<unsigned char> buffer);
	SignupRequest deserializeSignupRequest(std::vector<unsigned char> buffer);
};