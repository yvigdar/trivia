#include "GameManager.h"

GameManager::GameManager(IDatabase* db) : m_database(db)
{ }

GameManager::~GameManager()
{
    for (int i = 0; i < m_games.size(); i++)
    {
        deleteGame(*(m_games[i]));
    }
}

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
    m_games.push_back(game);

    return game;
}

void GameManager::deleteGame(Game game)
{
    auto it = std::find_if(m_games.begin(), m_games.end(), [&](const Game* g) {
        return g->getID() == game.getID();
        });

    if (it != m_games.end())
    {
        delete* it;
        m_games.erase(it);
    }
}

void GameManager::sendDataToDatabaseOnGameEnd(Game& game) const
{
    game.sendGameStats(m_database);
}

Game* GameManager::getLatestGame() const
{
    return m_games[m_games.size() - 1];
}
