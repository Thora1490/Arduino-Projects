   /* 
   Bu uygulama otonom sumo robotlarla insan karşılaşmasını sağlamak amacıyla yapılmıştır. Biz insanların refleks,düşünme ve 
   zeka kabiliyetimiz karşısında yapay zekalı robotların bir nevi karşılaştırmasını içermektedir. Çalışmada katkılarından 
   dolayı madsci ps2 kütüphanesi yazarına ve bu uygulamanın ilk sunucusu olan Bill Porter' a teşekkürlerimizi sunarız.
   */

#include <Wire.h>
#include <Adafruit_MotorShield.h> // Adafruit motorshield v2 kütüphanesi dahil edilmiştir.
#include <PS2X_lib.h>             // PS2 Madsci kütüphanesi dahil edilmştir.

Adafruit_MotorShield AFMS = Adafruit_MotorShield(); // Motor tanımlamalaları yapıldı.
Adafruit_DCMotor *SAGMotor = AFMS.getMotor(1);      // Sağ motor sürücünün M1 klemmensine takıldığı tanımlanmıştır.
Adafruit_DCMotor *SOLMotor = AFMS.getMotor(3);      // Sağ motor sürücünün M1 klemmensine takıldığı tanımlanmıştır.

PS2X ps2x;          // PS2X controller bildirildi.

int error = 0;                  //PS2X elemanı hataları tespit eder.
byte type = 0;                  //PS2X elemanı  kontrol tiplerini tespit eder.
byte vibrate = 0;               //Titreşim kontrolü yapılır.

#define QTR_THRESHOLD    400    // Çizgi parlaklık eşik değeri

int cizgi_sag_sensor= A0;       // Çizgi parlaklık eşik değeri
int cizgi_sol_sensor= A1;
int CSagd;
int CSold;

void setup(){
 
 Serial.begin(57600);  //Serial monitor kumandanın bağlanıp bağlanmadığı hakkında yardım eder.
 error = ps2x.config_gamepad(13,11,8,12, true, true);   //Ps2 bağlantı sıralamamız.  GamePad(clock, command, attention, data, Pressures?, Rumble?) check for error
 type = ps2x.readType();
 
 pinMode(A0,INPUT);                 //
 pinMode(A1,INPUT);                 //

 AFMS.begin(); 
 SAGMotor->run(RELEASE);
 SOLMotor->run(RELEASE);
 delay(50);
 
}

void loop(){


   ps2x.read_gamepad(false, vibrate);          //read controller and set large motor to spin at 'vibrate' speed    
   vibrate = ps2x.Analog(PSAB_BLUE);          //this will set the large motor vibrate speed based on 
   digitalWrite(A1,vibrate);                  //if the vibrate takes a value > threshold it will set the A1 (LASER) to high
   Stop(); 
    
   CSagd=analogRead(A0);
   CSold=analogRead(A1);
   delay(1);
   
  if ( CSagd > QTR_THRESHOLD&& CSold < QTR_THRESHOLD)
    {

     Backward(); 
     delay(200);
    
     Left();
     delay(200);

  }
  else if ( CSold > QTR_THRESHOLD && CSagd < QTR_THRESHOLD)
  {
    Backward(); 
    delay(200);
   
    Right(); 
    delay(200);  
    
  }
    else if ( CSold < QTR_THRESHOLD && CSagd < QTR_THRESHOLD)
  {
    Backward();  
    delay(400);
    Right(); 
    delay(400);  
    
  }
   
    else
  {
   //Forward sequence
   if(255-ps2x.Analog(PSS_LY) > 130){         //This is how I detect that the stick is pushed up the value gotten should be 130-255
   Serial.println("Forward");                 //And the 255-... before is just to arrange values because it was inverted
   Forward();
   }
   
   //Backward sequence
   if(255-ps2x.Analog(PSS_LY) < 120){
   Serial.println("Backward"); 
   Backward();
   }
   
   //Right sequence
   if(ps2x.Analog(PSS_LX) > 130){           //X Axis wasn't inverted that's why you don't see the 255-...
   Serial.println("Right");
   Right();
   }
   
   //Left sequence
   if(ps2x.Analog(PSS_LX) < 120){
   Serial.println("Left");
   Left();
   }
  }

}

void Forward(){
  int  F1 = map(255-ps2x.Analog(PSS_LY), 130, 255, 0, 255);     //Changing the signal received from 130-255 to 0-255 to be able to write that value as PWM signal
   SAGMotor->run(FORWARD);
   SOLMotor->run(FORWARD);
   SAGMotor->setSpeed(F1);
   SOLMotor->setSpeed(F1);
  
  
}


void Backward(){
  int  F2 =  map(255-ps2x.Analog(PSS_LY), 120, 0, 0, 255);
   SAGMotor->run(BACKWARD);
   SOLMotor->run(BACKWARD);
   SAGMotor->setSpeed(F2);
   SOLMotor->setSpeed(F2);
}


void Right(){
  int  F3 =  map(255-ps2x.Analog(PSS_LX), 120, 0, 0, 255);
   SAGMotor->run(BACKWARD);
   SOLMotor->run(FORWARD);
   SAGMotor->setSpeed(F3);
   SOLMotor->setSpeed(F3);
  
}


void Left(){
  int  F4 =  map(255-ps2x.Analog(PSS_LX), 130, 255, 0, 255);
   SAGMotor->run(FORWARD);
   SOLMotor->run(BACKWARD);
   SAGMotor->setSpeed(F4);
   SOLMotor->setSpeed(F4);
  
}

void Stop(){
   SAGMotor->run(RELEASE);
   SOLMotor->run(RELEASE);
  
}  
