#include "Wifi/WifiManager.h"
#include "Config/Config.h"
#include "Time/TimeManager.h"
#include "PowerSensor/PowerSensor.h"
#include "MQTTManager/MQTTManager.h"

WifiManager wifiManager;
TimeManager timeManager;
PowerSensor powerSensor;
MQTTManager mqttManager;

void setup()
{
  Serial.begin(9600);
  pinMode(2, OUTPUT);
  wifiManager.begin();
  timeManager.begin();
  powerSensor.begin();
  mqttManager.begin();
  mqttManager.connect();
}

unsigned long previousPowerMeterCheck = -1900;
unsigned long previousWifiCheck = -59000;
unsigned long previousOTACheck = -59000;

const unsigned long powerMeterInterval = 2000; // 2s
const unsigned long wifiInterval = 60000;      // 1min
const unsigned long OTAInterval = 1000;      // 1s

bool ledState = false;


void loop() {
    wifiManager.handleOTA(); // processa OTA todo loop

    unsigned long currentMillis = millis();

    static bool connected = false;
    // Wi-Fi check só uma vez por minuto
    static unsigned long previousWifiCheck = 0;
    if (currentMillis - previousWifiCheck >= wifiInterval) {
        previousWifiCheck = currentMillis;
        connected = wifiManager.isConnected();
    }

    // Power meter
    static unsigned long previousPowerMeterCheck = 0;
    if (currentMillis - previousPowerMeterCheck >= powerMeterInterval) {
        previousPowerMeterCheck = currentMillis;

        String data, hora;
        timeManager.getFormattedDateTime(data, hora);
        Serial.printf("Data: %s Hora: %s\n", data.c_str(), hora.c_str());

        powerSensor.update();
        powerSensor.printData();
        mqttManager.loop();
        powerSensor.sendDataToMQTT(mqttManager);

        ledState = !ledState;
        digitalWrite(2, ledState ? HIGH : LOW);
    }
}
