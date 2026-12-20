# Gas Leakage Monitoring and Alerting System

IoT gas leakage detector on Arduino UNO: MQ-2 sensor, local LED/buzzer alert, ESP8266 upload to ThingSpeak, and SMS alert through Twilio.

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
4. The ESP8266 is driven with AT commands and uploads the gas value (field 1) and alarm state (field 2) to a ThingSpeak channel every 20 s, or every 16 s during an alarm.
5. A ThingSpeak React fires when the alarm field becomes 1 and runs a MATLAB Analysis that sends an SMS through Twilio.

## Status
- Detection and alert logic: simulated in Mokxi (reading 1023 triggers the alert).
- Wi-Fi/cloud upload and SMS: implemented (see `SETUP_GUIDE.md`). Add screenshots of the ThingSpeak chart and the received SMS after your hardware test.

The threshold needs calibration on real hardware. This is an educational prototype, not a certified safety device.
