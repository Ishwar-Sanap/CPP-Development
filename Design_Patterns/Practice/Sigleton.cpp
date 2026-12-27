#include <iostream>
using namespace std;

/*
Imagine you're developing a large C++ application containing multiple modules:

Authentication
Database
Network communication
File processing

All modules need to write logs.

Without Singleton:

Each module might create its own logger instance, potentially causing inconsistent configuration or file-access coordination problems.

With Singleton:

All modules use the same logger instance.
*/

class Logger
{
private:
    Logger() = default;

public:
    static Logger &getInstance()
    {
        // local static (thread safe)
        static Logger obj;
        return obj;
    }

    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

    void log(const std::string &msg)
    {
        std::cout << "[LOG] " << msg << "\n";
    }
};
void authentication()
{
    Logger::getInstance().log("User authenticated");
}

void database()
{
    Logger::getInstance().log("Database connected");
}

int main()
{
    authentication();
    database();
    Logger &obj1 = Logger::getInstance();
    obj1.log("done");
}