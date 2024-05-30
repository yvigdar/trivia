#pragma once
#include <iostream>
#include "LoginManager.h"
#include "IDatabase.h"
#include "RoomManager.h"
#include "StatisticsManager.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"

class LoginRequestHandler;
class MenuRequestHandler;

class RequestHandleFactory
{
public:
	RequestHandleFactory(LoginManager lm, IDatabase* db, StatisticsManager sm);

	// creates a new instance of the login request handler
	LoginRequestHandler* createLoginRequestHandler();

	// creates a new instance of the menu request handler
	MenuRequestHandler* createMenuRequestHandler(LoggedUser lu);

	RoomAdminRequestHandler* createRoomAdminRequestHandler(LoggedUser user, Room& room);
	RoomMemberRequestHandler* createRoomMemberRequestHandler(LoggedUser user, Room& room);
	

	// returns the loginManager
	LoginManager& getLoginManager();
	
	RoomManager& getRoomManager();

	StatisticsManager& getStatisticsManager();

private:
	// uses the loginmanager to add the info to the database
	LoginManager m_loginManager;

	// uses the database and the login manager to add the info to the database
	IDatabase* m_database;

	RoomManager m_roomManager;

	StatisticsManager m_StatisticsManager;
};