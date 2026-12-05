#include <SoftwareSerial.h>

#define GAS_SENSOR A0
#define LED 12
#define BUZZER 13

SoftwareSerial esp(2, 3);

int gasValue = 0;
int threshold = 400;

void setup()
{
    pinMode(GAS_SENSOR, INPUT);
    pinMode(LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);

    Serial.begin(9600);
    esp.begin(9600);

    delay(2000);

    Serial.println("Gas Leakage Detection System");
    Serial.println("System Started");
}

void loop()
{
    // Read Gas Sensor
    gasValue = analogRead(GAS_SENSOR);

    Serial.print("Gas Value: ");
    Serial.println(gasValue);

    // Check Gas Leakage
    if (gasValue > threshold)
    {
        digitalWrite(LED, HIGH);
        digitalWrite(BUZZER, HIGH);

        Serial.println("Gas Leakage Detected!");
    }
    else
    {
        digitalWrite(LED, LOW);
        digitalWrite(BUZZER, LOW);

        Serial.println("Normal Condition");
    }

    // Send Data to ESP8266
    esp.print("Gas Value: ");
    esp.println(gasValue);

    delay(2000);
}
