#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>

#include "utcOffset.h"
#include "config.h"

/* Reads the UTC offset in seconds (including DST) from the response.
 *
 * Supported formats
 * -----------------
 * worldtimeapi.org: {"raw_offset": 3600, "dst_offset": 0}
 * ipwho.is:         {"timezone": {"offset": 3600}}
 * ip-api.com:       {"offset": 3600}
 */
bool UtcOffset::parseOffset(const String& json, int& offset) {
  StaticJsonDocument<256> filter;
  filter["raw_offset"] = true;
  filter["dst_offset"] = true;
  filter["offset"] = true;
  filter["timezone"]["offset"] = true;

  StaticJsonDocument<256> doc;
  if (deserializeJson(doc, json, DeserializationOption::Filter(filter))) {
    return false;
  }

  if (doc["raw_offset"].is<int>()) {
    offset = doc["raw_offset"].as<int>() + doc["dst_offset"].as<int>();
  } else if (doc["timezone"]["offset"].is<int>()) {
    offset = doc["timezone"]["offset"].as<int>();
  } else if (doc["offset"].is<int>()) {
    offset = doc["offset"].as<int>();
  } else {
    return false;
  }

  // UTC-12 to UTC+14
  return offset >= -12 * 3600 && offset <= 14 * 3600;
}

// Keeps the last known timezone if the service fails or returns garbage.
void UtcOffset::updateLocalizedUtcOffset() {
  WiFiClient client;
  HTTPClient http;
  http.begin(client, Config::timezone_service);
  int responseCode = http.GET();
  String payload = responseCode == 200 ? http.getString() : String();
  http.end();

  int newTimezone;
  if (!UtcOffset::parseOffset(payload, newTimezone)) {
    // use last known offset
    Serial.print("Timezone service failed, HTTP code: ");
    Serial.println(responseCode);
    return;
  }

  if (Config::timezone != newTimezone) {
    // save new timezone to config
    Serial.print("Old timezone: ");
    Serial.println(Config::timezone);
    Serial.print("New timezone: ");
    Serial.println(newTimezone);

    Config::timezone = newTimezone;
    Config::save();
  }
}
