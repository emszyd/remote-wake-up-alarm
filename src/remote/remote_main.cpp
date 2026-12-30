#include <Arduino.h>
#include <IRremoteESP8266.h> //main library for IR
#include <IRrecv.h> // receiving & decoding
#include <IRutils.h> // helper for printing results
#include "config.h"
#include <WiFi.h>
#include <esp_now.h>
#include "protocol.h"



const uint16_t IR_PIN = 23; //esp board pin connected to receiver
IRrecv irrecv(IR_PIN); //tells receiver object which pin to watch
decode_results results; //empty container. library fills info about button press


//called by esp-Now when a message arrives
void onDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len){
    if (len != sizeof(AlarmMessage)){
        return;
    }

    AlarmMessage msg;
    memcpy(&msg, data, sizeof(msg));

    if (msg.type == MSG_ALARM_OFF) {
        Serial.println("Received OFF message");
    }

}

void setup() {
    Serial.begin(115200);
    irrecv.enableIRIn(); //turns on receiver for input
    WiFi.mode(WIFI_STA);
    if (esp_now_init() != ESP_OK){
        Serial.println("Error: ESP_now initialization failed");
        while (true);
        
    }
    esp_now_register_recv_cb(onDataRecv);
    esp_now_peer_info_t peer = {}; //peers settings start zeroed
    memcpy(peer.peer_addr, ALARM_MAC, 6); //copy mac address in
    peer.channel = 0;
    peer.encrypt = false;
    if (esp_now_add_peer(&peer) != ESP_OK){
        Serial.println("failed to add peer");
    }

}

void loop(){
    if(irrecv.decode(&results)){  //true when a full is signal received and decoded
        Serial.println(resultToHumanReadableBasic(&results)); //prints readable protocol and code
        if (results.value == ALARM_OFF_CODE){
            Serial.println("OFF button pressed!");
            AlarmMessage msg;
            msg.type = MSG_ALARM_OFF;
            esp_err_t result = esp_now_send(ALARM_MAC, (uint8_t *)&msg, sizeof(msg));
            if (result == ESP_OK){
                Serial.println("message handed to wifi radio");
            } else{
                Serial.println("Send failed");
            }
        }
        irrecv.resume(); //preps the receiver for the next button press
    }
}