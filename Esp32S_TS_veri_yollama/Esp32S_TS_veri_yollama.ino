//ESP32S ile thingspeak'e veri gönderme                                                            
String agAdi = "TurkTelekom_ZT3RF6_2.GHZ";                                 //Ağ adı.   
String agSifresi = "977tPXke3eFY";                                //Ağ şifresi.
 
String ip = "184.106.153.149";                                //Thingspeak ip adresi
 
void setup() {
   
  Serial.begin(115200);                                         //Seri port ile haberleşme başlatılıyor.
  Serial.println("Bağlantı Başlatılıyor");
  esp.begin(115200);                                            //ESP8266 ile seri haberleşme başlatılıyor.115200 olabilir
  esp.println("AT");                                          //AT komutu ile modül kontrolünü yapıyoruz.
  Serial.println("AT Komutu Yollandı");
  while(!esp.find("OK")){                                     //Modülün hazır olmasını bekliyoruz.
    esp.println("AT");
    Serial.println("ESP8266 ile Bağlantı Kurulamadı.");
  }
  Serial.println("OK Cevabı Alındı");
  esp.println("AT+CWMODE=1");                                 //ESP8266 modülünü client olarak ayarlıyoruz.
  while(!esp.find("OK")){                                     //Ayar yapılana kadar bekliyoruz.
    esp.println("AT+CWMODE=1");
    Serial.println("Modül Türü Ayarlanıyor.");
  }
  Serial.println("Client olarak ayarlandı");
  Serial.println("Ağa Bağlanılıyor...");
  esp.println("AT+CWJAP=\""+agAdi+"\",\""+agSifresi+"\"");    //Ağa bağlanıyoruz.
  while(!esp.find("OK"));                                     //Ağa bağlanana kadar bekliyoruz.
  Serial.println("Ağa Bağlanıldı.");
  delay(1000);
}
void loop() {
  esp.println("AT+CIPSTART=\"TCP\",\""+ip+"\",80");           //Thingspeak'e bağlanıyoruz.
  if(esp.find("Error")){                                      //Bağlantı hatası kontrolü yapıyoruz.
    Serial.println("AT+CIPSTART Error");
  }

   
  String veri = "GET https://api.thingspeak.com/update?api_key=N11LHPT0I62MZSO0";   //Thingspeak komutu. Key kısmına kendi api keyimizi yazıcaz.                                 
  veri += "&field1=";
  veri += String(deneme);                                  
  veri += "\r\n\r\n";
  esp.print("AT+CIPSEND=");                                   //ESP'ye gönderilecek veri uzunluğu.
  esp.println(veri.length()+2);
  delay(2000);
  if(esp.find(">")){                                          //ESP8266 hazır olduğunda içindeki komutlar çalışıyor.
    esp.print(veri);                                          //Veriyi gönderiyoruz.
    Serial.println(veri);
    Serial.println("Veri gonderildi.");
    delay(1000);
  }
  Serial.println("Baglantı Kapatildi.");
  esp.println("AT+CIPCLOSE");                                //Bağlantıyı kapatıyoruz
  delay(1000);                                               //Yeni veri gönderimi için 1 saniye bekliyoruz.
}
