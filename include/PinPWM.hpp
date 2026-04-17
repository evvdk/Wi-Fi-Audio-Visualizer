#pragma once
#include <Arduino.h>

class PinPWM {
    private:
        int pin;
        int pwmChannel = 0;
        int freq = 5000;
        int resolution = 10;
    public:
        PinPWM(int pin);
        void updateLED(float value);
};

PinPWM::PinPWM(int pin) {
    this->pin = pin;
    ledcSetup(pwmChannel, freq, resolution);
    ledcAttachPin(pin, pwmChannel);
}

void PinPWM::updateLED(float value) {
  value = constrain(value, 0.0, 1.0);
  int duty = (int)(value * ((1 << resolution) - 1));
  ledcWrite(pwmChannel, duty);
}

