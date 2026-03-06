
#include <Servo.h>

Servo servo9;
Servo servo3;
Servo servo12;
Servo servo6;

void setup() {
  servo9.attach(9);  
  servo3.attach(3); 
  servo6.attach(6);  
  servo12.attach(12); 

ayakta_dur();

}

void loop() {

}

void ayakta_dur(){
servo3.write(90);
servo6.write(90);
servo9.write(90);
servo12.write(90);


}