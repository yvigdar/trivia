#include "LoggedUser.h"

LoggedUser::LoggedUser(std::string username)
{
	m_username = username;
}

std::string LoggedUser::getUsername() const
{
	return m_username;
}

bool operator==(const LoggedUser& lhs, const LoggedUser& rhs)
{
	return lhs.getUsername() == rhs.getUsername();
}

bool operator<(const LoggedUser& lhs, const LoggedUser& rhs)
{
	return lhs.m_username < rhs.m_username;
}
