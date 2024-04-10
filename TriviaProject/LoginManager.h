#pragma once
#include "SqliteDatabase.h"
#include "LoggedUser.h"
#include <vector>

class LoginManager
{
public:
	LoginManager(IDatabase* db);
	void signup(std::string name, std::string password, std::string email);
	void login(std::string name, std::string password);
	void logout(std::string name);
private:
	IDatabase* m_database;
	std::vector<LoggedUser> m_loggedUsers;
};