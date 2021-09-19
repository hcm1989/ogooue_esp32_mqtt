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
#include <PubSubClient.h>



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
const uint32_t porta_mqtt = 1883;


const char* PARAM_USER = "user";
const char* PARAM_PASSWORD = "password";
//const String HTTP_USERNAME = "Ogooueadmin";
//const String HTTP_PASSWORD = "admin";



const char* mqtt_server = "192.168.8.171";
const char* mqtt_user = "admin";
const char* mqtt_pass= "admin";
unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE  (50)
char msg[MSG_BUFFER_SIZE];
int value = 0;

WiFiClient espClient;
PubSubClient client(espClient);

bool wifi_config = false;
bool errorLogin = false;


#define BUILTIN_LED 14

//Dimensionamento do JSON
const size_t JSON_SIZE =  JSON_OBJECT_SIZE(5) + 200;

char id[30];
char ssid_wifi[30];
char pw[30];
char http_username[30];
char http_password[20];


int estadoLed;

String admin;
String password_login;

#include "connect.h"


AsyncWebServer server(porta_webserver);
WebSocketsServer websockets(porta_websocket);



void notFound(AsyncWebServerRequest *request) 
{
    request->send(404, "text/plain", "Not found");
}



void notFile(AsyncWebServerRequest *request) 
{
    request->send(505, "text/plain", "Not load file");
}



String hexStr(const unsigned long &h, const byte &l = 8) 
{
  // Retorna valor em formato hexadecimal
  String s;
  s= String(h, HEX);
  s.toUpperCase();
  s = ("00000000" + s).substring(s.length() + 8 - l);
  return s;
}



String ipStr(const IPAddress &ip) 
{
  // Retorna IPAddress em formato "n.n.n.n"
  String sFn = "";
  for (byte bFn = 0; bFn < 3; bFn++) {
    sFn += String((ip >> (8 * bFn)) & 0xFF) + ".";
  }
  sFn += String(((ip >> 8 * 3)) & 0xFF);
  return sFn;
}



String deviceID() 
{
    // ESP32 utiliza função getEfuseMac()
    "IeC-" + hexStr(ESP.getEfuseMac());
}



// Funções de Configuração ------------------------------
void  configReset() 
{
  //configuração de Defeito
  strlcpy(id, "Ogooué Device", sizeof(id)); 
  strlcpy(ssid_wifi, ssid, sizeof(ssid_wifi)); 
  strlcpy(pw, "", sizeof(pw)); 
  strlcpy(http_username, "Ogooue", sizeof(http_username)); 
  strlcpy(http_password, "admin", sizeof(http_password));
}



boolean configRead() 
{
  // Leitura da configuração
  StaticJsonDocument<JSON_SIZE> jsonConfig;

  File file = SPIFFS.open(F("/Config.json"), "r");
  if (deserializeJson(jsonConfig, file)) {
    // Falha na leitura, assume valores de defeito
    configReset();

    Serial <<"Erro na leitura do CONFIG, os valores assumidos serão os de defeito."<<endl;
    return false;
  } else {
    // Sucesso na leitura
    strlcpy(id, jsonConfig["id"]      | "", sizeof(id)); 
    strlcpy(ssid_wifi, jsonConfig["ssid"]  | "", sizeof(ssid_wifi)); 
    strlcpy(pw, jsonConfig["pw"]      | "", sizeof(pw)); 
    strlcpy(http_username, jsonConfig["http_username"]      | "", sizeof(http_username)); 
    strlcpy(http_password, jsonConfig["http_password"]      | "", sizeof(http_password)); 

    file.close();

    Serial <<"A Ler no config:"<<endl;
    serializeJsonPretty(jsonConfig, Serial);
    Serial <<""<<endl;

    return true;
  }
}



