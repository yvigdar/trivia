#include "GameManager.h"

GameManager::GameManager(IDatabase* db) : m_database(db)
{ }

Game* GameManager::createGame(Room room)
{
    std::map<LoggedUser, GameData> userMap;
    std::list<Question> questionsList = m_database->getQuestions(room.getRoomData().numOfQuestionsInGame);
    std::vector<Question> questions{ std::begin(questionsList), std::end(questionsList) };

    GameData data(questions.front(), 0, 0, 0);
    // Initialize game data for each player
    for (const auto& user : room.getAllUsers())
    {
        userMap[LoggedUser(user)] = data;
    }
    Game* game = new Game(questions, userMap, room.getRoomData().id);

    return game;
}

void GameManager::deleteGame(Game game)
{
    
    
}
