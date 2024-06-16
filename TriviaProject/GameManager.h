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
#include <list>

class GameManager
{
public:
    GameManager(IDatabase* db);
    ~GameManager();

    Game* createGame(Room room);
    void deleteGame(Game game);

    void sendDataToDatabaseOnGameEnd(Game& game) const;

    Game* getLatestGame() const;

private:
    IDatabase* m_database;
    std::vector<Game*> m_games;
};