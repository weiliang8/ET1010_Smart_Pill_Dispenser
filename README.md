Built for **ET1010: Microcontroller Applications**, AY2021/2022 Semester 1, Singapore Polytechnic

# Smart Pill Dispenser

A microcontroller-based pill dispenser that reminds elderly users to take their medication and alerts a caregiver on Telegram when a dose is missed

## Problem

Elderly people with several chronic conditions often take many medicines. They may forget a dose, or take the wrong amount or the wrong tablet. Our dispenser releases one pill at a set interval and lets a caregiver know if it is left uncollected

## Features

- Timed dispensing, set up on a 4x4 keypad
- LCD showing the time, next dose and pills left
- LED and buzzer alert when a pill is due
- Infrared sensor to detect pill collection
- Telegram alerts for missed doses, low stock and an empty cartridge
- Dispensing works without internet (Wi-Fi is only needed for alerts)

## System Overview

![Block diagram](images/block-diagram.jpg)

Microntroller PIC18F4550 is the main microcontroller and runs the dispenser

- Language used: C

NodeMCU ESP8266 handles the Telegram alerts because it has built-in Wi-Fi

- Language used: C++


## Hardware

| Component | Qty |
|---|---|
| Microcontroller PIC18F4550 | 1 |
| NodeMCU Amica ESP8266 | 1 |
| 4x4 keypad | 1 |
| Alphanumeric LCD | 1 |
| HS-422 servo | 2 |
| FS90R continuous rotation servo | 1 |
| Infrared sensor | 1 |
| Push button | 1 |
| Mini buzzer | 1 |
| Red LED | 1 |

### Pin Connections (PIC18F4550)

| Pin | Connected to |
|---|---|
| RA0 | Push button (refill / stop alarm) |
| RA1 | LED |
| RA4 | Infrared sensor (low when triggered) |
| RA5 | Buzzer |
| RB0-RB3 | Keypad encoder data |
| RB5 | Keypad encoder data available |
| RC0 | Carousel servo |
| RC1 | Top hatch servo |
| RC2 | Bottom hatch servo |
| RC6 | ESP8266 GPIO14 (D5) |
| RC7 | ESP8266 GPIO12 (D6) |
| RD0-RD3 | LCD data (4-bit mode) |
| RD4 / RD5 / RD6 | LCD EN / WR / RS |

## Telegram Alerts  

| Event | RC6 | RC7 | Message |
|---|---|---|---|
| Dose missed | 0 | 1 | Medicine not taken |
| 2 pills left | 1 | 0 | Pill is running low |
| Cartridge empty | 1 | 1 | The pill cartridge is empty, please refill pill now |

PIC18F4550 triggers each alert by sending it a code using 2-bit parallel GPIO signalling (one-way, from RC6 and RC7).

![LCD showing the reminder](images/telegram-alert-trigger.jpg)



## How It Works

1. **Refill:** the top hatch opens. Load 4 pills, press button for pill carousel turn into new slot after each one.
![LCD showing the reminder](images/refill-pill.gif)

2. **Set time:** enter the current time as `hhmmss` (24-hour).
![Set up time](images/setup-time.gif)

3. **Set interval:** enter the time between doses as `hhmmss`.
![Set up interval](images/setup-pill-dispense-interval.gif)

4. **Dispense:** when a dose is due, the carousel turns, the bottom hatch opens, and the LED and buzzer switch on.
![Dispense](images/dispense.gif)


5. **Collect:** the infrared sensor or button ends the alert. After 10 seconds without either, the dose is marked as not taken.  
   ![Collect](images/collect-pill.gif)

6. **Repeat:** the next dose is scheduled one interval later.
 When the cartridge is empty, press the button to refill.

    ![LCD showing the reminder](images/alert.gif)

7. **Telegram alert:** the caregiver gets a Telegram message when a dose is missed, pills running low, or the cartridge is empty.

    ![Telegram alert messages](images/telegram-alert.gif)


## Repository Structure

```
Main_Microcontroller_Program/        MPLAB X project for the PIC18F4550
  mapp_project_latest_v9.X/
    newmain.c                        Main program
    lcd_utilities.c                  LCD driver
    keypad_utilities.c               Keypad input
    delays_utilities.c               Delay functions
Telegram_notification_script_for_esp/
  TelexEsp/TelexEsp.ino              ESP8266 Telegram Alert Program
images/                              README images
```

## Getting Started

### PIC18F4550

1. Open `mapp_project_latest_v9.X` in MPLAB X IDE
2. Select the XC8 compiler (the project was set up with v1.35)
3. Check the configuration bits for your board. The source does not set them, and the timing assumes a 48 MHz clock
4. Build and program the board

### ESP8266

1. In Arduino IDE, install the ESP8266 board package
2. Install the `UniversalTelegramBot` and `ArduinoJson` libraries
3. Create a bot with Telegram's BotFather and get your chat ID
4. In `TelexEsp.ino`, fill in your Wi-Fi name, password, bot token and chat ID. Do not commit these
5. Upload the sketch. The bot sends "Bot started up" once connected

Connect the two boards with a common ground

## Design

### Concept Sketch

![Concept sketch](images/concept-sketch.jpg)

### 3D Design

![3D design of the pill cartridge](images/3d-design.gif)

## My Contribution

Built in a team of 3. I worked on the main program:

- Developed the main program flow, from refill and keypad setup to timed dispensing, pill collection and missed-dose alerts
- Programmed a real-time clock using a 1-second Timer0 interrupt, which keeps time while the main program handles dispensing and schedules the next dose
- Integrated my teammates' subsystems into the main program: servo motors, infrared sensor, buzzer and Telegram alerts
