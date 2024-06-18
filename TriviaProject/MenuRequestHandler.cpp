#include "MenuRequestHandler.h"

MenuRequestHandler::MenuRequestHandler(RequestHandleFactory& factory, LoggedUser& lu) : m_handleFactory(factory), m_user(lu.getUsername())
{
    // Constructor initializes the MenuRequestHandler with the factory and logged user
}

bool MenuRequestHandler::isRequestRelevant(RequestInfo ri)
{
    // Check if the request is relevant to the MenuRequestHandler
    return ri.buffer[0] >= 3 && ri.buffer[0] <= 9;
}

RequestResult MenuRequestHandler::handleRequest(RequestInfo ri)
{
    if (ri.buffer[0] == 50)
    {
        m_handleFactory.getLoginManager().logout(m_user.getUsername());
    }
    RequestResult rr;
    if (isRequestRelevant(ri)) // If the request is relevant
    {
        // Check the request type and call the appropriate function
        switch (ri.buffer[0])
        {
        case 3:
            rr = signout(ri); // Call the signout function
            break;
        case 4:
            rr = getRooms(ri); // Call the getRooms function
            break;
        case 5:
            rr = getPlayersInRoom(ri); // Call the getPlayersInRoom function
            break;
        case 6:
            rr = joinRoom(ri); // Call the joinRoom function
            break;
        case 7:
            rr = createRoom(ri); // Call the createRoom function
            break;
        case 8:
            rr = getHighScore(ri); // Call the getHighScore function
            break;
        case 9:
            rr = getPersonalStats(ri); // Call the getPersonalStats function
            break;
        }
    }
    else
    {
        // If the request is not relevant, return an error response
        rr.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(m_user);
        ErrorResponse errorResponse;
        errorResponse.message = "Invalid operation type";

        // Serialize the error response
        rr.response = JsonResponsePacketSerializer::serializeResponse(errorResponse);
    }
    // Return the final response
    return rr;
}

RequestResult MenuRequestHandler::signout(RequestInfo ri)
{
    // Serialize the logout response
    RequestResult rr;
    LogoutResponse logoutResponse;

    // Logout the user
    m_handleFactory.getLoginManager().logout(m_user.getUsername());

    logoutResponse.status = 1;
    rr.response = JsonResponsePacketSerializer::serializeResponse(logoutResponse);

    // Set the new handler to the LoginRequestHandler
    rr.newHandler = (IRequestHandler*)m_handleFactory.createLoginRequestHandler();

    return rr;
}

RequestResult MenuRequestHandler::getRooms(RequestInfo ri) const
{
    RequestResult rr;
    GetRoomsResponse response;

    response.status = 1;
    // Get the list of rooms from the RoomManager
    response.rooms = m_handleFactory.getRoomManager().getRooms();

    // Remove active rooms from the response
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

    // Serialize the response
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    // Set the new handler to the current MenuRequestHandler
    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo ri) const
{
    RequestResult rr;
    GetPlayersInRoomResponse response;

    // Deserialize the GetPlayersInRoomRequest
    GetPlayersInRoomRequest request = JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(ri.buffer);

    // Get the players in the specified room from the RoomManager
    response.players = m_handleFactory.getRoomManager().getRoom(request.roomId).getAllUsers();

    // Serialize the response
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    // Set the new handler to the current MenuRequestHandler
    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::getPersonalStats(RequestInfo ri) const
{
    RequestResult rr;
    GetPersonalStatsResponse response;

    response.status = 1;
    // Get the personal statistics of the user from the StatisticsManager
    response.statistics = m_handleFactory.getStatisticsManager().getUserStatistics(m_user.getUsername());
    // Serialize the response
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    // Set the new handler to the current MenuRequestHandler
    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::getHighScore(RequestInfo ri) const
{
    RequestResult rr;
    GetHighScoreResponse response;

    response.status = 1;
    // Get the high score statistics from the StatisticsManager
    response.statistics = m_handleFactory.getStatisticsManager().getHighScore();
    // Serialize the response
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    // Set the new handler to the current MenuRequestHandler
    rr.newHandler = (IRequestHandler*)this;

    return rr;
}

RequestResult MenuRequestHandler::joinRoom(RequestInfo ri)
{
    RequestResult rr;
    JoinRoomResponse response;

    // Deserialize the JoinRoomRequest
    JoinRoomRequest request = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(ri.buffer);

    // Add the user to the specified room using the RoomManager
    if (m_handleFactory.getRoomManager().getRoom(request.roomId).addUser(m_user))
    {
        response.status = 1;
        // If the user successfully joins the room, set the new handler to the RoomMemberRequestHandler
        rr.newHandler = (IRequestHandler*)m_handleFactory.createRoomMemberRequestHandler(m_user, m_handleFactory.getRoomManager().getRoom(request.roomId));
    }
    else
    {
        response.status = 0;
        // If the user fails to join the room, set the new handler to the current MenuRequestHandler
        rr.newHandler = this;
    }

    // Serialize the response
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    return rr;
}

RequestResult MenuRequestHandler::createRoom(RequestInfo ri)
{
    RequestResult rr;
    CreateRoomResponse response;

    // Deserialize the CreateRoomRequest
    CreateRoomRequest request = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(ri.buffer);

    // Create a RoomData object with the requested room details
    RoomData data;
    data.id = m_handleFactory.getRoomManager().getNextRoomID();
    data.isActive = false;
    data.maxPlayers = request.maxUsers;
    data.name = request.roomName;
    data.numOfQuestionsInGame = request.questionCount;
    data.timePerQuestion = request.answerTimeout;

    // Create the room using the RoomManager
    response.status = m_handleFactory.getRoomManager().createRoom(m_user, data);
    if (response.status)
        // If the room is successfully created, set the new handler to the RoomAdminRequestHandler
        rr.newHandler = (IRequestHandler*)m_handleFactory.createRoomAdminRequestHandler(m_user, m_handleFactory.getRoomManager().getRoom(data.id));
    else
        // If the room creation fails, set the new handler to the current MenuRequestHandler
        rr.newHandler = this;

    // Serialize the response
    rr.response = JsonResponsePacketSerializer::serializeResponse(response);

    return rr;
}
