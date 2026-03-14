#include <Servo.h>
#include "BluetoothSerial.h"
#include <Wire.h>
#include <Adafruit_MLX90614.h>

BluetoothSerial SerialBT;
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

#define SOUND_SENSOR 34
#define SOIL_SENSOR 35
#define BUZZER 26

Servo cradleServo;

int soundValue;
int soilValue;

void setup()
{
  Serial.begin(115200);
  SerialBT.begin("Smart_Cradle");

  pinMode(SOUND_SENSOR, INPUT);
  pinMode(BUZZER, OUTPUT);

  cradleServo.attach(18);

  mlx.begin();

  Serial.println("Smart Cradle System Started");
}

void loop()
{

  soundValue = digitalRead(SOUND_SENSOR);
  soilValue = analogRead(SOIL_SENSOR);

  float temperature = mlx.readObjectTempC();

  Serial.print("Temperature: ");
  Serial.println(temperature);

  SerialBT.print("Temperature: ");
  SerialBT.println(temperature);

  SerialBT.print("Moisture: ");
  SerialBT.println(soilValue);


  // Baby Crying Detection
  if(soundValue == HIGH)
  {
    Serial.println("Baby Crying");
    SerialBT.println("Baby Crying - Cradle Swinging");

    for(int pos=60; pos<=120; pos++)
    {
      cradleServo.write(pos);
      delay(15);
    }

    for(int pos=120; pos>=60; pos--)
    {
      cradleServo.write(pos);
      delay(15);
    }
  }


  // Wet Diaper Alert
  if(soilValue < 2000)
  {
    SerialBT.println("ALERT: Diaper Wet");

    digitalWrite(BUZZER,HIGH);
    delay(1000);
    digitalWrite(BUZZER,LOW);
  }


  // High Temperature Alert
  if(temperature > 37)
  {
    SerialBT.println("ALERT: High Temperature");

    digitalWrite(BUZZER,HIGH);
    delay(1000);
    digitalWrite(BUZZER,LOW);
  }

  delay(1000);
}