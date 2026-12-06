#pragma once

#include "../../include/config/board.h"
#include "LedColor.h"
#include <QwiicLedStick.h>
#include <array>
#include <cstdint>

namespace led
{

class Frame
{
  public:
    Frame() = default;
    Frame(std::array<Color, LED_COUNT> pixels, uint16_t duration_ms) : pixels_(pixels), duration_ms_(duration_ms)
    {
    }

    void clear(const uint16_t duration_ms);
    void fill(Color color, const uint16_t duration_ms);
    void show(LED &leds) const;
    void setPixel(uint8_t index, Color color);
    void setDuration(uint16_t duration_ms);
    uint16_t getDuration() const;

  private:
    void printInfo() const;

    std::array<Color, LED_COUNT> pixels_;
    uint16_t duration_ms_;
};

} // namespace led
