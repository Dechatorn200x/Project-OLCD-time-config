#include "systemManager.h"

// ผูกพิน 4 ปุ่มเข้ากับอาร์เรย์ Button
systemManager::systemManager(int buttonPins[])
    : Button{hardwareSwitch(buttonPins[0]),
             hardwareSwitch(buttonPins[1]),
             hardwareSwitch(buttonPins[2]),
             hardwareSwitch(buttonPins[3])},
      pageNumber(0), arrowIndex(1),
      temp(0.0), humidity(0.0)
{
}

void systemManager::begin()
{
    lcd.begin();
    for (int i = 0; i < 4; i++)
    {
        Button[i].begin(); // เปิดใช้งานสวิตช์จริงทั้ง 4 ปุ่ม
    }
}

void systemManager::update()
{

static unsigned long lastDHTUpdate = 0;
    static float lastTemp = -999.0;    // ตั้งค่าติดลบไว้ก่อนเพื่อให้รอบแรกวาดจอแน่นอน
    static float lastHum = -999.0;
    static int lastPage = -1;
    static int lastArrow = -1;

    bool needsRefresh = false; // ตัวแปรเช็กสิทธิ์การรีเฟรชจอ

    // ⏳ 1. อ่านค่า DHT11 ทุก ๆ 2 วินาที (ห้ามถี่กว่านี้)
    if (millis() - lastDHTUpdate >= 2000) {
        myDHT.update(); 
        temp = myDHT.getTemperature();
        humidity = myDHT.getHumidity();
        lastDHTUpdate = millis();
        
        // ถ้าค่าอุณหภูมิหรือความชื้นเปลี่ยนจากเดิม ให้สั่งวาดจอใหม่
        if (temp != lastTemp || humidity != lastHum) {
            lastTemp = temp;
            lastHum = humidity;
            needsRefresh = true;
        }
    }

    // 🏠 [ กรณีที่ 1: หน้าแรกสุด (case 0) ] ---------------------------------
    if (pageNumber == 0)
    {
        if (Button[0].isPressed())
        {
            pageNumber = 1;
            arrowIndex = 1;
            delay(250);
        } // SW1 -> เข้าหน้า 1
        if (Button[1].isPressed())
        {
            pageNumber = 2;
            arrowIndex = 1;
            delay(250);
        } // SW2 -> เข้าหน้า 2
        if (Button[2].isPressed())
        {
            pageNumber = 3;
            arrowIndex = 1;
            delay(250);
        } // SW3 -> เข้าหน้า 3
        if (Button[3].isPressed())
        {
            pageNumber = 4;
            arrowIndex = 1;
            delay(250);
        } // SW4 -> เข้าหน้า 4
    }

    // 📑 [ กรณีที่ 2: อยู่ในหน้าเมนูย่อย (หน้า 1, 2, 3, 4) ] -------------------
    else
    {
        // SW1 ทำหน้าที่เป็น NEXT (เลื่อนลูกศรลงล่าง)
        if (Button[0].isPressed())
        {
            arrowIndex++;
            if (arrowIndex > 3)
                arrowIndex = 1; // สมมติตั้งไว้มี 3 เมนูย่อยต่อหน้า
            delay(250);
        }

        // SW2 ทำหน้าที่เป็น BACK (เลื่อนลูกศรขึ้นบน)
        if (Button[1].isPressed())
        {
            arrowIndex--;
            if (arrowIndex < 1)
                arrowIndex = 3;
            delay(250);
        }

        // SW3 ทำหน้าที่เป็น SAVE (บันทึกค่า)
        if (Button[2].isPressed())
        {
            int holdPreviousPage = pageNumber; // จำหน้าเดิมไว้ก่อน (เช่น หน้า 1)

            pageNumber = 5;                     // สั่งเปลี่ยนไปหน้า SUCCESS
            lcd.render(pageNumber, arrowIndex, temp, humidity); // สั่งจอวาดคำว่า SUCCESS ทันที

            delay(1500); // หน่วงเวลาให้ผู้ใช้เห็นข้อความแป๊บนึง (1.5 วินาที)

            pageNumber = holdPreviousPage; // เด้งกลับมาหน้าเมนูล่าสุดก่อนกดอัตโนมัติ
        }

        // SW4 ทำหน้าที่เป็น BackToHome (เด้งกลับไปหน้าแรก case 0)
        if (Button[3].isPressed())
        {
            pageNumber = 0; // เด้งกลับหน้าแรกทันที!
            delay(250);
        }
    }

if (needsRefresh) {
        lcd.render(pageNumber, arrowIndex, temp, humidity);
    }
}