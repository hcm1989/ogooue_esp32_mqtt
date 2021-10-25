#define IP WiFi.localIP()

#define REDE_CASA 0
#define REDE_MGERT 1

#define IP_ESTATICO_MGERT 0
#define IP_ESTATICO_CASA 1
#define IP_DHCP 2

const char* ssid;
const char* password;

void ledPixel(int led_funcao);



//Configuração do Wifi 
void adequirirRede(void)
{ 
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



void adequirirIp(void) 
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
//Configuração do ESP32 como dp ponto de acesso e estação
  //WiFi.mode(WIFI_AP_STA); 
  
  // Ligação ao modem wi-fi
    WiFi.begin(ssid, password);

//Verificação da ligação do wi-fi a rede
    while (WiFi.status() != WL_CONNECTED) 
    {
        delay(1000);
        Serial << "...";
        ledPixel(1);
    }
        Serial << " " <<endl;
        Serial << "WiFi Ligado." <<endl;
  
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
            Serial << "Endereco IP Estatico: " << IP << " Porta: "<< porta_webserver << endl;
            ledPixel(2);
            break;
        } 
        case (IP_ESTATICO_MGERT ): 
        { /* 
            IPAddress ip (10, 10, 0, 116);
            IPAddress subnet (255, 255, 255, 0);
            IPAddress gateway(10, 10, 01, 254);
            IPAddress DNServer (10, 10, 0, 254);
            WiFi.config(ip, DNServer, gateway, subnet);
            Serial << "Rede: " << ssid << endl;
            Serial << "Endereco IP Estatico: " << IP << " Porta: "<< porta_webserver << endl;
            ledPixel(2);
            break;
        } */
       case (IP_DHCP): 
       {
            wifi_config = true;
            Serial << "Rede: " << ssid << endl;
            Serial << "Endereco IP Dinamico: " << IP << " Porta: "<< porta_webserver << endl;
            Serial << "Configuração do Wifi: " << wifi_config << endl;
            ledPixel(2);
            break;
       }
    }
}
