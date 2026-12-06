#include "LedFrame.h"
#include <Arduino.h>
#include <stddef.h>

namespace led
{

void Frame::clear(const uint16_t duration_ms)
{
    fill(off, duration_ms);
}

void Frame::fill(const Color color, const uint16_t duration_ms)
{
    for (Color &pixel : pixels_)
    {
        pixel = color;
    }

    duration_ms_ = duration_ms;
}

void Frame::show(LED &leds) const
{
    std::array<uint8_t, LED_COUNT> red;
    std::array<uint8_t, LED_COUNT> green;
    std::array<uint8_t, LED_COUNT> blue;

    for (unsigned int i = 0; i < LED_COUNT; i++)
    {
        red[i] = pixels_[i].r;
        green[i] = pixels_[i].g;
        blue[i] = pixels_[i].b;
    }

    leds.setLEDColor(red.data(), green.data(), blue.data(), LED_COUNT);
    printInfo();
}

void Frame::setPixel(uint8_t index, Color color)
{
    if (index >= pixels_.size())
    {
        return;
    }

    pixels_[index] = color;
}

void Frame::setDuration(uint16_t duration_ms)
{
    duration_ms_ = duration_ms;
}

uint16_t Frame::getDuration() const
{
    return duration_ms_;
}

void Frame::printInfo() const
{
    Serial.print("[");

    for (size_t i = 0; i < pixels_.size(); i++)
    {
        std::string name = pixels_[i].toString();

        Serial.print(name.c_str());
        if (i < pixels_.size() - 1)
        {
            Serial.print(", ");
        }
    }

    Serial.print("] ");
    Serial.print(duration_ms_);
    Serial.println(" ms");
}

} // namespace led
