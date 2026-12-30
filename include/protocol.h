#pragma once
#include <stdint.h>

enum MessageType : uint8_t {
    MSG_ALARM_OFF = 1,   // remote → alarm: "turn off"
    MSG_ACK       = 2    // alarm → remote: "received" (used later)
};

struct AlarmMessage {
    uint8_t type;        // one of the MessageType values
};