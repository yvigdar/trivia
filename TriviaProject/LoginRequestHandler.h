#pragma once
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
class LoginRequestHandler : public IRequestHandler
{
	virtual bool isRequestRelevant(RequestInfo ri) override;
	virtual RequestResult handleRequest(RequestInfo ri) override;
};