#pragma once
#include <iostream>
#include <list>
#include <vector>
#include "Question.h"

class IDatabase
{
public:
	virtual bool openDatabase() = 0;
	virtual bool closeDatabase() = 0;
	virtual int doesUserExist(std::string username) = 0;
	virtual int doesPasswordMatch(std::string username, std::string password) = 0;
	virtual int addNewUser(std::string username, std::string password, std::string email) = 0;
	virtual std::list<Question> getQuestions(int amount) = 0;
	virtual float getAverageAnswerTime(std::string name) = 0;
	virtual int getNumOfTotalAnswers(std::string name) = 0;
	virtual int getNumOfCorrectAnswers(std::string name) = 0;
	virtual int getNumOfPlayerGames(std::string name) = 0;
	virtual int getPlayerScore(std::string name) = 0;
	virtual std::vector<std::string> getHighScores() = 0;
	virtual int executeUpdateStats(std::string newStats) = 0;
};
