#include <FastLED.h>

#include "grid.h"
#include "led.h"
#include "config.h"

int Led::getLedId(int id) {
  int col = id % GRID_COLS;
  int row = (floor)(id / GRID_COLS);
  int led = 0;

  if(GRID_FIRST == 3) {
    led = (row % 2 != GRID_ROWS % 2) ? (GRID_ROWS - row) * GRID_COLS - 1 - col : (GRID_ROWS - row - 1) * GRID_COLS + col;
  } else if(GRID_FIRST == 2) {
    led = (row % 2 == GRID_ROWS % 2) ? (GRID_ROWS - row) * GRID_COLS - 1 - col : (GRID_ROWS - row - 1) * GRID_COLS + col;
  } else if(GRID_FIRST == 1) {
    led = (row % 2 == 0) ? ((row * GRID_COLS) + col) : ((row + 1) * GRID_COLS) - col - 1;
  } else if(GRID_FIRST == 0) {
    led = (row % 2 == 1) ? ((row * GRID_COLS) + col) : ((row + 1) * GRID_COLS) - col - 1;
  }

  if(GRID_SINGLE_MINUTES == 0) {
    led += EXTRA_LEDS;
  }

  return led;
}

void Led::setup() {
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(Led::ids, NUM_LEDS);
  FastLED.setBrightness(50);

  for(int i = 0; i < NUM_LEDS; i++) {
    Led::ids[i].setRGB(0, 0, 0);
  }

  FastLED.show();
}

double Led::getMaxBrightnessPercnt() {
  const int max_consumption = getMaxNumberIlluminatedLeds() * CONSUMPTION_PER_LED;
  const double brightness_percnt = (Config::power_supply - CONSUMPTION_D1_MINI) / (double) max_consumption;

  return constrain(brightness_percnt, 0.0, 1.0);
}

int Led::getMaxNumberIlluminatedLeds() {

  int max_time_it_is = sizeof(Grid::time_it_is)/sizeof(Grid::time_it_is[0]);
  int max_time_minutes = sizeof(Grid::time_minutes[0])/sizeof(Grid::time_minutes[0][0]);
  int max_time_hours = sizeof(Grid::time_hours[0])/sizeof(Grid::time_hours[0][0]);

  return max_time_it_is + max_time_minutes + max_time_hours;
}

// Current of one LED in mA with this color and brightness.
static double getLedConsumption(const color_t &color, double brightness) {
  return CONSUMPTION_PER_LED * brightness * (color.r + color.g + color.b) / (3 * 255.0);
}

/* Factor to dim time and background, so that both together don't overload
 * the power supply. 1.0 = no need to dim.
 *
 * Both are dimmed by the same factor, which keeps their ratio. It always
 * assumes the longest time, otherwise the brightness would change every
 * 5 minutes.
 */
double Led::getPowerFactor() {
  const double foreground = getLedConsumption(Config::color_fg, Config::brightness);
  const double background = getLedConsumption(Config::color_bg, Config::brightness_bg);

  // With a shorter time some of the word LEDs show the background,
  // so use the larger value for them.
  const int word_leds = getMaxNumberIlluminatedLeds();
  const double consumption = word_leds * max(foreground, background) + (NUM_LEDS - word_leds) * background;
  const double available = max(Config::power_supply - CONSUMPTION_D1_MINI, 0);

  return (consumption <= available) ? 1.0 : available / consumption;
}

static CRGB dim(const color_t &color, double brightness) {
  // add 0.5 for rounding, so dark colors don't drop to 0 too early.
  return CRGB(color.r * brightness + 0.5, color.g * brightness + 0.5, color.b * brightness + 0.5);
}

CRGB Led::getForeground() {
  return dim(Config::color_fg, Config::brightness * Led::getPowerFactor());
}

CRGB Led::getBackground() {
  return dim(Config::color_bg, Config::brightness_bg * Led::getPowerFactor());
}

CRGB Led::ids[NUM_LEDS];
