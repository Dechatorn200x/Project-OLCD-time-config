#ifndef HARDWARESWITCH_H
#define HARDWARESWITCH_H

#include <Arduino.h>

class hardwareSwitch
{
private:
    int pin;

public:
hardwareSwitch(int _pin);
void begin();
bool isPressed();
};

#endif