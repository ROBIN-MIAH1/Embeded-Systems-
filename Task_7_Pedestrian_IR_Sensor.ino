#include <SoftwareSerial.h>

// RX, TX
SoftwareSerial communication(3, 5);

#define IR_SENSOR 2

#define PED_RED 4
#define PED_GREEN 7

bool irArmed = true;
bool requestPending = false;
bool crossingActive = false;

bool speedTooFast = false;

unsigned long greenStartTime = 0;

const unsigned long GREEN_TIME = 10000;

void setup() {
  pinMode(IR_SENSOR, INPUT);

  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  communication.begin(9600);

  digitalWrite(PED_RED, HIGH);
  digitalWrite(PED_GREEN, LOW);
}

void loop() {

  // Receive speed status from Arduino 1
  while (communication.available() > 0) {

    char message = communication.read();

    if (message == 'R') {
      speedTooFast = true;
    }

    if (message == 'G' || message == 'Y') {
      speedTooFast = false;
    }
  }

  // Detect pedestrian
  int irValue = digitalRead(IR_SENSOR);

  if (irValue == HIGH) {
    irArmed = true;
  }

  if (irValue == LOW && irArmed) {
    irArmed = false;
    requestPending = true;
  }

  // Unsafe speed: pedestrian must stay red
  if (speedTooFast) {

    digitalWrite(PED_RED, HIGH);
    digitalWrite(PED_GREEN, LOW);

    crossingActive = false;
  }

  // Safe speed: allow requested crossing
  else if (requestPending) {

    if (!crossingActive) {
      crossingActive = true;
      greenStartTime = millis();
    }

    digitalWrite(PED_RED, LOW);
    digitalWrite(PED_GREEN, HIGH);

    if (millis() - greenStartTime >= GREEN_TIME) {

      digitalWrite(PED_RED, HIGH);
      digitalWrite(PED_GREEN, LOW);

      requestPending = false;
      crossingActive = false;
    }
  }

  else {
    digitalWrite(PED_RED, HIGH);
    digitalWrite(PED_GREEN, LOW);
  }
}