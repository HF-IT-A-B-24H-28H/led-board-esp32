#include <Arduino.h>
#include <QwiicLedStick.h>

struct Farbe
{
    uint8_t R;

    uint8_t G;

    uint8_t B;
};

const Farbe animation[] = {
    {255, 0, 0},    // Rot
    {0, 255, 0},    // Gruen
    {0, 0, 255},    // Blau
    {255, 255, 0},  // Gelb
    {0, 255, 255},  // Cyan
    {255, 0, 255},  // Magenta
    {255, 255, 255} // Weiss;
};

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

// void loop(void)
// {
//     // put your main code here, to run repeatedly:
//     leds.setLEDColor(0, 0, 255);
//     delay(250);
//     leds.setLEDColor(0, 255, 0);
//     delay(250);
//     leds.setLEDColor(255, 0, 0);
//     delay(250);
//     leds.setLEDColor(255, 255, 0);
//     delay(250);
// }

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

const int FRAME_DAUER_MS = 250;
const int ANZAHL_FRAMES = sizeof(animation) / sizeof(animation[0]);

void loop(void)
{
    for (int i = 0; i < ANZAHL_FRAMES; i++)
    {
        leds.setLEDColor(animation[i].R, animation[i].G, animation[i].B);
        Serial.printf("Frame %d: R=%d G=%d B=%d\n", i, animation[i].R, animation[i].G, animation[i].B);
        delay(FRAME_DAUER_MS);
    }
}

// zum ausschalten der LEDs
// void loop(void)
// {
// }