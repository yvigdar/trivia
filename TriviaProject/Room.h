#pragma once

#include <vector>
#include "RoomData.h"
#include "LoggedUser.h"

class Room
{
public:
	//constructor
	Room(RoomData metadata);
	//destructor
	~Room() = default;
	
	//adds a user to the room
	bool addUser(LoggedUser user);

	//removes a user from the room
	void removeUser(LoggedUser user);

	//gets all of the users in the room
	std::vector<std::string> getAllUsers() const;

	//starts the game
	void startGame();

	//gets the room data
	RoomData getRoomData() const;


private:
	RoomData m_metadata;
	std::vector<LoggedUser> m_users;
};