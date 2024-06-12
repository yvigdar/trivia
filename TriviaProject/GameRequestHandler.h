#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "RequestHandleFactory.h" 

class GameRequestHandler : public IRequestHandler
{
public:
    GameRequestHandler(LoggedUser& user, RequestHandleFactory& handleFactory);

    virtual bool isRequestRelevant(RequestInfo requestInfo) override;
    virtual RequestResult handleRequest(RequestInfo requestInfo) override;

private:
    LoggedUser m_user;
    RequestHandleFactory& m_handleFactory;

    RequestResult leaveGameRequest(RequestInfo requestInfo);
    RequestResult getQuestionRequest(RequestInfo requestInfo);
    RequestResult submitAnswerRequest(RequestInfo requestInfo);
    RequestResult getGameResultsRequest(RequestInfo requestInfo);
};