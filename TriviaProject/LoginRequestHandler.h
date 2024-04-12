#pragma once
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandleFactory.h"

class LoginRequestHandler : public IRequestHandler
{
public:
	LoginRequestHandler(RequestHandleFactory& factory);

	virtual bool isRequestRelevant(RequestInfo ri) override;
	virtual RequestResult handleRequest(RequestInfo ri) override;

private:
	RequestHandleFactory& m_handleFactory;

	RequestResult login(RequestInfo ri);
	RequestResult signup(RequestInfo ri);
};