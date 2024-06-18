#pragma once

#include <iostream>
#include <vector>


class Question
{
public:
	//constructor
	Question(std::string question, std::vector<std::string> possibleAnswers, int correctAnswerID);

	std::string getQuestion() const;
	void setQuestion(std::string question);
	std::vector<std::string> getPossibleAnswers() const;
	void setPossibleAnswers(std::string answer);
	int getCorrectAnswerId() const;
	void setCorrectAnswerID(int id);

private:
	std::vector<std::string> m_possibleAnswers;
	std::string m_question;
	int m_correctAnswerID;
};
