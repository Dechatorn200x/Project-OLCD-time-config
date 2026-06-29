#ifndef SHOWDISPLAY_H
#define SHOWDISPLAY_H

#include <Arduino.h>
#include <U8g2lib.h>


class showDisplay
{
private:
    U8G2_ST7920_128X64_F_SW_SPI u8g2;

public:
    showDisplay();

void begin();
    void drawBaseFrame();
    void render(int pageNumber, int arrowIndex, float temp, float humidity);
};

#endif