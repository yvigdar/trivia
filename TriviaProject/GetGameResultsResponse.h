#pragma once

#include <iostream>
#include <vector>
#include "PlayerResults.h"

typedef struct GetGameResultsResponse
{
    unsigned int status;
    std::vector<PlayerResults> results;
} GetGameResultsResponse;
