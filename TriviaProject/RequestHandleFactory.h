#pragma once
#include <iostream>
#include "LoginManager.h"
#include "IDatabase.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"

class RequestHandleFactory
{
public:
	RequestHandleFactory(LoginManager lm, IDatabase* db);

	// creates a new instance of the login request handler
	LoginRequestHandler* createLoginRequestHandler();

	// creates a new instance of the menu request handler
	MenuRequestHandler* createMenuRequestHandler();
	
	// returns the loginManager
	LoginManager& getLoginManager();

private:
	// uses the loginmanager to add the info to the database
	LoginManager m_loginManager;

	// uses the database and the login manager to add the info to the database
	IDatabase* m_database;
};