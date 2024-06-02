#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "RequestHandleFactory.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

class MenuRequestHandler : public IRequestHandler
{
public:
	MenuRequestHandler(RequestHandleFactory& factory, LoggedUser& lu);

	// checks if the request is relevant
	virtual bool isRequestRelevant(RequestInfo ri) override;

	// handles the request
	virtual RequestResult handleRequest(RequestInfo ri) override;
private:
	RequestHandleFactory& m_handleFactory;

	LoggedUser m_user;

	RequestResult signout(RequestInfo ri);
	RequestResult getRooms(RequestInfo ri) const;
	RequestResult getPlayersInRoom(RequestInfo ri) const;
	RequestResult getPersonalStats(RequestInfo ri) const;
	RequestResult getHighScore(RequestInfo ri) const;
	RequestResult joinRoom(RequestInfo ri);
	RequestResult createRoom(RequestInfo ri);
};