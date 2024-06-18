#pragma once
#include "IDatabase.h"
#include "sqlite3.h"
#include <io.h>
#include <string>

#define DATABASE_FILENAME "database.db"

class SqliteDatabase : public IDatabase
{
public:
	// opens the database
	virtual bool openDatabase() override;
	// closes the database
	virtual bool closeDatabase() override;

	// checks if the user exists
	virtual int doesUserExist(std::string username) override;

	// checks if the password matches the username
	virtual int doesPasswordMatch(std::string username, std::string password) override;

	// adds a new user to the database
	virtual int addNewUser(std::string username, std::string password, std::string email) override;

	//gets all questions
	virtual std::list<Question> getQuestions(int amount) override;

	//gets a users avarage asnwer time 
	virtual float getAverageAnswerTime(std::string name) override;

	//gets the amount of total answers
	virtual int getNumOfTotalAnswers(std::string name) override;

	//gets the amount of correct answers
	virtual int getNumOfCorrectAnswers(std::string name) override;

	//gets a players score
	virtual int getPlayerScore(std::string name) override;

	//gets the three highscores
	virtual std::vector<std::string> getHighScores() override;

	//gets the amount of games a player played
	virtual int getNumOfPlayerGames(std::string name) override;

	//executes a specific sql statement to update the database when a game ends
	virtual int executeUpdateStats(std::string newStats) override;
	
private:
	// the database we are working with
	sqlite3* db;

	// callbacks
	static int callbackInt(void* data, int argc, char** argv, char** azColName);

	static int callbackQuestions(void* data, int argc, char** argv, char** azColName);

	static int callbackScores(void* data, int argc, char** argv, char** azColName);

	// executes an sql command
	bool exec(std::string command);
};
