#include <Servo.h>

int pos;
int koprudeger;
int led = 9;
Servo kopru;
void setup() {
  kopru.attach(11);
  pinMode(8, INPUT_PULLUP);
  pinMode(led, OUTPUT);
}

void loop() {
  koprudeger = digitalRead(8);
  while (pos > 90 && pos < 180) {
    digitalWrite(led, HIGH);
    delay(1000);
    digitalWrite(led, HIGH);
    delay(1000);
  }
  if (koprudeger == 1) {
    while (true) {
      for (pos = 180; pos >= 90; pos -= 1) {
        kopru.write(pos);
        delay(100);
      }
    }
  } else {
    for (pos = 90; pos <= 180; pos += 1) {
      kopru.write(pos);
      delay(100);
    }
  }
}
