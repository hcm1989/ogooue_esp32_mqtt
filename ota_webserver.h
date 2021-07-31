const uint32_t PORTA = 4000;

//Informações técnicas
const uint32_t chipID = (uint32_t)(ESP.getEfuseMac() >> 32); //O ID exclusivo do Chip
const String CHIP_ID = "<p> Chip ID: " + String(chipID) + "</p>"; // Apresentar no code HTML
const String VERSION = "<p> Versão: 1.0 </p>"; //Versão de actualização

// Concatenação das Informações técnicas
const String INFOS = VERSION + CHIP_ID;

// Verificação da autorização do OTA
boolean OTA_AUTORIZADO = false;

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
          <h2>Juntos <span style="color:#8bc34a">Inovamos</span></h2>
        </div>
        
        <div class="col s6">
          <div class="card white" style="border-radius:10px">
            <div class="card-content white-black" >
                <div class="row">
                  <div class="input-field col s12">
                    <input id="email" type="text" class="validate" name="administrador">
                    <label for="email">Administrador</label>
                  </div>
                  
                  <div class="input-field col s12">
                    <input id="password" type="password" class="validate" type="password" name="password">
                    <label for="password">Palavra-passe</label>
                  </div>
                  
                  <div class="center">
                    <div class="input-field col s12">
                      <a class="waves-effect waves-light btn"   style="border-radius:5px" type="submit"  value="Entrar" >Iniciar sessão</a>
                    </div>
                  </div>
                </div>
            </div>
          </div >
        </div>
        
      </div>
  <p style="margin-top: 14em">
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


