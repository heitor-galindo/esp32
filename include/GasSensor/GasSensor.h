#ifndef GAS_SENSOR_H
#define GAS_SENSOR_H

class GasSensor
{
public:
    void begin();
    bool isGasDetected();
private:
    bool gasDetected = false;
};

#endif