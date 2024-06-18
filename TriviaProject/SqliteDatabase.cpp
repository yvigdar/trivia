#include "SqliteDatabase.h"

bool SqliteDatabase::openDatabase()
{
    std::string dbFileName = DATABASE_FILENAME;

    // Check if the file exists
    int file_exist = _access(dbFileName.c_str(), 0);
    int res = sqlite3_open(dbFileName.c_str(), &db);
    if (res != SQLITE_OK)
    {
        db = nullptr;
        std::cout << "Failed to open DB" << std::endl;
        return false;
    }

    if (file_exist != 0)
    {
        // Create all the tables if the database file doesn't exist
        std::string sqlStatement = "CREATE TABLE USERS (NAME TEXT PRIMARY KEY, PASSWORD TEXT, EMAIL TEXT);";
        std::string sqlStatement2 = "CREATE TABLE QUESTIONS (QUESTION TEXT PRIMARY KEY, POSS_ANS1 TEXT, POSS_ANS2 TEXT, POSS_ANS3, POSS_ANS4, ANSWER INTEGER);";
        std::string sqlStatement3 = "INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who is the kachushest?\", \"vigder\", \"rudberg\", \"turgi\", \"dan\", 0);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who made these questions at 6 am alone?\", \"dan + vigder\", \"dan\", \"rudberg for dan\", \"turgi for dan\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who is the nonchalantest in the class?\", \"vigder\", \"rudberg\", \"dan\", \"arnon\", 3);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"how much water should you drink in a day in liters\", \"3.7 men, 2.7 women\", \"2.5 men, 1.5 women\", \"4.1 men, 3.3 women\", \"3.3 men, 2.9 women\", 0);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who was the best teacher in magshimim?\", \"tarazan\", \"salman\", \"noa\", \"ron\", 2);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who is on the david goggins grind for magshimim\", \"vigder\", \"dan\", \"arnon\", \"turgiman\", 3);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"how many lines of code did turgiman write\", \"10,200\", \"5,500\", \"100,000 he sucks\", \"6,300\", 1);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"why did rudberg sit so long on his gui\", \"hes dumb\", \"he wanted it to look good\", \"he failed(ours is better)\", \"he spent all pesach\", 2);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"whos the most goated team\", \"turgiman + rudberg(amitim)\", \"aronon + rudberg\", \"turgiman + turgiman\", \"dan + vigder\", 3);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who was ori fisher\", \"a man with a goated camera\", \"an ex member of magshimim\", \"a man that didnt do his homework\", \"all of the above\", 3);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who has the largest head\", \"turgiman + arnon(i dont know which is bigger)\", \"rudberg\", \"vigder\", \"dan\", 0);INSERT INTO QUESTIONS(QUESTION, POSS_ANS1, POSS_ANS2, POSS_ANS3, POSS_ANS4, ANSWER) VALUES(\"who spent the least time doing this project\", \"rudberg + arnon\", \"turgiman + turgiman (he thinks hes cool)\", \"dan + vigder\", \"ofir + fisher\", 3);";
        std::string sqlStatement4 = "CREATE TABLE STATISTICS (NAME TEXT PRIMARY KEY, SCORE INTEGER, TIME_PLAYED INTEGER, GAMES_PLAYED INTEGER, QUESTIONS_ANSWERED INTEGER, CORRECT_ANSWERS INTEGER);";
        return exec(sqlStatement) && exec(sqlStatement2) && exec(sqlStatement3) && exec(sqlStatement4);
    }

    return true;
}

bool SqliteDatabase::closeDatabase()
{
    // If the database is open, close it
    if (db)
    {
        sqlite3_close(db);
        db = nullptr;
    }

    return true;
}

int SqliteDatabase::doesUserExist(std::string username)
{
    int found = 0;
    //get the amount of users with that name
    std::string sqlStatement = "SELECT COUNT(*) FROM USERS WHERE NAME = '" + username + "' LIMIT 1;";

    char* errMessage;
    int res = sqlite3_exec(db, sqlStatement.c_str(), callbackInt, &found, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cout << errMessage << std::endl;
        return 0;
    }

    return found;
}

int SqliteDatabase::doesPasswordMatch(std::string username, std::string password)
{
    int found = 0;
    //get the amount of users with that name and password
    std::string sqlStatement = "SELECT COUNT(*) FROM USERS WHERE NAME = '" + username + "' AND PASSWORD = '" + password + "' LIMIT 1;";

    char* errMessage;
    int res = sqlite3_exec(db, sqlStatement.c_str(), callbackInt, &found, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cout << errMessage << std::endl;
        return 0;
    }
    return found;
}

int SqliteDatabase::addNewUser(std::string username, std::string password, std::string email)
{
    //set statistics to zero and add user stats
    std::string sqlStatement2 = "INSERT INTO STATISTICS (NAME, SCORE, TIME_PLAYED, GAMES_PLAYED, QUESTIONS_ANSWERED, CORRECT_ANSWERS) VALUES('" + username + "', 0, 0, 0, 0, 0);";
    std::string sqlStatement = "INSERT INTO USERS(NAME, PASSWORD, EMAIL) VALUES('" + username + "', '" + password + "', '" + email + "');";

    return exec(sqlStatement) && exec(sqlStatement2);
}

