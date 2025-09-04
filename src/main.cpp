#include <Arduino.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd (13,12,11,10,9,8);

#define pulsador1 2
#define pulsador2 4
#define pulsadorRet 3

int contador;
int ret = 2;
volatile bool ret_ext = 0;

void int_ext(){
  ret_ext = 1;
}

void setup() {
attachInterrupt(digitalPinToInterrupt(3), int_ext, FALLING);
pinMode(pulsador1, INPUT_PULLUP);
pinMode(pulsador2, INPUT_PULLUP);
pinMode(pulsadorRet, INPUT_PULLUP);
lcd.begin(16,2);
}

void loop(){
  if(digitalRead(pulsador1) == LOW){
    ret = 0;
    contador = 0;

  }
  if (digitalRead(pulsador2) == LOW){
   ret = 1;
   contador = 9;
  }
  if(ret == 0){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(contador);
    contador++;
    delay(1000);
    if( contador >= 9){
      contador = 9;
    }
    if(ret_ext == 1){
      lcd.setCursor(0,1);
      lcd.print("interrumpido     ");
      delay(5000);
    }
    ret_ext = 0;
    lcd.setCursor(0,1);
      lcd.print("                   ");
  }

  if(ret == 1){
    lcd.clear();
    lcd.print(contador);
    contador --;
    delay(1000);
    if(contador <= 0){
      contador = 0;
    }
    if(ret_ext == 1 && ret==1){
      lcd.clear();
      lcd.setCursor(0,1);
      lcd.print("interrumpido     ");
      delay(5000);
      ret_ext = 0;
    }

    lcd.setCursor(0,1);
      lcd.print("                   ");
  }

}
