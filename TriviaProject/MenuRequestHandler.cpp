#include "MenuRequestHandler.h"


MenuRequestHandler::MenuRequestHandler(RequestHandleFactory& factory, LoggedUser& lu) : m_handleFactory(factory), m_user(lu.getUsername())
{ }

bool MenuRequestHandler::isRequestRelevant(RequestInfo ri)
{
    return ri.buffer[0] >= 3 && ri.buffer[0] <= 9;
}


RequestResult MenuRequestHandler::handleRequest(RequestInfo ri)
{
    RequestResult rr;
    if (isRequestRelevant(ri)) // if the request is relevant
    {
        // checks the request type
        switch (ri.buffer[0])
        {
        case 3:
            rr = signout(ri); // calls the login
            break;
        case 4:
            rr = getRooms(ri); // calls the signup
            break;
        case 5:
            rr = getPlayersInRoom(ri);
            break;
        case 6:
            rr = joinRoom(ri);
            break;
        case 7:
            rr = createRoom(ri);
            break;
        case 8:
            rr = getHighScore(ri);
            break;
        case 9:
            rr = getPersonalStats(ri);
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

RequestResult MenuRequestHandler::signout(RequestInfo ri)
{
    // serializes the signup response
    RequestResult rr;
    LogoutResponse logoutResponse;

    m_handleFactory.getLoginManager().logout(m_user.getUsername());

    logoutResponse.status = 1;
    rr.response = JsonResponsePacketSerializer::serializeResponse(logoutResponse);

    rr.newHandler = m_handleFactory.createMenuRequestHandler(m_user);

    return rr;
}

RequestResult MenuRequestHandler::getRooms(RequestInfo ri) const
{
    RequestResult rr;
    GetRoomsResponse response;
    
    response.status = 1;
    response.rooms = m_handleFactory.getRoomManager().getRooms();
    
    for (auto it = response.rooms.begin(); it != response.rooms.end();)
    {
        if (it->isActive)
        {
            it = response.rooms.erase(it);
        }
        else
        {
            it++;
        }
    }

    rr.response = JsonResponsePacketSerializer::serializeResponse(response);
    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo ri) const
{
    RequestResult rr;
    GetPlayersInRoomResponse response;

    GetPlayersInRoomRequest request = JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(ri.buffer);

    response.players = m_handleFactory.getRoomManager().getRoom(request.roomId).getAllUsers();
    
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::getPersonalStats(RequestInfo ri) const
{
    RequestResult rr;
    GetPersonalStatsResponse response;

    response.status = 1;
    response.statistics = m_handleFactory.getStatisticsManager().getUserStatistics(m_user.getUsername());
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::getHighScore(RequestInfo ri) const
{
    RequestResult rr;
    GetHighScoreResponse response;

    response.status = 1;
    response.statistics = m_handleFactory.getStatisticsManager().getHighScore();
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::joinRoom(RequestInfo ri)
{
    RequestResult rr;
    JoinRoomResponse response;

    JoinRoomRequest request = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(ri.buffer);

    if (m_handleFactory.getRoomManager().getRoom(request.roomId).addUser(m_user))
    {
        response.status = 1;
        rr.newHandler = (IRequestHandler*)m_handleFactory.createRoomMemberRequestHandler(m_user, m_handleFactory.getRoomManager().getRoom(request.roomId));
    }
    else
    {
        response.status = 0;
        rr.newHandler = this;
    }

    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    return rr;
}

RequestResult MenuRequestHandler::createRoom(RequestInfo ri)
{
    RequestResult rr;
    CreateRoomResponse response;

    CreateRoomRequest request = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(ri.buffer);

    RoomData data;
    data.id = m_handleFactory.getRoomManager().getNextRoomID();
    data.isActive = false;
    data.maxPlayers = request.maxUsers;
    data.name = request.roomName;
    data.numOfQuestionsInGame = request.questionCount;
    data.timePerQuestion = request.answerTimeout;

    response.status = m_handleFactory.getRoomManager().createRoom(m_user, data);
    if (response.status)
        rr.newHandler = (IRequestHandler*)m_handleFactory.createRoomAdminRequestHandler(m_user, m_handleFactory.getRoomManager().getRoom(data.id));
    else
        rr.newHandler = this;


    rr.response = JsonResponsePacketSerializer::serializeResponse(response);
   

    return rr;
}
