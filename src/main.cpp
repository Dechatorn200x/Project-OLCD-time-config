#include <Arduino.h>
#include <U8g2lib.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif

// -------------------------------------------------------------------------
// 🛠️ 1. ตั้งค่าการเชื่อมต่อหน้าจอ LCD ST7920 128x64 (โหมด Software SPI)
// -------------------------------------------------------------------------
// การเชื่อมต่อสายไฟ: 
// CLK -> Pin 52, DATA -> Pin 51, CS -> Pin 10, RST -> ต่อเข้าพิน RESET ของบอร์ด
U8G2_ST7920_128X64_F_SW_SPI u8g2(/*R2=180*/U8G2_R2, /* clock=*/ 52, /* data=*/ 51, /* cs=*/ 10, /* reset=*/ U8X8_PIN_NONE);

// -------------------------------------------------------------------------
// 🛠️ 2. ตั้งค่าพินสำหรับสวิตช์กด (ปุ่มกด 4 ปุ่ม)
// -------------------------------------------------------------------------
const int PIN_SW1 = 2;
const int PIN_SW2 = 4;
const int PIN_SW3 = 6;
const int PIN_SW4 = 8;

// ตัวแปรจำสถานะเก่าของปุ่มเพื่อเช็กจังหวะ "กดลง" (Edge Detection)
int lastSw1 = 1, lastSw2 = 1, lastSw3 = 1, lastSw4 = 1;

// ตัวแปรควบคุมหน้าจอหลักและตำแหน่งตัวเลือกเมนู
int currentPage = 0; // 0: Home, 1: Menu, 2: Time, 3: Manual, 4: Log
int menuIndex   = 1; // ตำแหน่งลูกศรเมนูย่อย (1, 2, 3)

// -------------------------------------------------------------------------
// 🎨 3. Class สำหรับจัดการหน้าจอ (OOP)
// -------------------------------------------------------------------------
class DisplayLcd {
public:
  // เมธอดหลักวาดเฟรมพื้นฐานรอบจอ
  void drawBaseFrame() {
    u8g2.drawFrame(0, 0, u8g2.getDisplayWidth(), u8g2.getDisplayHeight());
  }

  // เมธอดประมวลผลวาดหน้าจอตามค่าสถานะปัจจุบัน
  void render(int pageNumber, int arrowIndex) {
    u8g2.firstPage();
    do {
      drawBaseFrame(); // วาดกรอบสี่เหลี่ยมทุก ๆ หน้าจอ

      switch (pageNumber) {
        // 🏠 [ หน้าที่ 0: HOME ]
        case 0:
          u8g2.drawStr(4, 16, "=== SMART FARM ===");
          u8g2.drawStr(4, 32, "1:MENU     2:TIME");
          u8g2.drawStr(4, 48, "3:MANUAL   4:LOG");
          u8g2.drawStr(4, 60, "Status: System OK");
          break;

        // 📑 [ หน้าที่ 1: MENU ]
        case 1:
          u8g2.drawStr(12, 16, "[ MENU ]");
          u8g2.drawStr(16, 34, "Setting 1");
          u8g2.drawStr(16, 46, "Setting 2");
          u8g2.drawStr(16, 58, "Setting 3");
          // วาดลูกศรชี้ (>) นำทางตามค่า arrowIndex
          if (arrowIndex == 1) u8g2.drawStr(4, 34, ">");
          if (arrowIndex == 2) u8g2.drawStr(4, 46, ">");
          if (arrowIndex == 3) u8g2.drawStr(4, 58, ">");
          break;

        // ⏰ [ หน้าที่ 2: TIME SETTING ]
        case 2:
          u8g2.drawStr(12, 16, "[ TIME SETTING ]");
          u8g2.drawStr(16, 34, "Set Start Time");
          u8g2.drawStr(16, 46, "Set Stop Time");
          u8g2.drawStr(16, 58, "Set Realtime");
          if (arrowIndex == 1) u8g2.drawStr(4, 34, ">");
          if (arrowIndex == 2) u8g2.drawStr(4, 46, ">");
          if (arrowIndex == 3) u8g2.drawStr(4, 58, ">");
          break;

        // 🕹️ [ หน้าที่ 3: MANUAL CONTROL ]
        case 3:
          u8g2.drawStr(12, 16, "[ MANUAL MODE ]");
          u8g2.drawStr(16, 34, "Pump 1: OFF");
          u8g2.drawStr(16, 46, "Valve 2: OFF");
          u8g2.drawStr(16, 58, "Fan 3: ON");
          if (arrowIndex == 1) u8g2.drawStr(4, 34, ">");
          if (arrowIndex == 2) u8g2.drawStr(4, 46, ">");
          if (arrowIndex == 3) u8g2.drawStr(4, 58, ">");
          break;

        // 📝 [ หน้าที่ 4: SYSTEM LOG ]
        case 4:
          u8g2.drawStr(12, 16, "[ SYSTEM LOG ]");
          u8g2.drawStr(16, 34, "Log 1: Water Low");
          u8g2.drawStr(16, 46, "Log 2: Pump Active");
          u8g2.drawStr(16, 58, "Log 3: Temp High");
          if (arrowIndex == 1) u8g2.drawStr(4, 34, ">");
          if (arrowIndex == 2) u8g2.drawStr(4, 46, ">");
          if (arrowIndex == 3) u8g2.drawStr(4, 58, ">");
          break;
      }

    } while (u8g2.nextPage());
  }
};

