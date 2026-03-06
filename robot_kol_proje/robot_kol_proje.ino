//robot kol projesi kodları
#include <Servo.h>
Servo kol1servo;
Servo kol2servo;
Servo kol3servo;
int kol1i = 0 /*minimum bilgi öğrenilecek kol1*/;
int kol2i = 150/*minimum bilgi öğrenilecek kol2*/;
int kol3i = 0/*minimum bilgi öğrenilecek kol3*/;
#define vrx A6
#define vry A7
#define btn 7
  void setup() {
  kol1servo.attach(9);
  kol2servo.attach(10);
  kol3servo.attach(8);
  kol1servo.write(0/*kurulum bilgi öğrenilecek*/);
  kol2servo.write(150/*kurulum bilgi öğrenilecek*/);
  kol3servo.write(0/*kurulum bilgi öğrenilecek*/);
  pinMode(btn, INPUT);
  pinMode(vrx, INPUT);
  pinMode(vry, INPUT);
}

void loop() {
  if(kol1i < 125){
  if (analogRead(vrx) > 0 && analogRead(vrx) <= 1023) {  //kol1 yukarı döngüsü
    kol1i++;
    kol1servo.write(kol1i);
    delay(50);   
  }
 
  }
  if(kol1i > 0){
  if (analogRead(vrx) < 0 && analogRead(vrx) >= -1023) {  //kol1 aşağı döngüsü
    kol1i--;
    kol1servo.write(kol1i);
    delay(50);
  }
  }
  if(kol2i < 150) {
  if (analogRead(vry) > 0 && analogRead(vry) <= 1023) {  //kol2 yukarı döngüsü
    kol2i++;
    kol2servo.write(kol2i);
    delay(50);
  }
  }
  if(kol2i > 70) {
  if (analogRead(vry) < 0 && analogRead(vry) >= -1023) {  //kol2 aşağı döngüsü
    kol2i--;
    kol2servo.write(kol2i);
    delay(50);
  }
  }
}
