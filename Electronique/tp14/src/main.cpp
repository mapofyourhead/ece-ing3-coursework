/* Code pour E2 pour Teleplot*/

/*
#include <NeuroBoardS3.h>
const int analogInPin = 2; // GPIO 2 sur la NeuroBoard S3
int sensorValue = 0;
int percent = 0;
void setup() {
pinMode(analogInPin, INPUT);
Serial.begin(115200); // Vitesse standard pour l'ESP32
}
void loop() {
sensorValue = analogRead(analogInPin);
// Mappage de la résolution 12 bits (0-4095) vers le pourcentage (0-100)
percent = map(sensorValue, 0, 4095, 0, 100);
Serial.print(">pot_percent:");
Serial.println(percent);
delay(1000);
}
*/


/* Version E4 avec diagnostic série.
#include <Arduino.h>
#include <ESP32_Servo.h>

PositionalServo monServomoteur;
const int pinServo = 5;
const int pinPotentiometre = 2;
unsigned long dernierAffichage = 0;

void setup() {
  Serial.begin(115200);
  pinMode(pinPotentiometre, INPUT);
  analogReadResolution(12);
  if (!monServomoteur.attach(pinServo, 500, 2500, 180, 50)) {
    Serial.printf("ESP32_Servo: erreur de configuration sur GPIO %d\n", pinServo);
    while (true) {
      delay(1000);
    }
  }
}

void loop() {
  const int lecture = analogRead(pinPotentiometre);
  const int position = map(lecture, 0, 4095, 0, 180);
  monServomoteur.write(position);

  const unsigned long maintenant = millis();
  if (maintenant - dernierAffichage >= 500) {
    dernierAffichage = maintenant;
    Serial.printf("ADC=%d  angle=%d deg\n", lecture, position);
  }
  delay(15);
}
*/

// Code 14.3 adapté pour E4 : commande par potentiomètre.
#include <NeuroBoardS3.h>
#include <ESP32_Servo.h>

PositionalServo monServomoteur;
const int pinServo = 5;
const int pinPotentiometre = 2;

void setup() {
  pinMode(pinPotentiometre, INPUT);
  analogReadResolution(12);
  monServomoteur.attach(pinServo);
}

void loop() {
  int lecture = analogRead(pinPotentiometre);
  int position = map(lecture, 0, 4095, 0, 180);
  monServomoteur.write(position);
  delay(15);
}
/*
// Test du servomoteur sur GPIO 6.
#include <Arduino.h>
#include <ESP32_Servo.h>

const int pinServo = 6;
PositionalServo servoTest;

void setup() {
  Serial.begin(115200);
  if (!servoTest.attach(pinServo, 500, 2500, 180, 50)) {
    Serial.println("ESP32_Servo: erreur de configuration sur GPIO 6");
    while (true) {
      delay(1000);
    }
  }
}

void loop() {
  for (const uint32_t impulsionUs : {1100u, 1900u}) {
    servoTest.writeMicroseconds(impulsionUs);
    Serial.printf("ESP32_Servo GPIO 6: %lu us\n", static_cast<unsigned long>(impulsionUs));
    delay(2000);
  }
}
*/
