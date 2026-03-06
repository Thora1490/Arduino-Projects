
void setup() {
  pinMode(A0, INPUT);
  pinMode(A1, INPUT); //Sensörlerimizi giriş olarak tanımlıyoruz.
  pinMode(A2, INPUT);
  pinMode(A3, INPUT);
  Serial.begin(9600);  //Seri haberleşmeyi başlatıyoruz.
  Serial.println("Cizgi Sensoru Testi");
  delay(2000);
}
void loop() {
  Serial.print(analogRead(A0));
  Serial.print(",");
  Serial.print(analogRead(A1));
  Serial.print(",");
  Serial.println(analogRead(A2));
  Serial.print(",");
  Serial.print(analogRead(A3));
  Serial.print(",");
  delay(1000);
}
