#include "RequestHandleFactory.h"

RequestHandleFactory::RequestHandleFactory(LoginManager lm, IDatabase* db) : m_loginManager(lm), m_database(db)
{ }

LoginRequestHandler* RequestHandleFactory::createLoginRequestHandler()
{
    return new LoginRequestHandler(*this);
}

LoginManager& RequestHandleFactory::getLoginManager()
{
    return m_loginManager;
}
