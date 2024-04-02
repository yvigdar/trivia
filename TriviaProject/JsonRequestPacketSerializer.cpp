#include "JsonRequestPacketSerializer.h"


std::vector<unsigned char> JsonRequestPacketSerializer::serializeResponse(LoginResponse lr)
{
    nlohmann::json j;
    j["status"] = lr.status;
    
    std::string data = j.dump();

    return std::vector<unsigned char>(data.begin(), data.end());
}

std::vector<unsigned char> JsonRequestPacketSerializer::serializeResponse(SignupResponse lr)
{
    nlohmann::json j;
    j["status"] = lr.status;

    std::string data = j.dump();

    return std::vector<unsigned char>(data.begin(), data.end());
}

std::vector<unsigned char> JsonRequestPacketSerializer::serializeResponse(ErrorResponse lr)
{
    nlohmann::json j;
    j["message"] = lr.message;

    std::string data = j.dump();

    return std::vector<unsigned char>(data.begin(), data.end());
}
