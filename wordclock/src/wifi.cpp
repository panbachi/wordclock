#include <ESP8266WiFi.h>
#include <WiFiManager.h>

#include "wifi.h"

/* How long to look for the saved WiFi before the setup portal opens. */
#define RECONNECT_TIMEOUT_MS (15UL * 60UL * 1000UL)

/* How often to start a new connection attempt during that time. */
#define RECONNECT_INTERVAL_MS (30UL * 1000UL)

/* Seconds the setup portal stays open before a clock that already knows a WiFi
 * restarts and looks for it again. */
#define PORTAL_TIMEOUT 300

// After a power failure the clock boots faster than the router.
static void waitForSavedWifi() {
  const unsigned long start = millis();

  while (millis() - start < RECONNECT_TIMEOUT_MS) {
    WiFi.begin();

    const unsigned long attempt = millis();
    while (millis() - attempt < RECONNECT_INTERVAL_MS) {
      if (WiFi.status() == WL_CONNECTED) {
        return;
      }
      delay(250);
    }
  }
}

void Wifi::setup() {
  WiFi.hostname("WordClock");
  WiFi.mode(WIFI_STA);

  // Read before autoConnect(), opening the portal clears the active settings.
  const bool hasSavedWifi = WiFi.SSID() != "";

  WiFiManager wifiManager;

  // On first setup the portal opens at once and stays open without a limit.
  if (hasSavedWifi) {
    waitForSavedWifi();
    wifiManager.setConfigPortalTimeout(PORTAL_TIMEOUT);
  }

  if (!wifiManager.autoConnect("WordClock") && hasSavedWifi) {
    Serial.println("Saved WiFi not reachable, restarting to try again.");
    ESP.restart();
  }
}

void Wifi::reset() {
  WiFi.disconnect(true);
}
