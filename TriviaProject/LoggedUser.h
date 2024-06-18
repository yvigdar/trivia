#pragma once
#include <string>
class LoggedUser
{
private:
	std::string m_username;
public:
	LoggedUser(std::string username);
	
	// a function to get the username
	std::string getUsername() const;

	//== and < operatoprs
	friend bool operator==(const LoggedUser& lhs, const LoggedUser& rhs);
	friend bool operator<(const LoggedUser& lhs, const LoggedUser& rhs);

};