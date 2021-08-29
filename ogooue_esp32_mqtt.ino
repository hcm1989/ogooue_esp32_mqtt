//Bibliotecas 
#include <Streaming.h>
#include <SPI.h>
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>
#include <WebServer.h>
#include <Update.h>
#include <ESPAsyncWebServer.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
//#include <DHT.h> 
#include <SPIFFS.h>
#include <Ticker.h>


//Declaração de variaveis 
//#define TIPO_DE_REDE REDE_MGERT 
#define TIPO_DE_REDE REDE_CASA

//Escolher do IP 
//#define TIPO_DE_IP IP_ESTATICO_CASA
#define TIPO_DE_IP IP_DHCP
//#define TIPO_DE_IP IP_ESTATICO_MGERT

#define PIN 18
#define NUMPIXELS 1
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
Ticker timer;


const uint32_t porta_webserver = 4000;
const uint32_t porta_websocket = 4001;

const char* PARAM_USER = "user";
const char* PARAM_PASSWORD = "password";
const String HTTP_USERNAME = "Ogooue";
const String HTTP_PASSWORD = "admin";

bool wifi_config = false;


//Dimensionamento do JSON
const size_t JSON_SIZE =  JSON_OBJECT_SIZE(3) + 130;

char id[30];
char ssid_wifi[30];
char pw[30];

#include "connect.h"


AsyncWebServer server(porta_webserver);
WebSocketsServer websockets(porta_websocket);



void notFound(AsyncWebServerRequest *request) 
{
    request->send(404, "text/plain", "Not found");
}

//apagar esta função 
void log(String s) {
  // Gera log na Serial
  Serial.println(s);
}


String hexStr(const unsigned long &h, const byte &l = 8) {
  // Retorna valor em formato hexadecimal
  String s;
  s= String(h, HEX);
  s.toUpperCase();
  s = ("00000000" + s).substring(s.length() + 8 - l);
  return s;
}



String ipStr(const IPAddress &ip) {
  // Retorna IPAddress em formato "n.n.n.n"
  String sFn = "";
  for (byte bFn = 0; bFn < 3; bFn++) {
    sFn += String((ip >> (8 * bFn)) & 0xFF) + ".";
  }
  sFn += String(((ip >> 8 * 3)) & 0xFF);
  return sFn;
}


String deviceID() {
    // ESP32 utiliza função getEfuseMac()
    "IeC-" + hexStr(ESP.getEfuseMac());
}


// Funções de Configuração ------------------------------
void  configReset() {
  //configuração de Defeito
  strlcpy(id, "Ogooué Device", sizeof(id)); 
  strlcpy(ssid_wifi, "", sizeof(ssid_wifi)); 
  strlcpy(pw, "", sizeof(pw)); 
}


boolean configRead() {
  // Leitura da configuração
  StaticJsonDocument<JSON_SIZE> jsonConfig;

  File file = SPIFFS.open(F("/Config.json"), "r");
  if (deserializeJson(jsonConfig, file)) {
    // Falha na leitura, assume valores de defeito
    configReset();

    log(F("Erro na leitura do CONFIG, os valores assumidos serão os de defeito."));
    return false;
  } else {
    // Sucesso na leitura
    strlcpy(id, jsonConfig["id"]      | "", sizeof(id)); 
    strlcpy(ssid_wifi, jsonConfig["ssid"]  | "", sizeof(ssid_wifi)); 
    strlcpy(pw, jsonConfig["pw"]      | "", sizeof(pw)); 

    file.close();

    log(F("\nA Ler no config:"));
    serializeJsonPretty(jsonConfig, Serial);
    log("");

    return true;
  }
}


boolean configSave() {
  // Gravação da configuração
  StaticJsonDocument<JSON_SIZE> jsonConfig;

  File file = SPIFFS.open(F("/Config.json"), "w+");
  if (file) {
    // Atribui valores ao JSON e grava
    jsonConfig["id"]    = id;
    jsonConfig["ssid"]  = ssid_wifi;
    jsonConfig["pw"]    = pw;

    serializeJsonPretty(jsonConfig, file);
    file.close();

    log(F("\nA Gravar no config:"));
    serializeJsonPretty(jsonConfig, Serial);
    log("");

    return true;
  }
  return false;
}


void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) 
{
    switch (type) 
    {
        case WStype_DISCONNECTED:
            Serial << "[" << num << "]" << " Disconnected!" << endl;
            break;
        case WStype_CONNECTED: 
        {
            IPAddress ip = websockets.remoteIP(num);
            Serial.printf("[%u] Connected from %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
        }
        break;
        case WStype_TEXT:
            Serial.printf("[%u] get Tex: %s\n", num, payload);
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
//Leitura da configuração
     configRead();

     configSave();

    server.on("/", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
        request->send(SPIFFS, "/homeIndex.html", "text/html"); 
    });

    server.on("/login", HTTP_POST, [](AsyncWebServerRequest *request){
        String admin;
        String password;
        if (request->hasParam(PARAM_USER, true)) {
            admin = request->getParam(PARAM_USER, true)->value();
        }
        if (request->hasParam(PARAM_PASSWORD, true)) {
            password = request->getParam(PARAM_PASSWORD, true)->value();
        }else {
            admin = "Administrador Invalido";
            password = "Password Invalida";
        }
        
        if(HTTP_USERNAME == admin && HTTP_PASSWORD == password){
   /*       request->send(SPIFFS, "/dashboard.html", "text/html");
          Serial << admin << endl;
          Serial << password << endl;

*/
        File file = SPIFFS.open("/dashboard.html", "r");
        if (file) {
            file.setTimeout(100);
            String s = file.readString();
            file.close();
            // Atualiza conteúdo dinâmico
            s.replace(F("#id#")       , id);
            //Serial.println(s);   
            // Enviar os dados
            //request->send(200, F("text/html"), s);
            //request->send(SPIFFS, "/dashboard.html", "text/html");
            request->send(200, F("text/html"), s);
   
            //log("Home - Cliente: " + ipStr(server.client().remoteIP()) +
            //  (server.uri() != "/" ? " [" + server.uri() + "]" : ""));
            } else {
                request->send(500, F("text/plain"), F("Home - ERROR 500"));
            }
            //request->send(404, "text/plain", "Not found");
        }
        else{
          //server.onNotFound(notFound);
          request->send(SPIFFS, "/errorLogin.html", "text/html");
          Serial << "Nome do Administrador invalido e Password invalida" << endl;
        }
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

   // timer.attach(2,enviarDados);
    
}



void loop() 
{
    websockets.loop();
}



void ledPixel(int led_funcao)
{
    switch(led_funcao)
    {
        case 1:
        {
            pixels.setPixelColor(0, pixels.Color(0, 0, 20));
            pixels.show();
            delay(200);
            pixels.setPixelColor(0, pixels.Color(0, 0, 0));
            pixels.show();
            break;
        }
        case 2:
        {
            pixels.setPixelColor(0, pixels.Color(0, 0, 20));
            pixels.show();
            break;
        }      
    }
}


/*
void enviarDados() {

  if (isnan(HTTP_USERNAME) || isnan(HTTP_PASSWORD) {
    Serial << "Falha no envio dos dados"<<endl;
    return;
    }
  String JSON_Data = "{\"Admin\":";
          JSON_Data += HTTP_USERNAME;
          JSON_Data += ",\"Pass\":";
          JSON_Data += HTTP_PASSWORD;
          JSON_Data += "}";
          
   Serial.println(JSON_Data);
   websockets.broadcastTXT(JSON_Data);  // envia datos a todos los clientes conectados
}*/
