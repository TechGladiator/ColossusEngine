#pragma once

#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace Colossus
{
    enum class LogLevel
    {
        Trace,
        Info,
        Warn,
        Error
    };

    struct LogMessage
    {
        LogLevel Level = LogLevel::Info;
        std::string Timestamp;
        std::string Category;
        std::string Message;
    };

    class Log
    {
    public:
        static void Init();
        static void Write(LogLevel level, std::string_view category, std::string_view message);
        static std::vector<LogMessage> GetMessages();
        static void Clear();

    private:
        static std::string FormatTimestamp();

    private:
        static std::mutex s_Mutex;
        static std::vector<LogMessage> s_Messages;
    };
}

#define COLOSSUS_CORE_TRACE(message) ::Colossus::Log::Write(::Colossus::LogLevel::Trace, "Core", message)
#define COLOSSUS_CORE_INFO(message) ::Colossus::Log::Write(::Colossus::LogLevel::Info, "Core", message)
#define COLOSSUS_CORE_WARN(message) ::Colossus::Log::Write(::Colossus::LogLevel::Warn, "Core", message)
#define COLOSSUS_CORE_ERROR(message) ::Colossus::Log::Write(::Colossus::LogLevel::Error, "Core", message)

#define COLOSSUS_EDITOR_INFO(message) ::Colossus::Log::Write(::Colossus::LogLevel::Info, "Editor", message)
#define COLOSSUS_EDITOR_WARN(message) ::Colossus::Log::Write(::Colossus::LogLevel::Warn, "Editor", message)
#define COLOSSUS_EDITOR_ERROR(message) ::Colossus::Log::Write(::Colossus::LogLevel::Error, "Editor", message)
