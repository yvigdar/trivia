#include "Question.h"

Question::Question(std::string question, std::vector<std::string> possibleAnswers, int correctAnswerID) 
    : m_question(question), m_possibleAnswers(possibleAnswers), m_correctAnswerID(correctAnswerID)
{ }

std::string Question::getQuestion() const
{
	return m_question;
}

void Question::setQuestion(std::string question)
{
	m_question = question;
}

std::vector<std::string> Question::getPossibleAnswers() const
{
	return m_possibleAnswers;
}

void Question::setPossibleAnswers(std::string answer)
{
	m_possibleAnswers.push_back(answer);
}

int Question::getCorrectAnswerId() const
{
	return m_correctAnswerID;
}

void Question::setCorrectAnswerID(int id)
{
	m_correctAnswerID = id;
}
