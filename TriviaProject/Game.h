#pragma once
#include <vector>
#include <map>
#include "Question.h"
#include "LoggedUser.h"
#include "GetQuestionResponse.h"
#include "SubmitAnswerResponse.h"
#include <list>
#include "GameData.h"
#include "IDatabase.h"
#include "GetGameResultsResponse.h"
#include "PlayerResults.h"
#include <iostream>
#include <chrono>
#include <math.h>
#include <ctime>

class Game
{
public:
    //constructor
    Game(const std::vector<Question>& questions, const std::map<LoggedUser, GameData>& players, const unsigned int gameId);

    //removes a player from the game
    //input: LoggedUser user - the user
    //output: none
    void removePlayer(LoggedUser user);

    //gets the question for a specific user
    //input: LoggedUser user - the user
    //output: GetQuestionResponse - the response containing the question
    GetQuestionResponse getQuestionForUser(LoggedUser user);

    //submits an answer for a specific user
    //input: LoggedUser user - the user, unsigned int answerId - the ID of the answer 
    //output: SubmitAnswerResponse - the response indicating the result
    SubmitAnswerResponse submitAnswer(LoggedUser user, unsigned int answerId);

    //gets the game results
    //input: none
    //output: GetGameResultsResponse - the response containing the game results
    GetGameResultsResponse getGameResults() const;

    //sends the game statistics to the database
    //input: IDatabase* db - pointer to the database interface
    //output: none
    void sendGameStats(IDatabase* db);

    //gets the game ID
    //output: unsigned int - the game ID
    unsigned int getID() const;

private:
    //submits the game statistics for a specific user to the database
    //input: LoggedUser user - the user, GameData gd - the game data for the user, IDatabase* db - pointer to the database interface
    //output: none
    void submitGameStatsToDB(LoggedUser user, GameData gd, IDatabase* db);

    unsigned int m_gameId;
    std::vector<Question> m_questions;
    std::map<LoggedUser, GameData> m_players;
    std::map<LoggedUser, std::chrono::system_clock::time_point> m_timePerPlayer;
};