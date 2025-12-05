#include "Observer.h"
#include <iostream>
#include <fstream>

void ConsoleObserver::onKill(const std::string &message)
{
    std::cout << "Бой: " << message << std::endl;
}

void FileObserver::onKill(const std::string &message)
{
    std::ofstream log("log.txt", std::ios::app);
    if (log)
    {
        log << message << std::endl;
    }
}