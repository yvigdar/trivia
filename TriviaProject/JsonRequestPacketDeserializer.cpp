#include "JsonRequestPacketDeserializer.h"

LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(std::vector<unsigned char> buffer)
{
    LoginRequest request;

    // Convert the buffer to a JSON object
    nlohmann::json j = nlohmann::json::parse(buffer);

    // Extract the values from the JSON object
    request.username = j.value("username", "");
    request.password = j.value("password", "");

    return request;

}

SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(std::vector<unsigned char> buffer)
{
    SignupRequest request;

    // Convert the buffer to a JSON object
    nlohmann::json j = nlohmann::json::parse(buffer);

    // Extract the values from the JSON object
    request.username = j.value("username", "");
    request.password = j.value("password", "");
    request.email = j.value("email", "");

    return request;
}
