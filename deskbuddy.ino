/*
 Desk Buddy OS v2 (Starter)
 ESP32-WROVER + 16x2 I2C LCD + DHT11
*/

#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <time.h>

const char* ssid = "##########";
const char* password = "###########";

LiquidCrystal_I2C lcd(0x27,16,2);

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN,DHTTYPE);

const char* ntpServer="pool.ntp.org";
const long gmtOffset_sec=0;
const int daylightOffset_sec=3600;

unsigned long lastPage=0;
int page=0;
unsigned long startMillis;

void bootScreen(const char* msg){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Desk Buddy OS");
  lcd.setCursor(0,1);
  lcd.print(msg);
}

void setup(){
  Serial.begin(115200);
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  dht.begin();
  startMillis=millis();

  bootScreen("Starting...");
  delay(1000);

  bootScreen("Connecting...");
  WiFi.begin(ssid,password);
  while(WiFi.status()!=WL_CONNECTED){
    delay(300);
  }

  configTime(gmtOffset_sec,daylightOffset_sec,ntpServer);
  bootScreen("Ready!");
  delay(1000);
}

void showClock(){
  struct tm t;
  lcd.clear();
  if(getLocalTime(&t)){
    char buf[17];
    strftime(buf,sizeof(buf),"%H:%M:%S",&t);
    lcd.print((t.tm_sec%6==0)?"(-_-)":"(^_^)");
    lcd.setCursor(0,1);
    lcd.print(buf);
  } else {
    lcd.print("Time Error");
  }
}

void showEnv(){
  lcd.clear();
  lcd.print("T:");
  lcd.print(dht.readTemperature(),1);
  lcd.print((char)223);
  lcd.print("C");
  lcd.setCursor(0,1);
  lcd.print("H:");
  lcd.print(dht.readHumidity(),0);
  lcd.print("%");
}

void showWifi(){
  lcd.clear();
  lcd.print("WiFi ");
  int r=WiFi.RSSI();
  int bars=1;
  if(r>-55) bars=4;
  else if(r>-67) bars=3;
  else if(r>-75) bars=2;
  for(int i=0;i<bars;i++) lcd.print("|");
  lcd.setCursor(0,1);
  lcd.print(r);
  lcd.print(" dBm");
}

void showUptime(){
  lcd.clear();
  unsigned long s=(millis()-startMillis)/1000;
  unsigned h=s/3600; s%=3600;
  unsigned m=s/60; s%=60;
  lcd.print("Uptime");
  lcd.setCursor(0,1);
  char b[17];
  sprintf(b,"%02u:%02u:%02lu",h,m,s);
  lcd.print(b);
}

void loop(){
  if(millis()-lastPage>6000){
    lastPage=millis();
    page=(page+1)%4;
  }

  switch(page){
    case 0: showClock(); break;
    case 1: showEnv(); break;
    case 2: showWifi(); break;
    case 3: showUptime(); break;
  }

  delay(200);
}