boolean configSave() 
{
  // Gravação da configuração
  StaticJsonDocument<JSON_SIZE> jsonConfig;

  File file = SPIFFS.open(F("/Config.json"), "w+");
  if (file) {
    // Atribui valores ao JSON e grava
    jsonConfig["id"]    = id;
    jsonConfig["ssid"]  = ssid_wifi;
    jsonConfig["pw"]    = pw;
    jsonConfig["http_username"]    = http_username;
    jsonConfig["http_password"]    = http_password;
    
    serializeJsonPretty(jsonConfig, file);
    file.close();

    Serial <<"A Gravar no config:"<<endl;
    serializeJsonPretty(jsonConfig, Serial);
    Serial <<""<<endl;

    return true;
  }
  return false;
}



//função mqtt
void callback(char* topic, byte* payload, unsigned int length) 
{
    Serial << "Message arrived [" << topic << "] ";
    for (int i = 0; i < length; i++) {
      Serial << (char)payload[i] << endl;
    }


    // Switch on the LED if an 1 was received as first character
    if ((char)payload[0] == '0') {
      estadoLed=0;
      statusLed(estadoLed);
      //digitalWrite(BUILTIN_LED, LOW);   // Turn the LED on (Note that LOW is the voltage level
      // but actually the LED is on; this is because
      // it is active low on the ESP-01)
    } else {
      //digitalWrite(BUILTIN_LED, HIGH);  // Turn the LED off by making the voltage HIGH
      estadoLed=1;
      statusLed(estadoLed);
    }

}



void reconnect() 
{
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial << "Attempting MQTT connection..." << endl;
    // Create a random client ID
    String clientId = "ES32Client-";
    clientId += String(random(0xffff), HEX);
    // Attempt to connect
    if (client.connect(clientId.c_str(),mqtt_user,mqtt_pass)) {
      Serial << "connected" << endl;
      // Once connected, publish an announcement...
      client.publish("outTopic", "hello world");
      // ... and resubscribe
      client.subscribe("inTopic");
    } else {
      Serial << "failed, rc=" <<  client.state() << " try again in 5 seconds" << endl;
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}



void sendMessageMqtt()
{
    unsigned long now = millis();
    if (now - lastMsg > 2000) {
      lastMsg = now;
      ++value;
      snprintf (msg, MSG_BUFFER_SIZE, "hello world #%ld", value);
      Serial << "Publish message: " <<endl;
      Serial << msg << endl;
      client.publish("outTopic", msg); 
    }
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
          
            DynamicJsonDocument doc(200); // documento (capacidad)
            DeserializationError error = deserializeJson(doc, mensagem);
            if (error) {
                Serial << "deserializeJson() failed: " << error.c_str() << endl;
                return;
              }
            
             estadoLed = doc["Led"]; // el estado será de 0 o 1
            //digitalWrite(BUILTIN_LED,estadoLed);
              statusLed(estadoLed);
            }          
}




void setup()
{
    pinMode(BUILTIN_LED, OUTPUT);     // Initialize the BUILTIN_LED pin as an output
    pixels.begin();
    adequirirRede();
    Serial.begin(115200); 
    Serial << "A Ligar Wifi..." << endl;
    adequirirIp();

    if(!SPIFFS.begin())
    {
       Serial << "Erro durante a montagem do SPIFFS" << endl;
       return;
    }

    client.setServer(mqtt_server, porta_mqtt); 
    client.setCallback(callback);
    
     //Leitura da configuração
     configRead();

     configSave();

//apagar Serial**
    Serial << "Teste Identicficação: " +String(http_username) << endl; 
    // HTML autenticação 
    server.on("/", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
        request->send(SPIFFS, "/homeIndex.html", "text/html"); 
    });

    //HTML dashboard
    server.on("/dashboard", HTTP_POST, [](AsyncWebServerRequest *request){

        if (request->hasParam(PARAM_USER, true)) {
            admin = request->getParam(PARAM_USER, true)->value();
        }
        if (request->hasParam(PARAM_PASSWORD, true)) {
            password_login = request->getParam(PARAM_PASSWORD, true)->value();
        }/*else {
            admin = "Administrador Invalido";
            password = "Password Invalida";
            server.onNotFound(notFound);
            Serial << "AQUI 2"<< endl;// apagar
        }*/
        
        if(String(http_username) == admin && String(http_password) == password_login){

          File file = SPIFFS.open("/dashboard.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo dinâmico
              s.replace(F("#id#")       , id);
              s.replace(F("#ssid_wifi#")       , ssid_wifi);
              s.replace(F("#ip#")       , ipStr(IP));
              s.replace(F("#porta_webserver#")       , String(porta_webserver));
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#porta_websocket#")       , String(porta_websocket));
              
              /*Serial.println(s);   
              Enviar os dados
              request->send(200, F("text/html"), s);
              request->send(SPIFFS, "/dashboard.html", "text/html");*/
              //Enviar os dados
              request->send(200, F("text/html"), s);
     
              /*log("Home - Cliente: " + ipStr(server.client().remoteIP()) +
              (server.uri() != "/" ? " [" + server.uri() + "]" : ""));*/
              
              //File file = SPIFFS.open("/update.html", "r");
              
            } 
            else {
              server.onNotFound(notFile);
            }   
        }
        else {
          request->send(SPIFFS, "/errorLogin.html", "text/html");
        }
    });
