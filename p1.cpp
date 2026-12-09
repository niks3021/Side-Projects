#include <iostream>
#include <chrono>
#include <string>
#include <fstream>
#include <format>
#include <print>

std::string getCurrentTimestamp()
{
    auto now = std::chrono::zoned_time{
    std::chrono::current_zone(),
    std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now())
    };

    return std::format("{:%Y-%m-%d %H:%M:%S}", now);
}

class LogBook
{
private:
    std::string filename;

public:
    LogBook(std::string file) : filename(file) {}

    void addEntry(const std::string &text)
    {
        std::ofstream outFile(filename, std::ios::app);
        if (outFile)
        {
            outFile << std::format("[{}] {}\n", getCurrentTimestamp(), text);
        }
    }

    void viewLogs()
    {
        std::ifstream inFile(filename);

        if (!inFile)
        {
            std::println("No logs found yet! Add an entry first to create '{}'.", filename);
            return;
        }

        std::string line;
        while (std::getline(inFile, line))
        {
            std::println("{}", line);
        }
    }
    void source(std::string newsrc)
    {
        filename = newsrc;
    }
    void clearLogs()
    {
        std::ofstream outFile(filename, std::ios::trunc);

        if (outFile)
        {
            std::println("Cleared all logs in '{}'.", filename);
        }
        else
        {
            std::println("Error: Could not clear '{}'.", filename);
        }
    }
};

static void printHelp()
{
    std::cout << "commands:\n"
                 "  add <text>          add new log\n"
                 "  print               print the value for a key\n"
                 "  help                prints this screen\n"
                 "  input <file name>.  change log file to a different one(no spaces in file name)\n"
                 "  clear               to clear the contents of current log file\n"
                 "  quit                exit\n";
}

int main()
{
    std::string cmd;
    std::string input;
    printHelp();
    std::cout << "Enter log file name: ";
    std::cin >> input;
    LogBook newLog(input);
    while (std::cout << "> " && cmd != "quit")
    {
        std::cin >> cmd;
        if (cmd == "add")
        {
            std::getline(std::cin, input);
            newLog.addEntry(input);
        }
        else if (cmd == "print")
        {
            newLog.viewLogs();
        }
        else if (cmd == "help")
        {
            printHelp();
        }
        else if (cmd == "input")
        {
            std::cin >> input;
            newLog.source(input);
        }
                else if (cmd == "clear")
        {
            newLog.clearLogs();
        }
        else if (cmd == "quit")
        {
            std::cout << "Quiting!...\n";
            break;
        }
        else
        {
            std::cout << "Invalid command! Try Again\n";
        }
    }
    return 0;
}