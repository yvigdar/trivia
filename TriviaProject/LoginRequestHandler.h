#pragma once
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "RequestHandleFactory.h"

class LoginRequestHandler : public IRequestHandler
{
public:
	//constructor
	LoginRequestHandler(RequestHandleFactory& factory);

	// checks if the request is relevant
	virtual bool isRequestRelevant(RequestInfo ri) override;

	// gets the request info, checks what type it is, and handles it based on the message code
	virtual RequestResult handleRequest(RequestInfo ri) override;

private:
	RequestHandleFactory& m_handleFactory;

	// gets the request info and tries to login the user
	RequestResult login(RequestInfo ri);

	// gets the request info and tries to signup the user
	RequestResult signup(RequestInfo ri);
};