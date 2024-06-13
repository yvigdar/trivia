#include "GameManager.h"

GameManager::GameManager(IDatabase* db) : m_database(db)
{ }

Game GameManager::createGame(Room room)
{

    // Create new game, get questions from DB
    Game game(room.getAllUsers(), m_database->getQuestions(room.getRoomData().numOfQuestionsInGame));

    std::cout << "shalom" << std::endl;
    std::cout << m_database->getQuestions(room.getRoomData().numOfQuestionsInGame).front().getQuestion() << std::endl;
    std::cout << m_database->getQuestions(room.getRoomData().numOfQuestionsInGame).front().getPossibleAnswers().front() << std::endl;

    // Initialize game data for each player
    for (const auto& user : room.getAllUsers())
    {
        GameData data(game.getQuestions().front(), 0, 0, 0);
        m_players[user] = data;
    }

    return game;
}

void GameManager::deleteGame(Game game)
{
    // Remove game data for users
    for (const auto& user : game.getPlayers())
    {
        m_players.erase(user);
    }
}

GetQuestionResponse GameManager::getQuestionForUser(LoggedUser user)
{
    GetQuestionResponse response;
    response.status = 1;

    GameData data = m_players[user];
    response.question = data.currentQuestion.getQuestion();
    
    std::map<unsigned int, std::string> mapp;
    std::vector<std::string> vectorr = data.currentQuestion.getPossibleAnswers();
    for (int i = 0; i < vectorr.size(); i++)
    {
        mapp[i + 1] = vectorr[i];
    }

    response.answers = mapp;

    return response;
}

SubmitAnswerResponse GameManager::submitAnswer(LoggedUser user, unsigned int answerId)
{
    SubmitAnswerResponse response;
    response.status = 1;

    GameData& data = m_players[user];
    if (answerId == data.currentQuestion.getCorrectAnswerId())
    {
        data.correctAnswerCount++;
    }
    else
    {
        data.wrongAnswerCount++;
    }

    // Update answer time, move to next question
    // TODO

    return response;
}

GetGameResultsResponse GameManager::getGameResults(LoggedUser user)
{
    GetGameResultsResponse response;
    response.status = 1;

    GameData data = m_players[user];
    PlayerResults result;
    result.username = user.getUsername();
    result.correctAnswerCount = data.correctAnswerCount;
    result.wrongAnswerCount = data.wrongAnswerCount;
    result.averageAnswerTime = data.averageAnswerTime;
    response.results.push_back(result);

    return response;
}