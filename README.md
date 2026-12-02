# Smart Tool Management Berbasis RFID & ESP32

An RFID-based electronic lock for a tool drawer in a laboratory or workshop. A registered RFID card opens the lock, and the transaction is sent over Wi-Fi to a web dashboard that shows the access history.

Group coursework project (5 members) for RFID Technology, Automation Engineering Technology, Faculty of Engineering, Universitas Negeri Jakarta, 2026.


## Overview

| | |
|---|---|
| **Objective** | Restrict access to a tool drawer electronically and record who opened it |
| **Type** | Group project (5 members) |
| **Status** | Prototype built and tested (results below) |

## How it works

1. The user taps an RFID card on the **RC522** reader (13.56 MHz, SPI).
2. The **ESP32** reads the card UID and compares it with the registered list.
3. **Registered card:** the servo turns from 0° (locked) to 180° (open), then returns to 0°. The ESP32 sends the transaction (time, name, UID) to the server by HTTP POST over Wi-Fi.
4. **Unregistered card:** the servo stays locked at 0°, and nothing is sent or saved.
5. A 16x2 LCD (PCF8574 I2C backpack) and a buzzer give feedback at the device.
6. A **PHP + MySQL** web dashboard shows the current device state (status, user, UID, servo) and the latest access history, refreshing automatically without reloading the page.

## Test results (from the project report)

| Test scenario | Servo response | Data sent to server |
|---|---|---|
| Registered card (Technician A) | Turns 180° (open) | Success (log saved) |
| Unregistered card | Stays at 0° (locked) | Failed / rejected |
| Registered card (Technician B) | Turns 180° (open) | Success (log saved) |

## Design and prototype

**Circuit schematic (Wokwi)**

![Wokwi schematic](images/schematic-wokwi.png)

**System flowchart**

![System flowchart](images/flowchart.png)

**Prototype**

![Prototype](images/prototype.png)

**Web monitoring test**

| | |
|---|---|
| ![Web test 1](images/web-test-1.png) | ![Web test 2](images/web-test-2.png) |

## Hardware

- ESP32 NodeMCU
- RFID reader RC522 + RFID cards/tags
- Servo motor MG90S / SG90 (electronic lock)
- LCD 16x2 with PCF8574 I2C backpack
- Buzzer

## Software

- Arduino IDE: MFRC522, ESP32Servo, LiquidCrystal_I2C libraries
- PHP and MySQL (web server and database)
- Wokwi (circuit simulation)

## Setup

1. Import `database/schema.sql` into MySQL.
2. Copy `web/config.example.php` to `web/config.php` and enter your database details.
3. Put the `web` folder in your web server directory (for example `htdocs/smart-tool`).
4. In `firmware/smart_tool_management.ino`, set your Wi-Fi name and password, the server address, and your own card UIDs (tap a card and read the UID in the Serial Monitor).
5. Check the pin numbers and LCD address in the code against your own wiring. They are marked as assumptions in the file.
6. Upload to the ESP32 and open `http://<server-address>/smart-tool/`.

## Project structure

```
firmware/   ESP32 code
web/        save_log.php (receiver), data.php (JSON feed), index.php (dashboard)
database/   MySQL schema
images/     schematic, flowchart, prototype, web test photos
```

## My contribution

As a member of a five-person team, I contributed to the design, implementation and testing of the system:

- **ESP32 access-control firmware:** Developed the ESP32 program that reads RFID card UIDs from the RC522 module over SPI, validates them against the list of registered cards, and controls the servo lock accordingly.
- **Web monitoring system:** Built the PHP and MySQL backend that receives access data from the ESP32 over HTTP POST, and the dashboard that displays the current device state and the latest access history.
- **Circuit simulation:** Designed and simulated the circuit in Wokwi to verify the connections between the ESP32, RC522 reader and servo before building the physical prototype.
- **System testing:** Tested the system with registered and unregistered cards, checking the servo response and whether the data was stored on the server.

**Skills applied:** ESP32 / Arduino C++, SPI and I2C communication, PHP, MySQL, HTTP POST, circuit simulation in Wokwi.

## Possible improvements (from the report)

- Automatic tool return recording
- Notifications for late returns
- Database security and user authentication with different access rights
- Richer web monitoring (usage reports and statistics)
- Door or weight sensors to confirm that a tool was actually taken or returned
