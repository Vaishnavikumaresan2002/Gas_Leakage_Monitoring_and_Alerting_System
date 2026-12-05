Simulation Documentation

1. Simulation Overview

The Gas Leakage Monitoring and Alerting System was simulated using the Mokxi browser-based circuit simulator.

The simulation demonstrates gas sensor reading, threshold-based detection, and alert message generation using Arduino UNO.

2. Simulation Tool

- Simulator: Mokxi
- Microcontroller: Arduino UNO
- Programming Language: Embedded C/C++ (Arduino)

3. Components Used

1. Arduino UNO
2. MQ-2 Gas Sensor
3. ESP8266 Wi-Fi Module
4. LED
5. Buzzer

4. Simulation Process

1. Created the circuit using Arduino UNO and the required components.
2. Connected the gas sensor to the Arduino analog input.
3. Connected LED and buzzer to digital output pins.
4. Added the gas leakage detection program.
5. Started the simulation.
6. Observed the sensor reading and alert message in the Serial Monitor.

5. Simulation Test Result

The Serial Monitor displayed:

Gas Value: 1023
Gas Leakage Detected!
Gas Value: 1023
Gas Leakage Detected!

Result Analysis

- Sensor Reading: 1023
- Threshold Value: 400
- Condition: 1023 > 400
- Detection Status: Gas Leakage Detected!

The program successfully entered the threshold-exceeded condition and displayed the alert message.

6. Simulation Status

Test| Status
Arduino program execution| Passed
Gas sensor reading| Observed
Threshold comparison| Passed
Alert message generation| Passed
Normal condition testing| Pending
Wi-Fi connectivity| Pending
Cloud communication| Pending

7. Conclusion

The simulation demonstrates the basic operation of the Gas Leakage Monitoring and Alerting System. The Arduino successfully reads the sensor value and generates an alert message when the reading exceeds the programmed threshold.

Further testing is required to verify normal-condition operation and complete the Wi-Fi and cloud communication features.

8. Note

This simulation is for educational purposes. The prototype is not a certified gas safety device. The threshold value is an example and requires calibration for actual hardware.


simulation link

https://mokxi.com/p/8eKKHIeznp5dVbWF?utm_source=share&utm_medium=link&ref=H2_KxW5IBDOAccEu5Qav61nT_jqjnOcfbYsbnXv1g7oUxa-r7_CvIhA
