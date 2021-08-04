const uint32_t PORTA = 4000;

//Informações técnicas
const uint32_t chipID = (uint32_t)(ESP.getEfuseMac() >> 32); //O ID exclusivo do Chip
const String CHIP_ID = "<p> Chip ID: " + String(chipID) + "</p>"; // Apresentar no code HTML
const String VERSION = "<p> Versão: 1.0 </p>"; //Versão de actualização

// Concatenação das Informações técnicas
const String INFOS = VERSION + CHIP_ID;

// Verificação da autorização do OTA
boolean OTA_AUTORIZADO = false;

const char* PARAM_USER = "user";
const char* PARAM_PASSWORD = "password";

const String HTTP_USERNAME = "admin";
const String HTTP_PASSWORD = "admin";


void notFound(AsyncWebServerRequest *request) {
    request->send(404, "text/plain", "Not found");
}

//WebServer server(PORTA);
AsyncWebServer server(PORTA);

//Páginas HTML OTA WEBSERVER index
const char homeIndex[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <!--Import Google Icon Font-->
    <link href="https://fonts.googleapis.com/icon?family=Material+Icons" rel="stylesheet">
    <!--Import materialize.css-->
    <link type="text/css" rel="stylesheet" href="materialize.min.css"  media="screen,projection"/>

    <!--Let browser know website is optimized for mobile-->
    <meta name="viewport" content="width=device-width, initial-scale=1.0"/>
    <script type="text/javascript" src="materialize.js"></script>
    <title>Page Title</title>

</head>
<body style="background:#F2F2F2">
    <div class="container">
        <p style="margin-top: 8em">
        </p>

      <div class="row">
        <div class="col s6">
          <img class="responsive-img" src="logoOgooue" width="250">
          <h2><span style="color:#fb8c00">Juntos</span> <span style="color:#8bc34a">Inovamos</span></h2>
        </div>
        
        <div class="col s6">
          <div class="card white" style="border-radius:10px">
            <div class="card-content white-black" >
                <div class="row">
                <form  action="/login" method="post" enctype="multipart/form-data">
                  <div class="input-field col s12">
                    <input id="admin" type="text" class="validate" name="user">
                    <label for="admin">Administrador</label>
                  </div>
                  
                  <div class="input-field col s12">
                    <input id="password" type="password" class="validate" type="password" name="password">
                    <label for="password">Palavra-passe</label>
                  </div>
                  
                  <div class="center">
                    <div class="input-field col s12">
                      <input class="waves-light btn"   style="border-radius:5px" type="submit"  value="Iniciar sessão">
                    </div>
                  </div>
                </form>
                </div>
            </div>
          </div >
        </div>
        
      </div>
  <p style="margin-top: 23em">
  </p>

  </div>
    <div class="row">
      <div class="center">
        <div class="col s12">
          <h6>Patrocinadores:</h6>
          <img class="responsive-img" src="logoMgert" width="200" >    <img class="responsive-img" src="logoEst" width="100" height="10">
        </div>
      </div>
    </div>
</body>
</html>)=====";




void otaWebServerPag(void) {

  server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/html", homeIndex);
  });

  server.on("/logoOgooue", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/image/logo.png", "image/png");
  });
  server.on("/logoMgert", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/image/Logo_MGERT.png", "image/png");
  });
  server.on("/logoEst", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/image/Logo_EST.png", "image/png");
  });
  server.on("/materialize.js", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/js/materialize.js", "text/javascript");
  });

  server.on("/materialize.min.css", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/css/materialize.min.css", "text/css");
  });

  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/favicon.ico", "text/plain");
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
          request->send(200, "text/plain", "Username: " + admin + "\n" + "Password: " + password );
          Serial << admin << endl;
          Serial << password << endl;
        }
        else{
          //server.onNotFound(notFound);
          request->send(200, "text/plain", "Nome do utilizador invalido e Password invalida");
          Serial << "Nome do utilizador invalido e Password invalida" << endl;
        }
  });

        // Send a GET request to <IP>/get?message=<message>
    server.on("/getLogin", HTTP_GET, [] (AsyncWebServerRequest *request) {
        String admin;
        String password;
        if (request->hasParam(PARAM_USER)) {
            admin = request->getParam(PARAM_USER)->value();
        } 
        if (request->hasParam(PARAM_PASSWORD)) {
            password = request->getParam(PARAM_PASSWORD)->value();
        }else {
            admin = "Administrador Invalido";
        }
        request->send(200, "text/plain", "Hello, GET: " + admin + " " + password );
        Serial << admin << endl;
        Serial << password << endl;
    });

  server.begin();
}
