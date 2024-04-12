#pragma once
#include <iostream>
#include "LoginManager.h"
#include "IDatabase.h"
#include "LoginRequestHandler.h"

class RequestHandleFactory
{
public:
	RequestHandleFactory(LoginManager lm, IDatabase* db);

	LoginRequestHandler* createLoginRequestHandler();
	LoginManager& getLoginManager();

private:
	LoginManager m_loginManager;
	IDatabase* m_database;
};