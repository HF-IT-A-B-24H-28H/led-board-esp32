#include <Fill.h>
#include <LedColor.h>
#include <LedFrame.h>
#include "../../include/config/board.h"

namespace led
{

static constexpr Color COLOR_FILLED = off;
static constexpr Color COLOR_UNFILLED = red;
static constexpr uint16_t FRAME_DURATION_MS = 100;

void renderFill(Frame &frame, uint32_t animationFrame)
{
    uint32_t filledCount = animationFrame % (LED_COUNT + 1);

    frame.clear(FRAME_DURATION_MS);

    for (uint32_t i = 0; i < filledCount; i++)
    {
        frame.setPixel(i, COLOR_FILLED);
    }

    for (uint32_t i = filledCount; i < LED_COUNT; i++)
    {
        frame.setPixel(i, COLOR_UNFILLED);
    }
}

const Animation motorFillAnimation = {
    "Motor Fill",
    renderFill,
    (LED_COUNT + 1) * FRAME_DURATION_MS,
};

} // namespace led
