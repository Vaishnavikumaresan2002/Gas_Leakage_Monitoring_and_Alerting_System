# Cloud + SMS Setup Guide (about 30 minutes)

## 1. ESP8266: set 9600 baud once
Many ESP-01 modules default to 115200. Use an Arduino with an empty sketch, wire the ESP8266 to the Arduino's pins 0/1 through the 1k/2k divider, open Serial Monitor at 115200 with "Both NL & CR", and send:
1. `AT` (expect OK)
2. `AT+UART_DEF=9600,8,1,0,0` (expect OK), then rewire it to D2/D3 as in the sketch.
Power the ESP8266 from its own 3.3 V supply (the Arduino 3.3 V pin is too weak). Tie CH_PD/EN to 3.3 V.

## 2. ThingSpeak channel (cloud)
1. Create a free account at thingspeak.com, then Channels > New Channel.
2. Name it "Gas Leakage Monitor". Field 1 = Gas Value, Field 2 = Alarm. Save.
3. API Keys tab: copy the **Write API Key** into `API_KEY` in the sketch. Add your WiFi name and password.
4. The free tier accepts one update per 15 seconds, which the sketch respects.

## 3. SMS with Twilio
1. Sign up for a Twilio trial account, verify your own phone number, and get a Twilio phone number.
2. Copy your Account SID and Auth Token from the Twilio console.
3. In ThingSpeak: Apps > MATLAB Analysis > New > Custom (no starter code). Paste `ThingSpeak_SMS_Analysis.m`, fill in your values, and save. Run it once to test: your phone should get the SMS.
4. Apps > React > New React: choose your channel, condition **Field 2 is equal to 1**, Action = **MATLAB Analysis** (select the one above), and run it **only the first time the condition is met** (this avoids repeat texts for the same leak).

## 4. Test
1. Upload the sketch and open Serial Monitor at 9600. Expect "WiFi connected", then "Uploaded to ThingSpeak".
2. Check the channel: field 1 should plot the gas value.
3. Hold a lighter (unlit, gas only) near the MQ-2: the LED and buzzer turn on, Field 2 becomes 1, and the SMS arrives.
4. Take screenshots of the Serial Monitor, the ThingSpeak chart and the SMS for your GitHub README.

## Important notes
- Twilio trial accounts only text verified numbers and add a "trial" prefix. SMS from foreign numbers to India can be delayed or filtered. If your SMS does not arrive, tell me and we will switch to another method.
- MQ-2 sensors need warm-up (a couple of minutes each start) and calibration in clean air before choosing THRESHOLD.
- This is a learning prototype, not a certified safety device.
- Keep your Wi-Fi password, Write API Key and Twilio credentials out of GitHub. Commit the sketch with the placeholders.
