#include "RoomManager.h"

int RoomManager::roomID = 0;

RoomManager::RoomManager()
{
}

int RoomManager::createRoom(LoggedUser user, RoomData rd)
{
    for (const auto& item : m_rooms)
    {
        if (item.second.getRoomData().name == rd.name)
        {
            return 0;
        }
    }
    if (m_rooms.find(rd.id) == m_rooms.end())
    {
        Room r(rd);
        r.addUser(user);
        m_rooms.insert(std::make_pair(rd.id, r));
        
        return rd.id;
    }
    return 0;
}

void RoomManager::deleteRoom(int id)
{
    auto it = m_rooms.find(id);
    if (it != m_rooms.end())
    {
        m_rooms.erase(it);
    }
}

unsigned int RoomManager::getRoomState(int id) const
{
    auto it = m_rooms.find(id);
    if (it != m_rooms.end())
    {
        return it->second.getRoomData().isActive;
    }

    return 100;
}

std::vector<RoomData> RoomManager::getRooms() const
{
    std::vector<RoomData> retVector;

    for (const auto& item : m_rooms)
    {
        retVector.push_back(item.second.getRoomData());
    }

    return retVector;
}

Room& RoomManager::getRoom(int id)
{
    auto it = m_rooms.find(id);
    return it->second;
}

int RoomManager::getNextRoomID() const
{
    roomID++;
    return roomID;
}
