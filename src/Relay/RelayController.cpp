#include <Arduino.h>
#include "Config/Config.h"
#include "Relay/RelayController.h"

void RelayController::begin()
{
    pinMode(EMERGENCY_BUTTON, INPUT_PULLUP);
    pinMode(RELAY_1, OUTPUT);
    pinMode(RELAY_2, OUTPUT);
    digitalWrite(RELAY_1, LOW);
    digitalWrite(RELAY_2, LOW);
    relay1State = getRelay1State();
    relay2State = getRelay2State();
}

bool RelayController::getRelay1State() const {
    return digitalRead(RELAY_1) == LOW;
}
bool RelayController::getRelay2State() const {
    return digitalRead(RELAY_2) == LOW;
}

void RelayController::updateState(float temp, float hum, bool gasDetectado, int buttonState)
{
    bool emergencyState = (temp > TEMPERATURE_THRESHOLD ||
                           hum > HUMIDITY_THRESHOLD ||
                           gasDetectado ||
                           buttonState == LOW);

    if (emergencyState)
    {
        if (!relay1State)
        {
            digitalWrite(RELAY_1, HIGH);
            relay1State = true;
        }
        if (!relay2State)
        {
            digitalWrite(RELAY_2, HIGH);
            relay2State = true;
        }
    }
    else
    {
        if (relay1State)
        {
            digitalWrite(RELAY_1, LOW);
            relay1State = false;
        }
        if (relay2State)
        {
            digitalWrite(RELAY_2, LOW);
            relay2State = false;
        }
    }
}
