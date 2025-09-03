#include "GasSensor/GasSensor.h"
#include <Arduino.h>
#include "Config/Config.h"

void GasSensor::begin()
{
    pinMode(MQ9_DIGITAL_PIN, INPUT);
}
bool GasSensor::isGasDetected()
{
    return digitalRead(MQ9_DIGITAL_PIN) == LOW; // LOW indicates gas detected
}