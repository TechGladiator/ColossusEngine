#include "Engine/Core/Log.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace Colossus
{
    std::mutex Log::s_Mutex;
    std::vector<LogEntry> Log::s_Entries;

    void Log::Initialize()
    {
        Write(LogLevel::Info, "Colossus Engine logging initialized.");
    }

    void Log::Write(LogLevel level, const std::string& message)
    {
        const LogContext* context = nullptr;
        Write(level, message, context);
    }

    void Log::Write(LogLevel level, const std::string& message, const LogContext& context)
    {
        Write(level, message, &context);
    }

    void Log::Write(LogLevel level, const std::string& message, const LogContext* context)
    {
        std::lock_guard lock(s_Mutex);

        const auto now = std::chrono::system_clock::now();
        const auto time = std::chrono::system_clock::to_time_t(now);
        std::tm localTime {};
#if defined(_WIN32)
        localtime_s(&localTime, &time);
#else
        localtime_r(&time, &localTime);
#endif

        std::ostringstream stream;
        stream << std::put_time(&localTime, "%H:%M:%S") << " [" << ToPrefix(level) << "] " << message;

        LogEntry entry;
        entry.Level = level;
        entry.Message = stream.str();
        if (context != nullptr)
        {
            entry.Context = *context;
        }

        s_Entries.push_back(entry);
        std::cout << entry.Message << std::endl;
    }

    void Log::Clear()
    {
        std::lock_guard lock(s_Mutex);
        s_Entries.clear();
    }

    std::vector<LogEntry> Log::GetEntries()
    {
        std::lock_guard lock(s_Mutex);
        return s_Entries;
    }

    const char* Log::ToPrefix(LogLevel level)
    {
        switch (level)
        {
        case LogLevel::Trace:
            return "Trace";
        case LogLevel::Info:
            return "Info";
        case LogLevel::Warning:
            return "Warn";
        case LogLevel::Error:
            return "Error";
        default:
            return "Unknown";
        }
    }
}
