#include "RequestHandleFactory.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"

RequestHandleFactory::RequestHandleFactory(LoginManager lm, IDatabase* db, StatisticsManager sm) : m_loginManager(lm), m_database(db), m_StatisticsManager(sm), m_roomManager(RoomManager())
{ }

LoginRequestHandler* RequestHandleFactory::createLoginRequestHandler()
{
    // creates a login request handler
    return new LoginRequestHandler(*this);
}

MenuRequestHandler* RequestHandleFactory::createMenuRequestHandler(LoggedUser lu)
{
    // creates a menu request handler
    return new MenuRequestHandler(*this, lu);
}

RoomAdminRequestHandler* RequestHandleFactory::createRoomAdminRequestHandler(LoggedUser user, Room& room)
{
    return new RoomAdminRequestHandler(user, room, *this);
}

RoomMemberRequestHandler* RequestHandleFactory::createRoomMemberRequestHandler(LoggedUser user, Room& room)
{
    return new RoomMemberRequestHandler(user, room, *this);
}
LoginManager& RequestHandleFactory::getLoginManager()
{
    // returns the login manager
    return m_loginManager;
}

RoomManager& RequestHandleFactory::getRoomManager()
{
    return m_roomManager;
}

StatisticsManager& RequestHandleFactory::getStatisticsManager()
{
    return m_StatisticsManager;
}
