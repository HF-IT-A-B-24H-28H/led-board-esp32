#include "LedColor.h"
#include <string.h>

bool colorsEqual(LedColor a, LedColor b)
{
    return (a.r == b.r) && (a.g == b.g) && (a.b == b.b);
}

const char *colorToString(LedColor color)
{
    if (colorsEqual(color, LED_OFF))
        return "Off";
    if (colorsEqual(color, LED_RED))
        return "Red";
    if (colorsEqual(color, LED_ORANGE))
        return "Orange";
    if (colorsEqual(color, LED_YELLOW))
        return "Yellow";
    if (colorsEqual(color, LED_GREENYELLOW))
        return "GreenYellow";
    if (colorsEqual(color, LED_GREEN))
        return "Green";
    if (colorsEqual(color, LED_AQUAMARINE))
        return "Aquamarine";
    if (colorsEqual(color, LED_AQUA))
        return "Aqua";
    if (colorsEqual(color, LED_DODGERBLUE))
        return "DodgerBlue";
    if (colorsEqual(color, LED_BLUE))
        return "Blue";
    if (colorsEqual(color, LED_PURPLE))
        return "Purple";

    return "Custom";
}

void stringToColor(LedColor *dst, const char *str, size_t len)
{
    dst->r = 0;
    dst->g = 0;
    dst->b = 0;

    if (str[0] == '#')
    {
        /* Create a local copy to ensure NUL-termination */
        char color_str[7];
        strncpy(color_str, &str[1], sizeof(color_str));
        color_str[6] = '\0';

        unsigned long rgb = strtoul(color_str, 0, 16);
        dst->r = (rgb >> 16) & 0xFF;
        dst->g = (rgb >> 8) & 0xFF;
        dst->b = rgb & 0xFF;
    }
    else if ((len == 3) && (strncmp(str, "red", len) == 0))
    {
        dst->r = 255;
    }
    else if ((len == 5) && (strncmp(str, "green", len) == 0))
    {
        dst->g = 255;
    }
    else if ((len == 4) && (strncmp(str, "blue", len) == 0))
    {
        dst->b = 255;
    }
}
