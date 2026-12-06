#include <KnightRider.h>

namespace led
{

void renderKnightRider(Frame &frame, uint32_t animationFrame)
{
    frame.clear(100);

    unsigned int position = animationFrame % ((LED_COUNT * 2) - 2);

    if (position >= LED_COUNT)
    {
        position = ((LED_COUNT * 2) - 2) - position;
    }

    frame.setPixel(position, red);
}

}
