#include "Game.h"

Game::Game(const std::vector<Question>& questions, const std::map<LoggedUser, GameData>& players, const unsigned int gameId) : m_questions(questions), m_players(players), m_gameId(gameId)
{
    
}

void Game::removePlayer(LoggedUser user)
{
}

GetQuestionResponse Game::getQuestionForUser(LoggedUser user)
{
    GetQuestionResponse response;
    response.status = 1;

    GameData data = m_players[user];
    response.question = data.currentQuestion.getQuestion();


    std::map<unsigned int, std::string> mapp;
    std::vector<std::string> vectorr = data.currentQuestion.getPossibleAnswers();
    for (int i = 0; i < vectorr.size(); i++)
    {
        mapp[i + 1] = vectorr[i];
    }

    response.answers = mapp;

    return response;
}

SubmitAnswerResponse Game::submitAnswer(LoggedUser user, unsigned int answerId)
{
    SubmitAnswerResponse response;
    response.status = 1;

    GameData& data = m_players[user];
    if (answerId == data.currentQuestion.getCorrectAnswerId())
    {
        data.correctAnswerCount++;
    }
    else
    {
        data.wrongAnswerCount++;
    }

    // Update answer time, move to next question
    // TODO

    return response;
}

unsigned int Game::getID() const
{
    return m_gameId;
}

void Game::submitGameStatsToDB(GameData gd) const
{
}
