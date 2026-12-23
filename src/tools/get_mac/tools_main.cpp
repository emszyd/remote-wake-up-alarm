#include <Arduino.h> //loads arduino framework
#include <WiFi.h> //loads ESP32's wireless functions


void setup() {
    //runs once at power on, preps the board
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);
    delay(500);
}

void loop() {
    //runs repeatedly forever after setup, tells the monitor the mac address
    Serial.print("MAC address: ");
    Serial.println(WiFi.macAddress());
    delay(2000);
}