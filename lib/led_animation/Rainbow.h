#pragma once

#include <LedFrame.h>
#include <stdint.h>

namespace led
{

const std::array<Color, LED_COUNT> ledRainbow = {
    red, orange, yellow, greenYellow, green, aquaMarine, aqua, dodgerBlue, blue, purple,
};

void renderStaticRainbow(Frame &frame, uint32_t animationFrame);
void renderRunningRainbow(Frame &frame, uint32_t animationFrame);

} // namespace led
