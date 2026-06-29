#ifndef DATATEMP_H
#define DATATEMP_H

#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>

class dataTemp
{
private:
    float temp;
    float humidity;
    int pin;
    uint8_t type;

    DHT *dht;

public:
    // ✨ ปรับคอนสตรักเตอร์ให้รับค่าตั้งแต่เริ่มสร้าง
    dataTemp(int _pin, uint8_t _type);
    ~dataTemp(); // เพิ่ม Destructor เพื่อคืนหน่วยความจำ
    void begin();
    void update();

    float getTemperature();
    float getHumidity();
};
#endif