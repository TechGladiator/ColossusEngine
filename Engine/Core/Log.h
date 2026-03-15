#pragma once

#include <mutex>
#include <string>
#include <vector>

namespace Colossus
{
    enum class LogLevel
    {
        Trace = 0,
        Info,
        Warning,
        Error
    };

    struct LogEntry
    {
        LogLevel Level = LogLevel::Info;
        std::string Message;
    };

    class Log
    {
    public:
        static void Initialize();
        static void Write(LogLevel level, const std::string& message);
        static std::vector<LogEntry> GetEntries();

    private:
        static const char* ToPrefix(LogLevel level);

        static std::mutex s_Mutex;
        static std::vector<LogEntry> s_Entries;
    };
}

#define COLOSSUS_TRACE(message) ::Colossus::Log::Write(::Colossus::LogLevel::Trace, (message))
#define COLOSSUS_INFO(message) ::Colossus::Log::Write(::Colossus::LogLevel::Info, (message))
#define COLOSSUS_WARN(message) ::Colossus::Log::Write(::Colossus::LogLevel::Warning, (message))
#define COLOSSUS_ERROR(message) ::Colossus::Log::Write(::Colossus::LogLevel::Error, (message))
