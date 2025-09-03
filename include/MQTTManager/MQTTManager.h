#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <WiFi.h>
#include <PubSubClient.h>
#include <string>

class MQTTManager {
public:
    void begin();
    bool connect();
    void loop();
    bool publish(const char* topic, const char* payload);
    void setCallback(MQTT_CALLBACK_SIGNATURE);

private:
    WiFiClient espClient;
    PubSubClient client{espClient};
};

#endif
