#pragma once

#include <LedFrame.h>
#include <cstdint>
#include <string>

namespace led
{

typedef void (*RenderFunction)(Frame &frame, uint32_t animationFrame);

struct Animation
{
    std::string name;
    RenderFunction render;
    uint32_t duration_ms;
};

}
