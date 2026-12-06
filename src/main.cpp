#include <Animation.h>
#include <Arduino.h>
#include <Bgr.h>
#include <Complex.h>
#include <KnightRider.h>
#include <LedColor.h>
#include <LedFrame.h>
#include <QwiicLedStick.h>
#include <Rainbow.h>
#include <config/board.h>

static LED leds = LED();

static unsigned int currentAnimationIndex = 0;
static unsigned long currentAnimationStartMs = 0;
static unsigned long currentFrameStartMs = 0;
static unsigned long animationFrameCounter = 0;

static led::Frame currentFrame;

static const std::array<led::Animation, 7> animations = {{
    {"B-G-R sequence", led::renderBgr, 6000},
    {"Knight Rider", led::renderKnightRider, 8000},
    {"Complex animation", led::renderComplexAnimation, 6000},
    {"Complex + LED0 R-G-B-Off", led::renderComplexAnimationWithLed0RgbOff, 8000},
    {"Complex + LED0 Rainbow", led::renderComplexAnimationWithLed0Rainbow, 8000},
    {"Static Rainbow", led::renderStaticRainbow, 5000},
    {"Running Rainbow", led::renderRunningRainbow, 10000},
}};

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

    currentAnimationStartMs = millis();
    currentFrameStartMs = millis();

    animations[currentAnimationIndex].render(currentFrame, animationFrameCounter);
    currentFrame.show(leds);
}

void loop(void)
{
    // put your main code here, to run repeatedly:
    unsigned long now = millis();

    const led::Animation &currentAnimation = animations[currentAnimationIndex];

    if (now - currentAnimationStartMs >= currentAnimation.duration_ms)
    {
        currentAnimationIndex++;

        if (currentAnimationIndex >= animations.size())
        {
            currentAnimationIndex = 0;
        }

        currentAnimationStartMs = now;
        currentFrameStartMs = now;
        animationFrameCounter = 0;

        Serial.print("Switching to animation: ");
        Serial.println(animations[currentAnimationIndex].name.c_str());

        animations[currentAnimationIndex].render(currentFrame, animationFrameCounter);
        currentFrame.show(leds);
        return;
    }

    if (now - currentFrameStartMs >= currentFrame.getDuration())
    {
        currentFrameStartMs = now;
        animationFrameCounter++;

        animations[currentAnimationIndex].render(currentFrame, animationFrameCounter);
        currentFrame.show(leds);
    }
}
