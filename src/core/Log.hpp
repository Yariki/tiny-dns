#pragma once

#include <string>

namespace dns
{

    enum class LogLevel
    {
        Debug = 0,
        Info = 1,
        Warning = 2,
        Error = 3
    };

    void setLogLevel(LogLevel level);
    LogLevel logLevel();
    void log(LogLevel level, const std::string &message);

    inline void logDebug(const std::string &message)
    {
        log(LogLevel::Debug, message);
    }

    inline void logInfo(const std::string &message)
    {
        log(LogLevel::Info, message);
    }

    inline void logWarning(const std::string &message)
    {
        log(LogLevel::Warning, message);
    }

    inline void logError(const std::string &message)
    {
        log(LogLevel::Error, message);
    }

}
