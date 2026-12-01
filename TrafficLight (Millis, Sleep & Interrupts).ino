
#include <avr/sleep.h>
#define RED 13
#define YELLOW 12
#define GREEN 10

#define PED_GREEN 7
#define PED_RED 4

#define BUTTON 2

int state = 0;

volatile bool pedestrianRequest = false;

unsigned long previousTime = 0;
unsigned long currentTime = 0;


// Pedestrian button interrupt
void buttonPressed()
{
  pedestrianRequest = true;
}

void lowPowerMode()
{
  set_sleep_mode(SLEEP_MODE_IDLE);

  sleep_enable();

  sleep_cpu();

  sleep_disable();
}

void setup()
{
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  pinMode(BUTTON, INPUT);

  attachInterrupt(digitalPinToInterrupt(BUTTON),
                  buttonPressed, FALLING);

  previousTime = millis();
}


void loop()
{
  currentTime = millis();

  switch (state)
  {

    case 0: // GREEN

      digitalWrite(RED, LOW);
      digitalWrite(YELLOW, LOW);
      digitalWrite(GREEN, HIGH);

      digitalWrite(PED_RED, HIGH);
      digitalWrite(PED_GREEN, LOW);

      if (currentTime - previousTime >= 10000)
      {
        state = 1;
        previousTime = currentTime;
      }

      break;


    case 1: // YELLOW

      digitalWrite(RED, LOW);
      digitalWrite(YELLOW, HIGH);
      digitalWrite(GREEN, LOW);

      digitalWrite(PED_RED, HIGH);
      digitalWrite(PED_GREEN, LOW);

      if (currentTime - previousTime >= 5000)
      {
        state = 2;
        previousTime = currentTime;
      }

      break;


    case 2: // RED

      digitalWrite(RED, HIGH);
      digitalWrite(YELLOW, LOW);
      digitalWrite(GREEN, LOW);

      digitalWrite(PED_RED, HIGH);
      digitalWrite(PED_GREEN, LOW);

      if (currentTime - previousTime >= 3500)
      {
        if (pedestrianRequest == true)
        {
          pedestrianRequest = false;
          state = 3;
        }
        else
        {
          state = 4;
        }

        previousTime = currentTime;
      }

      break;


    case 3: // PEDESTRIAN GREEN

      digitalWrite(RED, HIGH);
      digitalWrite(YELLOW, LOW);
      digitalWrite(GREEN, LOW);

      digitalWrite(PED_RED, LOW);
      digitalWrite(PED_GREEN, HIGH);

      if (currentTime - previousTime >= 10000)
      {
         pedestrianRequest = false;
        state = 4;
        previousTime = currentTime;
      }

      break;


    case 4: // RED + YELLOW

      digitalWrite(RED, HIGH);
      digitalWrite(YELLOW, HIGH);
      digitalWrite(GREEN, LOW);

      digitalWrite(PED_RED, HIGH);
      digitalWrite(PED_GREEN, LOW);

      if (currentTime - previousTime >= 2500)
      {
        state = 0;
        previousTime = currentTime;
      }
    

      break;

  }
  lowPowerMode();
}
