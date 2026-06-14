#include <Arduino.h>
#include <Pin.h>
#include <TimerOne.h>



// Interrupt Routine)
volatile bool checkTimeFlag = false;
void timerIsr()
{
  checkTimeFlag = true; // ชูธงขึ้นมาว่าครบ 1 วินาทีแล้วนะ
}

struct DateTime
{
  byte second ;
  byte minute ;
  byte hour ;
  byte dayOfWeek ;
  byte dayOfMonth ;
  byte month ;
  byte year ;
};

//calculation bit
byte decToBcd(byte val) { return ((val / 10 * 16) + (val % 10));}
byte bcdToDec(byte val){return ((val / 16 * 10) + (val % 16));}

// date and time from the DS1307 + OLED
void getDateDs1307()
{

  DateTime now;
  Wire.beginTransmission(DS1307_I2C_ADDRESS);
  Wire.write(0);
  Wire.endTransmission();

 
  if (Wire.requestFrom(DS1307_I2C_ADDRESS, 7)== 7){
  now.second      = bcdToDec(Wire.read() & 0x7F);
  now.minute      = bcdToDec(Wire.read());
  now.hour        = bcdToDec(Wire.read() & 0x3F);
  now.dayOfWeek   = bcdToDec(Wire.read());
  now.dayOfMonth  = bcdToDec(Wire.read());
  now.month       = bcdToDec(Wire.read());
  now.year        = bcdToDec(Wire.read());
  }
  else{ Serial.print("Error: Failed to read RTC data!");}


  // Print the time 
  OLED.clearDisplay();             // Clear
  OLED.setTextColor(WHITE, BLACK); // White text/ black bg
 
  OLED.setCursor(30, 30);             // Position X, Y
  OLED.setTextSize(1);                // Size
  char DateString[10];
  sprintf(DateString, "%02u/%02u/%04u \0", now.dayOfMonth, now.month, 2000 + now.year);
  OLED.print(DateString);         

  OLED.setCursor(30, 40);             // Position X, Y
  OLED.setTextSize(1);                 // Size  
  char TimeString[10];
  sprintf(TimeString, "%02u:%02u:%02u \0", now.hour, now.minute, now.second);
  OLED.print(TimeString);         
  
}

void setup()
{
  Serial.begin(9600);
  Wire.begin();

  if (!OLED.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  { // สั่งให้จอ OLED เริ่มทำงานที่ Address 0x3C
    Serial.println("SSD1306 allocation failed");
  }
  else
  {
    Serial.println("OLED Start Working !!!");
  }

// --- สิ่งที่ต้องเพิ่มสำหรับ Timer1 ---
  Timer1.initialize(1000000);         // Time fig 1,000,000 Us (= 1 Sec)
  Timer1.attachInterrupt(timerIsr);   // Time ISR


}

void loop()
{
// Check Timer1 
  if (checkTimeFlag == true)
  {
    getDateDs1307();      // RTC data Time & Date
    OLED.display();       // Show OLED
    
    checkTimeFlag = false;
  }
}