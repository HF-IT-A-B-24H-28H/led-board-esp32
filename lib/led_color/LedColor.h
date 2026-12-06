#pragma once

#include <cstdint>
#include <string>

namespace led
{

struct Color
{
    uint8_t r;
    uint8_t g;
    uint8_t b;

    std::string toString() const;
};

Color stringToColor(const std::string &text);

constexpr Color off{0, 0, 0};
constexpr Color red{255, 0, 0};
constexpr Color orange{255, 165, 0};
constexpr Color yellow{255, 255, 0};
constexpr Color greenYellow{173, 255, 47};
constexpr Color green{0, 128, 0};
constexpr Color aquaMarine{127, 255, 212};
constexpr Color aqua{0, 255, 255};
constexpr Color dodgerBlue{30, 144, 255};
constexpr Color blue{0, 0, 255};
constexpr Color purple{128, 0, 128};

constexpr bool operator==(Color lhs, Color rhs)
{
    return lhs.r == rhs.r && lhs.g == rhs.g && lhs.b == rhs.b;
}

} // namespace led
