#include <iostream>
#include <string>

class Logger {
public:

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    void log(const std::string& message) {
        std::cout << "[LOG]: " << message << std::endl;
    }

private:
    Logger() {
        std::cout << "Logger instance initialized.\n";
    }

    ~Logger() {
        std::cout << "Logger instance destroyed.\n";
    }
};

int main() {
    Logger::getInstance().log("Application started.");
    Logger::getInstance().log("Performing work...");

    Logger& logger1 = Logger::getInstance();
    Logger& logger2 = Logger::getInstance();

    std::cout << "Are both references identical? " 
              << (&logger1 == &logger2 ? "Yes" : "No") << std::endl;

    return 0;
}