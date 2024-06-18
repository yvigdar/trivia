#include "Room.h"

Room::Room(RoomData metadata) : m_metadata(metadata)
{
}

bool Room::addUser(LoggedUser user)
{
    // Check if the user is already in the room or if the room is full
    auto it = std::find(m_users.begin(), m_users.end(), user);
    if (it == m_users.end() && m_users.size() < m_metadata.maxPlayers)
    {
        // If the user is not in the room and the room is not full, add the user to the room
        m_users.push_back(user);
        return true;
    }
    return false;
}

void Room::removeUser(LoggedUser user)
{
    // Find the user in the room
    auto it = std::find(m_users.begin(), m_users.end(), user);
    if (it != m_users.end())
    {
        // If the user is found, remove the user from the room
        m_users.erase(it);
    }
}

RoomData Room::getRoomData() const
{
    // Get the metadata of the room
    return m_metadata;
}

std::vector<std::string> Room::getAllUsers() const
{
    std::vector<std::string> retVector;
    for (const LoggedUser& item : m_users)
    {
        // Add the username of each user in the room to the return vector
        retVector.push_back(item.getUsername());
    }
    return retVector;
}

void Room::startGame()
{
    // Set the room status to active, indicating that the game has started
    m_metadata.isActive = true;
}
