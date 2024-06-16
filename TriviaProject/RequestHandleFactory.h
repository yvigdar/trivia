#pragma once
#include <iostream>
#include "LoginManager.h"
#include "IDatabase.h"
#include "RoomManager.h"
#include "StatisticsManager.h"
#include "GameManager.h"

class LoginRequestHandler;
class MenuRequestHandler;
class RoomAdminRequestHandler;
class RoomMemberRequestHandler;
class GameRequestHandler;

class RequestHandleFactory
{
public:
	RequestHandleFactory(LoginManager lm, IDatabase* db, StatisticsManager sm, GameManager gm);

	// creates a new instance of the login request handler
	LoginRequestHandler* createLoginRequestHandler();

	// creates a new instance of the menu request handler
	MenuRequestHandler* createMenuRequestHandler(LoggedUser lu);

	RoomAdminRequestHandler* createRoomAdminRequestHandler(LoggedUser user, Room& room);
	RoomMemberRequestHandler* createRoomMemberRequestHandler(LoggedUser user, Room& room);
	
	GameRequestHandler* createGameRequestHandler(LoggedUser user, Game& game);
	
	// returns the loginManager
	LoginManager& getLoginManager();
	
	RoomManager& getRoomManager();

	GameManager& getGameManager();

	StatisticsManager& getStatisticsManager();


private:
	// uses the loginmanager to add the info to the database
	LoginManager m_loginManager;

	// uses the database and the login manager to add the info to the database
	IDatabase* m_database;

	RoomManager m_roomManager;

	StatisticsManager m_StatisticsManager;

	GameManager m_gameManager;
};