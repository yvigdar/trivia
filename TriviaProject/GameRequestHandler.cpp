#include "GameRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"


GameRequestHandler::GameRequestHandler(LoggedUser& user, RequestHandleFactory& handleFactory, Game& game, GameManager& gameManager) : m_user(user.getUsername()), m_handleFactory(handleFactory), m_game(game), m_gameManager(gameManager)
{
}

bool GameRequestHandler::isRequestRelevant(RequestInfo requestInfo)
{
    return requestInfo.buffer[0] >= 14 && requestInfo.buffer[0] <= 17;
}

RequestResult GameRequestHandler::handleRequest(RequestInfo requestInfo)
{
    RequestResult result;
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
    std::vector<RoomData> vectorr = m_handleFactory.getRoomManager().getRooms();
    for (const auto& h : vectorr)
    {
        std::vector<std::string> h123 = m_handleFactory.getRoomManager().getRoom(h.id).getAllUsers();
        for (const auto& h1 : h123)
        {
            if (m_user.getUsername() == h1)
            {
                break1 = true;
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
    GetQuestionResponse response = m_game.getQuestionForUser(m_user);
    RequestResult result;

    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;
    return result;
}

RequestResult GameRequestHandler::submitAnswer(RequestInfo requestInfo)
{
    SubmitAnswerRequest request = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(requestInfo.buffer);
    SubmitAnswerResponse response = m_game.submitAnswer(m_user, request.answerId);

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;
    return result;
}

RequestResult GameRequestHandler::getGameResults(RequestInfo requestInfo)
{
    GetGameResultsResponse response = m_game.getGameResults();
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);

    if (response.status == 2)
    {
        result.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(LoggedUser(m_user.getUsername()));
        m_handleFactory.getGameManager().sendDataToDatabaseOnGameEnd(m_game);

        m_handleFactory.getRoomManager().deleteRoom(m_game.getID());
    }
    else
    {
        result.newHandler = this;
    }

    return result;
}