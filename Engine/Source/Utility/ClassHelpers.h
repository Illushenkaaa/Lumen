#pragma once

namespace Lumen
{

class NonCopyable
{
public:
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;

protected:
    NonCopyable() = default;
    ~NonCopyable() = default;
};

class NonMovable
{
public:
    NonMovable(NonMovable&&) = delete;
    NonMovable& operator=(NonMovable&&) = delete;

protected:
    NonMovable() = default;
    ~NonMovable() = default;
};

}  // namespace Lumen

#define LUMEN_PLATFORM_BREAK() __debugbreak()

#define LUMEN_DECLARE_PROPERTY(PropertyType, PropertyName) \
public:                                                    \
    void set##PropertyName(PropertyType value)             \
    {                                                      \
        m_##PropertyName = value;                          \
    }                                                      \
    [[nodiscard]] PropertyType get##PropertyName() const   \
    {                                                      \
        return m_##PropertyName;                           \
    }                                                      \
                                                           \
private:                                                   \
    PropertyType m_##PropertyName{};
