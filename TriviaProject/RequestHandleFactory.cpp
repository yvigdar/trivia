#include "RequestHandleFactory.h"
#include "LoginRequestHandler.h"

RequestHandleFactory::RequestHandleFactory(LoginManager lm, IDatabase* db) : m_loginManager(lm), m_database(db)
{ }

LoginRequestHandler* RequestHandleFactory::createLoginRequestHandler()
{
    // creates a login request handler
    return new LoginRequestHandler(*this);
}

MenuRequestHandler* RequestHandleFactory::createMenuRequestHandler()
{
    // creates a menu request handler
    return new MenuRequestHandler();
}

LoginManager& RequestHandleFactory::getLoginManager()
{
    // returns the login manager
    return m_loginManager;
}
