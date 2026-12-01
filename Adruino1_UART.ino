
#include <avr/sleep.h>

#define RED 13
#define YELLOW 12
#define GREEN 10

int state = 0;

bool pedestrianRequest = false;

unsigned long previousTime = 0;
unsigned long currentTime = 0;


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
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  Serial.begin(9600);

  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, HIGH);

  previousTime = millis();
}


void loop()
{
  currentTime = millis();

  // Receive message from Arduino 2
  while (Serial.available() > 0)
  {
    char message = Serial.read();

    if (message == 'R' && state != 3)
    {
      pedestrianRequest = true;
    }
  }


  switch (state)
  {

    case 0: // GREEN

      digitalWrite(RED, LOW);
      digitalWrite(YELLOW, LOW);
      digitalWrite(GREEN, HIGH);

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

      if (currentTime - previousTime >= 3500)
      {
        if (pedestrianRequest == true)
        {
          pedestrianRequest = false;

          Serial.write('W');

          state = 3;
        }
        else
        {
          state = 4;
        }

        previousTime = currentTime;
      }

      break;


    case 3: // PEDESTRIAN CROSSING

      digitalWrite(RED, HIGH);
      digitalWrite(YELLOW, LOW);
      digitalWrite(GREEN, LOW);

      if (currentTime - previousTime >= 10000)
      {
        Serial.write('S');

        state = 4;
        previousTime = currentTime;
      }

      break;


    case 4: // RED + YELLOW

      digitalWrite(RED, HIGH);
      digitalWrite(YELLOW, HIGH);
      digitalWrite(GREEN, LOW);

      if (currentTime - previousTime >= 2500)
      {
        state = 0;
        previousTime = currentTime;
      }

      break;

  }

  lowPowerMode();
}