//Páginas HTML OTA WEBSERVER login
/*const char serverIndex[] PROGMEM = R"=====(
<!DOCTYPE html>
    <html>
    <head>
    <meta name="viewport" content="width=device-width, initial-scale=1" charset="UTF-8">
    <title>Login Administrador</title>
    <style>
        #custom-button 
        {
            border:0;
            background:none;
                        margin: 20px auto;
                        text-align:center;
                        border:2px solid #2ecc71;
                        padding: 14px 40px;
                        outline: none;
                        color:black;
                        border-radius:24px;
                        transition:0.25s;
                        cursor:pointer;
                      }
                      
                     #custom-button:hover {
                        background-color: #2ecc71;
                     }

                     .custom-button1 {
                        border:0;
                        background:#2ecc71;
                        margin: 20px auto;
                        text-align:center;
                        border:2px solid #2ecc71;
                        padding: 14px 40px;
                        outline: none;
                        color:black;
                        border-radius:24px;
                        transition:0.25s;
                        cursor:pointer;
                      }

                     .custom-button1:hover {
                        background-color: #01DF74;
                     }

                      

                     #custom-text {
                        margin-left: 10px;
                        font-family: sans-serif;
                        color: #aaa;margin: 20px auto;
                     }
                     
                     .progress {
                        position: relative;
                        width: 530px;
                        height: 30px;
                        background: #819FF7;
                        border-radius: 5px;
                        overflow: hidden;
                        margin: 20px auto;
                      }
                      
                     .progress__fill {
                        width: 0%;
                        height: 100%;
                        background: #0040FF;
                        transition: all 0.2s;
                      }
                      
                     .progress__text {
                        position: absolute;
                        top: 50%;
                        right: 5px;
                        transform: translateY(-50%);
                        font: bold 14px 'Quicksand', sans-serif;
                        color: #ffffff;
                      }
                      
                     .box{
                        width:550px;
                        padding:70px; 
                        position: absolute;
                        top: 50%;
                        left:50%;
                        transform: translate(-50%,-50%);
                        background:#F2F2F2;
                        text-align:center;
                        border-radius:24px;border:2px solid #3498db;
                     }
                     
                     div.fixed {
                        width:120px;
                        padding:5px;
                        position: absolute;
                        top: 5%;
                        left:95%;
                        transform: translate(-50%,-50%); 
                        text-align:center;
                     }
                      
                      </style>
                      </head>
                      
                      <body>
                      <script src="https://ajax.googleapis.com/ajax/libs/jquery/3.2.1/jquery.min.js"></script>

                      <form class="box" id="upload_form" method="POST" action="/update" enctype="multipart/form-data">
                        <h1>WebOTA ESP32S2 - Atualização</h1>
                        <span id="INFOS">%INFOS%</span></p>
                        <p>Escolher o ficheiro e clique em Atualizar.</p>
                        <input type="file" id="real-file" hidden="hidden" name="update"/>
                        <button type="button" id="custom-button">Escolher ficheiro</button>
                        <span id="custom-text">Nenhum ficheiro selecionado </span>
                        <input type="submit" class="custom-button1" value="Atualizar">
                        <div class="progress">
                              <div class="progress__fill"></div>
                              <span class="progress__text">0%</span>
                        </div>
                        <div id="prg1"></div>
                      </form>
                      
                      <div class="fixed">
                        <p><a href="http://10.10.0.116:4000/"><button class="custom-button1">Sair</button></a></p>
                      </div>

                       
                      <script>
                        function updateProgressBar(progressBar, value) {
                          value = Math.round(value);
                          progressBar.querySelector('.progress__fill').style.width = `${value}%`;
                          progressBar.querySelector('.progress__text').textContent = `${value}%`;
                        }
                        const myProgressBar = document.querySelector('.progress')
                      </script>

                      <script>
                        const realFileBtn = document.getElementById('real-file');
                        const customBtn = document.getElementById('custom-button');
                        const customTxt = document.getElementById('custom-text');
                       
                        customBtn.addEventListener('click', function() {
                          realFileBtn.click();
                        });
                        
                        realFileBtn.addEventListener('change', function() {
                          if (realFileBtn.value) {
                            customTxt.innerHTML = realFileBtn.value.match(/[\/\\]([\w\d\s\.\-\(\)]+)$/)[1];
                          } else {
                            customTxt.innerHTML = 'Nenhum ficheiro selecionado.';
                          }
                        });
                       </script>
                     
                       <script>
                          $('form').submit(function(e){e.preventDefault();
                            var form = $('#upload_form')[0];
                            var data = new FormData(form);
                          $.ajax({
                            url: '/update',
                            type: 'POST',
                            data: data,
                            contentType: false,
                            processData:false,
                        xhr: function() {
                            var xhr = new window.XMLHttpRequest();
                            xhr.upload.addEventListener('progress', function(evt) {
                              if (evt.lengthComputable) {
                                var per = evt.loaded / evt.total;
                                updateProgressBar(myProgressBar, Math.round(per*100));
                             }
                             if ((Math.round(per*100))==100)$('#prg1').html('Atualização Completa');
                        }, false);
                        return xhr;
                        },
                        success:function(data) {
                          console.log('Sucesso!');
  
                        },
                        error: function (data) {
                          console.log('Faha!');
                       }
                       });
                       });
                      </script>

                      <script>
                      var xhttp = new XMLHttpRequest();
                      xhttp.onreadystatechange = function() {
                          if (this.readyState == 4 && this.status == 200) {
                            document.getElementById("INFOS").innerHTML = this.responseText;
                          }
                      };
                      xhttp.open("GET", "/login", true);
                      xhttp.send();
                      </script>
                       
                      </body>
                      </html> )=====";


const char Resultado_Erro[] PROGMEM = R"=====(
                      <!DOCTYPE html>
                      <html lang='en'dir='ltr'>
                      <head>
                      <meta charset='utf-8'>
                      <title>Login Administrador</title>
                      </head>
                      
                      <style>
                      body{
                        margin:0;
                        padding:0;
                        font-family:sans-serif;
                      }
                      
                      .box{
                        width:400px;
                        padding:40px;
                        position: absolute;
                        top: 50%;
                        left:50%;
                        transform: translate(-50%,-50%);
                        background:#F2F2F2;
                        text-align:center;
                        border-radius:24px;
                        border:2px solid #FF0000;
                      }
                      
                      .box h1{
                        color:black;
                        text-transform: uppercase;
                        font-weight:500;
                      }
                      
                      .box input[type='text'],.box input[type='password']{
                        border:0;
                        background:none;
                        display:block;
                        margin: 20px auto;
                        text-align:center;
                        border:2px solid #3498db;
                        padding: 14px 10px;
                        width: 200px;
                        outline: none;
                        color:black;
                        border-radius:24px;
                        transition:0.25s;
                      }
                      
                      .box input[type='text']:focus,.box input[type='password']:focus{
                        width:280px;
                        border-color:#2ecc71;
                      }
                      
                      .box input[type='submit']{
                        border:0;
                        background:none;
                        display:block;
                        margin: 20px auto;
                        text-align:center;
                        border:2px solid #2ecc71;
                        padding: 14px 40px;
                        outline: none;
                        color:black;
                        border-radius:24px;
                        transition:0.25s;
                        cursor:pointer; 
                      }
                      
                      .box input[type='submit']:hover{ 
                        background: #2ecc71;
                       }
                       
                      .div {
                        width:300px;
                        padding:40px;
                        position: absolute;
                        top: 106%;
                        left:50%;
                        transform: translate(-50%,-50%);
                      }
                      
                      h4{
                        color:red;
                      }
                      
                      </style>
                      <body>
                      <form class='box' action='/login' method='post'>
                        <div class='div'>
                          <h4>O nome do administrador ou a senha é invalida!</h4>
                        </div>
                        <h1>Web OTA ESP32</h1>
                        <input type='text' name='administrador' placeholder='Administrador'>
                        <input type='password' name='password' placeholder='Senha'>
                        <input type='submit'  value='Entrar'>
                      </form>
                      </body>
                      </html>)=====";
*/

