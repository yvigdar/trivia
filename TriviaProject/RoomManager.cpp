#include "RoomManager.h"

RoomManager::RoomManager()
{
}

bool RoomManager::createRoom(LoggedUser user, RoomData rd)
{
    if (m_rooms.find(rd.id) == m_rooms.end())
    {
        Room r(rd);
        r.addUser(user);
        m_rooms.insert(std::make_pair(rd.id, r));
        
        return true;
    }
    return false;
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
