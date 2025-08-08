#include <Arduino.h>

#define KIRMIZI_LED 10
#define SARI_LED 9
#define YESIL_LED 8
#define BUTTON_PIN 12

enum LedState 
{
  LedState_kirmizi,
  LedState_sari,
  LedState_yesil,
  LedState_yaya_sari,
  LedState_yaya_kirmizi,
};

LedState currentState = LedState_kirmizi;
bool yonbelirleme = true; 

uint16_t time_KIRMIZI = 5000;
uint16_t time_YESIL = 5000;
uint16_t time_SARI = 3000;
uint16_t time_yaya_sari = 3000;
uint16_t time_yaya_kirmizi = 10000;

unsigned long previousMillis = 0;

void setup() 
{
  pinMode(KIRMIZI_LED, OUTPUT);
  pinMode(SARI_LED, OUTPUT);
  pinMode(YESIL_LED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() 
{
  unsigned long currentMillis = millis();

  bool butonabasildi = digitalRead(BUTTON_PIN) == LOW;

  switch (currentState) 
  {
    case LedState_kirmizi:
      digitalWrite(KIRMIZI_LED, HIGH);
      digitalWrite(SARI_LED, LOW);
      digitalWrite(YESIL_LED, LOW);

      if (currentMillis - previousMillis >= time_KIRMIZI) 
      {
        previousMillis = currentMillis;
        
        if (yonbelirleme) 
        {
          currentState = LedState_sari;
        } 
        
        else 
        {
          yonbelirleme = true;
          currentState = LedState_sari;
        }
      }
      break;

    case LedState_sari:
      digitalWrite(KIRMIZI_LED, LOW);
      digitalWrite(SARI_LED, HIGH);
      digitalWrite(YESIL_LED, LOW);

      if (currentMillis - previousMillis >= time_SARI) 
      {
        previousMillis = currentMillis;
        
        if (yonbelirleme) 
        {
          currentState = LedState_yesil;
        } 
        
        else 
        {
          currentState = LedState_kirmizi;
        }
      }
      break;

    case LedState_yesil:
      digitalWrite(KIRMIZI_LED, LOW);
      digitalWrite(SARI_LED, LOW);
      digitalWrite(YESIL_LED, HIGH);

      if (butonabasildi)
      {
        previousMillis = currentMillis;
        currentState = LedState_yaya_sari;
        break;
      }

      if (currentMillis - previousMillis >= time_YESIL) 
      {
        previousMillis = currentMillis;
        currentState = LedState_sari;
        yonbelirleme = false;  
      }
      break;

      case LedState_yaya_sari:
        digitalWrite(KIRMIZI_LED, LOW);
        digitalWrite(SARI_LED, HIGH);
        digitalWrite(YESIL_LED, LOW);

        if (currentMillis - previousMillis >= time_yaya_sari)
        {
          previousMillis = currentMillis;
          currentState = LedState_yaya_kirmizi;
        }
        break;

      case LedState_yaya_kirmizi:
        digitalWrite(KIRMIZI_LED, HIGH);
        digitalWrite(SARI_LED, LOW);
        digitalWrite(YESIL_LED, LOW);

        if (currentMillis - previousMillis >= time_yaya_kirmizi)
        {
          previousMillis = currentMillis;
          currentState = LedState_sari;
          yonbelirleme = true;
        }
        break;
  }
}