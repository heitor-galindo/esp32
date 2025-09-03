#ifndef CONFIG_H
#define CONFIG_H

// baud rate
#define SERIAL_BAUD_RATE 9600

// OTA
#define OTA_HOSTNAME "ESP32_PowerSensor"
#define OTA_PASSWORD "xxxxxxxxxxxxx"

// MQTT
#define MQTT_SERVER "10.1.1.118"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "esp32_client"

// wifi
#define WIFI_SSID "xxxxxxxxxxxx"
#define WIFI_PASSWORD "xxxxxxxxxxxxxxxxxxxxx"

// display
#define TFT_CS 15
#define TFT_DC 2
#define TFT_RST 4
#define TFT_MOSI 23
#define TFT_SCL 18
#define BACKGROUND_COLOR ST77XX_BLACK
#define SCREEN_ROTATION 2
#define SCREEN_WIDTH  240
#define LINE_HEIGHT 20
#define SCREEN_HEIGHT 240
#define LINE_1 LINE_HEIGHT*1
#define LINE_2 LINE_HEIGHT*2
#define LINE_3 LINE_HEIGHT*3
#define LINE_4 LINE_HEIGHT*4
#define LINE_5 LINE_HEIGHT*5
#define LINE_6 LINE_HEIGHT*6
#define LINE_7 LINE_HEIGHT*7
#define LINE_8 LINE_HEIGHT*8
#define LINE_9 LINE_HEIGHT*9
#define LINE_10 LINE_HEIGHT*10
#define LINE_11 LINE_HEIGHT*11

// sensors
#define BME280_I2C_ADDRESS 0x76
#define BME280_SDA 21
#define BME280_SCL 22
#define MQ9_DIGITAL_PIN 19

// thresholds
#define TEMPERATURE_THRESHOLD 25.0f
#define HUMIDITY_THRESHOLD 70.0f

// other configurations
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC -3 * 3600 // GMT-3
#define DAYLIGHT_OFFSET_SEC 0

// relay
#define EMERGENCY_BUTTON 32
#define RELAY_1 25
#define RELAY_2 26

// power sensors
#define PZEM1_RX 16
#define PZEM1_TX 17
#define PZEM2_RX 4
#define PZEM2_TX 5

#endif

