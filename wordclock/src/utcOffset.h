#ifndef WORDCLOCK_UTC_OFFSET_H
#define WORDCLOCK_UTC_OFFSET_H

#include <Arduino.h>

class UtcOffset {
  static bool parseOffset(const String& json, int& offset);

  public:
    static void updateLocalizedUtcOffset();
};

#endif
