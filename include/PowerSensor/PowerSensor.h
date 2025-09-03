#ifndef POWER_SENSOR_H
#define POWER_SENSOR_H

#include <PZEM004Tv30.h>
#include <HardwareSerial.h>
#include <Arduino.h>
#include "Config/Config.h"
#include "MQTTManager/MQTTManager.h"

class PowerSensor
{
public:
    void begin();                                       // Inicializa os PZEM
    void update();                                      // Lê os sensores e atualiza valores
    void printData() const;                             // Imprime dados no Serial
    void sendDataToMQTT(MQTTManager& mqttManager) const; // Envia dados via MQTT

    // getters diretos (opcional)
    float voltage1() const { return v1; }
    float current1() const { return i1; }
    float power1() const { return p1; }
    float energy1() const { return e1; }

    float voltage2() const { return v2; }
    float current2() const { return i2; }
    float power2() const { return p2; }
    float energy2() const { return e2; }

    float totalCurrent() const { return it; }
    float totalPower() const { return pt; }
    float totalEnergy() const { return et; }

private:
    HardwareSerial PZ1{1};
    HardwareSerial PZ2{2};

    PZEM004Tv30 pzem1{PZ1, PZEM1_RX, PZEM1_TX};
    PZEM004Tv30 pzem2{PZ2, PZEM2_RX, PZEM2_TX};

    // valores individuais
    float v1 = 0, i1 = 0, p1 = 0, e1 = 0;
    float v2 = 0, i2 = 0, p2 = 0, e2 = 0;

    // totais
    float it = 0, pt = 0, et = 0;
};

#endif