/*
  void otaWebServerPag(void) {
    if (WiFi.status() == WL_CONNECTED) //Verificar a Ligação do Wifi
    {
        server.on("/", HTTP_GET, []()
    {
        server.sendHeader("Connection", "close");
        server.send(200, "text/html", homeIndex);
    });

        server.on("/login", HTTP_POST, [] ()
    {
        Serial << "Em server.on /login: args= " + String(server.arg("password")) << endl;
        Serial << "Em server.on /login: args= " + String(server.arg("administrador")) << endl;
  //Verificação da password
        if ((server.arg("password") == "admin")&&(server.arg("administrador") == "admin"))
        {
  // validação realizada com sucesso
            OTA_AUTORIZADO = true;
            server.sendHeader("Connection", "close");
            server.send(200, "text/html", serverIndex);
            server.send(200, "text/plain", INFOS);
        }
        else
        {
  //em caso de erro na validação
            server.sendHeader("Connection", "close");
            server.send(200, "text/html", Resultado_Erro);
  //ESP.restart();
            Serial << "Administrador ou senha invalida!" << endl;
        }
    });

    server.on("/login", HTTP_GET, []()
    {
        server.sendHeader("Connection", "close");
        server.send(200, "text/plain", INFOS);
    });

    server.on("/update", HTTP_POST, []()
    {
  //Verificação do processo de autorização da OTA
        if (OTA_AUTORIZADO == false)
        {
            server.sendHeader("Connection", "close");
            server.send(200, "text/html", Resultado_Erro);
            return;
        }
  //Durante o processo do resultado da atualização
        server.sendHeader("Connection", "close");
        server.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
        delay(1000);
        ESP.restart();
    }, []()
        {
  //Inicia a atualização, se a autorização for valida
        HTTPUpload& upload = server.upload();
        if (upload.status == UPLOAD_FILE_START)
        {
            Serial.setDebugOutput(true);
            Serial.printf("A Atualizar:... %s\n", upload.filename.c_str());
            if (!Update.begin())
            {
  // Envia mensagem de erro para porta serial, caso a atualização não iniciar
              Update.printError(Serial);
            }
        }
                else if (upload.status == UPLOAD_FILE_WRITE)
                {
                    if (Update.write(upload.buf, upload.currentSize) != upload.currentSize)
                    {
  //Envia mensagem de erro para comunicação serial, caso não conseguir escrever no arquivo
                        Update.printError(Serial);
                    }
                }
                        else if (upload.status == UPLOAD_FILE_END)
                        {
                            if (Update.end(true))
                            {
  //Envia mensagem para comunicação serial, caso a atualização for carregada com sucesso
                                Serial << "Atualização bem sucedida! %u\nReiniciando...\n", upload.totalSize<< endl;
                            }
                                else
                                {
  //se não finalizou a atualização, envia o erro para a serial.
                                    Update.printError(Serial);
                                }
                        Serial.setDebugOutput(false);
                        }
                                    else
                                    {
  //Envia mensagem para comunicação serial, caso não conseguir identificar a falha no processo
                                    Serial << "Atualização falhou inesperadamente! (possivelmente a conexão foi perdida.): status=%d\n", upload.status<< endl;
                                    }
        });

        server.begin();

        Serial << INFOS << endl;// Enviar para as Informações técnicas
        Serial << "Servidor em: "<< endl;
        Serial <<  WiFi.localIP().toString() + ":" + PORTA<< endl;
    }
      else
      {
          Serial << "Erro na ligação do WiFi."<< endl;
      }
  }
*/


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

  server.begin();
}