std::list<Question> SqliteDatabase::getQuestions(int amount)
{
    std::list<Question> questions;
    // Get a random set of questions from the database
    std::string getAllAlbums = "SELECT * FROM QUESTIONS ORDER BY RANDOM() LIMIT " + std::to_string(amount) + ";";
    char* errMessage = nullptr;
    int res = sqlite3_exec(db, getAllAlbums.c_str(), callbackQuestions, &questions, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }
    return questions;
}

float SqliteDatabase::getAverageAnswerTime(std::string name)
{
    //gets the total amount of answers
    int totalAnswers = getNumOfTotalAnswers(name);
    int num = 0;
    //gets the amount of time played by the user
    std::string getNum = "SELECT TIME_PLAYED FROM STATISTICS WHERE NAME = '" + name + "';";
    char* errMessage = nullptr;
    int res = sqlite3_exec(db, getNum.c_str(), callbackInt, &num, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }

    if (num == 0)
    {
        return 0;
    }
    return (float)(num / totalAnswers);
}

int SqliteDatabase::getNumOfTotalAnswers(std::string name)
{
    int num = -1;
    //gets the amount of questions answerd
    std::string getNum = "SELECT QUESTIONS_ANSWERED FROM STATISTICS WHERE NAME = '" + name + "';";
    char* errMessage = nullptr;
    int res = sqlite3_exec(db, getNum.c_str(), callbackInt, &num, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }
    return num;
}

int SqliteDatabase::getNumOfCorrectAnswers(std::string name)
{
    int num = -1;
    //gets the amount of questions answerd correctly
    std::string getNum = "SELECT CORRECT_ANSWERS FROM STATISTICS WHERE NAME = '" + name + "';";
    char* errMessage = nullptr;
    int res = sqlite3_exec(db, getNum.c_str(), callbackInt, &num, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }
    return num;
}

int SqliteDatabase::getPlayerScore(std::string name)
{
    int num = -1;
    //gets players score
    std::string getNum = "SELECT SCORE FROM STATISTICS WHERE NAME = '" + name + "';";
    char* errMessage = nullptr;
    int res = sqlite3_exec(db, getNum.c_str(), callbackInt, &num, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }
    return num;
}

std::vector<std::string> SqliteDatabase::getHighScores()
{
    std::vector<std::string> scores;
    //gets highscores
    std::string getNum = "SELECT SCORE FROM STATISTICS ORDER BY SCORE DESC LIMIT 3;";
    char* errMessage = nullptr;
    int res = sqlite3_exec(db, getNum.c_str(), callbackScores, &scores, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }

    while (scores.size() < 3)
    {
        scores.push_back("0");
    }
    return scores;
}

int SqliteDatabase::getNumOfPlayerGames(std::string name)
{
    int num = -1;
    //gets the amount of games played by the user
    std::string getNum = "SELECT GAMES_PLAYED FROM STATISTICS WHERE NAME = '" + name + "';";
    char* errMessage = nullptr;
    int res = sqlite3_exec(db, getNum.c_str(), callbackInt, &num, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }
    return num;
}

int SqliteDatabase::executeUpdateStats(std::string newStats)
{
    //executes the sql statement
    return exec(newStats);
}

int SqliteDatabase::callbackInt(void* data, int argc, char** argv, char** azColName)
{
    //gets an int from the sql
    *(int*)data = std::stoi(argv[0]);
    return 0;
}

int SqliteDatabase::callbackQuestions(void* data, int argc, char** argv, char** azColName)
{
    std::list<Question>* questions = (std::list<Question>*)data;
    std::string question;
    std::vector<std::string> answers;
    int id = 0;
    //gets a question from the sql
    question = std::string(argv[0]);
    answers.push_back(std::string(argv[1]));
    answers.push_back(std::string(argv[2]));
    answers.push_back(std::string(argv[3]));
    answers.push_back(std::string(argv[4]));
    id = std::stoi(argv[5]);

    questions->push_back(Question(question, answers, id));
    return 0;
}

int SqliteDatabase::callbackScores(void* data, int argc, char** argv, char** azColName)
{
    //gets the scores from the sql
    std::vector<std::string>* scores = (std::vector<std::string>*)data;
    for (int i = 0; i < argc; i++)
    {
        scores->push_back(std::string(argv[i]));
    }
    return 0;
}

bool SqliteDatabase::exec(std::string command)
{
    // Execute a SQL command
    char* errMessage;
    int res = sqlite3_exec(db, command.c_str(), nullptr, nullptr, &errMessage);
    if (res != SQLITE_OK)
    {
        std::cout << errMessage << std::endl;
        return false;
    }
    return true;
}

