#include "MenuRequestHandler.h"

MenuRequestHandler::MenuRequestHandler(RequestHandleFactory& factory, LoggedUser lu) : m_handleFactory(factory), m_user(lu)
{ }

bool MenuRequestHandler::isRequestRelevant(RequestInfo ri)
{
    return ri.buffer[0] == 3 || ri.buffer[0] == 4 || ri.buffer[0] == 5 || ri.buffer[0] == 6 || ri.buffer[0] == 7 || ri.buffer[0] == 8 || ri.buffer[0] == 9;
}

RequestResult MenuRequestHandler::handleRequest(RequestInfo ri)
{
    return RequestResult(); // empty for now
}
