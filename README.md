# ESP32 Wi-Fi LED Control System

A simple IoT project where an ESP32 creates its own Wi-Fi network and hosts a web dashboard. Any phone or laptop can connect to it and switch an LED on or off from a browser, with no internet or router needed.

## Demo
- [Watch the demo video](PROJECTESP32.mp4)
- [Project certificate](CERTIFICATE.jpg)

## Overview
I built this project to learn the basics of IoT and embedded systems: running an ESP32 as a Wi-Fi access point, hosting a web server on a microcontroller, and controlling a GPIO pin over HTTP.

## Features
- ESP32 runs as a Wi-Fi Access Point (network name: `AIMLA`)
- Web dashboard hosted directly on the ESP32
- POWER ON and POWER OFF buttons to control the LED
- Live status display (LED state, device status, power level bar)
- Dashboard refreshes its status automatically every 3 seconds
- Responsive design that works on both mobile and desktop

## Hardware Required
- ESP32 development board
- LED (the onboard LED on GPIO 2 can be used)
- 220 ohm resistor, breadboard and jumper wires (if using an external LED)

## Software Required
- Arduino IDE
- ESP32 board package for Arduino IDE
- Libraries: `WiFi.h` and `WebServer.h` (included with the ESP32 package)

## Pin Connection
| ESP32 Pin | Connected To |
|-----------|--------------|
| GPIO 2    | LED (through a 220 ohm resistor) |
| GND       | LED negative leg |

## How It Works
1. The ESP32 starts its own Wi-Fi network named `AIMLA`.
2. A phone or laptop connects to that network.
3. Opening `192.168.4.1` in a browser loads the dashboard from the ESP32.
4. Pressing POWER ON or POWER OFF sends a request to `/on` or `/off`.
5. The ESP32 changes the LED on GPIO 2 and replies with the new state.
6. The dashboard updates, and checks `/status` every 3 seconds to stay in sync.

## How to Run
1. Install the Arduino IDE and add ESP32 board support.
2. Open `ESP32.ino`.
3. Select your ESP32 board and the correct COM port.
4. Click **Upload**.
5. Open the Serial Monitor at 115200 baud and check that the IP address is printed.
6. On your phone or laptop, connect to Wi-Fi network `AIMLA` (password: `12345678`).
7. Open `http://192.168.4.1` in a browser and control the LED.

## Future Improvements
- Control multiple LEDs or relays
- Add a temperature or humidity sensor to the dashboard
- Add PWM brightness control
- Let the ESP32 join a home Wi-Fi network as well
- Add password protection to the dashboard

## Author
**Aarya Vishwakarma**
First Year, Department of CSIML
SIRT College, Bhopal
Email: aarya.vishwakarma123@gmail.com
GitHub: [TheAarya1111](https://github.com/TheAarya1111)

## License
This project is licensed under the MIT License.
