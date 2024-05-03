#include "Question.h"

Question::Question(std::string question, std::vector<std::string> possibleAnswers, int correctAnswerID) : m_question(question), m_possibleAnswers(m_possibleAnswers), m_correctAnswerID(correctAnswerID)
{ }

std::string Question::getQuestion() const
{
	return m_question;
}

std::vector<std::string> Question::getPossibleAnswers() const
{
	return m_possibleAnswers;
}

int Question::getCorrectAnswerId() const
{
	return m_correctAnswerID;
}
