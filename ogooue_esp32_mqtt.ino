   //Bibliotecas 
#include "sha/sha_parallel_engine.h"
#include <Streaming.h>
#include <SPI.h>
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>
#include <WebServer.h>
#include <Update.h>
#include <ESPAsyncWebServer.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include <DHT.h> 
#include <SPIFFS.h>
#include <Ticker.h>
#include <PubSubClient.h>
#include <DNSServer.h>


//Escolher do IP 
#define IP WiFi.localIP()
#define IP_AP WiFi.softAPIP()
#define HTML_RSSI WiFi.RSSI()
#define IPTeste IPAddress
#define PIN 18
#define NUMPIXELS 1
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
Ticker timer;
Ticker timer1;

const uint32_t porta_webserver = 4000;
const uint32_t porta_websocket = 4001;
const uint32_t porta_websocketsAnalog = 4002;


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


unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE  (50)
char msg[MSG_BUFFER_SIZE];
char msg1[MSG_BUFFER_SIZE];
char msgTeste[MSG_BUFFER_SIZE];
int value = 0;

WiFiClient espClient;
PubSubClient client(espClient);

bool wifi_tipo = false;
bool errorLogin = false;

//OUTPUT
#define BUILTOUT_LED_33 33
#define BUILTOUT_LED_34 34
#define BUILTOUT_LED_35 35
#define BUILTOUT_LED_36 36
#define BUILTOUT_LED_39 39

int estadoLed33;
int estadoLed34;
int estadoLed35;
int estadoLed36;
int estadoLed39;


//INPUT
#define BUILTIN_6 6
#define BUILTIN_7 7
#define BUILTIN_8 8
#define BUILTIN_9 9
#define BUILTIN_10 10
#define BUILTIN_11 11
#define BUILTIN_12 12
#define BUILTIN_13 13
#define BUILTIN_14 14
#define BUILTIN_15 15
#define BUILTIN_16 16
#define BUILTIN_17 17
#define BUILTIN_19 19
#define BUILTIN_20 20
#define BUILTIN_37 37
#define BUILTIN_38 38

#define DHTPIN_5 5
#define DHTPIN_21 21
#define DHTTYPE    DHT11
DHT dht_5(DHTPIN_5, DHTTYPE);
DHT dht_21(DHTPIN_21, DHTTYPE);
float h_5;
float t_5;
float h_21;
float t_21;

int countError5;
int countError21;

int ERRODHT_5;
int ERRODHT_21;

int SENSOR_INPUT_6;
int SENSOR_INPUT_7;
int SENSOR_INPUT_8;
int SENSOR_INPUT_9;
int SENSOR_INPUT_10;
int SENSOR_INPUT_11;
int SENSOR_INPUT_12;
int SENSOR_INPUT_13;
int SENSOR_INPUT_14;
int SENSOR_INPUT_15;
int SENSOR_INPUT_16;
int SENSOR_INPUT_17;
int SENSOR_INPUT_19;
int SENSOR_INPUT_20;
int SENSOR_INPUT_37;
int SENSOR_INPUT_38;


//Dimensionamento do JSON
const size_t JSON_SIZE =  JSON_OBJECT_SIZE(18) + 613;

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

String admin;
String password_login;

String html_ssid = "n.d.";
String html_statusWifi = "Desligado";

int statusRssi_dashboard;
int statusMQTT_dashboard;
int html_statusMQTT;

String html_statusMQTTColor ="color:#616161";
int html_statusErroMQTT;
//#include "connect.h"

char getCharIpEst[16];
char getCharSubnet[16];
char getCharGateway[16];
char getCharDnsserver[16];

bool shouldReboot = false;

const uint32_t chipID = (uint32_t)(ESP.getEfuseMac() >> 32); //O ID exclusivo do Chip
const String CHIP_ID = String(chipID); // Apresentar no code HTML
const String VERSION = "1.1.1"; //Versão de actualização

AsyncWebServer server(porta_webserver);

WebSocketsServer websockets(porta_websocket);
WebSocketsServer websocketsAnalog(porta_websocketsAnalog);


void enviarDados();
void enviarDadosDigitalInOut();


String hexStr(const unsigned long &h, const byte &l = 4) 
{
  // Retorna valor em formato hexadecimal
  String s;
  s= String(h, HEX);
  s.toUpperCase();
  s = ("00000000" + s).substring(s.length() + 4 - l);
  return s;
}



String deviceID()
{ 
  return "ESP32Client-" + hexStr(ESP.getEfuseMac());
}



