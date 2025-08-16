#define coolerPin 9
#define pumpPin 8
#define DHT11_PIN 7
#include <Wire.h>

#include <SoftwareSerial.h>
SoftwareSerial bt1(10, 11); // RX, TX

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;

String cooler = "A0" , pump = "B0", val;
int temp = 0, humi = 0;
int sensorStatus = 0;
int pumpStatus = 0;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("Smart Cooler");
  bt1.begin(9600);
  Serial.begin(9600);
  pinMode(coolerPin, OUTPUT);
  pinMode(pumpPin, OUTPUT);
  digitalWrite(coolerPin, HIGH);
  digitalWrite(pumpPin, HIGH);
}

void loop() {
  DHT.read(DHT11_PIN);
  delay(2000);
  temp = DHT.temperature;
  humi = DHT.humidity;
  Serial.println("Temp: " + String(temp) + " Humi: " + String(humi));
  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print(" H:");
  lcd.print(humi);
  lcd.print(" P:");
  lcd.print(pumpStatus);
  

  if (bt1.available()) {
    val = bt1.readString();
    val.remove(val.length() - 2);
    Serial.println(val);
    if (val == "S1") {
      sensorStatus = 1;
      bt1.write("Sensor ON");
    } else if (val == "S0") {
      sensorStatus = 0;
      bt1.write("Sensor OFF");
    }
    if (sensorStatus == 1) {
      if (temp > 27) {
        digitalWrite(coolerPin, LOW);
      } else {
        digitalWrite(coolerPin, HIGH);
      }
      if (humi > 85) {
        digitalWrite(pumpPin, HIGH);
      } else {
        digitalWrite(pumpPin, LOW);
      }
    }

    if (sensorStatus  == 0) {
      if (val == "A1") {
        digitalWrite(coolerPin, LOW);
        bt1.write("Cooler ON");
      } else if (val == "A0") {
        digitalWrite(coolerPin, HIGH);
        bt1.write("Cooler OFF");
      } else if (val == "B1") {
        digitalWrite(pumpPin, LOW);
        bt1.write("pump ON");
        pumpStatus = 1;
      } else if (val == "B0") {
        digitalWrite(pumpPin, HIGH);
        bt1.write("pump OFF");
        pumpStatus = 0;
      }
    }
  }
}
