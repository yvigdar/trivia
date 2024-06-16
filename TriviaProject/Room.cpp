#include "Room.h"

Room::Room(RoomData metadata) : m_metadata(metadata)
{ }

bool Room::addUser(LoggedUser user)
{
	auto it = std::find(m_users.begin(), m_users.end(), user);
	if (it == m_users.end() && m_users.size() < m_metadata.maxPlayers)
	{
		m_users.push_back(user);
		return true;
	}
	return false;
}

void Room::removeUser(LoggedUser user)
{
	auto it = std::find(m_users.begin(), m_users.end(), user);
	if (it != m_users.end())
	{
		m_users.erase(it);
	}
}

RoomData Room::getRoomData() const
{
	return m_metadata;
}

std::vector<std::string> Room::getAllUsers() const
{
	std::vector<std::string> retVector;
	for (const LoggedUser& item : m_users)
	{
		retVector.push_back(item.getUsername());
	}
	return retVector;
}

void Room::startGame()
{
	m_metadata.isActive = true;
}