/*
    server.on("/update", HTTP_GET, [](AsyncWebServerRequest *request){
      request->send(SPIFFS, "/update.html", "text/html"); 
    });

*/
    server.on("/user", HTTP_GET, [](AsyncWebServerRequest *request){
        if(String(http_username) == admin && String(http_password) == password_login){

        File file = SPIFFS.open("/user.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo dinâmico;
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#http_password#")       , http_password);

              //Enviar os dados
              request->send(200, F("text/html"), s);
            } 
            else {
              server.onNotFound(notFile);
            }   
        } 
        else {
            request->send(SPIFFS, "/errorLogin.html", "text/html");
         }
    });



    server.on("/userConfig", HTTP_POST, [](AsyncWebServerRequest *request){
      //request->send(SPIFFS, "/update.html", "text/html"); 
        String admin_Config;
        String password_Config;
        String s;
        //Alteração do username
        if (request->hasParam(PARAM_USER, true)) {
            admin_Config = request->getParam(PARAM_USER, true)->value();
            Serial <<"Novo nome do user:" << admin_Config << endl;
            s = admin_Config;
            s.trim();
            strlcpy(http_username, s.c_str(), sizeof(http_username));
        }
        //Alteração da password
        if (request->hasParam(PARAM_PASSWORD, true)) {
            password_Config = request->getParam(PARAM_PASSWORD, true)->value();
            Serial <<"Nova password:" << password_Config << endl;
            s = password_Config;
            s.trim();
            if (s != "") {
              strlcpy(http_password, s.c_str(), sizeof(http_password));
            }
        }


            if (configSave()) {
      request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Configuração salva.');history.back()</script></html>"));
      //Serial "ConfigSave - Cliente: " << ipStr(server.client().remoteIP()) << endl;
    } else {
      request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Falha salvando configuração.');history.back()</script></html>"));
      Serial <<"ConfigSave - ERRO salvando Config" <<endl;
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

   //timer.attach(0.5,enviarDados);
    
}



void loop() 
{
    websockets.loop();
/*
    client.loop();
   
    if (!client.connected()) {
      reconnect();
    }

    sendMessageMqtt();
*/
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



void statusLed(int estadoLed)
{
  digitalWrite(BUILTIN_LED,estadoLed);
}



void enviarDados() 
{

 /* if (isnan(HTTP_USERNAME) || isnan(HTTP_PASSWORD) {
    Serial << "Falha no envio dos dados"<<endl;
    return;
    }
    */
  String JSON_Data = "{\"Led\":";
          JSON_Data += estadoLed;
          JSON_Data += "}";
          
   Serial.println(JSON_Data);
   websockets.broadcastTXT(JSON_Data);  // envia dados para todos os clientes ligados
}
