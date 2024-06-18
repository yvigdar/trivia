#pragma once
#include "SqliteDatabase.h"
#include "LoggedUser.h"
#include <vector>

class LoginManager
{
public:
	LoginManager(IDatabase* db);

	// adds the name and password to the database
	bool signup(std::string name, std::string password, std::string email);
	
	// checks if the username matches the password using the database
	bool login(std::string name, std::string password);

	// removes the user from the loggedUsers vector
	void logout(std::string name);

private:
	IDatabase* m_database;
	std::vector<LoggedUser> m_loggedUsers;
};