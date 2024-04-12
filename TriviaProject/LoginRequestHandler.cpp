#include "LoginRequestHandler.h"

LoginRequestHandler::LoginRequestHandler(RequestHandleFactory& factory) : m_handleFactory(factory)
{ }

bool LoginRequestHandler::isRequestRelevant(RequestInfo ri)
{
    return ri.buffer[0] == 1 || ri.buffer[0] == 2;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo ri)
{
    RequestResult rr;
    if (isRequestRelevant(ri))
    {
        switch (ri.buffer[0])
        {
        default:
        case 2:
            rr = login(ri);
            break;
        case 1:
            rr = signup(ri);
            break;
        }
    }
    else
    {
        rr.newHandler = nullptr;
        ErrorResponse errorResponse;
        errorResponse.message = "Invalid operation type";
        rr.response = JsonResponsePacketSerializer::serializeResponse(errorResponse);
    }
    return rr;
}

RequestResult LoginRequestHandler::login(RequestInfo ri)
{
    RequestResult rr;
    LoginResponse loginResponse;
    loginResponse.status = 1;
    rr.response = JsonResponsePacketSerializer::serializeResponse(loginResponse);
    //currently null as there isnt a next step yet
    rr.newHandler = nullptr;

    return rr;
}

RequestResult LoginRequestHandler::signup(RequestInfo ri)
{
    RequestResult rr;
    SignupResponse signupResponse;
    signupResponse.status = 1;
    rr.response = JsonResponsePacketSerializer::serializeResponse(signupResponse);
    //currently null as there isnt a next step yet
    rr.newHandler = nullptr;

    return rr;
}
