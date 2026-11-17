#include <Arduino.h>
#include <Wire.h>
#include <QwiicLedStick.h>
#define BLINK_DELAY_MS 500

static LED leds;

void setup()
{
    Serial.begin(115200);
    Wire.begin();
    if (!leds.begin())
    {
        Serial.println("LED initialisation failed");
        while (true)
        {
            delay(1000);
        }
    }
    leds.setLEDBrightness(1);
    leds.LEDOff();
    Serial.println("Blinky ready");
}

void loop()
{
    leds.setLEDColor(255, 0, 0);
    delay(BLINK_DELAY_MS);
    leds.LEDOff();
    delay(BLINK_DELAY_MS);
}
