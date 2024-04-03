#pragma once

#include <vector>
class IRequestHandler;

typedef struct RequestResult {
    std::vector<unsigned char> response;
    IRequestHandler* newHandler;
} RequestResult;