#include <PS2X_lib.h>
#include <Wire.h>
PS2X ps2x;
int error = 0;
byte type = 0;
byte vibrate = 0;
void setup() {
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  Serial.begin(57600);
  delay(300);
  error = ps2x.config_gamepad(13, 11, 8, 12, false, false);
  if (error == 0) {
    Serial.print("Found Controller, configured successful ");
    Serial.print("pressures = ");
  }
}

  void loop() {
    ps2x.read_gamepad(false, vibrate);
    if (ps2x.Button(PSB_PAD_UP)) {
      Serial.println("----------------");
      Serial.print("Yukarı tuşu basıldı: ");
      Serial.println(ps2x.Analog(PSAB_PAD_UP), DEC);
      Serial.println("Sol sensor");
      Serial.print(analogRead(A1));
      Serial.println("Sağ sensor");
      Serial.print(analogRead(A0));
    }
    if (ps2x.Button(PSB_PAD_RIGHT)) {
      Serial.println("----------------");
      Serial.print("sağ tuşu basıldı: ");
      Serial.println(ps2x.Analog(PSAB_PAD_RIGHT), DEC);
      Serial.println("Sol sensor");
      Serial.print(analogRead(A1));
      Serial.println("Sağ sensor");
      Serial.print(analogRead(A0));
    }
    if (ps2x.Button(PSB_PAD_LEFT)) {
      Serial.println("----------------");
      Serial.print("sol tuşu basıldı: ");
      Serial.println(ps2x.Analog(PSAB_PAD_LEFT), DEC);
      Serial.println("Sol sensor");
      Serial.print(analogRead(A1));
      Serial.println("Sağ sensor");
      Serial.print(analogRead(A0));
    }
    if (ps2x.Button(PSB_PAD_DOWN)) {
      Serial.println("----------------");
      Serial.print("aşağı tuşu basıldı: ");
      Serial.println(ps2x.Analog(PSAB_PAD_DOWN), DEC);
      Serial.println("Sol sensor");
      Serial.print(analogRead(A1));
      Serial.println("Sağ sensor");
      Serial.print(analogRead(A0));
    }
    delay(50);
  }
