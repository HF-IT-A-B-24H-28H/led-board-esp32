#pragma once

#include <LedFrame.h>
#include <stdint.h>

namespace led
{

void renderComplexAnimation(Frame &frame, uint32_t animationFrame);
void renderComplexAnimationWithLed0RgbOff(Frame &frame, uint32_t animationFrame);
void renderComplexAnimationWithLed0Rainbow(Frame &frame, uint32_t animationFrame);

}
