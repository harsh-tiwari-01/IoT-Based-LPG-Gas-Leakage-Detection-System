#define BLYNK_TEMPLATE_ID "TMPL3jwIL45Og"
#define BLYNK_TEMPLATE_NAME "Gas alert system"
#define BLYNK_AUTH_TOKEN "O7Lp2kVxjEAHRBxKcl7e9TBQ-0rDiVN1"

#include <Arduino.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Pins
int mq = 34;
int redLED = 2;
int greenLED = 15;
int buzzer = 18;
int servoPin = 14;

Servo regulatorServo;

int gas_threshold = 600;
bool gasDetected = false;

// WiFi
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

BlynkTimer timer;

// Send gas data to Blynk
void sendGas()
{
  int gasValue = analogRead(mq);
  Blynk.virtualWrite(V1, gasValue);    // Gas value

  if (gasDetected)
  {
    Blynk.virtualWrite(V3, 255);  // Red LED ON
    Blynk.virtualWrite(V2, 0);    // Green OFF
  }
  else
  {
    Blynk.virtualWrite(V3, 0);    // Red OFF
    Blynk.virtualWrite(V2, 255);  // Green ON
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(mq, INPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  regulatorServo.attach(servoPin);
  regulatorServo.write(90); // Normal

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Timer for sending gas reading
  timer.setInterval(1000L, sendGas);
}

void loop()
{
  Blynk.run();
  timer.run();

  int gasValue = analogRead(mq);
  Serial.println(gasValue);

  // -------- GAS HIGH ----------
  if (gasValue > gas_threshold)
  {
    if (!gasDetected)
    {
      regulatorServo.write(0);
      delay(400);

      gasDetected = true;

      // MOBILE NOTIFICATION
      Blynk.logEvent("gas_alert", "🔥 GAS LEAK DETECTED!");
    }

    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    digitalWrite(buzzer, HIGH);
    delay(150);
    digitalWrite(redLED, LOW);
    delay(150);
  }

  // -------- GAS NORMAL ----------
  else
  {
    if (gasDetected)
    {
      regulatorServo.write(90);
      delay(400);
      gasDetected = false;
    }

    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);

    // GREEN permanent blink
    digitalWrite(greenLED, HIGH);
    delay(200);
    digitalWrite(greenLED, LOW);
    delay(200);
  }
}