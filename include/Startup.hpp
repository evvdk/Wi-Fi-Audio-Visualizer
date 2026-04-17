#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include "Pin.hpp"

Pin led(2);

void InitSerial(){ 
    Serial.begin(115200);
    while (!Serial);
    Serial.println("Serial is online");
}

void InitWiFi(const char* ssid, const char* password){
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    Serial.printf("Connecting to %s via WiFi", ssid);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        led.toggle();
    }
    led.on();
    Serial.println();
    Serial.println("WiFi is online");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
}

void InitAP(const char* apssid) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(apssid);
    IPAddress myIP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(myIP);

    Serial.println("AP is online");
}