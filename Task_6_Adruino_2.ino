#define PED_RED 4
#define PED_GREEN 7

#define IR_SENSOR 2

#define TRIG_PIN 9
#define ECHO_PIN 10

bool requestSent = false;
bool crossingActive = false;
bool irArmed = true;

bool clearTiming = false;

unsigned long clearStartTime = 0;

const unsigned long GREEN_TIME = 10000;

// Measure distance using ultrasonic sensor
float getDistance()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0)
  {
    return 0;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}

void setup()
{
  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  pinMode(IR_SENSOR, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);

  digitalWrite(PED_RED, HIGH);
  digitalWrite(PED_GREEN, LOW);

  digitalWrite(TRIG_PIN, LOW);
}

void loop()
{
  // 1. Read IR sensor
  int irValue = digitalRead(IR_SENSOR);

  // No person detected: prepare for next request
  if (irValue == HIGH)
  {
    irArmed = true;
  }

  // Person detected: send only one request
  if (irValue == LOW && irArmed)
  {
    irArmed = false;

    if (!requestSent && !crossingActive)
    {
      Serial.write('R');
      requestSent = true;
    }
  }

  // 2. Receive messages from Arduino 1
  while (Serial.available() > 0)
  {
    char message = Serial.read();

    if (message == 'W')
    {
      crossingActive = true;
      clearTiming = false;
    }
  }

  // 3. Measure ultrasonic distance
  float distance = getDistance();

  // 4. Control pedestrian lights
  if (!crossingActive)
  {
    digitalWrite(PED_RED, HIGH);
    digitalWrite(PED_GREEN, LOW);
  }
  else
  {
    // Car detected within 50 cm or no echo
    if (distance <= 50)
    {
      digitalWrite(PED_RED, HIGH);
      digitalWrite(PED_GREEN, LOW);

      clearTiming = false;
    }

    // Crossing is clear
    else
    {
      digitalWrite(PED_RED, LOW);
      digitalWrite(PED_GREEN, HIGH);

      if (!clearTiming)
      {
        clearStartTime = millis();
        clearTiming = true;
      }

      // End after 10 continuous seconds of clear crossing
      if (millis() - clearStartTime >= GREEN_TIME)
      {
        digitalWrite(PED_RED, HIGH);
        digitalWrite(PED_GREEN, LOW);

        Serial.write('S');

        crossingActive = false;
        requestSent = false;
        clearTiming = false;
      }
    }
  }

  delay(100);
}