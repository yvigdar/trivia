#pragma once
#include "LoginResponse.h"
#pragma once
#include "LoginResponse.h"
#include "SignupResponse.h"
#include "ErrorResponse.h"
#include "LogoutResponse.h"
#include "GetRoomsResponse.h"
#include "GetPlayersInRoomResponse.h"
#include "JoinRoomResponse.h"
#include "CreateRoomResponse.h"
#include "GetHighScoreResponse.h"
#include "GetPersonalStatsResponse.h"
#include "CloseRoomResponse.h"
#include "StartGameResponse.h"
#include "LeaveRoomResponse.h"
#include "GetRoomStateResponse.h"
#include "json.hpp"
#include <vector>
#include "GetGameResultsResponse.h"
#include "SubmitAnswerResponse.h"
#include "GetQuestionResponse.h"
#include "LeaveGameResponse.h"

class JsonResponsePacketSerializer
{
public:
	// these functions are all for responses for a signup/login/error request from the user
	// it turns the errorresponse struct into a vector of bytes
	static std::vector<unsigned char> serializeResponse(const LoginResponse& lr);
	static std::vector<unsigned char> serializeResponse(const SignupResponse& lr);
	static std::vector<unsigned char> serializeResponse(const ErrorResponse& lr);

	static std::vector<unsigned char> serializeResponse(const LogoutResponse& lr);
	static std::vector<unsigned char> serializeResponse(const GetRoomsResponse& grs);
	static std::vector<unsigned char> serializeResponse(const GetPlayersInRoomResponse& gpirr);
	static std::vector<unsigned char> serializeResponse(const JoinRoomResponse& jrr);
	static std::vector<unsigned char> serializeResponse(const CreateRoomResponse& crr);
	static std::vector<unsigned char> serializeResponse(const GetHighScoreResponse& ghsr);
	static std::vector<unsigned char> serializeResponse(const GetPersonalStatsResponse& gpsr);

	static std::vector<unsigned char> serializeResponse(const CloseRoomResponse& crr);
	static std::vector<unsigned char> serializeResponse(const StartGameResponse& sgr);
	static std::vector<unsigned char> serializeResponse(const GetRoomStateResponse& grsr);
	static std::vector<unsigned char> serializeResponse(const LeaveRoomResponse& lrr);

	static std::vector<unsigned char> serializeResponse(const GetGameResultsResponse& response);
	static std::vector<unsigned char> serializeResponse(const SubmitAnswerResponse& response);
	static std::vector<unsigned char> serializeResponse(const GetQuestionResponse& response);
	static std::vector<unsigned char> serializeResponse(const LeaveGameResponse& response);

	// this will take a json string and will add the protocol code and the length in the start
	static std::vector<unsigned char> serializeResponse(const std::string& jsonResponse, int code);
private:
};
