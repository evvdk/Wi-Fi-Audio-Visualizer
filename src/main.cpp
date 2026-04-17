#include "Startup.hpp"
#include "PinPWM.hpp"
#include <WiFi.h>
#include <WiFiUdp.h>
#include <driver/i2s.h>

const char* ssid = "ESP";
const char* password = "11151972";
const int localPort = 1234;

struct SimpleFilter {
    float a0, a1, b1;
    float z1 = 0;

    float process(float in) {
        float out = in * a0 + z1;
        z1 = in * a1 - out * b1;
        return out;
    }
};

SimpleFilter low;
SimpleFilter high;

struct BandResult {
    float low;
    float mid;
    float high;
    float maxValue;
};

void initFilters(float sampleRate)
{
    float fLow  = 200.0;
    float fHigh = 4000.0;

    float wLow  = 2 * PI * fLow  / sampleRate;
    float wHigh = 2 * PI * fHigh / sampleRate;

    low.a0 = wLow;
    low.a1 = 0;
    low.b1 = wLow - 1;

    high.a0 = 1 - wHigh;
    high.a1 = -(1 - wHigh);
    high.b1 = -(1 - wHigh);
}

BandResult processAudioBands(int16_t* buf, int len, float gain)
{
    BandResult result = {0,0,0,0};

    for(int i = 0; i < len/2; i++)
    {
        float s = buf[i] * gain;

        if(s > 32767)  s = 32767;
        if(s < -32768) s = -32768;

        float sample = s / 32767.f;

        float lowBand  = low.process(sample);
        float highBand = high.process(sample);
        float midBand  = sample - lowBand - highBand;

        result.low  = max(result.low,  fabs(lowBand));
        result.mid  = max(result.mid,  fabs(midBand));
        result.high = max(result.high, fabs(highBand));

        result.maxValue = max(result.maxValue, fabs(sample));
    }

    return result;
}

WiFiUDP udp;
PinPWM red(14);
PinPWM yellow(27);
PinPWM green(16);

void setup() {
  InitSerial();
  InitAP(ssid);
  udp.begin(localPort);
  initFilters(44100.0f);
}

void loop() {
  int packetSize = udp.parsePacket();
  if(packetSize) {
    int16_t buffer[512];
    int len = udp.read((uint8_t*)buffer, sizeof(buffer));

    BandResult r = processAudioBands(buffer, len, 1.0f);
    red.updateLED(r.high);
    yellow.updateLED(r.mid);
    green.updateLED(r.low);
  }
}