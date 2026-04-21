#define BLYNK_TEMPLATE_ID "TMPL30Z-Q0KFo"
#define BLYNK_TEMPLATE_NAME "Fire detection"
#define BLYNK_AUTH_TOKEN "bd5dtDX6AvecjVnNJkOVd7G5hShIL63H"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "ATUL 4225";
char pass[] = "1234567890";

#define flamePin D2
#define buzzerPin D5
#define ledPin D3

bool alertSent = false;   

void setup()
{
  Serial.begin(9600);

  pinMode(flamePin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();

  int flame = digitalRead(flamePin);

  Serial.println(flame);

  if (flame == LOW)   
  {
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);
    Blynk.virtualWrite(V0, 1);

    
    if (!alertSent)
    {
      Blynk.logEvent("fire_alert", "Fire Detected! Take action immediately!");
      alertSent = true;
    }
  }
  else
  {
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledPin, LOW);
    Blynk.virtualWrite(V0, 0);

    alertSent = false;  
  }

  delay(200);
}