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

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomsResponse& grs)
{
    std::string allNames;
    for (const auto& room : grs.rooms) {
        allNames += room.name + " ";
    }
    nlohmann::json jsonResponse = {
         {"rooms", allNames}
    };
    return serializeResponse(jsonResponse.dump(), 4);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPlayersInRoomResponse& gpirr)
{
    nlohmann::json jsonResponse = {
         {"players", std::string(gpirr.players.begin(), gpirr.players.end())}
    };
    return serializeResponse(jsonResponse.dump(), 5);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const JoinRoomResponse& jrr)
{
    nlohmann::json jsonResponse = {
        {"status", jrr.status}
    };
    return serializeResponse(jsonResponse.dump(), 6);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CreateRoomResponse& crr)
{
    nlohmann::json jsonResponse = {
        {"status", crr.status}
    };
    return serializeResponse(jsonResponse.dump(), 7);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetHighScoreResponse& ghsr)
{
    nlohmann::json jsonResponse = {
         {"highScores", std::string(ghsr.statistics.begin(), ghsr.statistics.end())}
    };
    return serializeResponse(jsonResponse.dump(), 8);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPersonalStatsResponse& gpsr)
{
    nlohmann::json jsonResponse = {
         {"userStatistics", std::string(gpsr.statistics.begin(), gpsr.statistics.end())}
    };
    return serializeResponse(jsonResponse.dump(), 9);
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
