#ifndef SYSTEMMANAGER_H
#define SYSTEMMANAGER_H

#include <Arduino.h>
#include "hardwareSwitch.h"
#include "showDisplay.h"
#include "dataTemp.h"


class systemManager {
    // สร้างอาร์เรย์ Button จำนวน 4 ปุ่มเพื่อรองรับสวิตช์จริง
private:
    hardwareSwitch Button[4]; 
    showDisplay lcd;
    
   
    dataTemp myDHT = dataTemp(14, DHT11); 

    int pageNumber;
    int arrowIndex;
    float temp;
    float humidity;

public:
    // Constructor รับอาร์เรย์ของพิน 4 ปุ่มเข้ามา
    systemManager(int buttonPins[]); 
    void begin();
    void update();
};

#endif