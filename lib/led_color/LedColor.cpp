#include "LedColor.h"
#include <cctype>

namespace led
{

std::string Color::toString() const
{
    if (*this == off)
        return "Off";
    if (*this == red)
        return "Red";
    if (*this == orange)
        return "Orange";
    if (*this == yellow)
        return "Yellow";
    if (*this == greenYellow)
        return "GreenYellow";
    if (*this == green)
        return "Green";
    if (*this == aquaMarine)
        return "Aquamarine";
    if (*this == aqua)
        return "Aqua";
    if (*this == dodgerBlue)
        return "DodgerBlue";
    if (*this == blue)
        return "Blue";
    if (*this == purple)
        return "Purple";

    return "Custom";
}

Color stringToColor(const std::string &text)
{
    std::string normalized = text;
    for (char &c : normalized)
    {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }

    if (normalized.size() == 7 && normalized[0] == '#')
    {
        uint32_t rgb = 0;
        for (std::size_t i = 1; i < normalized.size(); ++i)
        {
            const char c = normalized[i];
            uint32_t digit;
            if (c >= '0' && c <= '9')
                digit = c - '0';
            else if (c >= 'a' && c <= 'f')
                digit = c - 'a' + 10;
            else
                return off;

            rgb = (rgb << 4) | digit;
        }

        return {static_cast<uint8_t>(rgb >> 16), static_cast<uint8_t>(rgb >> 8),
                static_cast<uint8_t>(rgb)};
    }

    if (normalized == "off")
        return off;
    if (normalized == "red")
        return red;
    if (normalized == "orange")
        return orange;
    if (normalized == "yellow")
        return yellow;
    if (normalized == "greenyellow")
        return greenYellow;
    if (normalized == "green")
        return green;
    if (normalized == "aquamarine")
        return aquaMarine;
    if (normalized == "aqua")
        return aqua;
    if (normalized == "dodgerblue")
        return dodgerBlue;
    if (normalized == "blue")
        return blue;
    if (normalized == "purple")
        return purple;

    return off;
}

} // namespace led
