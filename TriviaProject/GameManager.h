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
    //constructor
    GameManager(IDatabase* db);

    //destructor
    ~GameManager();
    
    //the function creates a game
    //input: Room room - the room
    //output: a pointer to the game created
    Game* createGame(Room room);

    //the function remoives a game from the list of games
    //input: Game game - the game
    void deleteGame(Game game);

    //the function sends the data of a game to the database
    //input: Game& game - the game
    //output: none
    void sendDataToDatabaseOnGameEnd(Game& game) const;

    //the function return the last game made
    //input: none
    //output: a pointer to the game
    Game* getLatestGame() const;

private:
    IDatabase* m_database;
    std::vector<Game*> m_games;
};