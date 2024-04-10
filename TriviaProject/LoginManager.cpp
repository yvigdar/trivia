#include "LoginManager.h"

LoginManager::LoginManager(IDatabase* db)
{
	m_database = db;
}

void LoginManager::signup(std::string name, std::string password, std::string email)
{
	if (!m_database->doesUserExist(name))
	{
		m_database->addNewUser(name, password, email);
		m_loggedUsers.push_back(LoggedUser(name));
	}
}

void LoginManager::login(std::string name, std::string password)
{
	if (m_database->doesPasswordMatch(name, password))
	{
		m_loggedUsers.push_back(LoggedUser(name));
	}
}

void LoginManager::logout(std::string name)
{
	for (int i = 0; i < m_loggedUsers.size(); i++)
	{
		if (m_loggedUsers[i].getUsername() == name)
		{
			m_loggedUsers.erase(m_loggedUsers.begin() + i);
		}
	}
}
