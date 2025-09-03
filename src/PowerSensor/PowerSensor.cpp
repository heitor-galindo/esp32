#include "PowerSensor/PowerSensor.h"

void PowerSensor::begin()
{
    PZ1.begin(SERIAL_BAUD_RATE, SERIAL_8N1, PZEM1_RX, PZEM1_TX);
    PZ2.begin(SERIAL_BAUD_RATE, SERIAL_8N1, PZEM2_RX, PZEM2_TX);
}

void PowerSensor::update()
{
    // Lê valores individuais (voltages, currents, power, energy)
    v1 = pzem1.voltage();
    i1 = pzem1.current();
    p1 = pzem1.power();
    e1 = pzem1.energy();

    v2 = pzem2.voltage();
    i2 = pzem2.current();
    p2 = pzem2.power();
    e2 = pzem2.energy();

    // calcula totais
    it = i1 + i2;
    pt = p1 + p2;
    et = e1 + e2;
}

void PowerSensor::printData() const
{
    Serial.printf("\nF1: %.1fV %.2fA %.0fW E: %.2fkWh\n", v1, i1, p1, e1);
    Serial.printf("F2: %.1fV %.2fA %.0fW E: %.2fkWh\n", v2, i2, p2, e2);
    Serial.printf("TOTAL: %.2fA %.0fW E: %.2fkWh\n", it, pt, et);
}

void PowerSensor::sendDataToMQTT(MQTTManager &mqttManager) const
{
    char buf[16];

    snprintf(buf, sizeof(buf), "%.2f", v1);
    mqttManager.publish("home/power/voltage1", buf);

    snprintf(buf, sizeof(buf), "%.2f", i1);
    mqttManager.publish("home/power/current1", buf);

    snprintf(buf, sizeof(buf), "%.0f", p1);
    mqttManager.publish("home/power/power1", buf);

    snprintf(buf, sizeof(buf), "%.2f", e1);
    mqttManager.publish("home/power/energy1", buf);

    snprintf(buf, sizeof(buf), "%.2f", v2);
    mqttManager.publish("home/power/voltage2", buf);

    snprintf(buf, sizeof(buf), "%.2f", i2);
    mqttManager.publish("home/power/current2", buf);

    snprintf(buf, sizeof(buf), "%.0f", p2);
    mqttManager.publish("home/power/power2", buf);

    snprintf(buf, sizeof(buf), "%.2f", e2);
    mqttManager.publish("home/power/energy2", buf);

    snprintf(buf, sizeof(buf), "%.2f", it);
    mqttManager.publish("home/power/total/current", buf);

    snprintf(buf, sizeof(buf), "%.0f", pt);
    mqttManager.publish("home/power/total/power", buf);

    snprintf(buf, sizeof(buf), "%.2f", et);
    mqttManager.publish("home/power/total/energy", buf);
}
