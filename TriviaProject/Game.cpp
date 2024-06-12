#include "Game.h"

Game::Game(const std::vector<std::string> players, const std::list<Question>& questions)
{
    for (const auto& h : players)
    {
        m_players.push_back(LoggedUser(h));
    }
    for (const auto& h : questions)
    {
        m_questions.push_back(h);
    }
}

std::vector<Question>& Game::getQuestions()
{
    return m_questions;
}

std::vector<LoggedUser>& Game::getPlayers()
{
    return m_players;
}