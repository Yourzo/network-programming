//
// Created by zuray on 11.7.2025.
//

#include "Logger.h"

#include <cstdlib>
#include <cstring>


#include <iostream>
#include <string>
#include <bits/ostream.tcc>

namespace zuray {
    Logger Logger::instance_;
    Logger & Logger::logger() {
        return instance_;
    }

    void Logger::info(const std::string &msg) {
        if (logLevel_ >= INFO) {
            std::cout << "[" <<"\033[32m" << "INFO" << "\033[0m" << "] " << msg << std::endl;
        }
        if (writeLogs_)
            writeLog("[INFO]: " + msg);
    }

    void Logger::warn(const std::string &msg) {
        if (logLevel_ >= WARN) {
            std::cout << "[" << "\033[33m" << "WARN" << "\033[0m" << "] " << msg << std::endl;
        }
        if (writeLogs_)
            writeLog("[WARN]: " + msg);
    }

    void Logger::err(const std::string &msg) {
        if (logLevel_ >= ERROR) {
            std::cout << "[" << "\033[31m" << "ERROR" << "\033[0m" << "] " << msg << std::endl;
        }
        if (writeLogs_)
            writeLog("[ERROR]: " + msg);
    }

    void Logger::debug(const std::string &msg) {
        if (logLevel_ >= DEBUG) {
            std::cout << "[" << "\033[34m" << "DEBUG" << "\033[0m" << "] " << msg << std::endl;
        }
        if (writeLogs_)
            writeLog("[DEBUG]: " + msg);
    }

    Logger::Logger() : logFile_(std::filesystem::current_path() / ".zit/logs" / "logs.log", std::ios::app) {
        if (const char* level = std::getenv("LOG_LEVEL"); level == nullptr)  logLevel_ = ERROR;
        else if (std::strcmp(level,"debug") == 0)  logLevel_ = DEBUG;
        else if (std::strcmp(level, "warn") == 0)  logLevel_ = WARN;
        else if (std::strcmp(level, "info") == 0)  logLevel_ = INFO;
        else { logLevel_ = ERROR; }
        logLevel_ = INFO;//TODO owerwrite
        writeLogs_ = std::getenv("WRITE_LOGS") != nullptr &&std::strcmp(std::getenv("WRITE_LOGS"), "true") == 0;
        logFile_ = std::ofstream("logging");
        this->info("logging to file: logging");
    }

    void Logger::writeLog(const std::string &log) {
        logFile_ << log << std::endl;
    }

} // zuray