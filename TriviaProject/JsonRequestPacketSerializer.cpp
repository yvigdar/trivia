#include "JsonRequestPacketSerializer.h"


std::vector<unsigned char> JsonRequestPacketSerializer::serializeResponse(LoginResponse lr)
{
    nlohmann::json j;
    j["status"] = lr.status;
  
    return jsonToMessage(j.dump(), 2);
}

std::vector<unsigned char> JsonRequestPacketSerializer::serializeResponse(SignupResponse lr)
{
    nlohmann::json j;
    j["status"] = lr.status;

    return jsonToMessage(j.dump(), 1);
}

std::vector<unsigned char> JsonRequestPacketSerializer::serializeResponse(ErrorResponse lr)
{
    nlohmann::json j;
    j["message"] = lr.message;

    return jsonToMessage(j.dump(), 0);
}

std::vector<unsigned char> JsonRequestPacketSerializer::jsonToMessage(std::string s, int code)
{
    std::vector<unsigned char> buffer;
    nlohmann::json j = s.size();

    buffer.push_back(code);
    buffer.emplace_back(j.dump().begin(), j.dump().end());
    buffer.emplace_back(s.begin(), s.end());
    
    return buffer;
}
