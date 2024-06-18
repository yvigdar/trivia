#pragma once

#include <string>
#include "IDatabase.h"

class StatisticsManager
{
public:
	//constructor
	StatisticsManager(IDatabase* db);

	//gets the three highscores
	std::vector<std::string> getHighScore();

	//gets a users stats
	std::vector<std::string> getUserStatistics(std::string username);
private:
	IDatabase* m_database;
};
