#include <AFMotor.h>
#include <QTRSensors.h>

AF_DCMotor sol(2);
AF_DCMotor sag(3);

QTRSensorsAnalog qtra((unsigned char[]) {  0, 1, 2, 3,} , 4);
unsigned int sensors[4];

int tabanhiz = 150; // buradaki ayar robotun sıfır hata ile giderken gittiği hızı gösterir. Pistteki virajlar arttıkça 80 e kadar düşürülebilir. En yüksek verilebilecek değer 255 tir.
int maxhiz = 160;
int sonhata = 0;
float Kp = 0.15;
float Kd = 2;
float Ki = 0.00001;

int sagmotorpwm = 0;
int solmotorpwm = 0;
int integral = 0;
int hata = 0;
int zemin = 1;
void setup()
{


  delay(4000);
  //**** kalibrasyon kodları kalibrasyon arduino üzerindeki led yanık oldugu sürece devam eder robotun çizgi sensörünü tam ortalayarak  yerleştirilmelidir

  int i;

  for (int i = 0; i < 160; i++)
  {
    if ( 0 <= i && i < 10   )  motorkontrol(0, -100);
    if ( 10 <= i && i  < 30   )  motorkontrol(0, 100);
    if ( 30 <= i && i < 50   )  motorkontrol(0, -100);
    if ( 50 <= i && i < 70   )  motorkontrol(0, 100);
    if ( 70 <= i && i < 90   )  motorkontrol(0, -100);
    if ( 90 <= i && i < 100   )  motorkontrol(0, 100);



    if ( i >= 100  )  {
      motorkontrol(0, 0);
      delay(50);
    }

    qtra.calibrate();
    delay(1);
  }
delay(4000);
//Serial.begin(9600);
}
void loop() {

  //********Burada çizginin pozisyon hesabı zemine bağlı oalrak otomatik yapılmaktadır
  unsigned int sensors[4];
  unsigned int position = qtra.readLine(sensors, 1, zemin);
  hata = position - 2500;


  integral += hata; //çizgiden uzaklaştıkça hataları toplar

  //////////// motorlara verilecek hız düzeltme oran hesabı
  int duzeltmehizi = Kp * hata + Kd * (hata - sonhata) + Ki * integral;
  sonhata = hata;

   /*
   Serial.print("s0=");
   Serial.print(sensors[0]);    
   Serial.print("    s2=");
   Serial.print(sensors[1]);
   Serial.print("    s3=");
   Serial.print(sensors[2]);
   Serial.print("    s4=");
   Serial.print(sensors[3]);
   Serial.print("   Hata=");
   Serial.println(hata);
   */ 
    
  
  //************* Motorlara uygulanacak kesin hız ayarları****
  sagmotorpwm = tabanhiz + duzeltmehizi   ;
  solmotorpwm = tabanhiz - duzeltmehizi  ;
  //********************


  /// motorlara hız ayarlarının uygulanması********
  sagmotorpwm = constrain(sagmotorpwm, -255, maxhiz); // Burada motorlara uygulanacak PWM değerlerine sınırlandırma getirilmiştir.
  solmotorpwm = constrain(solmotorpwm, -255, maxhiz);
/*
  if (sensors[0] < 500 && sensors[1] < 500 && sensors[2] < 500 && sensors[3] > 500  ) {
sagdon = 1;
delay(1);
  }
  if (sensors[0] > 500 && sensors[1] < 500 && sensors[2] < 500 && sensors[3] < 500 ) {
    soldon = 1;
    delay(1);
  }
  */
  if(hata==(2500)) motorkontrol(175,-125); else
  if(hata==-2500) motorkontrol(-125,175); else
  motorkontrol(solmotorpwm, sagmotorpwm);
  //**************

}
void motorkontrol(int solmotorpwm, int sagmotorpwm) {
  if (sagmotorpwm <= 0) {
    sag.run(BACKWARD);
    sagmotorpwm = abs(sagmotorpwm);
    sag.setSpeed(sagmotorpwm);
  }
  else {
    sag.run(FORWARD);
    sag.setSpeed(sagmotorpwm);
  }

  if (solmotorpwm <= 0) {
    sol.run(BACKWARD);
    solmotorpwm = abs(solmotorpwm);
    sol.setSpeed(solmotorpwm);
  }
  else {
    sol.setSpeed(solmotorpwm);
    sol.run(FORWARD);
  }

}
