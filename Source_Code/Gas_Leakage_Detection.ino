#include <SoftwareSerial.h>

#define GAS_SENSOR A0
#define LED        12
#define BUZZER     13

const char *WIFI_SSID = "YOUR_WIFI_NAME";
const char *WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char *API_KEY   = "YOUR_THINGSPEAK_WRITE_API_KEY";

const int THRESHOLD = 400;                     // calibrate in clean air on real hardware
const unsigned long NORMAL_UPLOAD_MS = 20000;  // ThingSpeak free tier accepts one update per 15 s
const unsigned long ALARM_UPLOAD_MS  = 16000;  // faster uploads while a leak is detected

SoftwareSerial esp(2, 3);                      // RX, TX
unsigned long lastUpload = 0;
bool wifiOk = false;

bool waitFor(const char *expect, unsigned long timeout)
{
  unsigned long t = millis();
  String resp;
  while (millis() - t < timeout) {
    while (esp.available()) {
      resp += (char)esp.read();
      if (resp.length() > 160) resp.remove(0, 80);     // keep RAM use small on the UNO
    }
    if (resp.indexOf(expect) != -1) return true;
  }
  return false;
}

bool sendCmd(const String &cmd, const char *expect, unsigned long timeout)
{
  while (esp.available()) esp.read();                  // clear old data
  esp.println(cmd);
  return waitFor(expect, timeout);
}

bool connectWifi()
{
  if (!sendCmd("AT", "OK", 1500)) { Serial.println("ESP8266 not responding (check wiring/baud)"); return false; }
  sendCmd("AT+CWMODE=1", "OK", 1500);
  bool ok = sendCmd(String("AT+CWJAP=\"") + WIFI_SSID + "\",\"" + WIFI_PASS + "\"", "OK", 15000);
  Serial.println(ok ? "WiFi connected" : "WiFi connect failed");
  return ok;
}

bool uploadToCloud(int value, int alarm)
{
  if (!sendCmd("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", "CONNECT", 8000)) {
    Serial.println("Cloud connect failed");
    return false;
  }
  String req = String("GET /update?api_key=") + API_KEY + "&field1=" + value + "&field2=" + alarm +
               " HTTP/1.1\r\nHost: api.thingspeak.com\r\nConnection: close\r\n\r\n";
  if (!sendCmd(String("AT+CIPSEND=") + req.length(), ">", 3000)) {
    sendCmd("AT+CIPCLOSE", "OK", 1000);
    return false;
  }
  esp.print(req);
  bool sent = waitFor("SEND OK", 5000);
  sendCmd("AT+CIPCLOSE", "OK", 1000);
  Serial.println(sent ? "Uploaded to ThingSpeak" : "Upload failed");
  return sent;
}

void setup()
{
  pinMode(GAS_SENSOR, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.begin(9600);
  esp.begin(9600);

  Serial.println("Gas Leakage Detection System");
  Serial.println("System Started");
  wifiOk = connectWifi();
}

void loop()
{
  int gasValue = analogRead(GAS_SENSOR);
  bool alarm = gasValue > THRESHOLD;

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  digitalWrite(LED, alarm);                            // local alert works even without internet
  digitalWrite(BUZZER, alarm);
  Serial.println(alarm ? "Gas Leakage Detected!" : "Normal Condition");

  unsigned long interval = alarm ? ALARM_UPLOAD_MS : NORMAL_UPLOAD_MS;
  if (millis() - lastUpload >= interval) {
    lastUpload = millis();
    if (!wifiOk) wifiOk = connectWifi();               // retry WiFi if it was down
    if (wifiOk) uploadToCloud(gasValue, alarm ? 1 : 0);
  }
  delay(1000);
}
