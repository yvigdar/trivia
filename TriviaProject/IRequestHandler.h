#pragma once

#include "RequestInfo.h"
#include "RequestResult.h"

class IRequestHandler
{
public:
	IRequestHandler() = default;
	bool virtual isRequestRelevant(RequestInfo ri) = 0;
	RequestResult virtual handleRequest(RequestInfo ri) = 0;
};