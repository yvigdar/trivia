#pragma once

#include <vector>
#include <map>
#include "Question.h"
#include "LoggedUser.h"
#include "GetQuestionResponse.h"
#include "SubmitAnswerResponse.h"
#include <list>
#include "GameData.h"

class Game
{
public:
    Game(const std::vector<Question>& questions, const std::map<LoggedUser, GameData>& players, const unsigned int gameId);

    void removePlayer(LoggedUser user);
    GetQuestionResponse getQuestionForUser(LoggedUser user);
    SubmitAnswerResponse submitAnswer(LoggedUser user, unsigned int answerId);

    unsigned int getID() const;

private:

    void submitGameStatsToDB(GameData gd) const;

    unsigned int m_gameId;
    std::vector<Question> m_questions;
    std::map<LoggedUser, GameData> m_players;
};