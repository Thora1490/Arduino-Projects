/*********
  Rui Santos
  Complete project details at https://randomnerdtutorials.com  
*********/
//Mehmet Efe Aygün düzenlenmiştir.
// Import required libraries
#include "WiFi.h"
#include "ESPAsyncWebServer.h"
#include <HCSR04.h>
long sure, mesafe;
// Replace with your network credentials
const char* ssid = "TurkTelekom_ZT3RF6_2.4GHZ";
const char* password = "977tPXke3eFY";
UltraSonicDistanceSensor mesafesn(22, 23);
// Create AsyncWebServer object on port 80
AsyncWebServer server(80);
//mesafesn.measureDistanceCm()
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="stylesheet" href="https://use.fontawesome.com/releases/v5.7.2/css/all.css" integrity="sha384-fnmOCqbTlWIlj8LyTjo7mOUStjsKC4pOpQbqyi7RrhN7udi9RwhKkMHpvLbHG9Sr" crossorigin="anonymous">
  <style>
    html {
     font-family: Arial;
     display: inline-block;
     margin: 0px auto;
     text-align: center;
    }
    h2 { font-size: 3.0rem; }
    p { font-size: 3.0rem; }
    .units { font-size: 1.2rem; }
    .dht-labels{
      font-size: 1.5rem;
      vertical-align:middle;
      padding-bottom: 15px;
    }
  </style>
</head>
<body>
  <h2>ESP32 DHT Server</h2>
  <p>
    <span class="dht-labels">Mesafe</span> 
    <span id="mesafe">%MESAFE%</span>
  </p>
</body>
<script>
setInterval(function ( ) {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      document.getElementById("mesafe").innerHTML = this.responseText;
    }
  };
  xhttp.open("GET", "/mesafe", true);
  xhttp.send();
}, 10000 ) ;

</script>
</html>)rawliteral";

// Replaces placeholder with DHT values
String processor(const String& var){
  //Serial.println(var);
  if(var == "MESAFE"){
    return mesafesn.measureDistanceCm();
  }
  return String();
}

void setup(){
  // Serial port for debugging purposes
  Serial.begin(115200);
 
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }

  // Print ESP32 Local IP Address
  Serial.println(WiFi.localIP());

  // Route for root / web page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/html", index_html, processor);
  });
  server.on("/mesafe", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/plain", mesafesn.measureDistanceCm().c_str());
  });

  // Start server
  server.begin();
}
 
void loop(){
  
}