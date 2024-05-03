#pragma once

#include <vector>
#include "RoomData.h"

typedef struct GetRoomsResponse
{
	unsigned int status;
	std::vector<RoomData> rooms;
} GetRoomsResponse;