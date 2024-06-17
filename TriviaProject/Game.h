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
    Game(const std::vector<Question>& questions, const std::map<LoggedUser, GameData>& players, const unsigned int gameId);

    void removePlayer(LoggedUser user);
    GetQuestionResponse getQuestionForUser(LoggedUser user);
    SubmitAnswerResponse submitAnswer(LoggedUser user, unsigned int answerId);

    GetGameResultsResponse getGameResults() const;

    void sendGameStats(IDatabase* db);

    unsigned int getID() const;

private:

    void submitGameStatsToDB(LoggedUser user, GameData gd, IDatabase* db);

    unsigned int m_gameId;
    std::vector<Question> m_questions;
    std::map<LoggedUser, GameData> m_players;
    std::map<LoggedUser, std::chrono::system_clock::time_point> m_timePerPlayer;
};