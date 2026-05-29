#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_BMP280 bmp;
bool sensorReady = false;

const char* ssid = "iPhone Andriy"; 
const char* password = "qwerty123";
const char* serverName = "http://172.20.10.2:5000/data";

unsigned long previousMillis = 0;
const long interval = 5000;

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.setClock(100000);
  
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Connecting Wi-Fi");
  
  WiFi.begin(ssid, password);
  
  int dots = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    lcd.setCursor(dots, 1);
    lcd.print(".");
    dots++;
    if (dots > 15) { 
      dots = 0; 
      lcd.setCursor(0, 1); 
      lcd.print("                "); 
    }
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Wi-Fi Connected!");
  delay(2000);
  
  lcd.clear();
  if (bmp.begin(0x76)) {
    sensorReady = true;
  } else {
    lcd.setCursor(0, 0);
    lcd.print("BMP280 Error");
  }
}

void loop() {
  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    if (sensorReady) {
      float temp = bmp.readTemperature();
      float press = bmp.readPressure() / 133.3224;
      
      lcd.setCursor(0, 0);
      lcd.print("T:");
      lcd.print(temp, 1);
      lcd.print("C  ");

      lcd.setCursor(0, 1);
      lcd.print("P:");
      lcd.print(press, 1);
      lcd.print("mmHg ");

      if(WiFi.status() == WL_CONNECTED){
        WiFiClient client;
        HTTPClient http;
        
        http.begin(client, serverName);
        http.addHeader("Content-Type", "application/json");
        
        String httpRequestData = "{\"temperature\":" + String(temp, 1) + ",\"pressure\":" + String(press, 1) + "}";
        
        int httpResponseCode = http.POST(httpRequestData);
        
        if (httpResponseCode == 200) {
          lcd.setCursor(11, 0);
          lcd.print("Snd:V");
        } else {
          lcd.setCursor(11, 0);
          lcd.print("Snd:X");
        }
        http.end();
      } else {
        lcd.setCursor(11, 0);
        lcd.print("No-Wi");
      }
    }
  }
}