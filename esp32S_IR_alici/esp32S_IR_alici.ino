
#include <IRremote.h>
#define led1 22
#define led2 21
#define VOLeksi 0xFF38C7
#define VOLarti 0xFF9867
#define Kapa 0xFFA25D
IRrecv irrecv(23);
decode_results results;

void setup() {
  Serial.begin(9600);
  irrecv.enableIRIn();
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  if (irrecv.decode(&results)){
    Serial.println(results.value, HEX);
  if (results.value == VOLarti){
    digitalWrite(led2, HIGH);
  }
  if (results.value == VOLeksi){
    digitalWrite(led1, HIGH);
  }
  if (results.value == Kapa){
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
  }
    irrecv.resume();
  }


}
