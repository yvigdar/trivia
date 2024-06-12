#pragma once

#include <string>
#include <map>
#include "LoggedUser.h"
#include "GameData.h"
#include "IDatabase.h" 
#include "Game.h"
#include "Room.h"
#include "GetQuestionResponse.h"
#include "SubmitAnswerResponse.h"
#include "GetGameResultsResponse.h"

class GameManager
{
public:
    GameManager(IDatabase* db);

    Game createGame(Room room);
    void deleteGame(Game game);

    GetQuestionResponse getQuestionForUser(LoggedUser user);
    SubmitAnswerResponse submitAnswer(LoggedUser user, unsigned int answerId);
    GetGameResultsResponse getGameResults(LoggedUser user);

private:
    IDatabase* m_database;
    std::map<LoggedUser, GameData> m_players;
};