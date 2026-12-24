#include <Arduino.h>

const int BUZZER_PIN = 25;

void setup(){
    pinMode(BUZZER_PIN, OUTPUT);
}

void loop(){
    digitalWrite(BUZZER_PIN, HIGH); //turns buzzer on at 3.3V
    delay(500); // wait half a second before off
    digitalWrite(BUZZER_PIN, LOW); //turns buzzer off
    delay(1000); // wait 1 second
}