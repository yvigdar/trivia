#include "LoginManager.h"

LoginManager::LoginManager(IDatabase* db) : m_database(db)
{ }

bool LoginManager::signup(std::string name, std::string password, std::string email)
{
	// checks if the user exists
	if (!m_database->doesUserExist(name))
	{
		// adds a new user to the database and the vector
		m_database->addNewUser(name, password, email);
		m_loggedUsers.push_back(LoggedUser(name));
		return true;
	}
	return false;
}

bool LoginManager::login(std::string name, std::string password)
{
	// checks if a user with that name is already logged in
	for (int i = 0; i < m_loggedUsers.size(); i++)
	{
		if (m_loggedUsers[i].getUsername() == name) // if the user is logged in return false
		{
			return false;
		}
	}
	// checks if the username matches the password
	if (m_database->doesPasswordMatch(name, password))
	{
		// adds the user to the vector
		m_loggedUsers.push_back(LoggedUser(name));
		
		return true;
	}
	return false;
}

void LoginManager::logout(std::string name)
{
	// checks if the user exists
	for (int i = 0; i < m_loggedUsers.size(); i++)
	{
		// if the username exists erase it from the vector
		if (m_loggedUsers[i].getUsername() == name) 
		{
			// erasing the user from the vector
			m_loggedUsers.erase(m_loggedUsers.begin() + i);
		}
	}
}
