# Programming 3 (`243-CD3-HR`) — Smart Authentication System

## 1. Student Information

| Field | Details |
| :--- | :--- |
| **Student Name** | `Gus Lepine` |
| **Course & Semester** | Programming 3 (`243-CD3-HR`) — Fall 2026 |
| **Board & Framework** | ESP32-S3-DevKitC-1 (ESP-IDF in VS Code, C / FreeRTOS) |

---

## 2. Project Overview

*(Write 3–4 concise sentences describing what your system does: 4-digit keypad authentication, RGB LED indicators, shared I²C bus on GPIO 38/37 with MPU-6050 and 5 V LCD1602 using a 2N7000 MOSFET level shifter, and multi-file HAL firmware.)*

`This system uses a 4x4 keypad to enter a 4-digit combination, allowing the user to control access to readings from the mpu6050. Both the MPU-6050 and the LCD1602 both transmit and receive information on the shared I2C bus, using a 2N7000 MOSFET level switcher to regulate the voltage, providing 3.3V to the MPU-6050 and 5V to the LCD1602. An RGB LED provides an indication of the current status of the system and the entire code is organized in a multi-file HAL firmware.`

---

## 3. Hardware Components & GPIO Pinout

Fill in the exact GPIO pins you used on your ESP32-S3-DevKitC-1:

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

Briefly list the `.h` and `.c` files inside your `main/` folder and what each module handles:

- `main/main.c` — `I/O pin initialisation, idle mode, keypad interfacing, password verification, access control to sensor readings.`
- `main/i2c_devices.h / .c` — `I2C initialisation, MPU6050 & LCD1602 setup and read/write`
- `main/io_hal.h / .c` — `Keypad and RGB LED functions for reading keypad and choosing RGB colour. Reset function for entered password.`
- `main/CMakeLists.txt` — Registers all `.c` source files for ESP-IDF compilation.

---

## 5. Circuit Photo

> Upload a clear, well-lit photo of your wired breadboard (showing the ESP32-S3, 2N7000 level shifter, LCD1602, MPU-6050, RGB LED, and Keypad) into an `images/` folder in your repo and update the filename below.

<img width="4000" height="3000" alt="Breadboard Layout" src="https://github.com/user-attachments/assets/0aad1a52-acf5-4b2b-8534-75f44a9341bb" />


---

## 6. Working Project Demo Video

> Record a short **30–60 second** working video showing:
> 1. Power-up prompt on the bright 5 V LCD (RGB Blue = Ready)
> 2. Incorrect PIN (Red LED + LCD `"Access Denied!"`)
> 3. Correct PIN (Green LED + LCD `"Access Granted!"` + MPU-6050 Accel, Gyro, and Temp readings on LCD & Serial Monitor)
> 4. Clean reset back to `"Enter Key Code:"`
>
> **How to add your video:** Either drag-and-drop a short `.mp4` (≤ 10 MB) straight into the GitHub `README.md` editor, OR upload it to your **Cégep OneDrive** (set sharing to *"People in Cégep Heritage College with the link can view"*) / **Unlisted YouTube** and paste the link below:

- **Demo Video Link:** `https://drive.google.com/file/d/1HkzeXjdPYvbKZ2eZa8Gcyyesqabbju59/view`
---

## 7. How to Build & Flash

1. Open this project folder in **VS Code** with the **ESP-IDF Extension**.
2. Set target to **`esp32s3`**.
3. Run **Build**, **Flash**, and **Monitor** (`idf.py build flash monitor`).

---

## 8. Quick Test Summary & Reflection

- **Tests Passed:**

`TC-01 - 2N7000 Level Shifter
SDA_3V3 & SCL_3V3 = 3.73V / SDA_5V & SCL_5V = 4.61V`

`TC-02 - Shared I²C Bus
MPU-6050 responded with 0x69 (connected to 3v3) and LCD displayed clear text when using address 0x27.`

`TC-03 -	Keypad & RGB Check
The keypad can read the correct keys and print them to serial and the RGB LED can cycle through all three colors.`

`TC-04 -	Power-Up & Idle
The RGB is BLUE, the LCD displays “Enter Key Code:” and the serial monitor prints “System running…” to prove non-blocking.`

`TC-05 -	Correct 4-Digit PIN
RGB = GREEN (8 s); LCD shows "Access Granted!" (2s) then Accel (2 s), Gyro (2 s), Temp (2 s); Serial prints matching values; returns to Idle. Some values were changed to speed up the process.`

`TC-06 -	Incorrect 4-Digit PIN
RGB = RED (2 s); LCD shows "Access Denied!"; Serial prints "Access Denied"; buffer clears & returns to Idle (Blue).`

`TC-07 -	Clear Key ('*') & No-Input Idle
LCD shows "Cleared!" (1 s) then resets to "Enter Key Code:"; RGB stays BLUE; Serial prints "System running..." with no false triggers.`

`TC-08	- HAL Build & Repeatability
Compiles cleanly from .h/.c/main.c; every cycle resets cleanly with no freeze or stuck LED/LCD.`

- **Biggest Challenge Solved:** `The libraries that I was trying to use for the LCD screen were not compatible with ESPIDF version 5.2 and/or the legacy I2C driver.	After searching through different libraries on the ESPIDF components registry , I found a different pair of LCD libraries (hd44780 & pcf8574) that work with my current ESPIDF version and legacy driver. These tow work together to interface the LCD with the PCF8574 I2C bus adapter.`
- **Key Takeaway:** `The most important takeaway from this project is that MOSFET level shifters are an essential part of a shared I2C bus, in order to protect the devices on it.`
