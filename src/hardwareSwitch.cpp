#include "hardwareSwitch.h"

hardwareSwitch::hardwareSwitch(int _pin){
    pin = _pin;
}


void hardwareSwitch::begin(){
    pinMode( pin, INPUT_PULLUP);
}

bool hardwareSwitch::isPressed() {
    if (digitalRead(pin) == LOW) {
        return true;  
    } 
    else {
        return false; 
}
}