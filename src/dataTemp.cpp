#include "dataTemp.h"

dataTemp::dataTemp(int _pin, uint8_t _type)
    : pin(_pin), type(_type), temp(0.0), humidity(0.0)
{
    dht = new DHT(pin, type); // ✨ ผูกคลาสมาตรฐานตรง ๆ หน้างาน
}

dataTemp::~dataTemp() {
    delete dht;
}

void dataTemp::begin()
{
    dht->begin(); 
}

void dataTemp::update()
{
    float t = dht->readTemperature();
    float h = dht->readHumidity();
    
    if (!isnan(t)) {
        temp = t;
    }
    if (!isnan(h)) {
        humidity = h;
    }
} // 🎯 ปีกาปิดฟังก์ชัน update() อยู่ตรงนี้ ถูกต้องตามบล็อกแล้ว!

float dataTemp::getTemperature() { 
    return temp; 
}

float dataTemp::getHumidity() { 
    return humidity; 
}