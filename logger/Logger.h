//
// Created by zuray on 11.7.2025.
//

#ifndef LOGGER_H
#define LOGGER_H
#include <string>
#include <filesystem>
#include <fstream>

namespace zuray {




class Logger {
public:
    static Logger& logger();
    void info(const std::string& msg);
    void warn(const std::string& msg);
    void err(const std::string& msg);
    void debug(const std::string& msg);
private:
    static Logger instance_;
    Logger();
    enum LogLevel {
        INFO = 4,
        DEBUG = 3,
        WARN = 2,
        ERROR = 1
    };
    LogLevel logLevel_;
    std::ofstream logFile_;
    bool writeLogs_ = false;
    void writeLog(const std::string& log);
};
} // zuray

#endif //LOGGER_H
