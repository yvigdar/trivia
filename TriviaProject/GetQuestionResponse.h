#pragma once
#include <iostream>
#include <map>

typedef struct GetQuestionResponse
{
    unsigned int status;
    std::string question;
    std::map<unsigned int, std::string> answers;
} GetQuestionResponse;

