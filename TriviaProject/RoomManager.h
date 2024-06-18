#pragma once

#include <iostream>
#include <map>
#include "Room.h"

class RoomManager
{
public:
	//constructor
	RoomManager();
	//destructor
	~RoomManager() = default;

	//creates a room
	int createRoom(LoggedUser user, RoomData rd);

	//deletes a room
	void deleteRoom(int id);

	//gets the state of a room
	unsigned int getRoomState(int id) const;

	//gets all rooms
	std::vector<RoomData> getRooms() const;

	//gets a specific room
	Room& getRoom(int id);

	//gets id of the next room to make
	int getNextRoomID() const;

private:
	std::map<unsigned int, Room> m_rooms;

	static int roomID;
};