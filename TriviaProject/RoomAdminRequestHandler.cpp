#include "RoomAdminRequestHandler.h"

RoomAdminRequestHandler::RoomAdminRequestHandler(LoggedUser& user, Room& room, RequestHandleFactory& handleFactory)
    : m_user(user.getUsername()), m_room(room), m_handleFactory(handleFactory)
{
}

bool RoomAdminRequestHandler::isRequestRelevant(RequestInfo requestInfo)
{
    // Check if the request is relevant to the RoomAdminRequestHandler
    return requestInfo.buffer[0] == 10 || requestInfo.buffer[0] == 11 || requestInfo.buffer[0] == 12;
}

RequestResult RoomAdminRequestHandler::handleRequest(RequestInfo requestInfo)
{
    RequestResult result;
    if (requestInfo.buffer[0] == 50)
    {
        result = closeRoomRequest(requestInfo);
        m_handleFactory.getLoginManager().logout(m_user.getUsername());
        return result;
    }

    if (isRequestRelevant(requestInfo))
    {
        // Check the request type and call the appropriate function
        switch (requestInfo.buffer[0])
        {
        case 10: // CloseRoomRequest
            result = closeRoomRequest(requestInfo);
            break;
        case 11: // StartGameRequest
            result = startGameRequest(requestInfo);
            break;
        case 12: // GetRoomStateRequest
            result = getRoomStateRequest(requestInfo);
            break;
        default:
            break;
        }
    }
    else
    {
        // If the request is not relevant, return an error response
        result.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(m_user);
        ErrorResponse errorResponse;
        errorResponse.message = "Invalid operation type";
        // Serialize the error response
        result.response = JsonResponsePacketSerializer::serializeResponse(errorResponse);
    }
    return result;
}

RequestResult RoomAdminRequestHandler::closeRoomRequest(RequestInfo requestInfo)
{
    RequestResult result;
    CloseRoomResponse response;
    LeaveRoomResponse leaveRoomResponse;
    leaveRoomResponse.status = 1;

    // Notify all users in the room to leave
    for (const auto& user : m_room.getAllUsers())
    {
        RequestInfo ri;
        ri.buffer = (JsonResponsePacketSerializer::serializeResponse("", 13));
        ri.RequestId = 1;
        ri.receivalTime = std::time(nullptr);
        (m_handleFactory.createRoomMemberRequestHandler(LoggedUser(user), m_room))->handleRequest(ri);
    }

    // Delete the room from the RoomManager
    m_handleFactory.getRoomManager().deleteRoom(m_room.getRoomData().id);

    response.status = 1;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(m_user);
    return result;
}

RequestResult RoomAdminRequestHandler::startGameRequest(RequestInfo requestInfo)
{
    RequestResult result;
    StartGameResponse response;
    response.status = 1;

    // Start the game in the room
    m_room.startGame();

    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = (IRequestHandler*)m_handleFactory.createGameRequestHandler(m_user, *(m_handleFactory.getGameManager().createGame(m_room)));

    return result;
}

RequestResult RoomAdminRequestHandler::getRoomStateRequest(RequestInfo requestInfo)
{
    RequestResult result;
    GetRoomStateResponse response;

    RoomData roomData = m_room.getRoomData();

    response.status = 1;

    // Set the response fields based on the room data
    response.hasGameBegun = roomData.isActive;
    response.players = m_room.getAllUsers();
    response.questionCount = roomData.numOfQuestionsInGame;
    response.answerTimeOut = roomData.timePerQuestion;

    result.response = JsonResponsePacketSerializer::serializeResponse(response);

    result.newHandler = this;
    return result;
}