#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

class DisplayManager
{
public:
  DisplayManager();
  void begin();

  void updateTime(const String &time);
  void updateDate(const String &date);
  void updateTemperature(float temp);
  void updateHumidity(float hum);
  void updateUptime(unsigned long uptime);
  void updateWifi(bool connected, const String &ip);
  void updateGasState(bool gasDetected);
  void updateRelayState(bool relay1, bool relay2);
  void serverConnection(bool connected, const String &ip);

private:
  Adafruit_ST7789 tft;

  float lastTemp = -1000;
  float lastHum = -1000;
  unsigned long lastUptime = 0;
  String lastTime = "";
  String lastDate = "";
  bool lastWifiState = false;
  String lastIp = "";
  bool lastGasState = !false;
  bool lastRelay1State = !false;
  bool lastRelay2State = !false;
  bool lastServerConnected = !false;
  String lastServerIP = "";

  void clearArea(int x, int y, int w, int h);
};

#endif
