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
    if (isRequestRelevant(ri)) // if the request is relevant
    {
        // checks the request type
        switch (ri.buffer[0])
        {
        case 2:
            rr = login(ri); // calls the login
            break;
        case 1:
            rr = signup(ri); // calls the signup
            break;
        }
    }
    else
    {
        // if the request is not relevant return an error
        rr.newHandler = m_handleFactory.createLoginRequestHandler();
        ErrorResponse errorResponse;
        errorResponse.message = "Invalid operation type";

        // serializes the error response
        rr.response = JsonResponsePacketSerializer::serializeResponse(errorResponse);
    }
    // returns the final response
    return rr;
}

RequestResult LoginRequestHandler::login(RequestInfo ri)
{
    // serializes the login response
    RequestResult rr;
    LoginResponse loginResponse;
    loginResponse.status = 1;
    // actually handles the response by deserializing it and adding it to the database and login manager
    LoginRequest lr = JsonRequestPacketDeserializer::deserializeLoginRequest(ri.buffer);
    if (m_handleFactory.getLoginManager().login(lr.username, lr.password))
    {
        // creates a new menu handler
        rr.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(LoggedUser(lr.username));
    }
    else
    {
        loginResponse.status = 0;
        // creates a new login handler
        rr.newHandler = m_handleFactory.createLoginRequestHandler();
    }

    rr.response = JsonResponsePacketSerializer::serializeResponse(loginResponse);
    return rr;
}

RequestResult LoginRequestHandler::signup(RequestInfo ri)
{
    // serializes the signup response
    RequestResult rr;
    SignupResponse signupResponse;
    signupResponse.status = 1;
    rr.response = JsonResponsePacketSerializer::serializeResponse(signupResponse);
    
    // handles the signup response by deserializing it and adding it to the database
    SignupRequest sr = JsonRequestPacketDeserializer::deserializeSignupRequest(ri.buffer);

    // making sure the signup request worked
    if (m_handleFactory.getLoginManager().signup(sr.username, sr.password, sr.email))
    {
        // creates a menu request handler
        rr.newHandler = (IRequestHandler*)m_handleFactory.createMenuRequestHandler(LoggedUser(sr.username));
    }
    else
    {
        signupResponse.status = 0;
        // creates a login request handler
        rr.newHandler = m_handleFactory.createLoginRequestHandler();
    }


    return rr;
}
