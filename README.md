# Wi-Fi Signal Motion Detector (ESP32)

Detects movement from fluctuations in Wi-Fi signal strength (RSSI), with no extra sensor.

## How it works
A moving body disturbs the signal between the router and the ESP32. The sketch keeps an exponentially weighted mean and variance of the RSSI, calibrates a threshold while the area is still, and turns on the LED when the variance exceeds it.

## Hardware
- ESP32 development board (LED on GPIO 2)
- 2.4 GHz Wi-Fi router or hotspot

## Setup
1. In `wifi_motion_detector/`, copy `secrets.example.h` to `secrets.h`.
2. Enter your Wi-Fi name and password in `secrets.h`.
3. Upload with the Arduino IDE and open Serial Monitor at 115200 baud.
4. Keep still until `Ready!` appears, then walk between the router and the board.

## Limitations
RSSI is coarse, so expect some false triggers and missed movements.

## Future work
CSI-based sensing, activity classification and MQTT alerts.
