#pragma once
#include <iostream>
#include <list>
#include <vector>
#include "Question.h"

class IDatabase
{
public:
    //opens the database connection
    //input: none
    //output: bool - true if the database connection is successfully opened, false otherwise
    virtual bool openDatabase() = 0;

    //closes the database connection
    //input: none
    //output: bool - true if the database connection is successfully closed, false otherwise
    virtual bool closeDatabase() = 0;

    //checks if a user exists in the database
    //input: std::string username - the username to check
    //output: int - 1 if the user exists, 0 otherwise
    virtual int doesUserExist(std::string username) = 0;

    //checks if the provided password matches the password stored for a user in the database
    //input: std::string username - the username, std::string password - the password to check
    //output: int - 1 if the password matches, 0 otherwise
    virtual int doesPasswordMatch(std::string username, std::string password) = 0;

    //adds a new user to the database
    //input: std::string username - the username of the new user, std::string password - the password of the new user, std::string email - the email of the new user
    //output: int - 1 if the user is successfully added, 0 otherwise
    virtual int addNewUser(std::string username, std::string password, std::string email) = 0;

    //retrieves a specified number of questions from the database
    //input: int amount - the number of questions to retrieve
    //output: std::list<Question> - a list of questions
    virtual std::list<Question> getQuestions(int amount) = 0;

    //retrieves the average answer time for a specific user from the database
    //input: std::string name - the name of the user
    //output: float - the average answer time
    virtual float getAverageAnswerTime(std::string name) = 0;

    //retrieves the total number of answers submitted by a specific user from the database
    //input: std::string name - the name of the user
    //output: int - the total number of answers
    virtual int getNumOfTotalAnswers(std::string name) = 0;

    // Retrieves the number of correct answers submitted by a specific user from the database
    // input: std::string name - the name of the user
    // output: int - the number of correct answers
    virtual int getNumOfCorrectAnswers(std::string name) = 0;

    //retrieves the number of games played by a specific user from the database
    //input: std::string name - the name of the user
    //output: int - the number of games played
    virtual int getNumOfPlayerGames(std::string name) = 0;

    //retrieves the score of a specific user from the database
    //input: std::string name - the name of the user
    //output: int - the player's score
    virtual int getPlayerScore(std::string name) = 0;

    //retrieves the high scores from the database
    //output: std::vector<std::string> - a vector of high scores
    virtual std::vector<std::string> getHighScores() = 0;

    //executes an update statement to update statistics in the database
    //input: std::string newStats - the sql statment to send
    //output: int - 1 if the update is successful, 0 otherwise
    virtual int executeUpdateStats(std::string newStats) = 0;
};