#include "JsonRequestPacketDeserializer.h"

LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(const std::vector<unsigned char>& buffer)
{
    // extracting the data from the json
    std::vector<unsigned char> jsonData = extractJsonData(buffer);

    // turning the json request string into a json object
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    // using the json object to convert it to a LoginRequest type
    LoginRequest loginRequest;
    loginRequest.username = jsonRequest["username"];
    loginRequest.password = jsonRequest["password"];

    return loginRequest;
}

SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(const std::vector<unsigned char>& buffer)
{
    // extracting the data from the json
    std::vector<unsigned char> jsonData = extractJsonData(buffer);

    // turning the json request string into a json object
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    // using the json object to convert it to a SignupRequest type
    SignupRequest signupRequest;
    signupRequest.username = jsonRequest["username"];
    signupRequest.password = jsonRequest["password"];
    signupRequest.email = jsonRequest["email"];
    return signupRequest;
}

CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer)
{
    // extracting the data from the json
    std::vector<unsigned char> jsonData = extractJsonData(buffer);

    // turning the json request string into a json object
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    CreateRoomRequest createRoomRequest;
    createRoomRequest.roomName = jsonRequest["roomName"];
    createRoomRequest.maxUsers = jsonRequest["maxUsers"];
    createRoomRequest.answerTimeout = jsonRequest["answerTimeout"];
    createRoomRequest.questionCount = jsonRequest["questionCount"];
    return createRoomRequest;
}

JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer)
{
    // extracting the data from the json
    std::vector<unsigned char> jsonData = extractJsonData(buffer);

    // turning the json request string into a json object
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    JoinRoomRequest joinRoomRequest;
    joinRoomRequest.roomId = jsonRequest["roomId"];
    return joinRoomRequest;
}

GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(const std::vector<unsigned char>& buffer)
{
    // extracting the data from the json
    std::vector<unsigned char> jsonData = extractJsonData(buffer);

    // turning the json request string into a json object
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    GetPlayersInRoomRequest getPlayersInRoomRequest;
    getPlayersInRoomRequest.roomId = jsonRequest["roomId"];
    return getPlayersInRoomRequest;
}

SubmitAnswerRequest JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer)
{
    // extracting the data from the json
    std::vector<unsigned char> jsonData = extractJsonData(buffer);

    // turning the json request string into a json object
    nlohmann::json jsonRequest = nlohmann::json::parse(jsonData.begin(), jsonData.end());

    SubmitAnswerRequest request;
    request.answerId = jsonRequest["answerId"];
    return request;
}

std::vector<unsigned char> JsonRequestPacketDeserializer::extractJsonData(const std::vector<unsigned char>& buffer)
{
    // reading the starting 4 bytes from the vector to get the message size
    int messageSize = (buffer[4] << 24) | (buffer[3] << 16) | (buffer[2] << 8) | buffer[1];

    // using the message size to determine how long the rest of the json data is
    std::vector<unsigned char> jsonData(buffer.begin() + 5, buffer.begin() + 5 + messageSize);

    // returning the json data
    return jsonData;
}

