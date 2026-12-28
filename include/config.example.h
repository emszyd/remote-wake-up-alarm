#pragma once
#include <stdint.h>

//Alarm 
//MAC address: 00:00:00:00:00:00
const uint8_t ALARM_MAC[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

//Remote
//MAC address: 00:00:00:00:00:00
const uint8_t REMOTE_MAC[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

//remote OK button, NEC protocol - turns off alarm
const uint64_t ALARM_OFF_CODE = 0x000000;