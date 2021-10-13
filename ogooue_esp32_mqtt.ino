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
#include <DNSServer.h>


//Declaração de variaveis 



//Escolher do IP 
#define IP WiFi.localIP()
#define IP_AP WiFi.softAPIP()
#define HTML_RSSI WiFi.RSSI()
#define IPTeste IPAddress
#define PIN 18
#define NUMPIXELS 1
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
Ticker timer;


const uint32_t porta_webserver = 4000;
const uint32_t porta_websocket = 4001;
//const uint32_t porta_mqtt = 1883;
//const byte DNSSERVER_PORT = 53;


const char* PARAM_SSID = "ssid_config";
const char* PARAM_PW_WIFI = "password_wifi_config";
const char* PARAM_USER = "user";
const char* PARAM_PASSWORD = "password";
const char* PARAM_TIPO_IP = "ip_config";
const char* PARAM_SOFTAP = "softap_config";
const char* PARAM_IP_ESTATICO = "ip_estatico";
const char* PARAM_SUBNET = "subnet_config";
const char* PARAM_GATEWAY = "gateway_config";
const char* PARAM_DNSSERVER = "dnsserver_config";
const char* PARAM_ID_NAME = "id_config";
const char* PARAM_PORT_MQTT = "port_mqtt_config";
const char* PARAM_IP_MQTT = "ip_mqtt_config";
const char* PARAM_USER_MQTT = "user_mqtt_config";
const char* PARAM_PW_MQTT = "pw_mqtt_config";
const char* PARAM_CHECKMQTT = "checkMqtt_config";

//const char* mqtt_server = "192.168.8.171";
//const char* mqtt_server = "192.168.1.129";
//const char* mqtt_user = "admin";
//const char* mqtt_pass= "admin";
unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE  (50)
char msg[MSG_BUFFER_SIZE];
int value = 0;

WiFiClient espClient;
PubSubClient client(espClient);

bool wifi_tipo = false;
bool errorLogin = false;

//OUTPUT
#define BUILTIN_LED_6 18
#define BUILTIN_LED_7 7
#define BUILTIN_LED_8 8
#define BUILTIN_LED 14

//INPUT
/*#define PUSH_BUTTON_10 10
#define PUSH_BUTTON_11 11
#define PUSH_BUTTON_12 12
#define PUSH_BUTTON_13 13
#define PUSH_BUTTON_14 14
#define PUSH_BUTTON_15 15
#define PUSH_BUTTON_16 16
#define PUSH_BUTTON_17 17
#define PUSH_BUTTON_18 18
#define PUSH_BUTTON_19 19
#define PUSH_BUTTON_33 33
#define PUSH_BUTTON_34 34*/
//#define BUILTIN_LED 14
/*
int SENSOR_IN_10;
int SENSOR_IN_11;
int SENSOR_IN_12;
int SENSOR_IN_13;
int SENSOR_IN_14;
int SENSOR_IN_15;
int SENSOR_IN_16;
int SENSOR_IN_17;
int SENSOR_IN_18;
int SENSOR_IN_19;
int SENSOR_IN_33;
int SENSOR_IN_34;
*/
//Dimensionamento do JSON
const size_t JSON_SIZE =  JSON_OBJECT_SIZE(19) + 613;

char id[30];
char ssid_wifi[30];
char pw[30];
char http_username[30];
char http_password[20];
char ipEst[16];
char subnet[16];
char gateway[16];
char dnsserver[16];
char portMqtt[5];
char ipMqtt[16];
char userMqtt[30];
char pwMqtt[30];
boolean ipEstatico;
boolean ipDinamico;
boolean configMqtt;
boolean configSoftAp;
boolean configWifi;
boolean configWifiFalha;

DNSServer dnsServer;

int estadoLed;
int estadoLed6;
int estadoLed7;
int estadoLed8;

String admin;
String password_login;

String html_ssid = "n.d.";
String html_statusWifi = "Desligado";
String html_statusRssi;
//#include "connect.h"

char getCharIpEst[16];
char getCharSubnet[16];
char getCharGateway[16];
char getCharDnsserver[16];


 String JSON_Data;

AsyncWebServer server(porta_webserver);
WebSocketsServer websockets(porta_websocket);


