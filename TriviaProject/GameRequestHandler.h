#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "Game.h"
#include "RequestHandleFactory.h"

class GameRequestHandler : public IRequestHandler
{
public:
    //constructor
    GameRequestHandler(LoggedUser& user, RequestHandleFactory& handleFactory, Game& game, GameManager& gameManager);

    //checks if the request is relevant to this handler
    //input: RequestInfo requestInfo - the request information
    //output: bool - true if the request is relevant, false otherwise
    virtual bool isRequestRelevant(RequestInfo requestInfo) override;

    //handles the request
    //input: RequestInfo requestInfo - the request information
    //output: RequestResult - the result of handling the request
    virtual RequestResult handleRequest(RequestInfo requestInfo) override;

private:
    LoggedUser m_user;
    RequestHandleFactory& m_handleFactory;
    Game& m_game;
    GameManager& m_gameManager; 

    //handles the request to leave the game
    //input: RequestInfo requestInfo - the request information
    //output: RequestResult - the result of leaving the game
    RequestResult leaveGame(RequestInfo requestInfo);

    //handles the request to get a question
    //input: RequestInfo requestInfo - the request information
    //output: RequestResult - the result of getting a question
    RequestResult getQuestion(RequestInfo requestInfo);

    //handles the request to submit an answer
    //input: RequestInfo requestInfo - the request information
    //output: RequestResult - the result of submitting an answer
    RequestResult submitAnswer(RequestInfo requestInfo);

    //handles the request to get game results
    //input: RequestInfo requestInfo - the request information
    //output: RequestResult - the result of getting game results
    RequestResult getGameResults(RequestInfo requestInfo);
};