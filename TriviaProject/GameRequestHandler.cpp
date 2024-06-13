#include "GameRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

GameRequestHandler::GameRequestHandler(LoggedUser& user, RequestHandleFactory& handleFactory)
    : m_user(user.getUsername()), m_handleFactory(handleFactory)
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
            result = getGameResultsRequest(requestInfo);
            break;
        case 15: // SubmitAnswerRequest 
            result = submitAnswerRequest(requestInfo);
            break;
        case 16: // GetQuestionRequest
            result = getQuestionRequest(requestInfo);
            break;
        case 17: // LeaveGameRequest
            result = leaveGameRequest(requestInfo);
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

RequestResult GameRequestHandler::leaveGameRequest(RequestInfo requestInfo)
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

RequestResult GameRequestHandler::getQuestionRequest(RequestInfo requestInfo)
{
    GetQuestionResponse response = m_handleFactory.getGameManager().getQuestionForUser(m_user);
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;
    return result;
}

RequestResult GameRequestHandler::submitAnswerRequest(RequestInfo requestInfo)
{
    SubmitAnswerRequest request = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(requestInfo.buffer);
    SubmitAnswerResponse response = m_handleFactory.getGameManager().submitAnswer(m_user, request.answerId);
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;
    return result;
}

RequestResult GameRequestHandler::getGameResultsRequest(RequestInfo requestInfo)
{
    GetGameResultsResponse response = m_handleFactory.getGameManager().getGameResults(m_user);
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;
    return result;
}