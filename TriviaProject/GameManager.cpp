#include "GameManager.h"

GameManager::GameManager(IDatabase* db) : m_database(db)
{
}

GameManager::~GameManager()
{
    // Destructor deletes all the games in the m_games vector
    for (int i = 0; i < m_games.size(); i++)
    {
        deleteGame(*(m_games[i]));
    }
}

Game* GameManager::createGame(Room room)
{
    std::map<LoggedUser, GameData> userMap;

    // Get the specified number of questions from the database
    std::list<Question> questionsList = m_database->getQuestions(room.getRoomData().numOfQuestionsInGame);

    // Convert the questionsList to a vector
    std::vector<Question> questions{ std::begin(questionsList), std::end(questionsList) };

    // Create initial game data for each player
    GameData data(questions.front(), 0, 0, 0);

    // Initialize game data for each player in the room
    for (const auto& user : room.getAllUsers())
    {
        userMap[LoggedUser(user)] = data;
    }

    // Create a new Game object with the questions, user map, and room ID
    Game* game = new Game(questions, userMap, room.getRoomData().id);

    // Add the game to the m_games vector
    m_games.push_back(game);

    return game;
}

void GameManager::deleteGame(Game game)
{
    // Find the game in the m_games vector using the game ID
    auto it = std::find_if(m_games.begin(), m_games.end(), [&](const Game* g) {
        return g->getID() == game.getID();
        });

    if (it != m_games.end())
    {
        // If the game is found, delete it and erase it from the vector
        delete* it;
        m_games.erase(it);
    }
}

void GameManager::sendDataToDatabaseOnGameEnd(Game& game) const
{
    // Send the game statistics to the database when the game ends
    game.sendGameStats(m_database);
}

Game* GameManager::getLatestGame() const
{
    // Get the latest game from the m_games vector
    return m_games[m_games.size() - 1];
}