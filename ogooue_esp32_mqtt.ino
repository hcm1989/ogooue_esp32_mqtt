#include <Streaming.h>
#include <SPI.h>
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>
#include <WebServer.h>
#include <Update.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>

//Escolher REDE
#define TIPO_DE_REDE REDE_MGERT 
//#define TIPO_DE_REDE REDE_CASA

//Escolher do IP 
//#define TIPO_DE_IP IP_ESTATICO_CASA
#define TIPO_DE_IP IP_DHCP
//#define TIPO_DE_IP IP_ESTATICO_MGERT

#include "connect.h"
#include "ota_webserver.h"

void setup() {
    pixels.begin();
    adequirirRede();
    Serial.begin(115200); 
    Serial << "A Ligar Wifi..." << endl;
    adequirirIp();
    otaWebServerPag();

      if(!SPIFFS.begin()){
        Serial.println("An Error has occurred while mounting SPIFFS");
        return;
  }

}

void loop() {
   // server.handleClient();
    delay(1);

}
