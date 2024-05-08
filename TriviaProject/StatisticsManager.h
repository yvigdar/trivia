#pragma once

#include <string>
#include "IDatabase.h"

class StatisticsManager
{
public:
	StatisticsManager(IDatabase* db);
	std::vector<std::string> getHighScore();
	std::vector<std::string> getUserStatistics(std::string username);
private:
	IDatabase* m_database;
};
