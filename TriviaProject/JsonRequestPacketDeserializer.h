#pragma once
#include "LoginRequest.h"
#include "SignupRequest.h"
#include <vector>
#include "json.hpp"
#include "CreateRoomRequest.h"
#include "JoinRoomRequest.h"
#include "GetPlayersInRoomRequest.h"
#include "SubmitAnswerRequest.h"
class JsonRequestPacketDeserializer
{
public:
    //deserializes a login request from the given buffer
    //input: const std::vector<unsigned char>& buffer - the buffer containing the serialized request
    //output: LoginRequest - the deserialized login request
    static LoginRequest deserializeLoginRequest(const std::vector<unsigned char>& buffer);

    //deserializes a signup request from the given buffer
    //input: const std::vector<unsigned char>& buffer - the buffer containing the serialized request
    //output: SignupRequest - the deserialized signup request
    static SignupRequest deserializeSignupRequest(const std::vector<unsigned char>& buffer);

    //deserializes a create room request from the given buffer
    //input: const std::vector<unsigned char>& buffer - the buffer containing the serialized request
    //output: CreateRoomRequest - the deserialized create room request
    static CreateRoomRequest deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer);

    //deserializes a join room request from the given buffer
    //input: const std::vector<unsigned char>& buffer - the buffer containing the serialized request
    //output: JoinRoomRequest - the deserialized join room request
    static JoinRoomRequest deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer);

    //deserializes a get players in room request from the given buffer
    //input: const std::vector<unsigned char>& buffer - the buffer containing the serialized request
    //output: GetPlayersInRoomRequest - the deserialized get players in room request
    static GetPlayersInRoomRequest deserializeGetPlayersInRoomRequest(const std::vector<unsigned char>& buffer);

    //deserializes a submit answer request from the given buffer
    //input: const std::vector<unsigned char>& buffer - the buffer containing the serialized request
    //output: SubmitAnswerRequest - the deserialized submit answer request
    static SubmitAnswerRequest deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer);

private:
    //extracts JSON data from the given buffer
    //input: const std::vector<unsigned char>& buffer - the buffer containing the serialized request
    //output: std::vector<unsigned char> - the extracted JSON data
    static std::vector<unsigned char> extractJsonData(const std::vector<unsigned char>& buffer);
};
