#pragma once

#include "RequestInfo.h"
#include "RequestResult.h"

class IRequestHandler
{
public:
	IRequestHandler() = default;
	virtual bool isRequestRelevant(RequestInfo ri) = 0;
	virtual RequestResult handleRequest(RequestInfo ri) = 0;
};