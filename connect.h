#define IP WiFi.localIP()

#define TIPO_DE_REDE REDE_CASA
#define REDE_CASA 0
#define REDE_MGERT 1

#define IP_ESTATICO_MGERT 0
#define IP_ESTATICO_CASA 1
#define IP_DHCP 2

#define PIN 18
#define NUMPIXELS 1

Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

const char* ssid;
const char* password ;

//Configuração do Wifi 
void adequirirRede(void) {
    switch (TIPO_DE_REDE)
    {
        case (REDE_CASA):
        {  
           ssid = "NOS-7BDF";  
           password = "M1QWZUNZ";   
        break;
        }
        case (REDE_MGERT): 
        {  
           ssid = "HUAWEI_B535_57A7";  
           password = "419YJ3NYLM0";      
        break;
        }
    }
}


void adequirirIp(void) { 
//Configuração do ESP32 como dp ponto de acesso e estação
  //WiFi.mode(WIFI_AP_STA); 
  
  // Ligação ao modem wi-fi
    WiFi.begin(ssid, password);

//Verificação da ligação do wi-fi a rede
    while (WiFi.status() != WL_CONNECTED) 
    {
        delay(1000);
        Serial << "...";
  
        pixels.setPixelColor(0, pixels.Color(0, 0, 20));
        pixels.show();
        delay(200);
        pixels.setPixelColor(0, pixels.Color(0, 0, 0));
        pixels.show();
    }
        Serial << " " <<endl;
        Serial << "WiFi Ligado." <<endl;
        pixels.setPixelColor(0, pixels.Color(0, 0, 20));
        pixels.show();
  
    switch (TIPO_DE_IP) 
    {
        case (IP_ESTATICO_CASA ): 
        {  
            IPAddress ip (192, 168, 1, 11);
            IPAddress subnet (255, 255, 255, 0);
            IPAddress gateway(192, 168, 1, 1);
            IPAddress DNServer (192, 168, 1, 1);
            WiFi.config(ip, DNServer, gateway, subnet);
            Serial << "Rede: " << ssid << endl;
            Serial << "Endereco IP Estatico: " << IP << endl;
            break;
        } 
        case (IP_ESTATICO_MGERT ): 
        {  
            IPAddress ip (10, 10, 0, 116);
            IPAddress subnet (255, 255, 255, 0);
            IPAddress gateway(10, 10, 0, 254);
            IPAddress DNServer (10, 10, 0, 254);
            WiFi.config(ip, DNServer, gateway, subnet);
            Serial << "Rede: " << ssid << endl;
            Serial << "Endereco IP Estatico: " << IP << endl;
            break;
        } 
       case (IP_DHCP): 
       {
            Serial << "Rede: " << ssid << endl;
            Serial << "Endereco IP Dinamico: " << IP<< endl; 
            break;
       }
    }
}
