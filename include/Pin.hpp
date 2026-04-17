#pragma once
#include <Arduino.h>

class Pin {
    private:
        int pin;
        bool isOn;
    public:
        Pin(int pin);
        void on();
        void off();
        void toggle();
};

Pin::Pin(int pin) {
    pinMode(pin, OUTPUT);
    this->pin = pin;
    this->isOn = false;
}

void Pin::off() {
    digitalWrite(pin, LOW);
    isOn = false;
}

void Pin::on() {
    digitalWrite(pin, HIGH);
    isOn=true;
}

void Pin::toggle() {
    if(isOn) off();
    else on();
}

