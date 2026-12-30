# Build Log

## 2026-12-15 — Initial repo and environment setup

**Goal:** Set up the development environment and project structure.

**What I did:**
- Created the GitHub repo and cloned it locally
- Set up PlatformIO in VS Code (C++ / Arduino framework)
- Created the folder structure: separate source folders for the alarm unit,
  remote unit, and tools, with one PlatformIO environment for each

**Decisions:**
- Chose C++ with PlatformIO over MicroPython because I wanted to practice embedded programming and a compiled language. 
- - Haven't used C++ in awhile and want a refresher
- Moved the repo out of OneDrive because syncing can lock files that Git and PlatformIO need to write to

**Problems and fixes:**
- Accidentally cloned into a nested folder; moved the inner repo out
  and verified with `git status`


## 2026-12-23

**Goal** : Upload MAC address reader to both boards

**What I did:** 
- updated the tools_main file to get the MAC Addresses
- plugged in alarm and remote esp32 boards
- downloaded universal driver for esp board support
- uploaded programs to boards
- retrieved mac addresses
- updated config.h
 
**Problems & Fixes:**
- There was a write timeout error during first upload attempt. 
- I checked Device Manager to see which port it was using and if I had a driver for it.
- After unplugging and replugging to find the port, I saw the error for the driver.
- I downloaded the universal driver and retried the upload.

## 2026-12-25

**Goal** : Connect RTC and ensure clock is accurate and works through power-loss

**What I did**:
- set up rtc on the breadboard
- - Wire color log:
    - Red = Power
    - Black = Ground (GND)
    - Yellow = SCA data
    - Green = SCL data
    - White = buzzer -> d25
- programmed rtc on alarm_main
- Power-loss test: unplugged for ~1 min, time remained correct on reconnect. The DS3231's backup battery keeps time without USB power."

## 2026-12-28

**goal**: Make the alarm beep at a specific time using the RTC. 

**What I did** :
- created state variables to track the time since the alarm started for duration and timeout
- - changed delay() to millis() because delay would block the program for the time specified but since the board has to continously check for the remote signal while beeping, the program cannot stop. millis() reads the boards' timer and decides whether it needs to turn on or off and whether timeout has passed
- updated loop() to check if the alarm is ringing, what the time is, and update the buzzer based on time as necessary

## 2026-12-30

**goal**: have the alarm unit receive messages from the remote unit using ESP_NOW

- added wifi functions via esp_now to both the alarm unit and remote units
- peer setup in the remote unit file to send messages from the remote
- included error checks


**troubleshooting & fixes**:
- switched lib_ldf_mode from deep+ to deep so that it doesn't skip the Network library which PlatformIO can't evaluate at the conditional checking stage

- initial tests failed because the callback was written but never registered with esp_now_register_recv_cb so messages arrived but were silently ignored
-- narrowed the problem down by checking MAC address first, ruling it out and leaving the receiving code as the problem