void setupWifi()
{

    if (configWifi == true)
    {

    // Ligação ao modem wi-fi
      WiFi.begin(ssid_wifi, pw);
  
    //Verificação da ligação do wi-fi a rede

        byte b = 0;
        while (WiFi.status() != WL_CONNECTED && b < 30 ) 
        {   
            html_statusWifi = "A ligar...";
            b++;
            delay(500);
            Serial << "...";
            ledPixel(1);
        }
        
          if (WiFi.status() == WL_CONNECTED) 
          {
          
              Serial << " " <<endl;
              Serial << "WiFi Ligado." <<endl;
  
    
          switch (ipEstatico) 
          {
             case (1):
             {
                  //wifi_tipo = false;
                  WiFi.config(getIpBytes(ipEst), getIpBytes(dnsserver), getIpBytes(gateway), getIpBytes(subnet));
                  Serial << "Rede: " << ssid_wifi << endl;
                  Serial << "Endereco IP Estatico: " << IP << " Porta: "<< porta_webserver << endl;
                  html_statusWifi = "Ligado";
                  ledPixel(2);
                  break;
             }
             case (0): 
             {
                  //wifi_tipo = true;
                  html_statusWifi = "Ligado";
                  Serial << "Estado:" << html_statusWifi << endl;
                  Serial << "Rede: " << ssid_wifi << endl;
                  Serial << "Endereco IP Dinamico: " << IP << " Porta: "<< porta_webserver << endl;
                  //Serial << "Sinal Wifi: " << String(WiFi.RSSI())<< endl;
                  //Serial << "Sinal Wifi: " << HTML_RSSI<< endl;
                  Serial << "RSSI: " << sinalEstadoWifi()<< endl;
                  ledPixel(2);
                  //break;
             }
          }
          
        }else {
           Serial << " " <<endl;
           Serial << "WiFi não ligado." <<endl;
           html_statusWifi = "Desligado";
           ledPixel(4);
           configWifiFalha = true;
           configWifi = false;
           configSave();
           delay(100);
           ESP.restart();
        }
      } else {
        ledPixel(3);
      }
}



void getHiddenWifiSoftAP()
{
    if (configSoftAp){
      WiFi.softAP(id);
    }
    else{
      WiFi.softAP(id, "", 1, true);
    }

  
}



void notFound(AsyncWebServerRequest *request) 
{
    request->send(404, "text/plain", "Not found");
}



void notFile(AsyncWebServerRequest *request) 
{
    request->send(505, "text/plain", "Not load file");
}



String statusNomeWifi()
{
  if (configWifi == true || configWifiFalha == true){
    html_ssid = ssid_wifi;
    Serial << "SSID: "<<html_ssid<<endl; 
  }
  else{
    html_ssid = "n.d.";
    Serial << "SSID: "<< html_ssid <<endl; 
  }
  return html_ssid;
}



String sinalEstadoWifi()
{
  Serial << "Sinal RSSI: " << String(HTML_RSSI)<< endl;
  if (HTML_RSSI > -50)
  {
    html_statusRssi = "Excelente";
  }
  if ((HTML_RSSI < -50) && (HTML_RSSI > -60))
  {
    html_statusRssi = "Bom";
  }
    if ((HTML_RSSI < -60) && (HTML_RSSI > -70))
  {
    html_statusRssi = "Razoável";
  }
  if (HTML_RSSI < -70)
  {
    html_statusRssi = "Franco";
  }  
  if (HTML_RSSI == 0)
  {
    html_statusRssi = "n.d";
  }

   return html_statusRssi;
}



class CaptiveRequestHandler : public AsyncWebHandler {
public:
  CaptiveRequestHandler() {}
  virtual ~CaptiveRequestHandler() {}

  bool canHandle(AsyncWebServerRequest *request){
    //request->addInterestingHeader("ANY");
    return true;
  }

