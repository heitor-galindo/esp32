#include "MQTTManager/MQTTManager.h"
#include "Config/Config.h"

void MQTTManager::begin()
{
    client.setServer(MQTT_SERVER, MQTT_PORT);
}

bool MQTTManager::connect()
{
    return client.connect(MQTT_CLIENT_ID);
}

void MQTTManager::loop()
{
    client.loop();
}

bool MQTTManager::publish(const char *topic, const char *payload)
{
    return client.publish(topic, payload);
}

void MQTTManager::setCallback(MQTT_CALLBACK_SIGNATURE)
{
    client.setCallback(callback);
}
