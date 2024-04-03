#include "LoginRequestHandler.h"

bool LoginRequestHandler::isRequestRelevant(RequestInfo ri)
{
    return ri.buffer[0] == 1 || ri.buffer[0] == 2;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo ri)
{
    RequestResult rr;
    if (isRequestRelevant(ri))
    {
        if(ri.buffer[0] == 2)
        {
            LoginResponse loginResponse;
            loginResponse.status = 1;
            rr.response =  JsonResponsePacketSerializer::serializeResponse(loginResponse);
            //currently null as there isnt a next step yet
            rr.newHandler = nullptr;
        }
        else
        {
            SignupResponse signupResponse;
            signupResponse.status = 1;
            rr.response = JsonResponsePacketSerializer::serializeResponse(signupResponse);
            //currently null as there isnt a next step yet
            rr.newHandler = nullptr;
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
