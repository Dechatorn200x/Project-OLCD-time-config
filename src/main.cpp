#include <Arduino.h>
#include "systemManager.h" 


int pins[] = {2, 4, 6, 8}; // พินปุ่มกดของคุณ
systemManager myManager(pins);

void setup() {
  Serial.begin(9600);
  myManager.begin(); // สั่งให้สมองกลเริ่มเปิดระบบปุ่มและจอ
}

void loop() {
  myManager.update(); // วิ่งวนลูปคอยตรวจจับปุ่มและเปลี่ยนหน้าจออัตโนมัติ
}