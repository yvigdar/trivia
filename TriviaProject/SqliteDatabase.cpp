#include "SqliteDatabase.h"

bool SqliteDatabase::openDatabase()
{
	std::string dbFileName = DATABASE_FILENAME;

	// check if the file exists
	int file_exist = _access(dbFileName.c_str(), 0);
	int res = sqlite3_open(dbFileName.c_str(), &db);
	if (res != SQLITE_OK)
	{
		db = nullptr;
		std::cout << "Failed to open DB" << std::endl;
		return false;
	}

	if (file_exist != 0)
	{
		// creating all the tables
		std::string sqlStatement = "CREATE TABLE USERS (NAME TEXT PRIMARY KEY, PASSWORD TEXT, EMAIL TEXT);";
		std::string sqlStatement2 = "CREATE TABLE QUESTIONS (QUESTION TEXT PRIMARY KEY, POSS_ANS1 TEXT, POSS_ANS2 TEXT, POSS_ANS3, POSS_ANS4, ANSWER INT);";
		std::string sqlStatement3 = "INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"0\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"1\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"2\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"3\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"4\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"5\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"6\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"7\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"8\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"9\", \"1\", \"1\", \"1\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"10\", \"1\", \"1\", \"1\", 1);";
		return exec(sqlStatement) && exec(sqlStatement2) && exec(sqlStatement3);
	}

	return true;

}

bool SqliteDatabase::closeDatabase()
{
	// if the db is open close it
	if (db)
	{
		sqlite3_close(db);
		db = nullptr;
	}

	return true;
}

int SqliteDatabase::doesUserExist(std::string username)
{
	int found = 0;
	std::string sqlStatement = "SELECT COUNT(*) FROM USERS WHERE NAME = '" + username + "' LIMIT 1;";
	
	char* errMessage;
	int res = sqlite3_exec(db, sqlStatement.c_str(), callbackInt, &found, &errMessage);
	if (res != SQLITE_OK)
	{
		std::cout << errMessage << std::endl;
		return 0;
	}

	return found;
}

int SqliteDatabase::doesPasswordMatch(std::string username, std::string password)
{
	int found = 0;
	std::string sqlStatement = "SELECT COUNT(*) FROM USERS WHERE NAME = '" + username + "' AND PASSWORD = " + password + " LIMIT 1;";

	char* errMessage;
	int res = sqlite3_exec(db, sqlStatement.c_str(), callbackInt, &found, &errMessage);
	if (res != SQLITE_OK)
	{
		std::cout << errMessage << std::endl;
		return 0;
	}
	return found;
}

int SqliteDatabase::addNewUser(std::string username, std::string password, std::string email)
{
	std::string sqlStatement = "INSERT INTO USERS(NAME, PASSWORD, EMAIL) VALUES('" + username + "', '" + password + "', '" + email + "');";

	return exec(sqlStatement);
}

int SqliteDatabase::callbackInt(void* data, int argc, char** argv, char** azColName)
{
	*(int*)data = std::stoi(argv[0]);
	return 0;
}

bool SqliteDatabase::exec(std::string command)
{
	// execute a sql command
	char* errMessage;
	int res = sqlite3_exec(db, command.c_str(), nullptr, nullptr, &errMessage);
	if (res != SQLITE_OK)
	{
		std::cout << errMessage << std::endl;
		return false;
	}
	return true;
}
