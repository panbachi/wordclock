#include <Arduino.h>

#include "healthcheck.h"
#include "config.h"
#include "led.h"

void Healthcheck::run() {
  const CRGB foreground = Led::getForeground();
  const CRGB background = Led::getBackground();

  FastLED.setBrightness(255); // the colors are already dimmed
  for(int i = 0; i < NUM_LEDS; i++) {
	Led::ids[i] = background;
  }
  FastLED.show();

  for(int i = 0; i < NUM_LEDS; i++) {
      Led::ids[i] = foreground;
      FastLED.show();
      delay(25);
      
      Led::ids[i] = background;
    }
  
  for(int i = 0; i < NUM_LEDS; i++) {
	Led::ids[i] = background;
  }
  FastLED.show();
}
