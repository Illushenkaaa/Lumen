#pragma once

#include <string>
#include <memory>
#include <source_location>
#include <concepts>
#include <type_traits>
#include <format>

#include "Core/Utility.h"
#include "Core/Types.h"

namespace Lumen
{

enum class LogVerbosity : uint8
{
    NoLogging = 0,
    Display,
    Warning,
    Error,
    Fatal
};

struct LogCategory final
{
    LogCategory(const std::string& name) : m_name(name) {}
    [[nodiscard]] const std::string& name() const { return m_name; }

private:
    const std::string m_name;
};

class Log final : NonCopyable, NonMovable
{
public:
    static Log& getInstance()
    {
        static Log instance;
        return instance;
    }

    // Thx LifeExe for this Log!!! (https://github.com/life-exe/LifeExeEngine)
    // !! Do not use the direct call; it's unsafe. Use macro version with static checks !!
    void log(const LogCategory& category,  //
        LogVerbosity verbosity,            //
        const std::string& message,        //
        bool showLocation = false,         //
        const std::source_location location = std::source_location::current()) const;

private:
    Log();
    ~Log();

    class Impl;
    std::unique_ptr<Impl> m_pImpl;
};

constexpr LogVerbosity c_minVerbosity = LogVerbosity::Display;
constexpr LogVerbosity c_maxVerbosity = LogVerbosity::Fatal;

// concepts
template <LogVerbosity Level>
concept ValidVerbosityLevel = Level >= LogVerbosity::NoLogging && Level <= c_maxVerbosity;

template <typename T>
concept ValidLogCategory = std::convertible_to<T, LogCategory>;

}  // namespace Lumen

#define LUMEN_DEFINE_LOG_CATEGORY_STATIC(logName) \
    namespace                                     \
    {                                             \
    const Lumen::LogCategory logName(#logName);   \
    }

#define LUMEN_LOG_IMPL(categoryName, verbosity, showLocation, ...)                                                                                                 \
    do                                                                                                                                                             \
    {                                                                                                                                                              \
        if constexpr (Lumen::LogVerbosity::verbosity >= Lumen::c_minVerbosity && Lumen::LogVerbosity::verbosity <= Lumen::c_maxVerbosity)                          \
        {                                                                                                                                                          \
            static_assert(Lumen::ValidVerbosityLevel<Lumen::LogVerbosity::verbosity>, "Verbosity must be one of: NoLogging, Display, Warning, Error, Fatal"); \
            static_assert(Lumen::ValidLogCategory<decltype(categoryName)>, "Category must be convertible to LogCategory");                                                \
            Lumen::Log::getInstance().log(categoryName, Lumen::LogVerbosity::verbosity, std::format(__VA_ARGS__), showLocation);                                   \
        }                                                                                                                                                          \
    } while (0)

#define LUMEN_LOG(categoryName, verbosity, ...) LUMEN_LOG_IMPL(categoryName, verbosity, false, __VA_ARGS__)
#define LUMEN_LOG_DEBUG(categoryName, verbosity, ...) LUMEN_LOG_IMPL(categoryName, verbosity, true, __VA_ARGS__)
