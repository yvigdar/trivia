#pragma once
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
class LoginRequestHandler : public IRequestHandler
{
	bool isRequestRelevant(RequestInfo ri) override;
	RequestResult handleRequest(RequestInfo ri) override;
};