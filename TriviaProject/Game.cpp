#include "Game.h"

Game::Game(const std::vector<Question>& questions, const std::map<LoggedUser, GameData>& players, const unsigned int gameId) : m_questions(questions), m_players(players), m_gameId(gameId)
{
    
}

void Game::removePlayer(LoggedUser user)
{
    auto it = m_players.find(user);
    if (it != m_players.end())
    {
        m_players.erase(it);
    }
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

void Game::submitGameStatsToDB(LoggedUser user, GameData gd, IDatabase* db)
{
    
    float averageAnswerTime = db->getAverageAnswerTime(user.getUsername());
    int totalAnswers = db->getNumOfTotalAnswers(user.getUsername());
    int correctAnswers = db->getNumOfCorrectAnswers(user.getUsername());
    int playerScore = db->getPlayerScore(user.getUsername());
    int playerGames = db->getNumOfPlayerGames(user.getUsername());

    int newTotalAnswers = totalAnswers + gd.correctAnswerCount + gd.wrongAnswerCount;
    int newCorrectAnswers = correctAnswers + gd.correctAnswerCount;
    float newAverageAnswerTime = (averageAnswerTime * totalAnswers + gd.averageAnswerTime * (gd.correctAnswerCount + gd.wrongAnswerCount)) / newTotalAnswers;
    int newPlayerScore = playerScore + (gd.correctAnswerCount * 100); 
    int newPlayerGames = playerGames + 1;

    std::string updateStmt = "UPDATE STATISTICS SET "
        "SCORE = " + std::to_string(newPlayerScore) + ", "
        "TIME_PLAYED = " + std::to_string(static_cast<int>(newAverageAnswerTime)) + ", "
        "GAMES_PLAYED = " + std::to_string(newPlayerGames) + ", "
        "QUESTIONS_ANSWERED = " + std::to_string(newTotalAnswers) + ", "
        "CORRECT_ANSWERS = " + std::to_string(newCorrectAnswers) + " "
        "WHERE NAME = '" + user.getUsername() + "';";

    db->executeUpdateStats(updateStmt);
}