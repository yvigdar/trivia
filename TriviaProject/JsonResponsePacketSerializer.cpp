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
    // serializes the response
    nlohmann::json jsonResponse = {
        {"status", lr.status}
    };
    return serializeResponse(jsonResponse.dump(), 3);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomsResponse& grs)
{
    std::string allNames;
    std::string IDs;
    //summing all the names into one string, all of the IDs into one string
    for (const auto& room : grs.rooms) {
        allNames += room.name + " ";
        IDs += std::to_string(room.id) + " ";
    }
    // serializes the response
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
    //summing all the names into one string
    for (const auto& name : gpirr.players)
    {
        allNames += name + " ";
    }
    // serializes the response
    nlohmann::json jsonResponse = {
         {"players", allNames}
    };
    return serializeResponse(jsonResponse.dump(), 5);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const JoinRoomResponse& jrr)
{
    // serializes the response
    nlohmann::json jsonResponse = {
        {"status", jrr.status}
    };
    return serializeResponse(jsonResponse.dump(), 6);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CreateRoomResponse& crr)
{
    // serializes the response
    nlohmann::json jsonResponse = {
        {"status", crr.status}
    };
    return serializeResponse(jsonResponse.dump(), 7);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetHighScoreResponse& ghsr)
{
    std::string stats;
    //summing all the stats into one string
    for (const auto& stat : ghsr.statistics) {
        stats += stat + " ";
    }
    // serializes the response
    nlohmann::json jsonResponse = {
         {"highScores", stats}
    };
    return serializeResponse(jsonResponse.dump(), 8);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPersonalStatsResponse& gpsr)
{
    std::string stats;
    //summing all the stats into one string
    for (const auto& stat : gpsr.statistics) {
        stats += stat + " ";
    }
    // serializes the response
    nlohmann::json jsonResponse = {
         {"userStatistics", stats}
    };
    return serializeResponse(jsonResponse.dump(), 9);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CloseRoomResponse& crr)
{
    // serializes the response
    nlohmann::json jsonResponse = {
        {"status", crr.status}
    };
    return serializeResponse(jsonResponse.dump(), 10);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const StartGameResponse& sgr)
{
    // serializes the response
    nlohmann::json jsonResponse = {
        {"status", sgr.status}
    };
    return serializeResponse(jsonResponse.dump(), 11);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomStateResponse& grsr)
{
    std::string playersList;
    //summing all the players into one string
    for (const auto& player : grsr.players) {
        playersList += player + " ";
    }
    // serializes the response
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
    // serializes the response
    nlohmann::json jsonResponse = {
        {"status", lrr.status}
    };
    return serializeResponse(jsonResponse.dump(), 13);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetGameResultsResponse& response)
{
    nlohmann::json jsonResponse;
    jsonResponse["status"] = response.status;
    std::string results = "";
    // serializes the response
    if (response.status == 2)
    {
        for (const auto& result : response.results)
        {
            results += result.username + " ";
            results += std::to_string(result.correctAnswerCount) + " ";
            results += std::to_string(result.wrongAnswerCount) + " ";
            results += std::to_string(result.averageAnswerTime) + " ";
        }
    }

    jsonResponse["results"] = results;

    return serializeResponse(jsonResponse.dump(), 14);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SubmitAnswerResponse& response)
{
    // serializes the response
    nlohmann::json jsonResponse;
    jsonResponse["status"] = response.status;
    return serializeResponse(jsonResponse.dump(), 15);
}
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetQuestionResponse& response)
{
    nlohmann::json jsonResponse;
    // serializes the response
    jsonResponse["status"] = response.status;
    if (response.status == 1)
    {
        jsonResponse["question"] = response.question;

        for (const auto& answer : response.answers)
        {
            jsonResponse["answer" + std::to_string(answer.first)] = answer.second;
        }
    }

    return serializeResponse(jsonResponse.dump(), 16);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveGameResponse& response)
{
    nlohmann::json jsonResponse;
    // serializes the response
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

