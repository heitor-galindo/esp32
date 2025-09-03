#include "Display/DisplayManager.h"
#include <Fonts/FreeSans9pt7b.h>
#include "Config/Config.h"

DisplayManager::DisplayManager() : tft(TFT_CS, TFT_DC, TFT_RST) {}


void DisplayManager::begin() {
  tft.init(SCREEN_WIDTH, SCREEN_HEIGHT);
  tft.setRotation(SCREEN_ROTATION);
  tft.fillScreen(BACKGROUND_COLOR);
  tft.setFont(&FreeSans9pt7b);
  tft.setTextWrap(false);

  tft.setTextColor(ST77XX_GREEN);  tft.setCursor(40, LINE_1);  tft.println("Dados do Sensor");
  tft.setTextColor(ST77XX_WHITE);  tft.setCursor(0, LINE_3);  tft.println("Temperatura:");
  tft.setTextColor(ST77XX_WHITE);  tft.setCursor(0, LINE_4);  tft.println("Umidade:");
  tft.setTextColor(ST77XX_WHITE);  tft.setCursor(0, LINE_5); tft.println("Gas:");
  tft.setTextColor(ST77XX_WHITE);  tft.setCursor(0, LINE_6); tft.println("Relay:");
  tft.setTextColor(ST77XX_GREEN);   tft.setCursor(0, LINE_9); tft.println("Wi-Fi:");
  tft.setTextColor(ST77XX_GREEN);   tft.setCursor(0, LINE_10); tft.println("Uptime:");
  tft.setTextColor(ST77XX_GREEN);   tft.setCursor(0, LINE_11); tft.println("MQTT:");
}

void DisplayManager::clearArea(int x, int y, int w, int h) {
  tft.fillRect(x, y - 12, w, h, BACKGROUND_COLOR);
}

void DisplayManager::updateDate(const String& date) {
  if (date != lastDate) {
    clearArea(20, LINE_2, 119, LINE_HEIGHT); 
    tft.setCursor(20, LINE_2);
    tft.setTextColor(ST77XX_ORANGE);
    tft.print(date);
    lastDate = date;
  }
}

void DisplayManager::updateTime(const String& time) {
  if (time != lastTime) {
    clearArea(120, LINE_2, 80, LINE_HEIGHT);
    tft.setCursor(120, LINE_2);
    tft.setTextColor(ST77XX_ORANGE);
    tft.print(time);
    lastTime = time;
  }
}


void DisplayManager::updateTemperature(float temp) {
  if (temp != lastTemp) {
    clearArea(130, LINE_3, 100, LINE_HEIGHT);
    tft.setCursor(130, LINE_3);
    tft.setTextColor(ST77XX_RED);
    tft.print(temp, 1);
    tft.print(" C");
    lastTemp = temp;
  }
}

void DisplayManager::updateHumidity(float hum) {
  if (hum != lastHum) {
    clearArea(130, LINE_4, 100, LINE_HEIGHT);
    tft.setCursor(130, LINE_4);
    tft.setTextColor(ST77XX_BLUE);
    tft.print(hum, 1);
    tft.print(" %");
    lastHum = hum;
  }
}

void DisplayManager::updateGasState(bool gasDetected) {
  if (gasDetected != lastGasState) {
    clearArea(130, LINE_5, 100, LINE_HEIGHT);
    tft.setCursor(130, LINE_5);
    tft.setTextColor(gasDetected ? ST77XX_RED : ST77XX_GREEN);
    tft.print(gasDetected ? "PERIGO" : "SEGURO");
    lastGasState = gasDetected;
  }
}

void DisplayManager::updateRelayState(bool relay1, bool relay2) {
  if (relay1 != lastRelay1State || relay2 != lastRelay2State) {
    clearArea(50, LINE_6, 150, LINE_HEIGHT);
    tft.setCursor(80, LINE_6);
    tft.setTextColor(relay1 ? ST77XX_GREEN : ST77XX_RED);
    tft.print(relay1 ? "ON " : "OFF");
    tft.setCursor(140, LINE_6);
    tft.setTextColor(relay2 ? ST77XX_GREEN : ST77XX_RED);
    tft.print(relay2 ? "ON" : "OFF");
    lastRelay1State = relay1;
    lastRelay2State = relay2;
  }
}


void DisplayManager::updateWifi(bool connected, const String& ip) {
  if (connected != lastWifiState || ip != lastIp) {
    clearArea(70, LINE_9, 150, LINE_HEIGHT);
    tft.setCursor(70, LINE_9);
    tft.setTextColor(connected ? ST77XX_GREEN : ST77XX_RED);
    if (connected) {
      tft.print(ip);
    } else {
      tft.print("DOWN");
    }
    lastWifiState = connected;
    lastIp = ip;
  }
}

void DisplayManager::updateUptime(unsigned long uptime) {
  if (uptime / 1000 != lastUptime / 1000) { 
    clearArea(70, LINE_10, 100, LINE_HEIGHT);
    tft.setCursor(70, LINE_10);
    tft.setTextColor(ST77XX_GREEN);
    tft.print(uptime / 1000);
    tft.print("s");
    lastUptime = uptime;
  }
}
void DisplayManager::serverConnection(bool connected, const String& ip) {
  if (connected != lastServerConnected || ip != lastIp) {
    clearArea(70, LINE_11, 150, LINE_HEIGHT);
    tft.setCursor(70, LINE_11);
    tft.setTextColor(connected ? ST77XX_GREEN : ST77XX_RED);
    if (connected) {
      tft.print(ip);
    } else {
      tft.print("OFFLINE");
    }
    lastServerConnected = connected;
    lastIp = ip;
  }
}


