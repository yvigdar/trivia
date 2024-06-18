#include "Game.h"

Game::Game(const std::vector<Question>& questions, const std::map<LoggedUser, GameData>& players, const unsigned int gameId) : m_questions(questions), m_players(players), m_gameId(gameId)
{
}

void Game::removePlayer(LoggedUser user)
{
    // Find the player in the map
    auto it = m_players.find(user);
    if (it != m_players.end())
    {
        // If the player is found, erase it from the map
        m_players.erase(it);
    }
}

GetQuestionResponse Game::getQuestionForUser(LoggedUser user)
{
    GetQuestionResponse response;
    response.status = 1;

    // Get the game data for the user
    GameData data = m_players[user];
    response.question = data.currentQuestion.getQuestion();

    // Record the start time for the user
    m_timePerPlayer[user] = std::chrono::system_clock::now();

    // Convert the possible answers from a vector to a map
    std::map<unsigned int, std::string> mapp;
    std::vector<std::string> vectorr = data.currentQuestion.getPossibleAnswers();
    for (int i = 0; i < vectorr.size(); i++)
    {
        mapp[i + 1] = vectorr[i];
    }

    response.answers = mapp;

    return response;
}

SubmitAnswerResponse Game::submitAnswer(LoggedUser user, unsigned int answerId)
{
    SubmitAnswerResponse response;
    response.status = 1;

    GameData& data = m_players[user];
    if (answerId == data.currentQuestion.getCorrectAnswerId())
    {
        // If the answer is correct, increment the correct answer count
        data.correctAnswerCount++;
    }
    else
    {
        response.status = 3;
        // If the answer is wrong, increment the wrong answer count
        data.wrongAnswerCount++;
    }

    // Calculate the time taken to answer the question
    std::chrono::duration<double> timeDiff = std::chrono::system_clock::now() - m_timePerPlayer[user];
    double endTime = timeDiff.count();

    // Update the average answer time for the user
    m_players[user].averageAnswerTime = std::round((((m_players[user].wrongAnswerCount + m_players[user].correctAnswerCount - 1) * m_players[user].averageAnswerTime) + endTime) / (m_players[user].wrongAnswerCount + m_players[user].correctAnswerCount));

    // Move to the next question if there are more questions
    if (data.correctAnswerCount + data.wrongAnswerCount < m_questions.size())
    {
        data.currentQuestion = m_questions[data.correctAnswerCount + data.wrongAnswerCount];
    }
    else
    {
        // If there are no more questions, set the current question to an empty question
        data.currentQuestion = Question("", { "", "", "", "" }, 0);
        response.status = 2;
    }

    return response;
}

GetGameResultsResponse Game::getGameResults() const
{
    GetGameResultsResponse response;

    bool gameEnded = true;

    for (const auto& item : m_players)
    {
        PlayerResults current;

        // Check if any player still has a non-empty current question
        if (item.second.currentQuestion.getQuestion() != "")
        {
            gameEnded = false;
        }

        current.averageAnswerTime = item.second.averageAnswerTime;
        current.correctAnswerCount = item.second.correctAnswerCount;
        current.wrongAnswerCount = item.second.wrongAnswerCount;
        current.username = item.first.getUsername();

        response.results.push_back(current);
    }

    // Set the status based on whether the game has ended or not
    response.status = gameEnded ? 2 : 1;

    return response;
}

void Game::sendGameStats(IDatabase* db)
{
    // Submit game statistics to the database for each player
    for (const auto& item : m_players)
    {
        submitGameStatsToDB(item.first, item.second, db);
    }
}

unsigned int Game::getID() const
{
    // Get the game ID
    return m_gameId;
}

void Game::submitGameStatsToDB(LoggedUser user, GameData gd, IDatabase* db)
{
    // Get the current statistics for the user from the database
    float averageAnswerTime = db->getAverageAnswerTime(user.getUsername());
    int totalAnswers = db->getNumOfTotalAnswers(user.getUsername());
    int correctAnswers = db->getNumOfCorrectAnswers(user.getUsername());
    int playerScore = db->getPlayerScore(user.getUsername());
    int playerGames = db->getNumOfPlayerGames(user.getUsername());

    // Calculate the updated statistics
    int newTotalAnswers = totalAnswers + gd.correctAnswerCount + gd.wrongAnswerCount;
    int newCorrectAnswers = correctAnswers + gd.correctAnswerCount;
    float timePlayed = averageAnswerTime * totalAnswers + gd.averageAnswerTime * (gd.correctAnswerCount + gd.wrongAnswerCount);
    int newPlayerScore = playerScore + (gd.correctAnswerCount * 100);
    int newPlayerGames = playerGames + 1;

    // Construct the SQL update statement
    std::string updateStmt = "UPDATE STATISTICS SET "
        "SCORE = " + std::to_string(newPlayerScore) + ", "
        "TIME_PLAYED = " + std::to_string(std::round(timePlayed)) + ", "
        "GAMES_PLAYED = " + std::to_string(newPlayerGames) + ", "
        "QUESTIONS_ANSWERED = " + std::to_string(newTotalAnswers) + ", "
        "CORRECT_ANSWERS = " + std::to_string(newCorrectAnswers) + " "
        "WHERE NAME = '" + user.getUsername() + "';";

    std::cout << db->getAverageAnswerTime(user.getUsername()) << std::endl;

    // Execute the update statement to update the statistics in the database
    db->executeUpdateStats(updateStmt);
}