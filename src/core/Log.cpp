
#include "core/Log.hpp"

#include <ctime>
#include <iostream>

namespace dns
{

    namespace
    {

#ifdef DNS_DEBUG
        LogLevel g_level = LogLevel::Debug;
#else
        LogLevel g_level = LogLevel::Info;
#endif

        const char *levelName(LogLevel level)
        {
            switch (level)
            {
            case LogLevel::Debug:
                return "DEBUG";
            case LogLevel::Info:
                return "INFO";
            case LogLevel::Warning:
                return "WARNING";
            case LogLevel::Error:
                return "ERROR";
            default:
                return "?";
            }
        }

        std::string timestamp()
        {
            std::time_t now = std::time(nullptr);
            std::tm parts{};
#ifdef _WIN32
            localtime_s(&parts, &now);
#else
            localtime_r(&now, &parts);
#endif
            char buffer[32];
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &parts);
            return buffer;
        }

    }

    void setLogLevel(LogLevel level)
    {
        g_level = level;
    }

    LogLevel logLevel()
    {
        return g_level;
    }

    void log(LogLevel level, const std::string &message)
    {
        if (level < g_level)
            return;
        std::ostream &out = (level >= LogLevel::Warning) ? std::cerr : std::cout;
        out << timestamp() << " [" << levelName(level) << "] " << message << std::endl;
    }

}
