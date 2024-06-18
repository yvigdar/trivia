#include "GameRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

GameRequestHandler::GameRequestHandler(LoggedUser& user, RequestHandleFactory& handleFactory, Game& game, GameManager& gameManager) : m_user(user.getUsername()), m_handleFactory(handleFactory), m_game(game), m_gameManager(gameManager)
{
}

bool GameRequestHandler::isRequestRelevant(RequestInfo requestInfo)
{
    // Check if the request type is between 14 and 17 (inclusive)
    return requestInfo.buffer[0] >= 14 && requestInfo.buffer[0] <= 17;
}

RequestResult GameRequestHandler::handleRequest(RequestInfo requestInfo)
{
    RequestResult result;
    if (requestInfo.buffer[0] == 50)
    {
        result = leaveGame(requestInfo);
        m_handleFactory.getLoginManager().logout(m_user.getUsername());
        return result;
    }
    if (isRequestRelevant(requestInfo))
    {
        switch (requestInfo.buffer[0])
        {
        case 14: // GetGameResultsRequest
            result = getGameResults(requestInfo);
            break;
        case 15: // SubmitAnswerRequest 
            result = submitAnswer(requestInfo);
            break;
        case 16: // GetQuestionRequest
            result = getQuestion(requestInfo);
            break;
        case 17: // LeaveGameRequest
            result = leaveGame(requestInfo);
            break;
        default:
            break;
        }
    }
    else
    {
        // If the request type is not relevant, create an ErrorResponse
        ErrorResponse errorResponse;
        errorResponse.message = "Invalid request type";
        result.response = JsonResponsePacketSerializer::serializeResponse(errorResponse);
        result.newHandler = this;
    }
    return result;
}

RequestResult GameRequestHandler::leaveGame(RequestInfo requestInfo)
{
    LeaveGameResponse response;
    response.status = 1;

    // Remove user from the room
    bool break1 = false;
    // get all rooms
    std::vector<RoomData> vectorr = m_handleFactory.getRoomManager().getRooms();
    for (const auto& h : vectorr)
    {
        //get all users
        std::vector<std::string> h123 = m_handleFactory.getRoomManager().getRoom(h.id).getAllUsers();
        for (const auto& h1 : h123)
        {
            //if the user is in the room
            if (m_user.getUsername() == h1)
            {
                break1 = true;
                //delete the room
                m_handleFactory.getRoomManager().getRoom(h.id).removeUser(m_user);
                break;
            }
        }
        if (break1)
        {
            break;
        }
    }

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(m_user);
    return result;
}

RequestResult GameRequestHandler::getQuestion(RequestInfo requestInfo)
{
    // Get the question for the user from the game
    GetQuestionResponse response = m_game.getQuestionForUser(m_user);

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;
    return result;
}

RequestResult GameRequestHandler::submitAnswer(RequestInfo requestInfo)
{
    // Deserialize the SubmitAnswerRequest from the request buffer
    SubmitAnswerRequest request = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(requestInfo.buffer);

    // Submit the answer to the game and get the response
    SubmitAnswerResponse response = m_game.submitAnswer(m_user, request.answerId);

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;
    return result;
}

RequestResult GameRequestHandler::getGameResults(RequestInfo requestInfo)
{
    // Get the game results from the game
    GetGameResultsResponse response = m_game.getGameResults();

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);

    if (response.status == 2)
    {
        // If the game has ended, create a MenuRequestHandler for the user
        result.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(LoggedUser(m_user.getUsername()));

        // Send the game data to the database and delete the room
        m_handleFactory.getGameManager().sendDataToDatabaseOnGameEnd(m_game);
        m_handleFactory.getRoomManager().deleteRoom(m_game.getID());
    }
    else
    {
        result.newHandler = this;
    }

    return result;
}