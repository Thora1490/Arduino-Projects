#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>

int veri=random(0,25);

WebServer server ( 80 );

const char* ssid     = "TurkTelekom_ZT3RF6_2.4GHZ";
const char* password = "977tPXke3eFy";


void setup() {
  connectToWifi();
  beginServer();
  Serial.begin(115200);
}

void loop() {
  server.handleClient();
  veriyollama();
  delay(1000);
}

void connectToWifi()
{
  WiFi.enableSTA(true);

  delay(2000);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void handleRoot() {}

void beginServer()
{
  server.on ( "/", handleRoot );
  server.begin();
  Serial.println ( "HTTP server started" );
}
void veriyollama() {
  server.send(veri);
  delay(5000);
}



String getPage() {
  String page = "<html lang=en-EN><head><meta http-equiv='refresh' content='60'/>";
  page += "<title>ESP32 Sunucusu - educ8s.tv</title>";
  page += "<style> body { background-color: #fffff; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }</style>";
  page += "</head><body><h1>ESP32 WebServer</h1>";
  page += "<li>veri: ";
  page += veri;
  page += "%</li>";
  page += " hPa</li></ul>";
  page += "<h3>GPIO</h3>";
  page += "<form action='/' method='POST'>";
  page += "</body></html>";
  return page;
}
