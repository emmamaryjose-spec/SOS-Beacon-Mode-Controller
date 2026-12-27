const int BUTTON_PIN = 2;
const int LED_PIN =8;

int stablestate = HIGH;
unsigned long lastchange = 0;

unsigned long previoustime = 0;
bool ledstate = false;

int mode = 3;
int previousstate = HIGH;

int index = 0;
const int durations[]=
{
    200, 200,
    200, 200,
    200, 600,

    600, 200,
    600, 200,
    600, 600,

    200, 200,
    200, 200,
    200, 1400
};

void setup()
{
  pinMode(LED_PIN,OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN,LOW);
  previoustime = millis();
}

void loop()
{
  unsigned long currenttime = millis();
  
  int currentstate = digitalRead(BUTTON_PIN);
  if(currentstate != previousstate)
  {
    lastchange = currenttime;
  }

  if(currenttime - lastchange >=50)
  {
    if (currentstate != stablestate)
    {
      stablestate = currentstate;
      if(stablestate == LOW)
      {
        mode = (mode+1)%4;
        index=0;
        previoustime = currenttime;
        ledstate = (mode!=3);
        digitalWrite(LED_PIN,ledstate ? HIGH:LOW);
      }
    }
  }
  previousstate = currentstate;
  switch (mode)
  {
    case 0:
    {
      if (currenttime - previoustime>=durations[index])
      {
        previoustime = currenttime;
        index = (index+1)%18;
        if (index%2==0)
          digitalWrite(LED_PIN,HIGH);
        else
          digitalWrite(LED_PIN,LOW);
      }
      break;
    }

    case 1:
      if (currenttime - previoustime >= 1000)
      {
        previoustime = currenttime;
        ledstate =! ledstate;
        digitalWrite(LED_PIN,ledstate ? HIGH:LOW);
      }
      break;

    case 2:
    {
      if (currenttime - previoustime >=200)
      {
        previoustime = currenttime;
        ledstate =! ledstate;
        digitalWrite(LED_PIN,ledstate ? HIGH:LOW);
      }
      break;
    }
    case 3:
    {
      digitalWrite(LED_PIN, LOW);
      break;
    }
  }
}
