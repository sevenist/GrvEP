#include "HWConfig.h"
#include <FastLED.h>

#define OOPSIE_LED_FLAG

extern CRGB leds[NUM_LEDS];

void setup_leds()
{
    FastLED.addLeds<SK6812, LED_DATA_PIN, BGR>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
    FastLED.clear(true); // all LEDs off
    Serial.printf("Driving %d LEDs on GPIO %d\n\r", NUM_LEDS, LED_DATA_PIN);
}

void test_leds()
{
    fill_solid(leds, NUM_LEDS, CRGB::White);
    FastLED.show();
    for (int i = 0; i < NUM_LEDS; i++)
    {
        i % 2 == 0 ? leds[i] = CRGB::Green : leds[i] = CRGB::GreenYellow;
        delay(150);
        FastLED.show();
    }
}

int crdToIdx(int x, int y)
{
    // 8*5 grid
#ifndef OOPSIE_LED_FLAG
    int table[NUM_LEDS + 4] = {
        3,
        2,
        1,
        0,
        /*intended repetition for simplicity*/
        3,
        2,
        1,
        0,
        4,
        5,
        6,
        7,
        8,
        9,
        10,
        11,
        19,
        18,
        17,
        16,
        15,
        14,
        13,
        12,
        20,
        21,
        22,
        23,
        24,
        25,
        26,
        27,
        35,
        34,
        33,
        32,
        31,
        30,
        29,
        28,
    };
#endif
#ifdef OOPSIE_LED_FLAG
    int table[NUM_LEDS + 4] = {
        32,
        33,
        34,
        35,
        /*intended repetition for silplicity*/
        32,
        33,
        34,
        35,
        31,
        30,
        29,
        28,
        27,
        26,
        25,
        24,
        16,
        17,
        18,
        19,
        20,
        21,
        22,
        23,
        15,
        14,
        13,
        12,
        11,
        10,
        9,
        8,
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
    };
#endif
    return table[x];
}