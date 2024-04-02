#include "JsonRequestPacketDeserializer.h"

LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(const std::vector<unsigned char>& buffer)
{
    std::vector<unsigned char> jsonData = extractJsonData(buffer);
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    LoginRequest loginRequest;
    loginRequest.username = jsonRequest["username"];
    loginRequest.password = jsonRequest["password"];

    return loginRequest;
}

SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(const std::vector<unsigned char>& buffer)
{
    std::vector<unsigned char> jsonData = extractJsonData(buffer);
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    SignupRequest signupRequest;
    signupRequest.username = jsonRequest["username"];
    signupRequest.password = jsonRequest["password"];
    signupRequest.email = jsonRequest["email"];

    return signupRequest;
}

std::vector<unsigned char> JsonRequestPacketDeserializer::extractJsonData(const std::vector<unsigned char>& buffer) 
{
    uint32_t messageSize = (buffer[4] << 24) | (buffer[3] << 16) | (buffer[2] << 8) | buffer[1];

    std::vector<unsigned char> jsonData(buffer.begin() + 5, buffer.begin() + 5 + messageSize);

    return jsonData;
}
