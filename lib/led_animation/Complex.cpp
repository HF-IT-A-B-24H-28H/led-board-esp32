#include <Complex.h>
#include <LedColor.h>
#include <Rainbow.h>
#include <array.h>

namespace led
{

static const std::array<Color, 4> rgbOffCycle = {
    red,
    green,
    blue,
    off,
};

const Frame complexAnimation[] = {
    {{off, red, off, off, off, off, off, off, off, red}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, green, off, off, off, off, off, green, off}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, off, blue, off, off, off, blue, off, off}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, off, off, red, off, red, off, off, off}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, off, off, off, green, off, off, off, off}, DEFAULT_FRAME_DURATION_MS},
    {{blue, blue, blue, blue, blue, blue, blue, blue, blue, blue}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, off, off, off, red, off, off, off, off}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, off, off, green, off, green, off, off, off}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, off, blue, off, off, off, blue, off, off}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, red, off, off, off, off, off, red, off}, DEFAULT_FRAME_DURATION_MS},
    {{off, green, off, off, off, off, off, off, off, green}, DEFAULT_FRAME_DURATION_MS},
    {{off, off, off, off, off, off, off, off, off, off}, DEFAULT_FRAME_DURATION_MS},
};

void renderComplexAnimation(Frame &frame, uint32_t animationFrame)
{
    unsigned int frameIndex = animationFrame % ARRAY_LENGTH(complexAnimation);

    frame = complexAnimation[frameIndex];
}

void renderComplexAnimationWithLed0RgbOff(Frame &frame, uint32_t animationFrame)
{
    renderComplexAnimation(frame, animationFrame);

    frame.setPixel(0, rgbOffCycle[(animationFrame / 5) % rgbOffCycle.size()]);
}

void renderComplexAnimationWithLed0Rainbow(Frame &frame, uint32_t animationFrame)
{
    renderComplexAnimation(frame, animationFrame);

    frame.setPixel(0, ledRainbow[(animationFrame / 5) % ledRainbow.size()]);
}

} // namespace led