// ประกาศเรียกใช้ Object จาก Class
DisplayLcd dMenu;

// -------------------------------------------------------------------------
// ⚙️ 4. ฟังก์ชันเริ่มต้นระบบ SETUP
// -------------------------------------------------------------------------
void setup(void) {
  // สั่งสตาร์ทและเซ็ตฟอนต์หน้าจอ
  u8g2.begin();
  u8g2.setFont(u8g2_font_6x10_tr);

  // ตั้งค่าพินสวิตช์เป็นแบบ INPUT_PULLUP (ไม่กดเป็น 1, เมื่อกดปุ่มแรงดันจะเป็น 0V)
  pinMode(PIN_SW1, INPUT_PULLUP);
  pinMode(PIN_SW2, INPUT_PULLUP);
  pinMode(PIN_SW3, INPUT_PULLUP);
  pinMode(PIN_SW4, INPUT_PULLUP);
}

// -------------------------------------------------------------------------
// 🔄 5. ฟังก์ชันวนลูปทำงานหลัก LOOP
// -------------------------------------------------------------------------
void loop(void) {
  // อ่านค่าแรงดันจากปุ่มดิจิตอลเข้ามาในลูป
  int sw1 = digitalRead(PIN_SW1);
  int sw2 = digitalRead(PIN_SW2);
  int sw3 = digitalRead(PIN_SW3);
  int sw4 = digitalRead(PIN_SW4);

  // =======================================================================
  // 🕹️ ระบบคุมวิถีปุ่มกดแบ่งตามสถานะหน้าจอปัจจุบัน (currentPage)
  // =======================================================================
  
  if (currentPage == 0) {
    // 🏠 MODE: หน้า HOME หลัก -> แต่ละปุ่มคือทางลัดเปิดวาร์ปเข้าสู่หน้าย่อย
    if (sw1 == 0 && lastSw1 == 1) { currentPage = 1; delay(50); } // ปุ่ม 1 วาร์ปไป Menu
    if (sw2 == 0 && lastSw2 == 1) { currentPage = 2; delay(50); } // ปุ่ม 2 วาร์ปไป Time
    if (sw3 == 0 && lastSw3 == 1) { currentPage = 3; delay(50); } // ปุ่ม 3 วาร์ปไป Manual
    if (sw4 == 0 && lastSw4 == 1) { currentPage = 4; delay(50); } // ปุ่ม 4 วาร์ปไป Log
  } 
  else {
    // 📑 MODE: หน้าเมนูย่อยอื่นๆ (1, 2, 3, 4) -> ปุ่มเปลี่ยนฟังก์ชันเป็นระบบสากลเหมือนกันหมด
    
    // 🌟 SW1: ทำหน้าที่เลื่อนลูกศรลงด้านล่าง
    if (sw1 == 0 && lastSw1 == 1) {
      menuIndex++;
      if (menuIndex > 3) menuIndex = 1; // เลื่อนเลยบรรทัด 3 ให้วนกลับไปบรรทัด 1
      delay(50);
    }
    
    // 🌟 SW2: ทำหน้าที่เลื่อนลูกศรขึ้นด้านบน
    if (sw2 == 0 && lastSw2 == 1) {
      menuIndex--;
      if (menuIndex < 1) menuIndex = 3; // เลื่อนขึ้นเกินบรรทัด 1 ให้วนไปบรรทัด 3
      delay(50);
    }

    // 🌟 SW3: ทำหน้าที่ ENTER (กดยืนยัน หรือ จัดการคำสั่งที่ลูกศรกำลังชี้อยู่)
    if (sw3 == 0 && lastSw3 == 1) {
      // ตัวอย่าง: ถ้าอยู่หน้า Manual (หน้า 3) แล้วเลื่อนลูกศรมาชี้บรรทัด 1 แล้วกดตกลง
      // if (currentPage == 3 && menuIndex == 1) { digitalWrite(PUMP_PIN, HIGH); } 
      delay(50);
    }
    
    // 🌟 SW4: ทำหน้าที่ BACK TO HOME (วาร์ปดีดตัวกลับสู่หน้าโฮม 0 ทันที)
    if (sw4 == 0 && lastSw4 == 1) {
      currentPage = 0; // กลับไปสู่จุดเริ่มต้นหน้าโฮม
      menuIndex = 1;   // รีเซ็ตตำแหน่งลูกศรให้ไปเริ่มต้นที่เมนูแรกเสมอ
      delay(50);
    }
  }

  // -------------------------------------------------------------------------
  // 💾 6. บันทึกสถานะปัจจุบันปุ่มกด เพื่อใช้เทียบขอบขาในลูปรอบถัดไป
  // -------------------------------------------------------------------------
  lastSw1 = sw1;
  lastSw2 = sw2;
  lastSw3 = sw3;
  lastSw4 = sw4;

  // -------------------------------------------------------------------------
  // 📺 7. สั่งคลาสหน้าจอวาด UI แบบเรียลไทม์ส่งตรงไปยังจอฮาร์ดแวร์
  // -------------------------------------------------------------------------
  dMenu.render(currentPage, menuIndex);
}