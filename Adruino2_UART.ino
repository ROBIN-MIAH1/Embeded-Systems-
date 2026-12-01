
#include <avr/sleep.h>

#define PED_RED 4
#define PED_GREEN 7

#define BUTTON 2

int state = 0;

volatile bool buttonPressed = false;

bool requestSent = false;

char message;

void buttonInterrupt()
{
  buttonPressed = true;
}


// Low power function
void lowPowerMode()
{
  set_sleep_mode(SLEEP_MODE_IDLE);

  sleep_enable();
  sleep_cpu();
  sleep_disable();
}


void setup()
{
  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  pinMode(BUTTON, INPUT);

  Serial.begin(9600);

  attachInterrupt(digitalPinToInterrupt(BUTTON),
                  buttonInterrupt, FALLING);

  digitalWrite(PED_RED, HIGH);
  digitalWrite(PED_GREEN, LOW);
}


void loop()
{
  // Check button request

  if (buttonPressed == true && requestSent == false)
  {
    buttonPressed = false;

    requestSent = true;

    Serial.write('R');
  }


  // Receive message from Arduino 1

  while (Serial.available() > 0)
  {
    message = Serial.read();

    if (message == 'W')
    {
      state = 1;
    }

    if (message == 'S')
    {
      state = 0;
      requestSent = false;
    }
  }


  switch (state)
  {

    case 0: // PEDESTRIAN RED

      digitalWrite(PED_RED, HIGH);
      digitalWrite(PED_GREEN, LOW);

      break;


    case 1: // PEDESTRIAN GREEN

      digitalWrite(PED_RED, LOW);
      digitalWrite(PED_GREEN, HIGH);

      break;

  }

  lowPowerMode();
}
