#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "RequestHandleFactory.h"

class MenuRequestHandler : public IRequestHandler
{
public:
	MenuRequestHandler(RequestHandleFactory& factory, LoggedUser lu);

	// checks if the request is relevant
	virtual bool isRequestRelevant(RequestInfo ri) override;

	// handles the request
	virtual RequestResult handleRequest(RequestInfo ri) override;
private:
	RequestHandleFactory& m_handleFactory;

	LoggedUser m_user;
};