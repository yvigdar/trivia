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
    RequestResult result;
    switch (requestInfo.buffer[0])
    {
    case 12: // GetRoomStateRequest
        result = getRoomStateRequest(requestInfo);
        break;
    case 13: // LeaveRoomRequest
        result = leaveRoomRequest(requestInfo);
        break;
    default:
        break;
    }
    return result;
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
    result.newHandler = this;
    return result;
}