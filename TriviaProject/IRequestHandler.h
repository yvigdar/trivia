#pragma once
#include "RequestInfo.h"
#include "RequestResult.h"

class IRequestHandler
{
public:
    //constructor
    IRequestHandler() = default;

    //checks if the request is relevant to this handler
    //input: RequestInfo ri - the request information
    //output: bool - true if the request is relevant, false otherwise
    virtual bool isRequestRelevant(RequestInfo ri) = 0;

    //handles the request
    //input: RequestInfo ri - the request information
    //output: RequestResult - the result of handling the request
    virtual RequestResult handleRequest(RequestInfo ri) = 0;
};