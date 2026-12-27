#ifndef WORDCLOCK_LED_H
#define WORDCLOCK_LED_H

#include <FastLED.h>

#define NUM_LEDS ((GRID_ROWS * GRID_COLS) + EXTRA_LEDS)

class Led {
  public:
    static CRGB ids[];

    static int getLedId(int id);
    static void setup();
    static double getMaxBrightnessPercnt();
    static int getMaxNumberIlluminatedLeds();
    // Below 1.0 if the power supply can't deliver enough for time and background together.
    static double getPowerFactor();
    // Colors of the time and the background, already dimmed.
    static CRGB getForeground();
    static CRGB getBackground();
};

#endif
