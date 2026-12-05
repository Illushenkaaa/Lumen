#include "Core/Log/Log.h"
#include "Utility/ClassHelpers.h"
#include "Core/Asserts.h"

#include <spdlog/logger.h>
#include <spdlog/sinks/stdout_color_sinks.h>

using namespace Lumen;

namespace
{
const std::unordered_map<LogVerbosity, spdlog::level::level_enum> c_verbosityMap =  //
    {{LogVerbosity::NoLogging, spdlog::level::off},                                 //
        {LogVerbosity::Display, spdlog::level::info},                               //
        {LogVerbosity::Warning, spdlog::level::warn},                               //
        {LogVerbosity::Error, spdlog::level::err},                                  //
        {LogVerbosity::Fatal, spdlog::level::critical}};

constexpr const char* c_logPattern = "[%H:%M:%S.%e] [%^%l%$] %v";
}  // namespace

class Log::Impl
{
public:
    Impl()
    {
        const auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        m_consoleLogger = std::make_unique<spdlog::logger>("console", consoleSink);
        m_consoleLogger->set_pattern(c_logPattern);
    }

    void log(LogVerbosity verbosity, const std::string& message) const
    {
        const auto it = c_verbosityMap.find(verbosity);
        LUMEN_ASSERT(it != c_verbosityMap.end(), "Unknown verbosity level");

        const auto spdLevel = it->second;
        if (m_consoleLogger->should_log(spdLevel))
        {
            m_consoleLogger->log(spdLevel, message);
        }

        if (verbosity == LogVerbosity::Fatal)
        {
            LUMEN_PLATFORM_BREAK();
        }
    }

private:
    std::unique_ptr<spdlog::logger> m_consoleLogger;
};

// interface

Log::Log() : m_pImpl(std::make_unique<Impl>()) {}
Log::~Log() = default;

void Log::log(const LogCategory& category, LogVerbosity verbosity, const std::string& message, bool showLocation, const std::source_location location) const
{
    const std::string fmtMsg = showLocation                                                                                               //
                                   ? std::format("[{}] [{}:{}] {}", category.name(), location.function_name(), location.line(), message)  //
                                   : std::format("[{}] {}", category.name(), message);                                                    //

    m_pImpl->log(verbosity, fmtMsg);
}
