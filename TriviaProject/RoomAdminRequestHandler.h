#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "RequestHandleFactory.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "RoomMemberRequestHandler.h"
#include "GameRequestHandler.h"
#include "GameManager.h"

class RoomAdminRequestHandler : public IRequestHandler
{
public:
    //constructor
    RoomAdminRequestHandler(LoggedUser& user, Room& room, RequestHandleFactory& handleFactory);

    // checks if the request is relevant
    virtual bool isRequestRelevant(RequestInfo requestInfo) override;

    // gets the request info, checks what type it is, and handles it based on the message code
    virtual RequestResult handleRequest(RequestInfo requestInfo) override;

private:
    LoggedUser m_user;
    Room& m_room;
    RequestHandleFactory& m_handleFactory;

    // gets the request info and tries to close a room
    RequestResult closeRoomRequest(RequestInfo requestInfo);

    // gets the request info and tries to start a game
    RequestResult startGameRequest(RequestInfo requestInfo);

    // gets the request info and tries to get a room's state
    RequestResult getRoomStateRequest(RequestInfo requestInfo);
};