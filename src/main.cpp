#include <Arduino.h>
#include <QwiicLedStick.h>

static LED leds = LED();

void setup(void)
{
    // put your setup code here, to run once:
    bool success = true;

    Serial.begin(115200);
    Wire.begin();

    Serial.print("Initializing LEDs...");
    success = success && leds.begin();
    leds.LEDOff();
    leds.setLEDBrightness(1);
    Serial.println(" done");

    if (!success)
    {
        Serial.println("Initialization failed at some point. Halting...");
        while (1)
        {
        }
    }
    else
    {
        Serial.println("Starting");
    }
}

void loop(void)
{
    // put your main code here, to run repeatedly:
    leds.setLEDColor(0, 0, 255);
    delay(250);
    leds.setLEDColor(0, 255, 0);
    delay(250);
    leds.setLEDColor(255, 0, 0);
    delay(250);
    leds.setLEDColor(255, 255, 0);
    delay(250);
}

// void loop(void)
// {
//     uint8_t r = 255;
//     uint8_t g = 0;
//     uint8_t b = 0;
//     leds.setLEDColor(r, g, b);
//     Serial.printf("R=%d G=%d B=%d\n", r, g, b);
//     delay(500);

//     r = 0;
//     g = 255;
//     b = 0;
//     leds.setLEDColor(r, g, b);
//     Serial.printf("R=%d G=%d B=%d\n", r, g, b);
//     delay(500);

//     r = 0;
//     g = 0;
//     b = 255;
//     leds.setLEDColor(r, g, b);
//     Serial.printf("R=%d G=%d B=%d\n", r, g, b);
//     delay(500);
// }
