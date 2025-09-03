#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

class WifiManager
{
public:
  bool begin();
  bool isConnected() const;
  IPAddress localIP() const;
  void handleOTA();
};

#endif