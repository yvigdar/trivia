#include "RequestHandleFactory.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "GameRequestHandler.h"

RequestHandleFactory::RequestHandleFactory(LoginManager lm, IDatabase* db, StatisticsManager sm, GameManager gm)
    : m_loginManager(lm), m_database(db), m_StatisticsManager(sm), m_roomManager(RoomManager()), m_gameManager(gm)
{
}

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
    // creates a room admin request handler
    return new RoomAdminRequestHandler(user, room, *this);
}

RoomMemberRequestHandler* RequestHandleFactory::createRoomMemberRequestHandler(LoggedUser user, Room& room)
{
    // creates a room member request handler
    return new RoomMemberRequestHandler(user, room, *this);
}

GameRequestHandler* RequestHandleFactory::createGameRequestHandler(LoggedUser user, Game& game)
{
    // creates a game request handler
    return new GameRequestHandler(user, *this, game, m_gameManager);
}

LoginManager& RequestHandleFactory::getLoginManager()
{
    // returns the login manager
    return m_loginManager;
}

RoomManager& RequestHandleFactory::getRoomManager()
{
    // returns the room manager
    return m_roomManager;
}

GameManager& RequestHandleFactory::getGameManager()
{
    // returns the game manager
    return m_gameManager;
}

StatisticsManager& RequestHandleFactory::getStatisticsManager()
{
    // returns the statistics manager
    return m_StatisticsManager;
}