  void handleRequest(AsyncWebServerRequest *request) {   
        File file = SPIFFS.open("/indexAp.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo dinâmico;
              s.replace(F("#id#")       , id);
              s.replace(F("#IP_AP#")       , ipStr(IP_AP));
              s.replace(F("#IP#")       , ipStr(IP));
              s.replace(F("#porta_webserver#")       , String(porta_webserver));
              s.replace(F("#statusNomeWifi().c_str()#")       , statusNomeWifi().c_str());
              s.replace(F("#html_statusWifi#")       , String(html_statusWifi));
              s.replace(F("#sinalEstadoWifi().c_str()#")       , sinalEstadoWifi().c_str());
              
              //Enviar os dados
              request->send(200, F("text/html"), s);
            } 
            else {
              server.onNotFound(notFile);
            }
  }
};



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



uint8_t* getIpBytes(char* ip) {
    uint8_t* ipBytes = (uint8_t*)malloc(sizeof(uint8_t) * 5);
    int index = 0;
    char* token = strtok(ip, ".");
    
    while (token != NULL) {
        ipBytes[index] = atoi(token);
        token = strtok(NULL, ".");
        ++index;
    }
    
    return ipBytes;
}



uint32_t* getPort(char* port) {
    uint32_t* portBytes = (uint32_t*)malloc(sizeof(uint32_t));
    int index = 0;
    
    portBytes[index] = atoi(port);
    
    return portBytes;
}



// Função  com valores de defeito ------------------------------
void  configReset() 
{
  //configuração de Defeito
  strlcpy(id, "Ogooué Device", sizeof(id)); 
  strlcpy(ssid_wifi, "HUAWEI_B535_57A7", sizeof(ssid_wifi)); 
  strlcpy(pw, "419YJ3NYLM0", sizeof(pw)); 
  strlcpy(http_username, "Ogooue", sizeof(http_username)); 
  strlcpy(http_password, "admin", sizeof(http_password));
  strlcpy(ipEst, "192.168.8.135", sizeof(ipEst));
  strlcpy(subnet, "250.250.250.0", sizeof(subnet));
  strlcpy(gateway, "192.168.8.1", sizeof(gateway));
  strlcpy(dnsserver, "192.168.8.1", sizeof(dnsserver));
  strlcpy(portMqtt, "1883", sizeof(portMqtt));
  strlcpy(ipMqtt, "192.168.1.129", sizeof(ipMqtt));
  strlcpy(userMqtt, "admin", sizeof(userMqtt)); 
  strlcpy(pwMqtt, "admin", sizeof(pwMqtt));
  ipEstatico = true;
  ipDinamico = false;
  configMqtt = false;
  configSoftAp = false; 
  configWifi = true;
  configWifiFalha = false;
}



// Função para ler no ficheiro ------------------------------
boolean configRead() 
{
  // Leitura da configuração
  StaticJsonDocument<JSON_SIZE> jsonConfig;

  File file = SPIFFS.open(F("/Config.json"), "r");
  if (deserializeJson(jsonConfig, file)) 
  {
    // Falha na leitura, assume valores de defeito
    configReset();

    Serial <<"Erro na leitura do CONFIG, os valores assumidos serão os de defeito."<<endl;
    return false;
  } 
  else {
    // Sucesso na leitura
    strlcpy(id, jsonConfig["id"]      | "", sizeof(id)); 
    strlcpy(ssid_wifi, jsonConfig["ssid_wifi"]  | "", sizeof(ssid_wifi)); 
    strlcpy(pw, jsonConfig["pw"]      | "", sizeof(pw)); 
    strlcpy(http_username, jsonConfig["http_username"]      | "", sizeof(http_username)); 
    strlcpy(http_password, jsonConfig["http_password"]      | "", sizeof(http_password));
    strlcpy(ipEst, jsonConfig["ipEst"]      | "", sizeof(ipEst));
    strlcpy(subnet, jsonConfig["subnet"]      | "", sizeof(subnet));
    strlcpy(gateway, jsonConfig["gateway"]      | "", sizeof(gateway));
    strlcpy(dnsserver, jsonConfig["dnsserver"]      | "", sizeof(dnsserver));
    strlcpy(portMqtt, jsonConfig["portMqtt"]      | "", sizeof(portMqtt));
    strlcpy(ipMqtt, jsonConfig["ipMqtt"]      | "", sizeof(ipMqtt));
    strlcpy(userMqtt, jsonConfig["userMqtt"]      | "", sizeof(userMqtt));
    strlcpy(pwMqtt, jsonConfig["pwMqtt"]      | "", sizeof(pwMqtt));
    ipEstatico = jsonConfig["ipEstatico"]     | true;
    ipDinamico = jsonConfig["ipDinamico"]     | false;
    configMqtt = jsonConfig["configMqtt"]     | false;
    configSoftAp = jsonConfig["configSoftAp"]     | false;
    configWifi = jsonConfig["configWifi"]     | true;
    configWifiFalha = jsonConfig["configWifiFalha"]     | false;
    
    file.close();

    Serial <<"A Ler no config:"<<endl;
    serializeJsonPretty(jsonConfig, Serial);
    Serial <<""<<endl;

    return true;
  }
}



