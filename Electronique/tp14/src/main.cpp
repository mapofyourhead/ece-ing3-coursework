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
/*#include <NeuroBoardS3.h>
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
  */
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

// E6 INTERRUPTIONS

/*
#include <Arduino.h>
#include <ESP32_Servo.h>

// Déclaration des broches
const int pinServo = 6;
const int pinBouton = 7;
const int pinLed = 3;

// Déclaration des variables
PositionalServo monServomoteur;

volatile bool balayageEnPause = false;
int position = 0;
int direction = 1;

// Fonction d'interruption externe (ISR)
void IRAM_ATTR interruption() {
    balayageEnPause = digitalRead(pinBouton);

    // Allumer la LED lorsque le bouton est appuyé
    digitalWrite(pinLed, balayageEnPause ? HIGH : LOW);
}

void setup() {
    Serial.begin(115200);

    pinMode(pinBouton, INPUT);
    pinMode(pinLed, OUTPUT);

    // Initialisation du servomoteur à 50 Hz
    if (!monServomoteur.attach(pinServo, 500, 2500, 180, 50)) {
        Serial.println("Erreur de configuration du servo");
        while (true) {
            delay(1000);
        }
    }

    // Position initiale
    monServomoteur.write(position);

    // Lecture de l'état initial du bouton
    balayageEnPause = digitalRead(pinBouton);
    digitalWrite(pinLed, balayageEnPause ? HIGH : LOW);

    // Interruption sur les fronts montant et descendant
    attachInterrupt(digitalPinToInterrupt(pinBouton),
                    interruption, CHANGE);
}

void loop() {

    // Balayage uniquement si le bouton est relâché
    if (!balayageEnPause) {

        position = position + direction;

        // Inverser le sens aux extrémités
        if (position >= 180) {
            position = 180;
            direction = -1;
        }
        else if (position <= 0) {
            position = 0;
            direction = 1;
        }

        monServomoteur.write(position);
    }

    // Envoi des données vers Téléplot
    Serial.print(">Angle:");
    Serial.println(position);

    Serial.print(">Bouton:");
    Serial.println(balayageEnPause ? 1 : 0);

    delay(20);
}

*/
// E8



#include <Arduino.h>

const int pinBouton = 7;
const uint32_t antiRebond = 50;

volatile bool etatBrut = LOW;
volatile uint32_t dernierChangement = 0;

bool etatStable = LOW;
bool premierAppui = true;
uint32_t dernierAppui = 0;

portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;

// Routine d'interruption
void IRAM_ATTR interruption() {
    portENTER_CRITICAL_ISR(&verrou);

    etatBrut = digitalRead(pinBouton);
    dernierChangement = millis();

    portEXIT_CRITICAL_ISR(&verrou);
}

void setup() {
    Serial.begin(115200);

    pinMode(pinBouton, INPUT_PULLDOWN);

    etatBrut = digitalRead(pinBouton);
    etatStable = etatBrut;
    dernierChangement = millis();

    attachInterrupt(digitalPinToInterrupt(pinBouton),
                    interruption, CHANGE);

    Serial.println("Appuyez deux fois sur le bouton.");
}

void loop() {
    bool etat;
    uint32_t instant;

    portENTER_CRITICAL(&verrou);
    etat = etatBrut;
    instant = dernierChangement;
    portEXIT_CRITICAL(&verrou);

    // Vérifier que le nouvel état est stable
    if (millis() - instant >= antiRebond
        && etat != etatStable) {

        etatStable = etat;

        // Comptabiliser uniquement les appuis
        if (etatStable == HIGH) {

            if (!premierAppui) {
                Serial.print("Temps entre deux appuis : ");
                Serial.print(instant - dernierAppui);
                Serial.println(" ms");
            } else {
                Serial.println("Premier appui detecte");
                premierAppui = false;
            }

            dernierAppui = instant;
        }
    }

    delay(5);
}
