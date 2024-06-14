#pragma once

#include <iostream>
#include <map>
#include "Room.h"

class RoomManager
{
public:
	RoomManager();
	~RoomManager() = default;

	int createRoom(LoggedUser user, RoomData rd);
	void deleteRoom(int id);
	unsigned int getRoomState(int id) const;
	std::vector<RoomData> getRooms() const;
	Room& getRoom(int id);
	int getNextRoomID() const;

private:
	std::map<unsigned int, Room> m_rooms;

	static int roomID;
};