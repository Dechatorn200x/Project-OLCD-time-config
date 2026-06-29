#include "showDisplay.h"


showDisplay::showDisplay() : u8g2(U8G2_R2, /* clock=*/52, /* data=*/51, /* cs=*/10, /* reset=*/U8X8_PIN_NONE)
{
}

void showDisplay::begin()
{
  u8g2.begin();

u8g2.firstPage();
    do 
    {
        u8g2.setFont(u8g2_font_6x10_tr);
        u8g2.drawStr(28, 28, "Hello world"); 
    } while ( u8g2.nextPage() );
    delay(2000);

  u8g2.setFont(u8g2_font_6x10_tr);
}

void showDisplay::drawBaseFrame()
{
  u8g2.drawFrame(0, 0, u8g2.getDisplayWidth(), u8g2.getDisplayHeight());
}

void showDisplay::render(int pageNumber, int arrowIndex, float _temp, float _humidity) 
{
  u8g2.firstPage();
  do
  {
    drawBaseFrame();

    switch (pageNumber)
    {
case 0:
    u8g2.setFont(u8g2_font_5x7_tf);  // ฟอนต์ขนาดเล็กจิ๋วสุดคมชัด (กว้าง 5 พิกเซล สูง 7 พิกเซล)

    u8g2.drawStr(4, 10, "TMP:");
    u8g2.setCursor(28, 10);
    u8g2.print(_temp, 1);      // โชว์ทศนิยม 1 ตำแหน่ง เช่น 32.5 C
    u8g2.print("C");

    u8g2.drawStr(70, 10, "HUM:");
    u8g2.setCursor(94, 10);
    u8g2.print(_humidity, 1);   // โชว์ทศนิยม 1 ตำแหน่ง เช่น 65.2 %
    u8g2.print("%");

    // ➖ เส้นคั่นระหว่างส่วนหัวกับเมนูเพื่อความสวยงามเป็นระเบียบ
    u8g2.drawHLine(0, 14, 128); 

    // 📑 --- ส่วนล่าง: เมนูหลัก 4 ปุ่มเ
    u8g2.drawStr(4, 28, "1:MENU     2:TIME");
    u8g2.drawStr(4, 42, "3:MANUAL   4:LOG");
    u8g2.drawStr(4, 58, "Status: System OK"); 
    break;

    case 1://PAGE MANU
      u8g2.drawStr(12, 16, "[ MENU ]");
      u8g2.drawStr(16, 34, "Setting 1");
      u8g2.drawStr(16, 46, "Setting 2");
      u8g2.drawStr(16, 58, "Setting 3");
      if (arrowIndex == 1)
        u8g2.drawStr(4, 34, ">");
      if (arrowIndex == 2)
        u8g2.drawStr(4, 46, ">");
      if (arrowIndex == 3)
        u8g2.drawStr(4, 58, ">");
      break;

    case 2://PAGE TIMESET
      u8g2.drawStr(12, 16, "[ TIME SETTING ]");
      u8g2.drawStr(16, 34, "Set Start Time");
      u8g2.drawStr(16, 46, "Set Stop Time");
      u8g2.drawStr(16, 58, "Set Realtime");
      if (arrowIndex == 1)
        u8g2.drawStr(4, 34, ">");
      if (arrowIndex == 2)
        u8g2.drawStr(4, 46, ">");
      if (arrowIndex == 3)
        u8g2.drawStr(4, 58, ">");
      break;

    case 3://PAGE MANUAL
      u8g2.drawStr(12, 16, "[ MANUAL MODE ]");
      u8g2.drawStr(16, 34, "Pump 1: OFF");
      u8g2.drawStr(16, 46, "Pump 2: OFF");
      u8g2.drawStr(102, 58, "Back");
      if (arrowIndex == 1)
        u8g2.drawStr(4, 34, ">");
      if (arrowIndex == 2)
        u8g2.drawStr(4, 46, ">");
      break;

    case 4:// PAGE LOG
      u8g2.drawStr(12, 16, "[ SYSTEM LOG ]");
      u8g2.drawStr(16, 34, "Log 1: Water Low");
      u8g2.drawStr(16, 46, "Log 2: Pump Active");
      if (arrowIndex == 1)
        u8g2.drawStr(4, 34, ">");
      if (arrowIndex == 2)
        u8g2.drawStr(4, 46, ">");

      break;

    case 5://save
      u8g2.drawStr(16, 32, "  SAVED STATUS  ");
      u8g2.drawStr(12, 48, ">> SUCCESS! <<");
      break;
    }

  } while (u8g2.nextPage());
}