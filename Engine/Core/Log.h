#pragma once

#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    // Severity levels used by the in-engine logging sink and editor console.
    enum class LogLevel
    {
        Trace = 0,
        Info,
        Warning,
        Error
    };

    struct LogContext
    {
        std::optional<UUID> EntityUuid;
        std::optional<std::string> EntityTag;
    };

    // Single recorded message captured by the global log service.
    struct LogEntry
    {
        LogLevel Level = LogLevel::Info;
        std::string Message;
        std::optional<LogContext> Context;
    };

    // Process-wide logger that stores entries and mirrors output to stdout.
    class Log
    {
    public:
        static void Initialize();
        static void Write(LogLevel level, const std::string& message);
        static void Write(LogLevel level, const std::string& message, const LogContext& context);
        static void Clear();
        static std::vector<LogEntry> GetEntries();

    private:
        static void Write(LogLevel level, const std::string& message, const LogContext* context);
        static const char* ToPrefix(LogLevel level);

        static std::mutex s_Mutex;
        static std::vector<LogEntry> s_Entries;
    };
}

#define COLOSSUS_TRACE(message) ::Colossus::Log::Write(::Colossus::LogLevel::Trace, (message))
#define COLOSSUS_INFO(message) ::Colossus::Log::Write(::Colossus::LogLevel::Info, (message))
#define COLOSSUS_WARN(message) ::Colossus::Log::Write(::Colossus::LogLevel::Warning, (message))
#define COLOSSUS_ERROR(message) ::Colossus::Log::Write(::Colossus::LogLevel::Error, (message))
#define COLOSSUS_TRACE_CONTEXT(message, context) ::Colossus::Log::Write(::Colossus::LogLevel::Trace, (message), (context))
#define COLOSSUS_INFO_CONTEXT(message, context) ::Colossus::Log::Write(::Colossus::LogLevel::Info, (message), (context))
#define COLOSSUS_WARN_CONTEXT(message, context) ::Colossus::Log::Write(::Colossus::LogLevel::Warning, (message), (context))
#define COLOSSUS_ERROR_CONTEXT(message, context) ::Colossus::Log::Write(::Colossus::LogLevel::Error, (message), (context))
