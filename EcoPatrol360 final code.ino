#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <IRremote.hpp>
#include <DHT.h>
#define RECV_PIN 12
#define DHTPIN 9
#define LIGHT_PIN A3
DHT dht(DHTPIN,DHT11);
hd44780_I2Cexp lcd;
bool lcdReady=false;
unsigned long previousMillis=0;
void drive(int l,int r){
 analogWrite(5,0); analogWrite(6,0);
 digitalWrite(2,l<0); digitalWrite(4,l>0);
 digitalWrite(7,r>0); digitalWrite(8,r<0);
 analogWrite(5,l?200:0); analogWrite(6,r?200:0);
}
void setup(){
 Serial.begin(9600);
 const int pins[]={2,4,7,8,5,6};
 for(int p:pins) pinMode(p,OUTPUT);
 drive(0,0); dht.begin(); pinMode(LIGHT_PIN,INPUT);
 lcdReady=lcd.begin(16,2)==0;
 if(lcdReady){lcd.backlight();lcd.print("EcoPatrol 360");}
 IrReceiver.begin(RECV_PIN);
}
void loop(){
 if(IrReceiver.decode()){
  unsigned int k=IrReceiver.decodedIRData.command;
  bool repeat=IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
  IrReceiver.resume();
  if(!repeat) switch(k){case 0x46:drive(1,1);break;case 0x15:drive(-1,-1);break;case 0x44:drive(-1,1);break;case 0x43:drive(1,-1);break;case 0x40:case 0x4A:drive(0,0);break;}
 }
 if(millis()-previousMillis>=2500){
  previousMillis=millis();
  float t=dht.readTemperature(),h=dht.readHumidity();
  int l=constrain(map(analogRead(LIGHT_PIN),0,1023,100,0),0,100);
  if(lcdReady){lcd.setCursor(0,0);lcd.print("                ");
  lcd.setCursor(0,0);lcd.print("T:");if(isnan(t))lcd.print("ERR");
  else{lcd.print(t,1);lcd.print("C");}lcd.setCursor(9,0);lcd.print("H:");if(isnan(h))lcd.print("ERR");else{lcd.print(h,0);lcd.print("%");}lcd.setCursor(0,1);lcd.print("                ");lcd.setCursor(0,1);lcd.print("Light:");lcd.print(l);lcd.print("%");}
  if(!isnan(t)&&!isnan(h)){Serial.print(t,1);Serial.print(',');Serial.print(h,1);Serial.print(',');Serial.println(l);}
 }
}
