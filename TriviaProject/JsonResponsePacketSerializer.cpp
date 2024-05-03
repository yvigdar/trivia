#include "JsonResponsePacketSerializer.h"


std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LoginResponse& lr) {
    // serializes the response
    nlohmann::json jsonResponse =
    {
        {"status", lr.status}
    };
    return serializeResponse(jsonResponse.dump(), 2);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SignupResponse& lr)
{
    // serializes the response
    nlohmann::json jsonResponse = {
        {"status", lr.status}
    };
    return serializeResponse(jsonResponse.dump(), 1);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const ErrorResponse& lr)
{
    // serializes the response
    nlohmann::json jsonResponse = {
        {"message", lr.message}
    };
    return serializeResponse(jsonResponse.dump(), 0);
   
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LogoutResponse& lr)
{
    nlohmann::json jsonResponse = {
        {"status", lr.status}
    };
    return serializeResponse(jsonResponse.dump(), 3);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LogoutResponse& lr)
{
    nlohmann::json jsonResponse = {
        {"status", lr.status}
    };
    return serializeResponse(jsonResponse.dump(), 3);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const std::string& jsonResponse, int code) {
    std::vector<unsigned char> buffer;

    // adding the message code
    buffer.push_back(code);

    // adding the size of the json response
    uint32_t jsonSize = jsonResponse.size();
    buffer.push_back(jsonSize & 0xFF);
    buffer.push_back((jsonSize >> 8) & 0xFF);
    buffer.push_back((jsonSize >> 16) & 0xFF);
    buffer.push_back((jsonSize >> 24) & 0xFF);

    // adding the json response
    buffer.insert(buffer.end(), jsonResponse.begin(), jsonResponse.end());

    return buffer;
}
