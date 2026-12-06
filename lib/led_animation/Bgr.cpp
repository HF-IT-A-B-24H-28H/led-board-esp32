#include <Bgr.h>
#include <LedColor.h>
#include <array>

namespace led
{

static const std::array<Color, 3> sequence = {
    blue,
    green,
    red,
};

void renderBgr(Frame &frame, uint32_t animationFrame)
{
    Color color = sequence[animationFrame % sequence.size()];
    frame.fill(color, 500);
}

}