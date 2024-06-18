#pragma once

#include "Question.h"

typedef struct GameData
{
    //constructor
    GameData(const Question& question, unsigned int correctCount, unsigned int wrongCount, unsigned int avgTime)
        : currentQuestion(question), correctAnswerCount(correctCount), wrongAnswerCount(wrongCount), averageAnswerTime(avgTime)
    { }

    //default constructor
    GameData() : currentQuestion("error", { "", "", "", "" }, 1)
    { }

    Question currentQuestion;
    unsigned int correctAnswerCount;
    unsigned int wrongAnswerCount;
    unsigned int averageAnswerTime;
} GameData;