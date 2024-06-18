#include "StatisticsManager.h"

StatisticsManager::StatisticsManager(IDatabase* db) : m_database(db)
{ }

std::vector<std::string> StatisticsManager::getHighScore()
{
    //gets highscores
    return m_database->getHighScores();
}

std::vector<std::string> StatisticsManager::getUserStatistics(std::string username)
{
    std::vector<std::string> stats;
    //gets stats
    stats.push_back(std::to_string(m_database->getAverageAnswerTime(username)));
    stats.push_back(std::to_string(m_database->getNumOfCorrectAnswers(username)));
    stats.push_back(std::to_string(m_database->getNumOfTotalAnswers(username)));
    stats.push_back(std::to_string(m_database->getPlayerScore(username)));
    stats.push_back(std::to_string(m_database->getNumOfPlayerGames(username)));

    return stats;
}
