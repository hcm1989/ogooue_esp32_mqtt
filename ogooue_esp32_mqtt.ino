//Bibliotecas 
#include <Streaming.h>
#include <SPI.h>
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>
#include <WebServer.h>
#include <Update.h>
#include <ESPAsyncWebServer.h>
#include <WebSocketsServer.h>
//#include <ArduinoJson.h>
//#include <DHT.h> 
#include <SPIFFS.h>


//Declaração de variaveis 
//#define TIPO_DE_REDE REDE_MGERT 
#define TIPO_DE_REDE REDE_CASA

//Escolher do IP 
//#define TIPO_DE_IP IP_ESTATICO_CASA
#define TIPO_DE_IP IP_DHCP
//#define TIPO_DE_IP IP_ESTATICO_MGERT

const uint32_t porta_webserver = 4000;
const uint32_t porta_websocket = 81;

bool wifi_config = false;

#include "connect.h"

AsyncWebServer server(porta_webserver);
WebSocketsServer websockets(porta_websocket);


void notFound(AsyncWebServerRequest *request) 
{
    request->send(404, "text/plain", "Not found");
}


void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) 
{
    switch (type) 
    {
        case WStype_DISCONNECTED:
            //Serial << num << " Desligado!" << endl;
            Serial.printf("[%u] ¡Desconectado!\n", num);
            break;
        case WStype_CONNECTED: 
        {
            IPAddress ip = websockets.remoteIP(num);
            //Serial << num <<" Ligado a partir da " << ip[0]<< ip[1]<< ip[2]<< ip[3] << "url: " << payload << endl;
            Serial.printf("[%u] Conectado en %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
        }
        break;
        case WStype_TEXT:
            //Serial << num << "Texto: " << payload << endl;
            Serial.printf("[%u] Texto: %s\n", num, payload);
            String mensagem = String((char*)( payload));
            Serial << mensagem << endl;
          /*
            DynamicJsonDocument doc(200); // documento (capacidad)
            DeserializationError error = deserializeJson(doc, mensaje);
            if (error) {
              Serial.print("deserializeJson() failed: ");
              Serial.println(error.c_str());
              return;
              }
            
            int estadoLed = doc["Led"]; // el estado será de 0 o 1
            digitalWrite(Led,estadoLed);*/
            }
            
}

void setup()
{
    pixels.begin();
    adequirirRede();
    Serial.begin(115200); 
    Serial << "A Ligar Wifi..." << endl;
    adequirirIp();
    //otaWebServerPag();

    if(!SPIFFS.begin())
    {
       Serial << "Erro durante a montagem do SPIFFS" << endl;
       return;
    }

    server.on("/", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
        request->send(SPIFFS, "/homeIndex.html", "text/html");
    });

    server.on("/logoOgooue", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/image/logo.png", "image/png");
    });
    
    server.on("/logoMgert", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/image/Logo_MGERT.png", "image/png");
    });
    
    server.on("/logoEst", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/image/Logo_EST.png", "image/png");
    });
    
    server.on("/materialize.js", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/js/materialize.js", "text/javascript");
    });
  
    server.on("/materialize.min.css", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/css/materialize.min.css", "text/css");
    });
  
    server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/favicon.ico", "text/plain");
    });

    server.onNotFound(notFound);
    server.begin();
  
    websockets.begin();
    websockets.onEvent(webSocketEvent);
}




void loop() 
{
    websockets.loop();
}
