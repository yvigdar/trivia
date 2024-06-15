#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "Game.h"
#include "RequestHandleFactory.h" 

class GameRequestHandler : public IRequestHandler
{
public:
    GameRequestHandler(LoggedUser& user, RequestHandleFactory& handleFactory, Game& game, GameManager& gameManager);

    virtual bool isRequestRelevant(RequestInfo requestInfo) override;
    virtual RequestResult handleRequest(RequestInfo requestInfo) override;

private:
    LoggedUser m_user;
    RequestHandleFactory& m_handleFactory;
    Game& m_game;
    GameManager& m_gameManager;

    RequestResult leaveGame(RequestInfo requestInfo);
    RequestResult getQuestion(RequestInfo requestInfo);
    RequestResult submitAnswer(RequestInfo requestInfo);
    RequestResult getGameResults(RequestInfo requestInfo);
};