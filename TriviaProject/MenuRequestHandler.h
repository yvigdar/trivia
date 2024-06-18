#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "RequestHandleFactory.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

class MenuRequestHandler : public IRequestHandler
{
public:
	//constructor
	MenuRequestHandler(RequestHandleFactory& factory, LoggedUser& lu);

	// checks if the request is relevant
	virtual bool isRequestRelevant(RequestInfo ri) override;

	// handles the request
	virtual RequestResult handleRequest(RequestInfo ri) override;
private:
	RequestHandleFactory& m_handleFactory;

	LoggedUser m_user;
	// gets the request info and tries to sign a user out
	RequestResult signout(RequestInfo ri);

	// gets the request info and tries to gets all open rooms
	RequestResult getRooms(RequestInfo ri) const;

	// gets the request info and tries to get all of the players in a room
	RequestResult getPlayersInRoom(RequestInfo ri) const;

	// gets the request info and tries to get the stats of a user
	RequestResult getPersonalStats(RequestInfo ri) const;

	// gets the request info and tries to get the three higest scores
	RequestResult getHighScore(RequestInfo ri) const;

	// gets the request info and tries to add a user to a room
	RequestResult joinRoom(RequestInfo ri);

	// gets the request info and tries to create a new room
	RequestResult createRoom(RequestInfo ri);
};