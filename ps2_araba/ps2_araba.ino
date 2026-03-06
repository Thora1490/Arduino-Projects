#include <Wire.h>
#include <PS2X_lib.h>
#include <Adafruit_MotorShield.h>
int vibrate = 0;
PS2X ps2x;
int error = 0;
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *sagMotor = AFMS.getMotor(4);
Adafruit_DCMotor *solMotor = AFMS.getMotor(3);
void setup() {
  error = ps2x.config_gamepad(12, 11, 10, 13, false, false);
  AFMS.begin();
    sagMotor->setSpeed(200);
    sagMotor->run(RELEASE);
    solMotor->setSpeed(200);
    solMotor->run(RELEASE);
}

void loop() {
  ps2x.read_gamepad(false, vibrate);
  if (ps2x.Button(PSB_PAD_UP)) {  //will be TRUE as long as button is pressed
    sagMotor->setSpeed(200);
    sagMotor->run(FORWARD);
    solMotor->setSpeed(200);
    solMotor->run(FORWARD);
  }
  if (ps2x.Button(PSB_PAD_RIGHT)) {
    sagMotor->setSpeed(200);
    sagMotor->run(RELEASE);
    solMotor->setSpeed(200);
    solMotor->run(FORWARD);
  }
  if (ps2x.Button(PSB_PAD_LEFT)) {
    sagMotor->setSpeed(200);
    sagMotor->run(FORWARD);
    solMotor->setSpeed(200);
    solMotor->run(RELEASE);
  }
  if (ps2x.Button(PSB_PAD_DOWN)) {
    sagMotor->setSpeed(200);
    sagMotor->run(BACKWARD);
    solMotor->setSpeed(200);
    solMotor->run(BACKWARD);
  }
  if (ps2x.Button(PSB_START)) {
    sagMotor->setSpeed(200);
    sagMotor->run(RELEASE);
    solMotor->setSpeed(200);
    solMotor->run(RELEASE);
  }
  delay(50);
}