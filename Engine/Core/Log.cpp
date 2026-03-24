#include "Core/Log.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace Colossus
{
    std::mutex Log::s_Mutex;
    std::vector<LogMessage> Log::s_Messages;

    void Log::Init()
    {
        Write(LogLevel::Info, "Core", "Logger initialized.");
    }

    void Log::Write(LogLevel level, std::string_view category, std::string_view message)
    {
        std::lock_guard<std::mutex> lock(s_Mutex);

        LogMessage entry;
        entry.Level = level;
        entry.Timestamp = FormatTimestamp();
        entry.Category = std::string(category);
        entry.Message = std::string(message);
        s_Messages.push_back(entry);

        const char* levelName = nullptr;
        switch (level)
        {
        case LogLevel::Trace: levelName = "Trace"; break;
        case LogLevel::Info: levelName = "Info"; break;
        case LogLevel::Warn: levelName = "Warn"; break;
        case LogLevel::Error: levelName = "Error"; break;
        }

        std::cout << "[" << entry.Timestamp << "][" << levelName << "][" << entry.Category << "] "
                  << entry.Message << std::endl;
    }

    std::vector<LogMessage> Log::GetMessages()
    {
        std::lock_guard<std::mutex> lock(s_Mutex);
        return s_Messages;
    }

    void Log::Clear()
    {
        std::lock_guard<std::mutex> lock(s_Mutex);
        s_Messages.clear();
    }

    std::string Log::FormatTimestamp()
    {
        const auto now = std::chrono::system_clock::now();
        const std::time_t timeValue = std::chrono::system_clock::to_time_t(now);
        std::tm localTime {};
        localtime_s(&localTime, &timeValue);

        std::ostringstream stream;
        stream << std::put_time(&localTime, "%H:%M:%S");
        return stream.str();
    }
}
