#define BUTTON 2
#define LED 3
long boardrate = 9600;
unsigned long curTime = 0;
const int holdTime = 3000;
int chedo = 0;
bool isPress = 0;
bool settingState = 0;
void setup() {
  // put your setup code here, to run once:
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, 1);
  Serial.begin(boardrate);
  Serial.println("BR: " + String(boardrate));
}

void loop() {
  // put your main code here, to run repeatedly:
  int btnState = digitalRead(BUTTON);
  if (btnState == LOW)
  {
    if (!isPress)
    {
      isPress = 1;
      curTime = millis();
    }
    if (millis() - curTime >= holdTime)
    {
      if (settingState == 0)
      {
        settingState = 1;
        Serial.println("--- Che do hieu chinh ---");
        curTime = millis();
        for (int i = 0; i < 4; i++)
        {
          digitalWrite(LED, 0);
          delay(50);
          digitalWrite(LED, 1);
          delay(50);
        }
      }
      else
      {
        settingState = 0;
        Serial.println("--- Thoat ---");
        curTime = millis();
      }
      isPress = 0;
    }
  }
  else
  {
    if (isPress == 1)
    {
      if (settingState)
      {
        chedo += 1;
        if (chedo > 1)
          chedo = 0;
        switch (chedo)
        {
          case 0:
          {
            boardrate = 9600;
            Serial.println("Dang chuyen board rate sang " + String(boardrate));
            // Serial.end();
            // delay(100);
            // Serial.begin(boardrate);
            digitalWrite(LED, 0);
            delay(300);
            digitalWrite(LED, 1);
            delay(500);
            Serial.println("Da chuyen sang " + String(boardrate));
            break;
          }
          case 1:
          {
            boardrate = 115200;
            Serial.println("Dang chuyen board rate sang " + String(boardrate));
            // Serial.end();
            // delay(100);
            // Serial.begin(boardrate);
            for (int i = 0; i < 2; i++)
            {
              digitalWrite(LED, 0);
              delay(150);
              digitalWrite(LED, 1);
              delay(150);
            }
            Serial.println("Da chuyen sang " + String(boardrate));
            break;
          }
        }
      }
    }
    isPress = 0;
  }
  // Serial.println("Board Rate = " + String(boardrate));
  delay(100);
}