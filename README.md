# SafeNest – IoT Smart Home

SafeNest is a smart home , to make the house smarter and safer for everyone.

**Course:** IoT (A0413404), MEU
**Team:** Jana , Qusai , Sara 

## Status (Phase 2)
- Working on hardware: PIR motion sensor -> LED -> Blynk dashboard
- Simulated in Wokwi: motion light, fan, door lock, gas alarm
- Next (Phase 3): We need to complete the full circiut and finalize all the componenets inside it, and prepare a nice prototype before making the final project for submission 

## Hardware used in the prototype
| Part | ESP32 pin |
|---|---|
| PIR sensor OUT | GPIO27 |
| LED (with 220 ohm resistor) | GPIO33 |

## Libraries
- Blynk 1.4.0
- WiFi (included with the ESP32 board package)

## How to run
1. Create a file named `secrets.h` next to the `.ino` file
2. Add your Blynk template ID, template name and token, plus `ssid` and `pass`
3. Select "ESP32 Dev Module" and upload

`secrets.h` is not included because it contains private credentials.

## Simulation
https://wokwi.com/projects/484847510875783169

## AI use
We used Claude AI for planning the project, choosing the pins, writing the ESP32 and Wokwi code, drawing the Wokwi circuit, and fixing errors. We built the hardware and ran the tests ourselves.
