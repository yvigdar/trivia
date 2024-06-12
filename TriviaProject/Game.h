#pragma once

#include <vector>
#include "Question.h"
#include "LoggedUser.h"
#include <list>

class Game
{
public:
    Game(const std::vector<std::string> players, const std::list<Question>& questions);

    std::vector<Question>& getQuestions();

    std::vector<LoggedUser>& getPlayers();

private:
    std::vector<LoggedUser> m_players;
    std::vector<Question> m_questions;
};