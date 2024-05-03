#pragma once

#include <iostream>
#include <vector>

typedef struct GetPersonalStatsResponse
{
	unsigned int status;
	std::vector<std::string> statistics;

} GetPersonalStatsResponse;