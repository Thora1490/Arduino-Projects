#include <Arduino.h>
#include <stdlib.h> // atoi ve atof fonksiyonları için
const char* keywords[] = {// Anahtar kelimeler ve yanıtlar
"Merhaba", 
"Nasılsın", 
"Ne yapabilirsin", 
"Hoşça kal", 
"Sen kimsin", 
"Senin kodunu kim yazdı", 
"Görevin ne",
"Matematik nedir", 
"Ne kadar hızlısın", 
"Yazılım nedir", 
"Adın neden ChatUno",
"GERÇEK Şampiyon kim?", 
"Help", // Yardım komutu ekleniyor
};
const char* responses[] = {
"Merhaba! Size nasıl yardımcı olabilirim?",
"Ben bir yapay zekayım, ama iyi olduğumu söyleyebilirim!",
"Sorularınızı cevaplayabilir, önerilerde bulunabilir, hatta matematik işlemleri yapabilirim!",
"Hoşça kal! Görüşmek üzere.",
"Ben bir Arduino tabanlı chatUno'yum, sorularınızı yanıtlamak için buradayım.",
"Benim kodumu bir geliştirici yazdı, ama sizin gibi herkesin faydalanabilmesi için tasarlandım!",
"Görevim, sizinle iletişim kurmak, merak ettiğiniz sorulara cevap vermek ve matematik işlemleri yapmak.",
"Matematik, sayılarla ve şekillerle yapılan bir bilim dalıdır.",
"Ben oldukça hızlı bir şekilde veri işleyebilirim.",
"Yazılım, bilgisayarları ve cihazları çalıştıran programların bütünüdür.",
"Benim adım ChatUno, çünkü ChatGPT ve anonim geliştiricim tarafından geliştirildim ve insanlara yardımcı olmak için burada bulunuyorum.",
"Tek efsane vardır.O da FENERBAHÇE!"
};
const int numKeywords = sizeof(keywords) / sizeof(keywords[0]);// Belirtilmeyen mesajlar için genel yanıt
const char* defaultResponse = "Bu soruya şu anda cevap verecek kadar geliştirilmedim, başka bir şey sormak ister misiniz?";// Kullanıcı girdisini okuma için tampon
char inputBuffer[64]; // Girdiler için 128 baytlık bir tampon
int inputIndex = 0;
void setup() {
  Serial.begin(9600); // Seri haberleşmeyi başlat
  Serial.println("ChatUno'ya hoş geldiniz!");
  Serial.println("Bana soru sorabilir,sohbet edebilir,hatta matematik işlemi bile yaparım.Help ile sorularınızı görün.");
  Serial.println("Soracağınız soru var mı?");
}
void loop() {
  // Seri porttan veri geldi mi?
  while (Serial.available() > 0) {
    char receivedChar = Serial.read(); // Karakter oku
    // Yeni satır karakterine kadar oku
    if (receivedChar == '\n') {
      inputBuffer[inputIndex] = '\0'; // Son karakter null terminator
      processInput(inputBuffer); // Girdi işle
      inputIndex = 0; // Tamponu sıfırla
    } else if (inputIndex < (sizeof(inputBuffer) - 1)) {
      inputBuffer[inputIndex++] = receivedChar; // Tampona ekle
    }
  }
}
void processInput(const char* input) {
  Serial.print("Sorunuz: ");
  Serial.println(input);
  if (strstr(input, "Help") != NULL) {
    Serial.println("Sorabileceğiniz sorular:");
    for (int i = 0; i < numKeywords; i++) {
      Serial.print(i + 1);
      Serial.print(". ");
      Serial.println(keywords[i]);
    }
    return;
  }
  if (isMathOperation(input)) {
    Serial.println("Matematik işlemi algılandı!");
    calculateMath(input); // Matematik işlemini hesapla
    return;
  }
  bool found = false;
  for (int i = 0; i < numKeywords; i++) {
    if (strstr(input, keywords[i]) != NULL) {
      Serial.println(responses[i]); // Yanıtı gönder
      found = true;
      break;
    }
  }
  if (!found) {
    Serial.println(defaultResponse);
  }
}
bool isMathOperation(const char* input) {
  return (strchr(input, '+') || strchr(input, '-') || strchr(input, '*') || strchr(input, '/'));
}
void calculateMath(const char* input) {
  char operatorChar = 0;
  float num1 = 0, num2 = 0;
  bool parsingError = true;
  char inputCopy[64];
  strncpy(inputCopy, input, sizeof(inputCopy));
  inputCopy[sizeof(inputCopy) - 1] = '\0'; // Null terminator ekle
  for (int i = 0; inputCopy[i] != '\0'; i++) {
    if (inputCopy[i] == '+' || inputCopy[i] == '-' || inputCopy[i] == '*' || inputCopy[i] == '/') {
      operatorChar = inputCopy[i]; // Operatörü bul
      inputCopy[i] = '\0'; // Operatörden önceki kısmı ayır
      num1 = atof(inputCopy); // İlk sayı
      num2 = atof(&inputCopy[i + 1]); // İkinci sayı
      parsingError = false;
      break;
    }
  }
  if (parsingError) {
    Serial.println("Hata: İşlemi doğru formatta yazınız (örnek: 12 + 8).");
    return;
  }
  float result = 0;
  switch (operatorChar) {
    case '+':
      result = num1 + num2;
      break;
    case '-':
      result = num1 - num2;
      break;
    case '*':
      result = num1 * num2;
      
      result =

      result;
break;
    case '/':
      if (num2 != 0) {
        result = num1 / num2;
      } else {
        Serial.println("Hata: Sıfıra bölme işlemi yapılamaz!");
        return;
      }
      break;
    default:
      Serial.println("Hata: Geçersiz işlem!");
      return;
  }
  Serial.print("Sonuç: ");
  Serial.println(result);
}