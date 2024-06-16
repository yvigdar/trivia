#pragma once

#include <vector>
#include "RoomData.h"
#include "LoggedUser.h"

class Room
{
public:
	Room(RoomData metadata);
	~Room() = default;

	bool addUser(LoggedUser user);
	void removeUser(LoggedUser user);
	std::vector<std::string> getAllUsers() const;

	void startGame();

	RoomData getRoomData() const;


private:
	RoomData m_metadata;
	std::vector<LoggedUser> m_users;
};