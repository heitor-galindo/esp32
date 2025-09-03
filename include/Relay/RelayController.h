#ifndef RELAY_CONTROLLER_H
#define RELAY_CONTROLLER_H

class RelayController
{
    public:
        void begin();
        void updateState(float temp, float hum, bool gasDetectado, int buttonState);
        bool getRelay1State() const;
        bool getRelay2State() const;
    private:
        bool relay1State = false;
        bool relay2State = false;
};

#endif