// Função para gravar no ficheiro ------------------------------
boolean configSave() 
{
  // Gravação da configuração
  StaticJsonDocument<JSON_SIZE> jsonConfig;

  File file = SPIFFS.open(F("/Config.json"), "w+");
  if (file) 
  {
    // Atribui valores ao JSON e grava
    jsonConfig["id"]    = id;
    jsonConfig["ssid_wifi"]  = ssid_wifi;
    jsonConfig["pw"]    = pw;
    jsonConfig["http_username"]    = http_username;
    jsonConfig["http_password"]    = http_password;
    jsonConfig["ipEst"]    = ipEst;
    jsonConfig["subnet"]    = subnet;
    jsonConfig["gateway"]    = gateway;
    jsonConfig["dnsserver"]    = dnsserver;
    jsonConfig["portMqtt"]    = portMqtt;
    jsonConfig["ipMqtt"]    = ipMqtt;
    jsonConfig["userMqtt"]    = userMqtt;
    jsonConfig["pwMqtt"]    = pwMqtt;
    jsonConfig["ipEstatico"]    = ipEstatico;
    jsonConfig["ipDinamico"]    = ipDinamico;
    jsonConfig["configMqtt"]    = configMqtt;
    jsonConfig["configSoftAp"]    = configSoftAp;
    jsonConfig["configWifi"]    = configWifi;
    jsonConfig["configWifiFalha"]    = configWifiFalha;
    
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
    for (int i = 0; i < length; i++) 
    {
      Serial << (char)payload[i] << endl;
    }


    // Switch on the LED if an 1 was received as first character
    if ((char)payload[0] == '0') 
    {
      estadoLed=0;
      statusLed(estadoLed);
      //digitalWrite(BUILTIN_LED, LOW);   // Turn the LED on (Note that LOW is the voltage level
      // but actually the LED is on; this is because
      // it is active low on the ESP-01)
    } 
    else {
      //digitalWrite(BUILTIN_LED, HIGH);  // Turn the LED off by making the voltage HIGH
      estadoLed=1;
      statusLed(estadoLed);
    }
}



void reconnect() 
{
  // Loop until we're reconnected
  while (!client.connected()) 
  {
    Serial << "Attempting MQTT connection..." << endl;
    // Create a random client ID
    String clientId = "ES32Client-";
    clientId += String(random(0xffff), HEX);
    // Attempt to connect
    if (client.connect(clientId.c_str(),userMqtt,pwMqtt)) 
    {
      Serial << "connected" << endl;
      // Once connected, publish an announcement...
      client.publish("outTopic", "hello world");
      // ... and resubscribe
      client.subscribe("inTopic");
    } 
    else {
      Serial << "failed, rc=" <<  client.state() << " try again in 5 seconds" << endl;
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}



void sendMessageMqtt()
{
  unsigned long now = millis();
  if (now - lastMsg > 2000) 
  {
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
          
            DynamicJsonDocument doc(2048); // documento (capacidad)
            DeserializationError error = deserializeJson(doc, mensagem);
            if (error) {
                Serial << "deserializeJson() failed: " << error.c_str() << endl;
                return;
              }
            
             estadoLed6 = doc["Input6"];// Estado 0 ou 1
             statusLed6(estadoLed6);
             Serial <<"estadoLed6: " <<estadoLed6 <<endl;
             
             estadoLed7 = doc["Input7"];// Estado 0 ou 1
             statusLed7(estadoLed7);
             Serial <<"estadoLed7: " <<estadoLed7 <<endl;
             
             estadoLed8 = doc["Input8"];// Estado 0 ou 1
             statusLed8(estadoLed8);
             Serial <<"estadoLed8: " <<estadoLed8 <<endl;
             
             estadoLed = doc["Led"];
             statusLed(estadoLed);
            //digitalWrite(BUILTIN_LED,estadoLed);
              
            }          
}



void setup()
{
  
   /* pinMode(PUSH_BUTTON_10, INPUT); 
    pinMode(PUSH_BUTTON_11, INPUT); 
    pinMode(PUSH_BUTTON_12, INPUT); 
    pinMode(PUSH_BUTTON_13, INPUT); 
    pinMode(PUSH_BUTTON_14, INPUT); 
    pinMode(PUSH_BUTTON_15, INPUT); 
    pinMode(PUSH_BUTTON_16, INPUT); 
    pinMode(PUSH_BUTTON_17, INPUT);
    pinMode(PUSH_BUTTON_18, INPUT); 
    pinMode(PUSH_BUTTON_19, INPUT); 
    pinMode(PUSH_BUTTON_33, INPUT); 
    pinMode(PUSH_BUTTON_34, INPUT);
*/
    pinMode(BUILTIN_LED, OUTPUT);     // Initialize the BUILTIN_LED pin as an output
    pinMode(BUILTIN_LED_6, OUTPUT);
    pinMode(BUILTIN_LED_7, OUTPUT);
    pinMode(BUILTIN_LED_8, OUTPUT);
    pixels.begin();
    //adequirirRede();
    Serial.begin(115200); 
    Serial << "A Ligar Wifi..." << endl;
    //adequirirIp();
    
    if(!SPIFFS.begin())
    {
       Serial << "Erro durante a montagem do SPIFFS" << endl;
       return;
    }


    //Leitura da configuração
    configRead();
     
    //Guarda a configuração
    configSave();

  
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

    server.on("/baseline_wifi_black", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/image/baseline_wifi_black.png", "image/png");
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
    
    server.on("/configWifi", HTTP_POST, [](AsyncWebServerRequest * request)
    { 
        String ssid_config;
        String password_wifi_config;
        String s;
        //Alteração do username
        if (request->hasParam(PARAM_SSID, true)) {
            ssid_config = request->getParam(PARAM_SSID, true)->value();
            s = ssid_config;
            s.trim();
            strlcpy(ssid_wifi, s.c_str(), sizeof(ssid_wifi));
        }
        //Alteração da password
        if (request->hasParam(PARAM_PW_WIFI, true)) {
            password_wifi_config = request->getParam(PARAM_PW_WIFI, true)->value();
            s = password_wifi_config;
            s.trim();
            if (s != "") {
              strlcpy(pw, s.c_str(), sizeof(pw));
            }
        }
        
        configWifi = true;

        if (configSave()) {
          request->send(SPIFFS, "/reboot.html", "text/html");
          delay(100);
          ESP.restart();
        } 
        else {
          request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Erro ao salvar a alteração.');history.back()</script></html>"));
        }  
    });
   
    if (configWifiFalha == true){
      html_statusWifi = "Ligação falhou.";
    }

    memcpy(getCharIpEst, ipEst, 16);
    memcpy(getCharSubnet, subnet, 16);
    memcpy(getCharGateway, gateway, 16);
    memcpy(getCharDnsserver, dnsserver, 16);

    getHiddenWifiSoftAP();
    dnsServer.start(53, "*", WiFi.softAPIP());
    server.addHandler(new CaptiveRequestHandler()).setFilter(ON_AP_FILTER);//only when requested from AP

    setupWifi();

    uint32_t* portMqttBytes = getPort(portMqtt);
    
    //Ligação doMQTT
    client.setServer(ipMqtt, portMqttBytes[0]); 
    client.setCallback(callback);
    

// HTML roo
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
        }
        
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


    server.on("/setup", HTTP_GET, [](AsyncWebServerRequest *request){
        if(String(http_username) == admin && String(http_password) == password_login){

        File file = SPIFFS.open("/setup.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo dinâmico;
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#http_password#")       , http_password);
              s.replace(F("#ssid_wifi#")       , ssid_wifi);
              s.replace(F("#pw#")       , pw);
             
              s.replace(F("#radioDCHP#") , !ipEstatico ? " checked" : "");
              s.replace(F("#radioEstatico#")  ,  ipEstatico ? " checked" : "");
              s.replace(F("#configSoftAp#") , configSoftAp ? " checked" : "");
              s.replace(F("#ipEst#")       , getCharIpEst);
              s.replace(F("#subnet#")       , getCharSubnet);
              s.replace(F("#gateway#")       , getCharGateway);
              s.replace(F("#dnsserver#")       , getCharDnsserver);
              s.replace(F("#id#")       , id);

              s.replace(F("#portMqtt#")       , portMqtt);
              s.replace(F("#ipMqtt#")       , ipMqtt);      
              s.replace(F("#userMqtt#")       , userMqtt); 
              s.replace(F("#pwMqtt#")       , pwMqtt); 
              s.replace(F("#checkConfigMqtt#")  ,  configMqtt ? " checked" : "");
                        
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
      if(String(http_username) == admin && String(http_password) == password_login){
        String admin_config;
        String password_config;
                String ip_estatico;
        String subnet_config;
        String gateway_config;
        String dnsserver_config;
        String s;
        //Alteração do username
        if (request->hasParam(PARAM_USER, true)) {
            admin_config = request->getParam(PARAM_USER, true)->value();
            s = admin_config;
            s.trim();
            strlcpy(http_username, s.c_str(), sizeof(http_username));
        }
        //Alteração da password
        if (request->hasParam(PARAM_PASSWORD, true)) {
            password_config = request->getParam(PARAM_PASSWORD, true)->value();
            s = password_config;
            s.trim();
            if (s != "") {
              strlcpy(http_password, s.c_str(), sizeof(http_password));
            }
        }

        memcpy(ipEst, getCharIpEst, 16);
        memcpy(subnet, getCharSubnet, 16);
        memcpy(gateway, getCharGateway, 16);
        memcpy(dnsserver, getCharDnsserver, 16);

        if (configSave()) {
          request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Alteração realizada com sucesso.');history.back()</script></html>"));
        } 
        else {
          request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Erro ao salvar a alteração.');history.back()</script></html>"));
        }
      }
      else {
        request->send(SPIFFS, "/errorLogin.html", "text/html");
      }
   
    });
    

    server.on("/networkConfig", HTTP_POST, [](AsyncWebServerRequest *request){
      if(String(http_username) == admin && String(http_password) == password_login){
        String ssid_config;
        String password_wifi_config;
        String ip_config;
        boolean softap_config=false;
        String ip_estatico;
        String subnet_config;
        String gateway_config;
        String dnsserver_config;
        String id_config;
        String s;

        //Alteração do username
          if (request->hasParam(PARAM_SSID, true)) {
              ssid_config = request->getParam(PARAM_SSID, true)->value();
              s = ssid_config;
              s.trim();
              strlcpy(ssid_wifi, s.c_str(), sizeof(ssid_wifi));
          }
          //Alteração da password
          if (request->hasParam(PARAM_PW_WIFI, true)) {
              password_wifi_config = request->getParam(PARAM_PW_WIFI, true)->value();
              s = password_wifi_config;
              s.trim();
              if (s != "") {
                strlcpy(pw, s.c_str(), sizeof(pw));
              }
          }
  
  
          if (request->hasParam(PARAM_TIPO_IP, true)) {
              ip_config = request->getParam(PARAM_TIPO_IP, true)->value();
              if (ip_config == "0")
                {
                  ipEstatico = false;
                }
                else {
                    ipEstatico = true;
              }
          }
  
          
          if (request->hasParam(PARAM_IP_ESTATICO, true)) {
              ip_estatico = request->getParam(PARAM_IP_ESTATICO, true)->value();
              s = ip_estatico;
              s.trim();
              strlcpy(ipEst, s.c_str(), sizeof(ipEst));
          }
           
      
          if (request->hasParam(PARAM_SUBNET, true)) {
              subnet_config = request->getParam(PARAM_SUBNET, true)->value();
              s = subnet_config;
              s.trim();
              strlcpy(subnet, s.c_str(), sizeof(subnet));
          }
  
          if (request->hasParam(PARAM_GATEWAY, true)) {
              gateway_config = request->getParam(PARAM_GATEWAY, true)->value();
              s = gateway_config;
              s.trim();
              strlcpy(gateway, s.c_str(), sizeof(gateway));
          }
      
          if (request->hasParam(PARAM_DNSSERVER, true)) {
              dnsserver_config = request->getParam(PARAM_DNSSERVER, true)->value();
              s = dnsserver_config;
              s.trim();
              strlcpy(dnsserver, s.c_str(), sizeof(dnsserver));
          }
   
          if (request->hasParam(PARAM_SOFTAP, true)) {
              softap_config = request->getParam(PARAM_SOFTAP, true)->value();
              configSoftAp = softap_config;
          }
          configSoftAp = softap_config;
         
          if (request->hasParam(PARAM_ID_NAME, true)) {
              id_config = request->getParam(PARAM_ID_NAME, true)->value();
              s = id_config;
              s.trim();
              strlcpy(id, s.c_str(), sizeof(id));
          }
  
          if (configSave()) {
            request->send(SPIFFS, "/reboot.html", "text/html");
            delay(100);
            ESP.restart();
          } 
          else {
            request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Erro ao salvar a alteração.');history.back()</script></html>"));
          }
      }
      else {
        request->send(SPIFFS, "/errorLogin.html", "text/html");
      }
   
    });


    server.on("/connectionConfig", HTTP_POST, [](AsyncWebServerRequest *request){
      if(String(http_username) == admin && String(http_password) == password_login){
        String port_mqtt_config;
        String ip_mqtt_config;
        String user_mqtt_config;
        String pw_mqtt_config;
        boolean checkMqtt_config=false;
        String s;

        memcpy(ipEst, getCharIpEst, 16);
        memcpy(subnet, getCharSubnet, 16);
        memcpy(gateway, getCharGateway, 16);
        memcpy(dnsserver, getCharDnsserver, 16);
 
        //Alteração do username
          if (request->hasParam(PARAM_PORT_MQTT , true)) {
              port_mqtt_config = request->getParam(PARAM_PORT_MQTT , true)->value();
              Serial <<"Porta MQTT: " << port_mqtt_config <<endl;
              s = port_mqtt_config;
              s.trim();
              strlcpy(portMqtt, s.c_str(), sizeof(portMqtt));
          }

          if (request->hasParam(PARAM_IP_MQTT  , true)) {
              ip_mqtt_config = request->getParam(PARAM_IP_MQTT  , true)->value();
              Serial <<"IP MQTT: " << ip_mqtt_config <<endl;
              s = ip_mqtt_config;
              s.trim();
              strlcpy(ipMqtt, s.c_str(), sizeof(ipMqtt));
          }

          if (request->hasParam(PARAM_USER_MQTT   , true)) {
              user_mqtt_config = request->getParam(PARAM_USER_MQTT   , true)->value();
              Serial <<"User MQTT: " << user_mqtt_config <<endl;
              s = user_mqtt_config;
              s.trim();
              strlcpy(userMqtt, s.c_str(), sizeof(userMqtt));
          }
          
          //Alteração da password
          if (request->hasParam(PARAM_PW_MQTT , true)) {
              pw_mqtt_config = request->getParam(PARAM_PW_MQTT , true)->value();
              Serial <<"PW MQTT: " << pw_mqtt_config <<endl;
              s = pw_mqtt_config;
              s.trim();
              if (s != "") {
                strlcpy(pwMqtt, s.c_str(), sizeof(pwMqtt));
              }
          }
       
   
          if (request->hasParam(PARAM_CHECKMQTT, true)) {
              checkMqtt_config = request->getParam(PARAM_CHECKMQTT, true)->value();
              configMqtt = checkMqtt_config;
          }
          configMqtt = checkMqtt_config;
          Serial <<"Estado MQTT: " << checkMqtt_config <<endl;
         

         if (configSave()) {
            request->send(SPIFFS, "/reboot.html", "text/html");
            delay(100);
            ESP.restart();
         } 
          else {
            request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Erro ao salvar a alteração.');history.back()</script></html>"));
          }
      }
      else {
        request->send(SPIFFS, "/errorLogin.html", "text/html");
      }
   
    });


    server.on("/statusTest", HTTP_GET, [](AsyncWebServerRequest *request){
        if(String(http_username) == admin && String(http_password) == password_login){

        File file = SPIFFS.open("/statusTest.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo dinâmico;
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#porta_websocket#")       , String(porta_websocket));

              s.replace(F("#estadoLed6#") , estadoLed6 ? "checked" : "");
              s.replace(F("#estadoButton6#") , estadoLed6 ? "true" : "false");
              s.replace(F("#Led6#") , estadoLed6 ? "color:#66bb6a" : "color:#616161");
              
              s.replace(F("#estadoLed7#") , estadoLed7 ? "checked" : "");
              s.replace(F("#estadoButton7#") , estadoLed7 ? "true" : "false");
              s.replace(F("#Led7#") , estadoLed7 ? "color:#66bb6a" : "color:#616161");
              
              s.replace(F("#estadoLed8#") , estadoLed8 ? "checked" : "");
              s.replace(F("#estadoButton8#") , estadoLed8 ? "true" : "false");
              s.replace(F("#Led8#") , estadoLed8 ? "color:#66bb6a" : "color:#616161");

               
                        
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
        
    server.onNotFound(notFound);
    server.begin();
  
    websockets.begin();
    websockets.onEvent(webSocketEvent);

   timer.attach(0.5,enviarDados);
}



void loop() 
{ 
       
    websockets.loop();
    
    dnsServer.processNextRequest();

    if(configMqtt){
      client.loop();
     
      if (!client.connected()) {
        reconnect();
      }
  
      sendMessageMqtt();
    }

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
        case 3:
        {
            pixels.setPixelColor(0, pixels.Color(0, 20, 0));
            pixels.show();
            break;
        }  
        case 4:
        {
            pixels.setPixelColor(0, pixels.Color(20, 0, 0));
            pixels.show();
            break;
        }   

             
    }
}



void enviarDados() 
{

 /* if (isnan(HTTP_USERNAME) || isnan(HTTP_PASSWORD) {
    Serial << "Falha no envio dos dados"<<endl;
    return;
    }
    */
    /*SENSOR_IN_10 = digitalRead(PUSH_BUTTON_10);
    SENSOR_IN_11 = digitalRead(PUSH_BUTTON_11);
    SENSOR_IN_12 = digitalRead(PUSH_BUTTON_12);
    SENSOR_IN_13 = digitalRead(PUSH_BUTTON_13);
    SENSOR_IN_14 = digitalRead(PUSH_BUTTON_14);
    SENSOR_IN_15 = digitalRead(PUSH_BUTTON_15);
    SENSOR_IN_16 = digitalRead(PUSH_BUTTON_16);
    SENSOR_IN_17 = digitalRead(PUSH_BUTTON_17);
    SENSOR_IN_18 = digitalRead(PUSH_BUTTON_18);
    SENSOR_IN_19 = digitalRead(PUSH_BUTTON_19);
    SENSOR_IN_33 = digitalRead(PUSH_BUTTON_33);
    SENSOR_IN_34 = digitalRead(PUSH_BUTTON_34);

      if ( SENSOR_IN_18 == LOW ){
      digitalWrite(BUILTIN_LED_8, LOW); 
      Serial <<SENSOR_IN_18<<endl;
      }
      else{
      digitalWrite(BUILTIN_LED_8, HIGH); 
      Serial <<SENSOR_IN_18<<endl;
      }
  */
   String JSON_Data = "{\"Input6\":";
          JSON_Data += estadoLed6;
          JSON_Data += "{\"Input7\":";
          JSON_Data += estadoLed7;
          JSON_Data += "{\"Led\":";
          JSON_Data += estadoLed;
          JSON_Data += "}";
          
   Serial.println(JSON_Data);
   websockets.broadcastTXT(JSON_Data);  // envia dados para todos os clientes ligados
          

}



void statusLed(int estadoLed)
{
  digitalWrite(BUILTIN_LED,estadoLed);
}

void statusLed6(int estadoLed6)
{
  digitalWrite(BUILTIN_LED_6,estadoLed6);
}

void statusLed7(int estadoLed)
{
  digitalWrite(BUILTIN_LED_7,estadoLed7);
}

void statusLed8(int estadoLed8)
{
  digitalWrite(BUILTIN_LED_8,estadoLed8);
}
