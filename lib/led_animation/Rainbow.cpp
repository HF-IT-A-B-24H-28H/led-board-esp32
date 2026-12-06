#include <Rainbow.h>

namespace led
{

void renderStaticRainbow(Frame &frame, uint32_t animationFrame)
{
    for (unsigned int i = 0; i < ledRainbow.size(); i++)
    {
        frame.setPixel(i, ledRainbow[i]);
    }

    frame.setDuration(500);
}

void renderRunningRainbow(Frame &frame, uint32_t animationFrame)
{
    for (unsigned int i = 0; i < LED_COUNT; i++)
    {
        frame.setPixel(i, ledRainbow[(i + animationFrame) % ledRainbow.size()]);
    }

    frame.setDuration(150);
}

}
