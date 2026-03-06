#include <AFMotor.h>
AF_DCMotor motorsag(2);
AF_DCMotor motorsol(3);

int soldeger;
int sagdeger;
void setup() {
  motorsag.setSpeed(200);
  motorsag.run(RELEASE);  
  motorsol.setSpeed(200);
  motorsol.run(RELEASE);
  pinMode(A1,INPUT);
  pinMode(A0,INPUT);
  pinMode(A3,OUTPUT);
  pinMode(A4,OUTPUT);
  delay(3000);
}

void loop() {
  sagdeger=analogRead(A1);
  soldeger=analogRead(A0);
  if(sagdeger > 400 && soldeger > 400){
    motorsag.setSpeed(70);
    motorsag.run(FORWARD);  
    motorsol.setSpeed(70);
    motorsol.run(FORWARD);
    analogWrite(A3,0);
    analogWrite(A4,0);
  }
    else if(sagdeger < 400 && soldeger > 400){
    motorsag.setSpeed(10);
    motorsag.run(FORWARD);  
    motorsol.setSpeed(70);
    motorsol.run(FORWARD);
    analogWrite(A4,200);
    analogWrite(A3,0);
  }
    else if(sagdeger > 400 && soldeger < 400){
    motorsag.setSpeed(70);
    motorsag.run(FORWARD);  
    motorsol.setSpeed(10);
    motorsol.run(FORWARD);
    analogWrite(A3,200);
    analogWrite(A4,0);
  }
}
