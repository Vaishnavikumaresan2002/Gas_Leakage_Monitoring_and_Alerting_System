# Gas Leakage Monitoring and Alerting System

Arduino UNO based gas leakage detector with an MQ-2 sensor, threshold-based LED and buzzer alerts, and an ESP8266 interface for cloud upload.

## Hardware
Arduino UNO, MQ-2 gas sensor, ESP8266 (ESP-01), LED + 220 ohm resistor, buzzer, breadboard, wires

## Pin connections
| Component | Arduino pin |
|---|---|
| MQ-2 analog output | A0 |
| LED | D12 |
| Buzzer | D13 |
| ESP8266 TX | D2 |
| ESP8266 RX | D3 (through a 1k/2k voltage divider, 3.3 V device) |

## How it works
1. Read the MQ-2 analog value (0-1023) every 2 seconds.
2. If the value is above the threshold (400), turn on the LED and buzzer and print "Gas Leakage Detected!".
3. Otherwise turn them off and print "Normal Condition".
4. Optional cloud mode (`CLOUD_ENABLED 1`): the ESP8266 is driven with AT commands and uploads the reading to ThingSpeak every 20 seconds. SMS alerts can be added with a ThingSpeak React/ThingHTTP rule.

## Status
- Detection and alert logic: simulated in Mokxi (reading 1023 triggers the alert).
- Wi-Fi/cloud upload and SMS: code written, hardware test pending.

The threshold needs calibration on real hardware. This is an educational prototype, not a certified safety device.
