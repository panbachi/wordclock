#include <Arduino.h>

#include "healthcheck.h"
#include "config.h"
#include "led.h"
#include "grid.h"
#include "time.h"

void Healthcheck::run() {
  FastLED.setBrightness(Config::brightness * 255);
  for(int i = 0; i < NUM_LEDS; i++) {
	Led::ids[i].setRGB(Config::color_bg.r * 0.2, Config::color_bg.g * 0.2, Config::color_bg.b * 0.2);
  }
  FastLED.show();

  for(int i = 0; i < NUM_LEDS; i++) {
      Led::ids[i].setRGB(Config::color_fg.r, Config::color_fg.g, Config::color_fg.b);
      FastLED.show();
      delay(25);
      
      Led::ids[i].setRGB(Config::color_bg.r * 0.2, Config::color_bg.g * 0.2, Config::color_bg.b * 0.2);
    }
    FastLED.setBrightness(Config::brightness * 255);
  
  for(int i = 0; i < NUM_LEDS; i++) {
	Led::ids[i].setRGB(Config::color_bg.r * 0.2, Config::color_bg.g * 0.2, Config::color_bg.b * 0.2);
  }
  FastLED.show();
}

void Healthcheck::startTest() {
  Healthcheck::testRunning = true;
  Healthcheck::testStart = millis();
  Healthcheck::testStep = -1;
}

/* Called from loop(). Returns immediately, so the web interface stays
 * available during the test.
 *
 * The LEDs light up in the order of the strip. If it stays dark from some
 * point on, the connection is broken there.
 */
bool Healthcheck::testLoop() {
  if(!Healthcheck::testRunning) {
    return false;
  }

  const unsigned long elapsed = millis() - Healthcheck::testStart;

  if(elapsed >= LED_TEST_DURATION_MS) {
    Healthcheck::testRunning = false;
    FastLED.clear(true);
    Grid::setTime(Time::hour, Time::minute);

    return false;
  }

  // Step 0 to NUM_LEDS - 1: single LED, NUM_LEDS: all of them.
  const int step = min((int) (elapsed / LED_TEST_STEP_MS), NUM_LEDS);

  if(step == Healthcheck::testStep) {
    return true;
  }

  Healthcheck::testStep = step;

  // 40 of 255, like the healthcheck sketch.
  int brightness = 40;

  if(step < NUM_LEDS) {
    fill_solid(Led::ids, NUM_LEDS, CRGB::Black);
    Led::ids[step] = CRGB::Red;
  } else {
    // All LEDs in white need much more current than the time, so limit the
    // brightness to what the power supply can deliver.
    const int limit = (Config::power_supply - CONSUMPTION_D1_MINI) * 255L / (NUM_LEDS * CONSUMPTION_PER_LED);
    brightness = constrain(limit, 1, brightness);
    fill_solid(Led::ids, NUM_LEDS, CRGB::White);
  }

  FastLED.setBrightness(brightness);
  FastLED.show();

  return true;
}

bool Healthcheck::testRunning = false;
unsigned long Healthcheck::testStart = 0;
int Healthcheck::testStep = -1;