void setupWifi()
{
    if (configWifi == true){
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
                  configWifiFalha = false;
                  ledPixel(2);
                  break;
             }
             case (0): 
             {
                  configWifiFalha = false;
                  html_statusWifi = "Ligado";
                  Serial << "Estado:" << html_statusWifi << endl;
                  Serial << "Rede: " << ssid_wifi << endl;
                  Serial << "Endereco IP Dinamico: " << IP << " Porta: "<< porta_webserver << endl;
                  ledPixel(2);
                  break;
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
    if (configSoftAp || configWifiFalha){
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



int getSinalEstadoWifi()
{
  int statusRssi;
  //Serial << "Sinal RSSI: " << String(HTML_RSSI)<< endl;
  if (HTML_RSSI > -50)
  {
    statusRssi=0;
  }
  if ((-50 > HTML_RSSI) && (HTML_RSSI < -60))
  {
    statusRssi=1;
  }
    if ((-60 > HTML_RSSI) && (HTML_RSSI < -70))
  {
    statusRssi=2;
  }
  if (HTML_RSSI < -70)
  {
    statusRssi=3;
  }  
  if (HTML_RSSI == 0)
  {
    //html_statusRssi = "n.d";
    statusRssi=4;
  }
 //Serial << "Estado int RSSI: " << String(statusRssi)<< endl;
   return statusRssi;
}



class CaptiveRequestHandler : public AsyncWebHandler 
{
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
              s.replace(F("#porta_websocketsAnalog#")       , String(porta_websocketsAnalog));
              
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



uint8_t* getIpBytes(char* ip) 
{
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



uint32_t* getPort(char* port) 
{
    uint32_t* portBytes = (uint32_t*)malloc(sizeof(uint32_t));
    int index = 0;
    
    portBytes[index] = atoi(port);
    
    return portBytes;
}



// Função  com valores de defeito ------------------------------
void  configReset() 
{
  //configuração de Defeito
  strlcpy(id, "Ogooue Client", sizeof(id)); 
  strlcpy(ssid_wifi, "", sizeof(ssid_wifi)); 
  strlcpy(pw, "", sizeof(pw)); 
  strlcpy(http_username, "Ogooue", sizeof(http_username)); 
  strlcpy(http_password, "admin", sizeof(http_password));
  strlcpy(ipEst, "0.0.0.0", sizeof(ipEst));
  strlcpy(subnet, "250.250.250.0", sizeof(subnet));
  strlcpy(gateway, "0.0.0.0", sizeof(gateway));
  strlcpy(dnsserver, "0.0.0.0", sizeof(dnsserver));
  strlcpy(portMqtt, "1883", sizeof(portMqtt));
  strlcpy(ipMqtt, "10.10.0.104", sizeof(ipMqtt));
  strlcpy(userMqtt, "admin", sizeof(userMqtt)); 
  strlcpy(pwMqtt, "admin", sizeof(pwMqtt));
  ipEstatico = false;
  configMqtt = false;
  configSoftAp = true; 
  configWifi = false;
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
    ipEstatico = jsonConfig["ipEstatico"]     | false;
    configMqtt = jsonConfig["configMqtt"]     | false;
    configSoftAp = jsonConfig["configSoftAp"]     | true;
    configWifi = jsonConfig["configWifi"]     | false;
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


    if ((String)topic == "inTopic"){
      // Switch on the LED if an 1 was received as first character
      if ((char)payload[0] == '0'){
        estadoLed33=0;
        statusLed33(estadoLed33);
            snprintf (msgTeste, MSG_BUFFER_SIZE, "Teste 33 %ld", estadoLed33);
    Serial << "Publish message: " <<endl;
    Serial << msgTeste << endl;
    client.publish("outTopic2", msgTeste); 
        //digitalWrite(BUILTIN_LED, LOW);   // Turn the LED on (Note that LOW is the voltage level
        // but actually the LED is on; this is because
        // it is active low on the ESP-01)
      } 
      else {
        //digitalWrite(BUILTIN_LED, HIGH);  // Turn the LED off by making the voltage HIGH
        estadoLed33=1;
        statusLed33(estadoLed33);
            snprintf (msgTeste, MSG_BUFFER_SIZE, "Teste 33 %ld", estadoLed33);
    Serial << "Publish message: " <<endl;
    Serial << msgTeste << endl;
    client.publish("outTopic2", msgTeste); 
      }
    }
    
    if ((String)topic == "inTopic1"){
        if ((char)payload[0] == '0'){
          estadoLed34=0;
          statusLed34(estadoLed33);
        } 
        else {
          estadoLed34=1;
          statusLed34(estadoLed33);
        }
    }
      
}



void reconnect() 
{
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
      client.publish("outTopic1", "channel teste");
      client.publish("outTopic2", "channel teste");
      // ... and resubscribe
      client.subscribe("inTopic");
      client.subscribe("inTopic1");
    } 
    else {
      html_statusErroMQTT=1;
      Serial << "failed, rc=" <<  client.state() << " try again in 5 seconds" << endl;
      // Wait 5 seconds before retrying
      delay(300);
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
    snprintf (msg1, MSG_BUFFER_SIZE, "estadoLed33 #%ld", estadoLed33);
    Serial << "Publish message: " <<endl;
    Serial << msg << endl;
    client.publish("outTopic", msg); 
    client.publish("outTopic1", msg1); 
  }
}
/*
void sendMessageMqttTeste()
{


    snprintf (msgTeste, MSG_BUFFER_SIZE, "Teste 33 %ld", estadoLed33);
    Serial << "Publish message: " <<endl;
    Serial << msgTeste << endl;
    client.publish("outTopic2", msgTeste); 
  
}

*/

void onUpload(AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final)
{
  //Handle upload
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
            IPAddress ip2 = websocketsAnalog.remoteIP(num);
            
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
            

            estadoLed33 = doc["Output33"];// Estado 0 ou 1
            statusLed33(estadoLed33);

            estadoLed34 = doc["Output34"];// Estado 0 ou 1
            statusLed34(estadoLed34);
            
            estadoLed35 = doc["Output35"];// Estado 0 ou 1
            statusLed35(estadoLed35);

            estadoLed36 = doc["Output36"];// Estado 0 ou 1
            statusLed36(estadoLed36);

            estadoLed39 = doc["Output39"];// Estado 0 ou 1
            statusLed39(estadoLed39);             
            }          
}



void setup()
{
    pinMode(BUILTIN_6, INPUT); 
    pinMode(BUILTIN_7, INPUT);
    pinMode(BUILTIN_8, INPUT); 
    pinMode(BUILTIN_9, INPUT); 
    pinMode(BUILTIN_11, INPUT); 
    pinMode(BUILTIN_12, INPUT); 
    pinMode(BUILTIN_13, INPUT); 
    pinMode(BUILTIN_14, INPUT); 
    pinMode(BUILTIN_15, INPUT); 
    pinMode(BUILTIN_16, INPUT); 
    pinMode(BUILTIN_17, INPUT); 
    pinMode(BUILTIN_19, INPUT); 
    pinMode(BUILTIN_20, INPUT); 
    pinMode(BUILTIN_37, INPUT); 
    pinMode(BUILTIN_38, INPUT); 

    pinMode(BUILTOUT_LED_33, OUTPUT);
    pinMode(BUILTOUT_LED_34, OUTPUT);
    pinMode(BUILTOUT_LED_35, OUTPUT);
    pinMode(BUILTOUT_LED_36, OUTPUT);
    pinMode(BUILTOUT_LED_39, OUTPUT);
    html_statusErroMQTT=0;
    pixels.begin();
    //adequirirRede();
    Serial.begin(115200); 
    dht_5.begin();
    dht_21.begin();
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

    server.on("/dashboard.js", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/js/dashboard.js", "text/javascript");
    });


    server.on("/dashboardDHT.js", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/js/dashboardDHT.js", "text/javascript");
    });

    server.on("/statusInput.js", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/js/statusInput.js", "text/javascript");
    });

    server.on("/statusOutput.js", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/js/statusOutput.js", "text/javascript");
    });

    server.on("/update.js", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/js/update.js", "text/javascript");
    });

    server.on("/setup.js", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/js/setup.js", "text/javascript");
    });
  
    server.on("/materialize.min.css", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/css/materialize.min.css", "text/css");
    });

    server.on("/materialize.css", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/css/materialize.css", "text/css");
    });
  
    server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest * request) 
    {
        request->send(SPIFFS, "/favicon.ico", "text/plain");
    });

    server.on("/rebootSetup", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
       if(String(http_username) == admin && String(http_password) == password_login){
         request->send(SPIFFS, "/rebootSetup.html", "text/html");  
         delay(200);
         ESP.restart();     

      }else {
           request->send(SPIFFS, "/errorLogin.html", "text/html");  
      } 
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
     // WiFi.softAP(id);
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

// HTML root
    server.on("/", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
          File file = SPIFFS.open("/IndexDashboard.html", "r");
            if (file) {
              file.setTimeout(200);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#id#")       , id);
              s.replace(F("#ssid_wifi#")       , ssid_wifi);
              
              s.replace(F("#ip#")       , ipStr(IP));
              
              s.replace(F("#porta_webserver#")       , String(porta_webserver));
              s.replace(F("#porta_websocketsAnalog#")       , String(porta_websocketsAnalog)); 
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#porta_websocket#")       , String(porta_websocket));
              s.replace(F("#html_statusWifi#")       , String(html_statusWifi));

              s.replace(F("#portMqtt#")       , portMqtt);
              s.replace(F("#ipMqtt#")       , ipMqtt);      
              s.replace(F("#userMqtt#")       , userMqtt);

              s.replace(F("#estadoConfigSoftAp#") , configSoftAp ? "Ligado" : "Desligado");
              s.replace(F("#estadoConfigSoftApColor#") , configSoftAp ? "color:#66bb6a" : "color:#616161");
              s.replace(F("#NomeAP#")       , id);
              s.replace(F("#clientState#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "Falha na ligação" : "");
              s.replace(F("#clientStateColor#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "color:red" : "color:#eeeeee ");
              
              //Enviar os dados
              request->send(200, F("text/html"), s);
   
            } 
            else {
              server.onNotFound(notFile);
            }     
    });


     server.on("/login", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
        request->send(SPIFFS, "/homeIndex.html", "text/html");     
    });


    //HTML dashboard
    server.on("/dashboard", HTTP_POST, [](AsyncWebServerRequest *request)
    {

        if (request->hasParam(PARAM_USER, true)) {
            admin = request->getParam(PARAM_USER, true)->value();
        }
        if (request->hasParam(PARAM_PASSWORD, true)) {
            password_login = request->getParam(PARAM_PASSWORD, true)->value();
        }
        
        if((String(http_username) == admin && String(http_password) == password_login)&& !html_statusErroMQTT){

          File file = SPIFFS.open("/dashboard.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#id#")       , id);
              s.replace(F("#ssid_wifi#")       , ssid_wifi);
              
              s.replace(F("#ip#")       , ipStr(IP));
              s.replace(F("#porta_webserver#")       , String(porta_webserver));              
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#porta_websocket#")       , String(porta_websocket));
              s.replace(F("#porta_websocketsAnalog#")       , String(porta_websocketsAnalog));
              s.replace(F("#html_statusWifi#")       , String(html_statusWifi));

              s.replace(F("#portMqtt#")       , portMqtt);
              s.replace(F("#ipMqtt#")       , ipMqtt);      
              s.replace(F("#userMqtt#")       , userMqtt);

              s.replace(F("#estadoConfigSoftAp#") , configSoftAp ? "Ligado" : "Desligado");
              s.replace(F("#estadoConfigSoftApColor#") , configSoftAp ? "color:#66bb6a" : "color:#616161");
              s.replace(F("#NomeAP#")       , id);
              s.replace(F("#clientState#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "Falha na ligação" : "");
              s.replace(F("#clientStateColor#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "color:red" : "color:#eeeeee ");
              

              //Enviar os dados
              request->send(200, F("text/html"), s);  
            } 
            else {
              server.onNotFound(notFile);
            }   
        }else if((String(http_username) == admin && String(http_password) == password_login)&& html_statusErroMQTT){

           File file = SPIFFS.open("/connectMQTT.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#ipMqtt#")       , ipMqtt);
              s.replace(F("#checkConfigMqtt#")  ,  configMqtt ? " checked" : "");
              
              s.replace(F("#clientState#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "Falha na ligação" : "Ligado");
              s.replace(F("#clientStateColor#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "color:red" : "color:green");

              //Enviar os dados
              request->send(200, F("text/html"), s);  
            }else {
              server.onNotFound(notFile);
            }           
        }else {
          request->send(SPIFFS, "/errorLogin.html", "text/html");
        }
    });


    server.on("/setup", HTTP_GET, [](AsyncWebServerRequest *request)
    {
        if((String(http_username) == admin && String(http_password) == password_login)&& !html_statusErroMQTT){

        File file = SPIFFS.open("/setup.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo ;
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
        } else if((String(http_username) == admin && String(http_password) == password_login)&& html_statusErroMQTT){

           File file = SPIFFS.open("/connectMQTT.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#ipMqtt#")       , ipMqtt);
              s.replace(F("#checkConfigMqtt#")  ,  configMqtt ? " checked" : "");
              
              s.replace(F("#clientState#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "Falha na ligação" : "Ligado");
              s.replace(F("#clientStateColor#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "color:red" : "color:green");

              //Enviar os dados
              request->send(200, F("text/html"), s);  
            }else {
              server.onNotFound(notFile);
            }           
        }else {
            request->send(SPIFFS, "/errorLogin.html", "text/html");
         }
    });


  // upload a file to /upload
    server.on("/upload", HTTP_POST, [](AsyncWebServerRequest *request)
    {
      request->send(200);
    }, onUpload);
  
    // send a file when /index is requested
    server.on("/index", HTTP_ANY, [](AsyncWebServerRequest *request)
    {
      request->send(SPIFFS, "/index.html");
    });


    server.on("/update", HTTP_GET, [](AsyncWebServerRequest *request)
    {
        if((String(http_username) == admin && String(http_password) == password_login)&& !html_statusErroMQTT){
          
          File file = SPIFFS.open("/update.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#CHIP_ID#")       , String(CHIP_ID));
              s.replace(F("#VERSION#")       , String(VERSION));
              

              //Enviar os dados
              request->send(200, F("text/html"), s);  
            }else {
              server.onNotFound(notFile);
            }   
        }else if((String(http_username) == admin && String(http_password) == password_login)&& html_statusErroMQTT){

           File file = SPIFFS.open("/connectMQTT.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#ipMqtt#")       , ipMqtt);
              s.replace(F("#checkConfigMqtt#")  ,  configMqtt ? " checked" : "");
              
              s.replace(F("#clientState#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "Falha na ligação" : "Ligado");
              s.replace(F("#clientStateColor#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "color:red" : "color:green");

              //Enviar os dados
              request->send(200, F("text/html"), s);  
            }else {
              server.onNotFound(notFile);
            }          
        }else {
          request->send(SPIFFS, "/errorLogin.html", "text/html");
        }
    });    
    

    server.on("/update", HTTP_POST, [](AsyncWebServerRequest *request)
    {
      shouldReboot = !Update.hasError();

      if (shouldReboot) {
            request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('OK');history.back()</script></html>"));
          } 
          else {
            request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('FAIL');history.back()</script></html>"));
          }
      delay(500);
      ESP.restart();
    },[](AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final){
    if(!index){
      Serial.printf("Update Start: %s\n", filename.c_str());
      //Update.runAsync(true);
      if(!Update.begin()){
        Update.printError(Serial);
      }
    }  Serial.printf("Update Start: %s\n", filename.c_str());
    if(!Update.hasError()){
      if(Update.write(data, len) != len){
        Update.printError(Serial);
      }
    }
    if(final){
      if(Update.end(true)){
        Serial.printf("Update Success: %uB\n", index+len);
      } else {
        Update.printError(Serial);
      }
    }
  });


    server.on("/userConfig", HTTP_POST, [](AsyncWebServerRequest *request)
    {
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
    

    server.on("/networkConfig", HTTP_POST, [](AsyncWebServerRequest *request)
    {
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
              if(s == ""){
                s = deviceID();
              }
              strlcpy(id, s.c_str(), sizeof(id));
          }
  
          if (configSave()) {
            request->send(SPIFFS, "/rebootSetup.html", "text/html");
            delay(200);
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


    server.on("/connectionConfig", HTTP_POST, [](AsyncWebServerRequest *request)
    {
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
            request->send(SPIFFS, "/rebootSetup.html", "text/html");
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


    server.on("/statusInputOutput", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
      if((String(http_username) == admin && String(http_password) == password_login)&& !html_statusErroMQTT){
                
        File file = SPIFFS.open("/statusInputOutput.html", "r");
            if (file) {
              file.setTimeout(200);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo dinâmico;
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#porta_websocket#")       , String(porta_websocket));
              s.replace(F("#porta_websocketsAnalog#")       , String(porta_websocketsAnalog));

              s.replace(F("#estadoLed33#") , estadoLed33 ? "checked" : "");
              s.replace(F("#estadoButton33#") , estadoLed33 ? "true" : "false");
              s.replace(F("#estadoButtonBinario33#") , estadoLed33 ? "1" : "0");
              s.replace(F("#Led33#") , estadoLed33 ? "color:#66bb6a" : "color:#616161");
              s.replace(F("#screenLed33#") , estadoLed33 ? "Ligado" : "Desligado");

              s.replace(F("#estadoLed34#") , estadoLed34 ? "checked" : "");
              s.replace(F("#estadoButton34#") , estadoLed34 ? "true" : "false");
              s.replace(F("#estadoButtonBinario34#") , estadoLed34 ? "1" : "0");
              s.replace(F("#Led34#") , estadoLed34 ? "color:#66bb6a" : "color:#616161");
              s.replace(F("#screenLed34#") , estadoLed34 ? "Ligado" : "Desligado");

              s.replace(F("#estadoLed35#") , estadoLed35 ? "checked" : "");
              s.replace(F("#estadoButton35#") , estadoLed35 ? "true" : "false");
              s.replace(F("#estadoButtonBinario35#") , estadoLed35 ? "1" : "0");
              s.replace(F("#Led35#") , estadoLed35 ? "color:#66bb6a" : "color:#616161");
              s.replace(F("#screenLed35#") , estadoLed35 ? "Ligado" : "Desligado");

              s.replace(F("#estadoLed36#") , estadoLed36 ? "checked" : "");
              s.replace(F("#estadoButton36#") , estadoLed36 ? "true" : "false");
              s.replace(F("#estadoButtonBinario36#") , estadoLed36 ? "1" : "0");
              s.replace(F("#Led36#") , estadoLed36 ? "color:#66bb6a" : "color:#616161");
              s.replace(F("#screenLed36#") , estadoLed36 ? "Ligado" : "Desligado");

              s.replace(F("#estadoLed39#") , estadoLed39 ? "checked" : "");
              s.replace(F("#estadoButton39#") , estadoLed39 ? "true" : "false");
              s.replace(F("#estadoButtonBinario39#") , estadoLed39 ? "1" : "0");
              s.replace(F("#Led39#") , estadoLed39 ? "color:#66bb6a" : "color:#616161");
              s.replace(F("#screenLed39#") , estadoLed39 ? "Ligado" : "Desligado");
                      
              //Enviar os dados
              request->send(200, F("text/html"), s);
            } 
            else {
              server.onNotFound(notFile);
            }  
            }else if((String(http_username) == admin && String(http_password) == password_login)&& html_statusErroMQTT){

            File file = SPIFFS.open("/connectMQTT.html", "r");
              if (file) {
                file.setTimeout(100);
                String s = file.readString();
                file.close();
                // Atualiza conteúdo 
                s.replace(F("#http_username#")       , http_username);
                s.replace(F("#ipMqtt#")       , ipMqtt);
                s.replace(F("#checkConfigMqtt#")  ,  configMqtt ? " checked" : "");
                
                s.replace(F("#clientState#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "Falha na ligação" : "Ligado");
                s.replace(F("#clientStateColor#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "color:red" : "color:green");
  
                //Enviar os dados
                request->send(200, F("text/html"), s);  
              } else {
              server.onNotFound(notFile);
              }          
          }else {
           request->send(SPIFFS, "/errorLogin.html", "text/html");  
        }
    });


    server.on("/reconfig", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
       if(String(http_username) == admin && String(http_password) == password_login){
         
         configReset();
         
          if (configSave()) {
            request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Configuração reiniciada com sucesso.');window.location = '/login'</script></html>"));
          } else {
            request->send(200, F("text/html"), F("<html><meta charset='UTF-8'><script>alert('Falha ao reiniciar a configuração.');history.back()</script></html>"));
          }  

      }else {
           request->send(SPIFFS, "/errorLogin.html", "text/html");  
      } 
    });


    server.on("/ipRemoto", HTTP_GET, [](AsyncWebServerRequest *request)
    {
      
        if((String(http_username) == admin && String(http_password) == password_login)&& !html_statusErroMQTT){
          
          File file = SPIFFS.open("/ipRemoto.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#IPRemoto0#")       , ipStr(websockets.remoteIP(0)));
              s.replace(F("#IPRemoto1#")       , ipStr(websockets.remoteIP(1)));
              s.replace(F("#IPRemoto2#")       , ipStr(websockets.remoteIP(2)));
              s.replace(F("#IPRemoto3#")       , ipStr(websockets.remoteIP(3)));

              //Enviar os dados
              request->send(200, F("text/html"), s);  
            }else {
              server.onNotFound(notFile);
            }   
        }else if((String(http_username) == admin && String(http_password) == password_login)&& html_statusErroMQTT){

           File file = SPIFFS.open("/connectMQTT.html", "r");
            if (file) {
              file.setTimeout(100);
              String s = file.readString();
              file.close();
              // Atualiza conteúdo 
              s.replace(F("#http_username#")       , http_username);
              s.replace(F("#ipMqtt#")       , ipMqtt);
              s.replace(F("#checkConfigMqtt#")  ,  configMqtt ? " checked" : "");
              
              s.replace(F("#clientState#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "Falha na ligação" : "Ligado");
              s.replace(F("#clientStateColor#") , (configMqtt && (client.state()== -2 || client.state()== -1)) ? "color:red" : "color:green");

              //Enviar os dados
              request->send(200, F("text/html"), s);  
            }else {
              server.onNotFound(notFile);
            }          
        }else {
          request->send(SPIFFS, "/errorLogin.html", "text/html");
        }
    });    


    server.on("/reboot", HTTP_GET, [](AsyncWebServerRequest * request)
    { 
       if(String(http_username) == admin && String(http_password) == password_login){
         request->send(SPIFFS, "/reboot.html", "text/html");  
         delay(200);
         ESP.restart();     

      }else {
           request->send(SPIFFS, "/errorLogin.html", "text/html");  
      } 
    });


    server.on("/logout", HTTP_POST, [](AsyncWebServerRequest * request)
    { 
       if(String(http_username) == admin && String(http_password) == password_login){
         admin = "";
         password_login="";
         request->send(SPIFFS, "/homeIndex.html", "text/html");     
       }else {
         request->send(SPIFFS, "/errorLogin.html", "text/html");  
      }
    });


    server.onFileUpload(onUpload);
    server.onNotFound(notFound);
    server.begin();
  
    websockets.begin();
    websocketsAnalog.begin();
    
    websockets.onEvent(webSocketEvent);
    websocketsAnalog.onEvent(webSocketEvent);

    //Ligação doMQTT
    client.setServer(ipMqtt, portMqttBytes[0]); 
    client.setCallback(callback);


    timer.attach(0.1,enviarDadosDigitalInOut);
    timer1.attach(2,enviarDados);
}



void loop() 
{       
    websockets.loop();
    websocketsAnalog.loop();
     //websockets.broadcastTXT(JSON_Data);
     
    dnsServer.processNextRequest();

    if(configMqtt){
      client.loop();
      if (!client.connected()) {
        reconnect();
      }
      html_statusErroMQTT=0;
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



int getStatusMqtt()
{
    if (configMqtt){
      html_statusMQTT = client.state();
    }else{
      html_statusMQTT =8;
    }
    return html_statusMQTT;
}




void enviarDadosDigitalInOut() 
{
      SENSOR_INPUT_6 = digitalRead(BUILTIN_6);
      SENSOR_INPUT_7 = digitalRead(BUILTIN_7);
      SENSOR_INPUT_8 = digitalRead(BUILTIN_8);
      SENSOR_INPUT_9 = digitalRead(BUILTIN_9);
      SENSOR_INPUT_10 = digitalRead(BUILTIN_10);
      SENSOR_INPUT_11 = digitalRead(BUILTIN_11);
      SENSOR_INPUT_12 = digitalRead(BUILTIN_12);
      SENSOR_INPUT_13 = digitalRead(BUILTIN_13);
      SENSOR_INPUT_14 = digitalRead(BUILTIN_14);
      SENSOR_INPUT_15 = digitalRead(BUILTIN_15);
      SENSOR_INPUT_16 = digitalRead(BUILTIN_16);
      SENSOR_INPUT_17 = digitalRead(BUILTIN_17);
      SENSOR_INPUT_19 = digitalRead(BUILTIN_19);
      SENSOR_INPUT_20 = digitalRead(BUILTIN_20);
      SENSOR_INPUT_37 = digitalRead(BUILTIN_37);
      SENSOR_INPUT_38 = digitalRead(BUILTIN_38);

      statusMQTT_dashboard =getStatusMqtt();
      
      String JSON_Data_Input = "{\"Input6\":";
      JSON_Data_Input += SENSOR_INPUT_6;
      JSON_Data_Input += ",\"Input7\":";
      JSON_Data_Input += SENSOR_INPUT_7;
      JSON_Data_Input += ",\"Input8\":";
      JSON_Data_Input += SENSOR_INPUT_8;
      JSON_Data_Input += ",\"Input9\":";
      JSON_Data_Input += SENSOR_INPUT_9;
      JSON_Data_Input += ",\"Input10\":";
      JSON_Data_Input += SENSOR_INPUT_10;
      JSON_Data_Input += ",\"Input11\":";
      JSON_Data_Input += SENSOR_INPUT_11;
      JSON_Data_Input += ",\"Input12\":";
      JSON_Data_Input += SENSOR_INPUT_12;
      JSON_Data_Input += ",\"Input13\":";
      JSON_Data_Input += SENSOR_INPUT_13;
      JSON_Data_Input += ",\"Input14\":";
      JSON_Data_Input += SENSOR_INPUT_14;
      JSON_Data_Input += ",\"Input15\":";
      JSON_Data_Input += SENSOR_INPUT_15;
      JSON_Data_Input += ",\"Input16\":";
      JSON_Data_Input += SENSOR_INPUT_16;
      JSON_Data_Input += ",\"Input17\":";
      JSON_Data_Input += SENSOR_INPUT_17;
      JSON_Data_Input += ",\"Input19\":";
      JSON_Data_Input += SENSOR_INPUT_19;
      JSON_Data_Input += ",\"Input20\":";
      JSON_Data_Input += SENSOR_INPUT_20;
      JSON_Data_Input += ",\"Input37\":";
      JSON_Data_Input += SENSOR_INPUT_37;
      JSON_Data_Input += ",\"Input38\":";
      JSON_Data_Input += SENSOR_INPUT_38;
      JSON_Data_Input += ",\"estMQTT\":";
      JSON_Data_Input += statusMQTT_dashboard;
      JSON_Data_Input += ",\"Output33\":";
      JSON_Data_Input += estadoLed33;
      JSON_Data_Input += ",\"Output34\":";
      JSON_Data_Input += estadoLed34;
      JSON_Data_Input += ",\"Output35\":";
      JSON_Data_Input += estadoLed35;
      JSON_Data_Input += ",\"Output36\":";
      JSON_Data_Input += estadoLed36;
      JSON_Data_Input += ",\"Output39\":";
      JSON_Data_Input += estadoLed39;
      JSON_Data_Input += "}";
      
      websockets.broadcastTXT(JSON_Data_Input);
}



void enviarDados() 
{
      h_5 = dht_5.readHumidity();
      t_5 = dht_5.readTemperature();      
      if ((isnan(h_5) || isnan(t_5))&& countError5 < 4) {
      //Serial<<"Erro no sensor DHT11_5!"<<endl;
        ERRODHT_5 = 1;
        countError5 ++;
      return;
      }else if (countError5 > 3 && (isnan(h_5) || isnan(t_5))){
        //Serial << "TEste_5  5: "<<countError5<<endl;
        ERRODHT_5 = 1;
        h_5=0.0;
        t_5=0.0;
      }else {
        ERRODHT_5 = 0; 
        countError5 = 0;
      }

      h_21 = dht_21.readHumidity();
      t_21 = dht_21.readTemperature();
      if ((isnan(h_21) || isnan(t_21))&& countError21 < 4) {
      //Serial<<"Erro no sensor DHT11_5!"<<endl;
        ERRODHT_21 = 1;
        countError21 ++;
      return;
      }else if (countError21 > 3 && (isnan(h_21) || isnan(t_21))){
        //Serial << "TEste_5  5: "<<countError5<<endl;
        ERRODHT_21 = 1;
        h_21=0.0;
        t_21=0.0;
      }else {
        ERRODHT_21 = 0; 
        countError21 = 0;
      }
   
      statusRssi_dashboard = getSinalEstadoWifi();

      String JSON_Data = "{\"temp5\":";
      JSON_Data += t_5;
      JSON_Data += ",\"hum5\":";
      JSON_Data += h_5;
      JSON_Data += ",\"sensorErrorDHT5\":";
      JSON_Data += ERRODHT_5;
      JSON_Data += ",\"temp21\":";
      JSON_Data += t_21;
      JSON_Data += ",\"hum21\":";
      JSON_Data += h_21;
      JSON_Data += ",\"sensorErrorDHT21\":";
      JSON_Data += ERRODHT_21;
      JSON_Data += ",\"RSSI\":";
      JSON_Data += statusRssi_dashboard;
      JSON_Data += "}";

   Serial.println(JSON_Data);
   websocketsAnalog.broadcastTXT(JSON_Data);  // envia dados para todos os clientes ligados
}



void statusLed33(int estadoLed)
{
  digitalWrite(BUILTOUT_LED_33,estadoLed);
}

void statusLed34(int estadoLed)
{
  digitalWrite(BUILTOUT_LED_34,estadoLed);
}

void statusLed35(int estadoLed)
{
  digitalWrite(BUILTOUT_LED_35,estadoLed);
}

void statusLed36(int estadoLed)
{
  digitalWrite(BUILTOUT_LED_36,estadoLed);
}

void statusLed39(int estadoLed)
{
  digitalWrite(BUILTOUT_LED_39,estadoLed);
}
