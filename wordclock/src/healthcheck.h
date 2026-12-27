#ifndef WORDCLOCK_HEALTHCHECK_H
#define WORDCLOCK_HEALTHCHECK_H

#include "config.h"
#include "led.h"

// LED test: every LED lights up on its own, then all of them together.
#define LED_TEST_STEP_MS 200
#define LED_TEST_ALL_MS 5000
#define LED_TEST_DURATION_MS ((unsigned long) NUM_LEDS * LED_TEST_STEP_MS + LED_TEST_ALL_MS)

class Healthcheck {
  static bool testRunning;
  static unsigned long testStart;
  static int testStep;

  public:
    static void run();

    static void startTest();
    // Continues a running LED test, returns false if there is none.
    static bool testLoop();
};

#endif
