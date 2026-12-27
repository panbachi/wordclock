#include <FastLED.h>
#define NUM_LEDS 121
#define DATA_PIN D4

CRGB leds[NUM_LEDS];
    
/* FastLED's NEOPIXEL driver, forced into IRAM.
 *
 * With ESP8266 core 3.x the FastLED send routine can end up in flash instead
 * of IRAM. A flash cache miss while sending the first bits stretches a 0 into
 * a 1, so the first LED shows a wrong color (too much green).
 *
 * "flatten" inlines the send routine into showPixels(), IRAM_ATTR puts it
 * into IRAM.
 */
class LedController : public NEOPIXEL<DATA_PIN> {
  protected:
    void showPixels(PixelController<GRB> &pixels) override;
};

void IRAM_ATTR __attribute__((flatten)) LedController::showPixels(PixelController<GRB> &pixels) {
  NEOPIXEL<DATA_PIN>::showPixels(pixels);
}

static LedController ledController;

void setup() {
  FastLED.addLeds(&ledController, leds, NUM_LEDS);
  FastLED.setBrightness( 40 );

}

void loop() {
  for(int i = 0; i < NUM_LEDS; i++) {
      int led = i;
      leds[led] = CRGB::Red; 
      FastLED.show();
      delay(100);
      
      leds[led] = CRGB::Black;
      FastLED.show();
      delay(100);
    }

    for(int i = 0; i < NUM_LEDS; i++) {
      int led = i;
      leds[led] = CRGB::White; 
      
    }
    FastLED.show();
    delay(5000);

    for(int i = 0; i < NUM_LEDS; i++) {
      int led = i;
      leds[led] = CRGB::Black; 
      
    }

    FastLED.show();
}
