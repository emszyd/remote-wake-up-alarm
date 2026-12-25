#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>


RTC_DS3231 rtc;
const int BUZZER_PIN = 25;

void setup(){
    pinMode(BUZZER_PIN, OUTPUT); 
    Serial.begin(115200); //opens connection btw board and computer at speed of monitor
    Wire.begin();
    if(!rtc.begin()){
        Serial.printf("Couldn't find RTC");
        while(true);
    }

    if (rtc.lostPower()){
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    
}

void loop(){
    digitalWrite(BUZZER_PIN, HIGH); //turns buzzer on at 3.3V
    delay(500); // wait half a second before off
    digitalWrite(BUZZER_PIN, LOW); //turns buzzer off
    delay(1000); // wait 1 second
    DateTime now = rtc.now();
    Serial.printf("%02d:%02d:%02d\n", now.hour(), now.minute(), now.second());
    delay(1000);

}
