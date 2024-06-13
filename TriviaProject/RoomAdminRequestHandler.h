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
    RoomAdminRequestHandler(LoggedUser& user, Room& room, RequestHandleFactory& handleFactory);

    virtual bool isRequestRelevant(RequestInfo requestInfo) override;
    virtual RequestResult handleRequest(RequestInfo requestInfo) override;

private:
    LoggedUser m_user;
    Room& m_room;
    RequestHandleFactory& m_handleFactory;

    RequestResult closeRoomRequest(RequestInfo requestInfo);
    RequestResult startGameRequest(RequestInfo requestInfo);
    RequestResult getRoomStateRequest(RequestInfo requestInfo);
};