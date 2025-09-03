#include "TempSensor/TempSensorManager.h"
#include "Config/Config.h"

bool TempSensorManager::begin()
{
  return bme.begin(BME280_I2C_ADDRESS);
}

float TempSensorManager::getTemperature()
{
  return bme.readTemperature();
}

float TempSensorManager::getHumidity()
{
  return bme.readHumidity();
}

float TempSensorManager::getPressure()
{
  return bme.readPressure() / 100.0F;
}

void TempSensorManager::printSensorData()
{
  Serial.print("Temperature: ");
  Serial.print(getTemperature());
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(getHumidity());
  Serial.println(" %");

  Serial.print("Pressure: ");
  Serial.print(getPressure());
  Serial.println(" hPa");
}
