# Programming 3 (`243-CD3-HR`) — Smart Authentication System

## 1. Student Information

| Field | Details |
| :--- | :--- |
| **Student Name** | `Gus Lepine` |
| **Course & Semester** | Programming 3 (`243-CD3-HR`) — Fall 2026 |
| **Board & Framework** | ESP32-S3-DevKitC-1 (ESP-IDF in VS Code, C / FreeRTOS) |

---

## 2. Project Overview

`This system uses a 4x4 keypad to enter a 4-digit combination, allowing the user to control access to readings from the mpu6050. Both the MPU-6050 and the LCD1602 both transmit and receive information on the shared I2C bus, using a 2N7000 MOSFET level switcher to regulate the voltage, providing 3.3V to the MPU-6050 and 5V to the LCD1602. An RGB LED provides an indication of the current status of the system and the entire code is organized in a multi-file HAL firmware.`

---

## 3. Hardware Components & GPIO Pinout

| Component | Pin / Signal | ESP32-S3 GPIO | Power / Notes |
| :--- | :--- | :--- | :--- |
| **Shared I²C Bus** | SDA (3.3 V side) | `GPIO 38` | Shared by MPU-6050 (`0x68`) & 2N7000 Level Shifter (`SDA_3V3`) |
| **Shared I²C Bus** | SCL (3.3 V side) | `GPIO 37` | Shared by MPU-6050 (`0x68`) & 2N7000 Level Shifter (`SCL_3V3`) |
| **MPU-6050 (I²C)** | VCC / GND | — | `3.3 V` / `GND` (Address: `0x68`, AD0 → GND) |
| **LCD1602 (I²C)** | VCC / GND / SDA_5V / SCL_5V | via 2N7000 | `5 V` / `GND` (Address: `0x27`) |
| **2N7000 Level Shifter** | 2× 2N7000 + 4× 10 kΩ | `GPIO 38 / 37` | Gate → `3.3 V`, Source → `3.3 V` side, Drain → `5 V` side |
| **RGB LED** | Red | `GPIO 4` | 220–330 Ω resistor (`Common Anode`) |
| **RGB LED** | Green | `GPIO 6` | 220–330 Ω resistor |
| **RGB LED** | Blue | `GPIO 7` | 220–330 Ω resistor |
| **4×4 Keypad** | Row 1 – Row 4 | `GPIO 15, 16, 17, 18` |  |
| **4×4 Keypad** | Col 1 – Col 4 | `GPIO 11, 12, 13, 14` | `Set to internal pullup` |

---

## 4. Firmware Architecture (Multi-File HAL)

- `main/main.c` — `I/O pin initialisation, idle mode, keypad interfacing, password verification, access control to sensor readings.`
- `main/i2c_devices.h / .c` — `I2C initialisation, MPU6050 & LCD1602 setup and read/write`
- `main/io_hal.h / .c` — `Keypad and RGB LED functions for reading keypad and choosing RGB colour. Reset function for entered password.`
- `main/CMakeLists.txt` — Registers all `.c` source files for ESP-IDF compilation.

---

## 5. Circuit Photo

<img width="2760" height="2854" alt="AdobeExpressPhotos_a3bf4c27e65b48ce8d16b1b7c5090473_CopyEdited" src="https://github.com/user-attachments/assets/5bdfb70c-b677-4a05-806d-35eae73170af" />




---

## 6. Working Project Demo Video

- **Demo Video Link:** `https://drive.google.com/file/d/1HkzeXjdPYvbKZ2eZa8Gcyyesqabbju59/view`
---

## 7. How to Build & Flash

1. Open this project folder in **VS Code** with the **ESP-IDF Extension**.
2. Set target to **`esp32s3`**.
3. Run **Build**, **Flash**, and **Monitor** (`idf.py build flash monitor`).

---

## 8. Quick Test Summary & Reflection

- **Tests Passed:**

`TC-01 -  N7000 Level Shifter
SDA_3V3 & SCL_3V3 = 3.73V / SDA_5V & SCL_5V = 4.61V`

`TC-02 -  Shared I²C Bus
MPU-6050 responded with 0x69 (connected to 3v3) and LCD displayed clear text when using address 0x27.`

`TC-03 -  Keypad & RGB Check
The keypad can read the correct keys and print them to serial and the RGB LED can cycle through all three colors.`

`TC-04 -  Power-Up & Idle
The RGB is BLUE, the LCD displays “Enter Key Code:” and the serial monitor prints “System running…” to prove non-blocking.`

`TC-05 -  Correct 4-Digit PIN
RGB = GREEN (8 s); LCD shows "Access Granted!" (2s) then Accel (2 s), Gyro (2 s), Temp (2 s); Serial prints matching values; returns to Idle. Some values were changed to speed up the process.`

`TC-06 -  Incorrect 4-Digit PIN
RGB = RED (2 s); LCD shows "Access Denied!"; Serial prints "Access Denied"; buffer clears & returns to Idle (Blue).`

`TC-07 -  Clear Key ('*') & No-Input Idle
LCD shows "Cleared!" (1 s) then resets to "Enter Key Code:"; RGB stays BLUE; Serial prints "System running..." with no false triggers.`

`TC-08 -  HAL Build & Repeatability
Compiles cleanly from .h/.c/main.c; every cycle resets cleanly with no freeze or stuck LED/LCD.`

- **Biggest Challenge Solved:** `The libraries that I was trying to use for the LCD screen were not compatible with ESPIDF version 5.2 and/or the legacy I2C driver. After searching through different libraries on the ESPIDF components registry , I found a different pair of LCD libraries (hd44780 & pcf8574) that work with my current ESPIDF version and legacy driver. These tow work together to interface the LCD with the PCF8574 I2C bus adapter.`
- **Key Takeaway:** `The most important takeaway from this project is that MOSFET level shifters are an essential part of a shared I2C bus, in order to protect the devices on it.`
