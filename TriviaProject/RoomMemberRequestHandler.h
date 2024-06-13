#pragma once
#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "RequestHandleFactory.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "GameRequestHandler.h"
#include "GameManager.h"

class RoomMemberRequestHandler : public IRequestHandler
{
public:
    RoomMemberRequestHandler(LoggedUser& user, Room& room, RequestHandleFactory& handleFactory);
    
    virtual bool isRequestRelevant(RequestInfo requestInfo) override;
    virtual RequestResult handleRequest(RequestInfo requestInfo) override;

private:
    LoggedUser m_user;
    Room& m_room;
    RequestHandleFactory& m_handleFactory;

    RequestResult leaveRoomRequest(RequestInfo requestInfo);
    RequestResult getRoomStateRequest(RequestInfo requestInfo);
};