#pragma once
#include <iostream>

class IDatabase
{
public:
	virtual bool openDatabase() = 0;
	virtual bool closeDatabase() = 0;
	virtual int doesUserExist(std::string username) = 0;
	virtual int doesPasswordMatch(std::string username, std::string password) = 0;
	virtual int addNewUser(std::string username, std::string password, std::string email) = 0;
};