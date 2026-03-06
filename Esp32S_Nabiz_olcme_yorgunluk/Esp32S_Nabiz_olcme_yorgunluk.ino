#define USE_ARDUINO_INTERRUPTS true  // Pulse kütüphanesinin daha doğru ölçüm yapabilmesi için bu ayarı etkinleştiriyoruz
#include <PulseSensorPlayground.h>   //Yazının başında bilgisayarımıza kurmuş olduğumuz Pulse Playground kütüphanesini ekliyoruz.

int nabiz;  //İçinde dakikadaki nabzı tutacağımız değişkeni oluşturuyoruz.

const int PulseWire = 23;  // Pulse sensörümüzü bağlamış olduğumuz Analog pinini belirliyoruz.
const int LED22 = 22;      // Arduino üzerindeki ledin nabzımızla birlikte yanıp sönmesi için bu değişkeni 13 numaralı pin olarak ayarlıyoruz.
int Threshold = 510;       // Yazının başında belirlemiş olduğumuz eşik değerini bu değişkene atıyoruz.

PulseSensorPlayground pulseSensor;  //Sensörümüzü kodumuzda kullanabilmek için onu obje olarak oluşturuyoruz.

void setup() {
  Serial.begin(115200);  //Bilgisayrımızla olan seri iletişimi başlatıyoruz.

  pulseSensor.analogInput(PulseWire);   //Pulse sensörünün bağlıu olduğu pini belirliyoruz.
  pulseSensor.blinkOnPulse(LED22);      //arduino üzerindeki ledin nabzımızla yanıp sönmesini istediğimizi söylüyoruz.
  pulseSensor.setThreshold(Threshold);  //Değişkene atamış olduğumuz eşik değerini uyguluyoruz.

  if (pulseSensor.begin()) {
    Serial.println("Pulse sensörü objesini yarattık.");
  }  //Pulse sensörü başarıyla başlatılırsa bilgisayara mesaj gönderioyoruz.
}

void loop() {
  if (pulseSensor.sawStartOfBeat()) {         //Eğer nabız algılarsak
    nabiz = pulseSensor.getBeatsPerMinute();  //Dakikadaki nabzı nabiz değişkenine kaydediyoruz.
    Serial.println("Nabız attı. ");
    Serial.print("BPM: ");
    Serial.println(nabiz);  //Dakikdaki nabız değerini aynıo zamanda bilgisayarımıza da gönderiyoruz.
  }

  if (nabiz > 100) {
    Serial.println("Yorgunsunuz,dinlenin");
  }

  delay(20);  //20 milisaniye bekletiyoruyuz.
}