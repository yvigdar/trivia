#include "RoomManager.h"

int RoomManager::roomID = 0;

RoomManager::RoomManager()
{
}

int RoomManager::createRoom(LoggedUser user, RoomData rd)
{
    // Check if a room with the same name already exists
    for (const auto& item : m_rooms)
    {
        if (item.second.getRoomData().name == rd.name)
        {
            return 0; // Room creation failed
        }
    }

    // Check if the room ID is not already used
    if (m_rooms.find(rd.id) == m_rooms.end())
    {
        Room r(rd);
        r.addUser(user);
        m_rooms.insert(std::make_pair(rd.id, r));

        return rd.id; // Room created successfully
    }

    return 0; // Room creation failed
}

void RoomManager::deleteRoom(int id)
{
    auto it = m_rooms.find(id);
    if (it != m_rooms.end())
    {
        // If the room with the given ID exists, erase it from the map
        m_rooms.erase(it);
    }
}

unsigned int RoomManager::getRoomState(int id) const
{
    auto it = m_rooms.find(id);
    if (it != m_rooms.end())
    {
        // If the room with the given ID exists, return its active state
        return it->second.getRoomData().isActive;
    }
    return 100; // Return a special value indicating that the room doesn't exist
}

std::vector<RoomData> RoomManager::getRooms() const
{
    std::vector<RoomData> retVector;
    for (const auto& item : m_rooms)
    {
        // Add the room data of each room to the return vector
        retVector.push_back(item.second.getRoomData());
    }
    return retVector;
}

Room& RoomManager::getRoom(int id)
{
    auto it = m_rooms.find(id);
    // Return a reference to the room with the given ID
    return it->second;
}

int RoomManager::getNextRoomID() const
{
    // Increment the room ID and return the new value
    roomID++;
    return roomID;
}
