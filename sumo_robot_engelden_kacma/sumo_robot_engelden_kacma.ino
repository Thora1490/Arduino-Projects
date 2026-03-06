#include <AFMotor.h>
const int e_sensor = 9;//ır engel sensörü tanmlama.
AF_DCMotor motor1(1);
AF_DCMotor motor4(4);

void setup() {
  pinMode(e_sensor,INPUT);
  motor1.run(RELEASE);
  motor4.run(RELEASE);
  motor1.setSpeed(0);
  motor4.setSpeed(0);
  pinMode(13,OUTPUT);//tanımlamalar
}

void loop() {
  if(digitalRead(e_sensor)==0){
  motor1.run(BACKWARD);
   motor1.setSpeed(100);
   motor4.run(BACKWARD);
   motor4.setSpeed(100);
   delay(250);//sensörün mesafesi kısa olduğu için robot kendini geri atıcak,
  motor1.run(RELEASE);
   motor1.setSpeed(100);
   motor4.run(RELEASE);
   motor4.setSpeed(0);
   delay(50);     
   motor1.run(FORWARD);
   motor1.setSpeed(100);
   motor4.run(RELEASE);
   motor4.setSpeed(0);
   digitalWrite(13,HIGH);
   delay(600);//burda ise sola dönecektir.   
  }
  else{
   motor1.run(FORWARD);
   motor1.setSpeed(130);
   motor4.run(FORWARD);
   motor4.setSpeed(130);
   delay(10);//eğer değilse de ileri gidecektir.
  }
}
