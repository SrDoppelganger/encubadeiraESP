/*
 * This ESP8266 NodeMCU code was developed by newbiely.com
 *
 * This ESP8266 NodeMCU code is made available for public use without any restriction
 *
 * For comprehensive instructions and wiring diagrams, please visit:
 * https://newbiely.com/tutorials/esp8266/esp8266-rtc
 */

// Date and time functions using a DS3231 RTC connected via I2C and Wire lib
#include <RTClib.h>

#define LED_1 0

uint8_t ACTIVE_HH   = 0; // armazena a hora do giro
uint8_t ACTIVE_MM   = 0; // armazena o minuto do giro
uint8_t ACTIVE_SS   = 0;// armazena o segundo do giro

RTC_DS3231 rtc;

char daysOfTheWeek[7][12] = {
  "Domingo",
  "Segunda",
  "Terca",
  "Quarta",
  "Quinta",
  "Sexta",
  "Sabado"
};

void setup () {
  Serial.begin(9600);

  pinMode(LED_1, OUTPUT);
  digitalWrite(LED_1, HIGH);
  // SETUP RTC MODULE
  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  // sets the RTC to the date & time on PC this sketch was compiled
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  // sets the RTC with an explicit date & time, for example to set
  // January 21, 2021 at 3am you would call:
  // rtc.adjust(DateTime(2021, 1, 21, 3, 0, 0));

}

void loop () {
  DateTime now = rtc.now();
  if (now.hour()   >=  ACTIVE_HH   && now.minute() >= ACTIVE_MM && now.second() > ACTIVE_SS) {
    Serial.println("Led acessa!");
    piscarLED();
    updateTime(now);
  } else {
    digitalWrite(LED_1, LOW); 
  }

  printTime(now);
}

void updateTime(DateTime time){
  //imprime quando a proxima rotação vai ocorrer
  int minute = time.minute() + 1;
  int hour = time.hour();


  ACTIVE_HH = time.hour() + 0; //zero só pra n ter que esperar uma hora msm :p
  ACTIVE_MM = time.minute() + 1;
  ACTIVE_SS = time.second();

  if(ACTIVE_MM > 59){
    ACTIVE_MM = ACTIVE_MM - 59;
    ACTIVE_HH = ACTIVE_HH + 1;
    minute = time.minute() - 59;
    hour = time.hour() + 1;
  }

  if(ACTIVE_SS > 59){
    ACTIVE_SS = 0;
    ACTIVE_MM = ACTIVE_MM + 1;
    minute = minute + 1;
  }

  //reseta para 0 dps de passar 24h
   if(ACTIVE_HH > 23){
    ACTIVE_HH = 0;
    hour = 0;
  }

  Serial.println("proxima rotação definida para:");
  Serial.print(hour);
  Serial.print(":");
  Serial.print(minute);
  Serial.print(":");
  Serial.println(time.second());
}

void piscarLED(){
  digitalWrite(LED_1, HIGH); 
  delay(1000);
  digitalWrite(LED_1, LOW);
  delay(1000);
}

void printTime(DateTime time) {
  Serial.print("TIME: ");
  Serial.print(time.year(), DEC);
  Serial.print('/');
  Serial.print(time.month(), DEC);
  Serial.print('/');
  Serial.print(time.day(), DEC);
  Serial.print(" (");
  Serial.print(daysOfTheWeek[time.dayOfTheWeek()]);
  Serial.print(") ");
  Serial.print(time.hour(), DEC);
  Serial.print(':');
  Serial.print(time.minute(), DEC);
  Serial.print(':');
  Serial.println(time.second(), DEC);
  delay(1000);
}
