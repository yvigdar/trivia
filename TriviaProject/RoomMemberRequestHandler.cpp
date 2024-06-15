// RoomMemberRequestHandler.cpp
#include "RoomMemberRequestHandler.h"

RoomMemberRequestHandler::RoomMemberRequestHandler(LoggedUser& user, Room& room, RequestHandleFactory& handleFactory)
    : m_user(user.getUsername()), m_room(room), m_handleFactory(handleFactory)
{
}

bool RoomMemberRequestHandler::isRequestRelevant(RequestInfo requestInfo)
{
    return requestInfo.buffer[0] == 12 || requestInfo.buffer[0] == 13;
}

RequestResult RoomMemberRequestHandler::handleRequest(RequestInfo requestInfo)
{
    RequestResult rr;
    if (isRequestRelevant(requestInfo))
    {
        switch (requestInfo.buffer[0])
        {
        case 12: // GetRoomStateRequest
            rr = getRoomStateRequest(requestInfo);
            break;
        case 13: // LeaveRoomRequest
            rr = leaveRoomRequest(requestInfo);
            break;
        default:
            break;
        }
    }
    else
    {
        // if the request is not relevant return an error
        rr.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(m_user);
        ErrorResponse errorResponse;
        errorResponse.message = "Invalid operation type";

        // serializes the error response
        rr.response = JsonResponsePacketSerializer::serializeResponse(errorResponse);
    }
    // returns the final response
    return rr;
}

RequestResult RoomMemberRequestHandler::leaveRoomRequest(RequestInfo requestInfo)
{
    RequestResult result;
    LeaveRoomResponse response;
    response.status = 1;

    m_room.removeUser(m_user);

    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(m_user);

    return result;
}

RequestResult RoomMemberRequestHandler::getRoomStateRequest(RequestInfo requestInfo)
{
    RequestResult result;
    GetRoomStateResponse response;
    RoomData roomData = m_room.getRoomData();

    response.status = 1;
    response.hasGameBegun = roomData.isActive;
    response.players = m_room.getAllUsers();
    response.questionCount = roomData.numOfQuestionsInGame;
    response.answerTimeOut = roomData.timePerQuestion;

    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    if (response.hasGameBegun)
    {
        result.newHandler = (IRequestHandler*)m_handleFactory.createGameRequestHandler(m_user, *(m_handleFactory.getGameManager().getLatestGame()));
    }
    else
    {
        result.newHandler = this;
    }
    return result;
}