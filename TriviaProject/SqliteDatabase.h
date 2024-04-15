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

private:
	// the database we are working with
	sqlite3* db;

	// checks if something exist
	static int callbackInt(void* data, int argc, char** argv, char** azColName);
	
	// executes an sql command
	bool exec(std::string command);
};