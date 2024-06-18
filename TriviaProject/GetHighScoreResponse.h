#pragma once

#include <iostream>
#include <vector>

typedef struct GetHighScoreResponse
{
	unsigned int status;
	std::vector<std::string> statistics;

} GetHighScoreResponse;