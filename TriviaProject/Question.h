#pragma once

#include <iostream>
#include <vector>


class Question
{
public:
	Question(std::string question, std::vector<std::string> possibleAnswers, int correctAnswerID);

	std::string getQuestion() const;
	std::vector<std::string> getPossibleAnswers() const;
	int getCorrectAnswerId() const;

private:
	std::vector<std::string> m_possibleAnswers;
	std::string m_question;
	int m_correctAnswerID;
};