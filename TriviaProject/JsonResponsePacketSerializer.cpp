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
        { "message", lr.message }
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
    std::string IDs;
    
    for (const auto& room : grs.rooms) {
        allNames += room.name + " ";
        IDs += std::to_string(room.id) + " ";
    }
    nlohmann::json jsonResponse = {
        { "status", 1 },
        { "rooms" , allNames },
        { "ids", IDs }
    };
    return serializeResponse(jsonResponse.dump(), 4);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPlayersInRoomResponse& gpirr)
{
    std::string allNames;
    for (const auto& name : gpirr.players)
    {
        allNames += name + " ";
    }
    nlohmann::json jsonResponse = {
         {"players", allNames}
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
    std::string stats;
    for (const auto& stat : ghsr.statistics) {
        stats += stat + " ";
    }
    nlohmann::json jsonResponse = {
         {"highScores", stats}
    };
    return serializeResponse(jsonResponse.dump(), 8);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPersonalStatsResponse& gpsr)
{
    std::string stats;
    for (const auto& stat : gpsr.statistics) {
        stats += stat + " ";
    }
    nlohmann::json jsonResponse = {
         {"userStatistics", stats}
    };
    return serializeResponse(jsonResponse.dump(), 9);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CloseRoomResponse& crr)
{
    nlohmann::json jsonResponse = {
        {"status", crr.status}
    };
    return serializeResponse(jsonResponse.dump(), 10);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const StartGameResponse& sgr)
{
    nlohmann::json jsonResponse = {
        {"status", sgr.status}
    };
    return serializeResponse(jsonResponse.dump(), 11);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomStateResponse& grsr)
{
    std::string playersList;
    for (const auto& player : grsr.players) {
        playersList += player + " ";
    }
    nlohmann::json jsonResponse = {
        {"status", grsr.status},
        {"hasGameBegun", grsr.hasGameBegun},
        {"players", playersList},
        {"questionCount", grsr.questionCount},
        {"answerTimeOut", grsr.answerTimeOut}
    };
    return serializeResponse(jsonResponse.dump(), 12);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveRoomResponse& lrr)
{
    nlohmann::json jsonResponse = {
        {"status", lrr.status}
    };
    return serializeResponse(jsonResponse.dump(), 13);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetGameResultsResponse& response)
{
    nlohmann::json jsonResponse;
    jsonResponse["status"] = response.status;

    if (response.status == 1)
    {
        for (const auto& result : response.results)
        {
            nlohmann::json jsonResult;
            jsonResult["username"] = result.username;
            jsonResult["correctAnswerCount"] = result.correctAnswerCount;
            jsonResult["wrongAnswerCount"] = result.wrongAnswerCount;
            jsonResult["averageAnswerTime"] = result.averageAnswerTime;
            jsonResponse["results"].push_back(jsonResult);
        }
    }

    return serializeResponse(jsonResponse.dump(), 14);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SubmitAnswerResponse& response)
{
    nlohmann::json jsonResponse;
    jsonResponse["status"] = response.status;
    return serializeResponse(jsonResponse.dump(), 15);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetQuestionResponse& response)
{
    nlohmann::json jsonResponse;
    jsonResponse["status"] = response.status;

    if (response.status == 1)
    {
        jsonResponse["question"] = response.question;

        int i = 0;
        for (const auto& answer : response.answers)
        {
            i++;
            jsonResponse[std::to_string(i)] = answer.second;
        }
    }

    return serializeResponse(jsonResponse.dump(), 16);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveGameResponse& response)
{
    nlohmann::json jsonResponse;
    jsonResponse["status"] = response.status;
    return serializeResponse(jsonResponse.dump(), 17);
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
