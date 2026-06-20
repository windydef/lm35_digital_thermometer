#include<Wire.h>
#include<LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0X3F,2,1,0,4,5,6,7,3,POSITIVE);
 
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  lcd.begin(16,2);
  lcd.clear();
}

void loop() {
  // put your main code here, to run repeatedly:
  float temp=0;
  temp=(4.93*analogRead(0))/1024.0;
  float celsius=(temp/25*100)+70;
  Serial.print(celsius);
  Serial.print("a");
  delay(1000);
  lcd.setCursor(0,0);
  lcd.print("Temp:");
  lcd.print(celsius);
  lcd.print(char(223));
  lcd.print("C");
  lcd.setCursor(0,1);
  lcd.print(temp);
  lcd.print("V");
  //lcd.print(celsius+273.15);
  //lcd.print("K");
  delay(1);
}
