#pragma once

#include "Core/Types.h"

#include <compare>
#include <cstddef>
#include <functional>

namespace Lumen
{

struct WindowId
{
    uint32 value{0};
    constexpr explicit WindowId(uint32 id = 0) : value(id) {}

    constexpr WindowId operator++(int)
    {
        WindowId temp = *this;
        ++value;
        return temp;
    }

    constexpr auto operator<=>(const WindowId&) const = default;
};

}  // namespace Lumen

namespace std
{

template <>
struct hash<Lumen::WindowId>
{
    std::size_t operator()(const Lumen::WindowId& id) const noexcept  //
    {                                                                 //
        return std::hash<Lumen::uint32>{}(id.value);                  //
    }
};

}  // namespace std
