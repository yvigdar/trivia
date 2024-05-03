#pragma once
#include <iostream>

typedef struct RoomData
{
	std::string name;
	unsigned int id;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	unsigned int isActive;
} RoomData;