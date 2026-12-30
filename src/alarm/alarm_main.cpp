#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>
#include <WiFi.h>
#include <esp_now.h>
#include "protocol.h"

const int ALARM_HOUR = 15;
const int ALARM_MIN = 34;
const unsigned long int ALARM_TIMEOUT = 30000; //how long the alarm rings until timeout 
int lastPrintedSecond = -1;

bool alarmRinging = false; //stores whether alarm is ringing right now
unsigned long alarmStartMs = 0; //stores milisecond value when alarm started
int lastAlarmDay = -1; //stores day of the month the alarm last went off. prevents same day re-ringing. -1 = never

RTC_DS3231 rtc;
const int BUZZER_PIN = 25;

volatile bool offRequested = false; //flag handled in loop(). volatile for unexpected changes in variable

//callback: called by esp-Now when a message arrives
void onDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len){
    if (len != sizeof(AlarmMessage)){
        return;
    }

    AlarmMessage msg;
    memcpy(&msg, data, sizeof(msg));

    if (msg.type == MSG_ALARM_OFF) {
        Serial.println("Received OFF message");
        offRequested = true;
    }

}

void setup(){
    pinMode(BUZZER_PIN, OUTPUT); 
    Serial.begin(115200); //opens connection btw board and computer at speed of monitor
    Wire.begin();
    if(!rtc.begin()){
        Serial.println("Couldn't find RTC");
        while(true);
    }

    if (rtc.lostPower()){
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    WiFi.mode(WIFI_STA);
    delay(500);   // give the wireless chip time to start before reading the MAC
    Serial.print("This board's MAC: ");
    Serial.println(WiFi.macAddress());

    if (esp_now_init() != ESP_OK){
        Serial.println("Error: ESP_now initialization failed");
        while (true);
        
    }
    esp_now_register_recv_cb(onDataRecv);  // tells ESP-NOW to call onDataRecv when a message arrives
    
}


void loop(){
    DateTime now = rtc.now();
    if (!alarmRinging &&  now.hour() == ALARM_HOUR && now.minute() == ALARM_MIN && (now.day() != lastAlarmDay)){
        
        alarmRinging = true;
        alarmStartMs = millis();
        lastAlarmDay = now.day();
        Serial.println("Alarm!");
    }

    if (offRequested){
        offRequested = false;
        if(alarmRinging){
            alarmRinging = false;
            digitalWrite(BUZZER_PIN, LOW);
            Serial.println("Alarm stopped by remote");
        }
    }

    if(alarmRinging){
        digitalWrite(BUZZER_PIN, (millis()/500)%2 ? HIGH : LOW);
        if (millis() - alarmStartMs > ALARM_TIMEOUT){
            alarmRinging = false;
            digitalWrite(BUZZER_PIN, LOW);
            Serial.println("Alarm Timed Out");
        }
    }

    if (now.second() != lastPrintedSecond){
        Serial.printf("%02d:%02d:%02d\n", now.hour(), now.minute(), now.second());
        lastPrintedSecond = now.second();
    }

}
