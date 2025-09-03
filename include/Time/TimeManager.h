#ifndef TIME_MANAGER_H
#define TIME_MANAGER_H

#include <Arduino.h>
#include <ctime>

class TimeManager
{
public:
  void begin();
  void getFormattedDateTime(String &dateStr, String &timeStr);
};

#endif
