#include <Arduino.h>
#include <IRremoteESP8266.h> //main library for IR
#include <IRrecv.h> // receiving & decoding
#include <IRutils.h> // helper for printing results
#include "config.h"


const uint16_t IR_PIN = 23; //esp board pin connected to receiver
IRrecv irrecv(IR_PIN); //tells receiver object which pin to watch
decode_results results; //empty container. library fills info about button press


void setup() {
    Serial.begin(115200);
    irrecv.enableIRIn(); //turns on receiver for input
}

void loop(){
    if(irrecv.decode(&results)){  //true wehn a full is signal received and decoded
        Serial.println(resultToHumanReadableBasic(&results)); //prints readable protocol and code
        if (results.value == ALARM_OFF_CODE){
            Serial.println("OFF button pressed!");
        }
        irrecv.resume(); //preps the receiver for the next button press
    }
}