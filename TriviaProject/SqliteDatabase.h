#pragma once
#include "IDatabase.h"
#include "sqlite3.h"
#include <io.h>

#define DATABASE_FILENAME "database.db"

class SqliteDatabase : public IDatabase
{
public:
	virtual bool open() override;
	virtual bool close() override;
	virtual int doesUserExist(std::string username) override;
	virtual int doesPasswordMatch(std::string username, std::string password) override;
	virtual int addNewUser(std::string username, std::string password, std::string email) override;

private:
	sqlite3* db;
	static int callbackInt(void* data, int argc, char** argv, char** azColName);
	bool exec(std::string command);
};