#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Adafruit_BME280.h>

class TempSensorManager
{
public:
  bool begin();
  float getTemperature();
  float getHumidity();
  float getPressure();
  void printSensorData();

private:
  Adafruit_BME280 bme;
};

#endif
