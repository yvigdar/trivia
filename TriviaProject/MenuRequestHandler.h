#pragma once
#include "IRequestHandler.h"

class MenuRequestHandler : public IRequestHandler
{
	// checks if the request is relevant
	virtual bool isRequestRelevant(RequestInfo ri) override;

	// handles the request
	virtual RequestResult handleRequest(RequestInfo ri) override;
};