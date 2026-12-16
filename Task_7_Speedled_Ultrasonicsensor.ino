#include <SoftwareSerial.h>

// Communication: RX, TX
SoftwareSerial communication(3, 2);

#define RED 13
#define YELLOW 12
#define GREEN 10

#define TRIG_PIN 8
#define ECHO_PIN 9

float previousDistance = -1;
unsigned long previousTime = 0;
unsigned long lastMeasurement = 0;

float speeds[5] = {0, 0, 0, 0, 0};
int speedIndex = 0;
int speedCount = 0;

char previousStatus = 'G';

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return -1;

  return duration * 0.0343 / 2;
}

void setLEDs(char status) {
  digitalWrite(GREEN, status == 'G');
  digitalWrite(YELLOW, status == 'Y');
  digitalWrite(RED, status == 'R');
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);
  communication.begin(9600);

  setLEDs('G');

  previousDistance = getDistance();
  previousTime = millis();
}

void loop() {

  if (millis() - lastMeasurement >= 100) {

    lastMeasurement = millis();

    float currentDistance = getDistance();
    unsigned long currentTime = millis();

    if (currentDistance > 0 && previousDistance > 0) {

      float timeDifference =
        (currentTime - previousTime) / 1000.0;

      float currentSpeed =
        (previousDistance - currentDistance) / timeDifference;

      if (currentSpeed < 0) {
        currentSpeed = 0;
      }

      // Store last five speed values
      speeds[speedIndex] = currentSpeed;

      speedIndex = (speedIndex + 1) % 5;

      if (speedCount < 5) {
        speedCount++;
      }

      float total = 0;

      for (int i = 0; i < speedCount; i++) {
        total += speeds[i];
      }

      float averageSpeed = total / speedCount;

      char status;

      if (averageSpeed < 20) {
        status = 'G';
      }
      else if (averageSpeed <= 30) {
        status = 'Y';
      }
      else {
        status = 'R';
      }

      setLEDs(status);

      // Send status only when it changes
      if (status != previousStatus) {
        communication.write(status);
        previousStatus = status;
      }

      Serial.print("Distance: ");
      Serial.print(currentDistance);
      Serial.print(" cm | Speed: ");
      Serial.print(averageSpeed);
      Serial.println(" cm/s");
    }

    if (currentDistance > 0) {
      previousDistance = currentDistance;
      previousTime = currentTime;
    }
  }
}