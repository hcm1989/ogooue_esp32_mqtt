var temperatura_5 = 0;
var humidade_5 = 0;	
var temperatura_21 = 0;
var humidade_21 = 0;	

		connection1.onmessage = function(event){
			var data_sensores = event.data;
			var data = JSON.parse(data_sensores);

			
			sensorInputErrorDHT_5 = data.sensorErrorDHT5;
			sensorInputErrorDHT_21 = data.sensorErrorDHT21;
			rssi_sinal = data.RSSI;
			


			if(sensorInputErrorDHT_5){
				temperatura_5 = data.temp5;
				humidade_5 = data.hum5;
				document.getElementById("temp_value5").innerHTML = temperatura_5;
				document.getElementById("hum_value5").innerHTML = humidade_5;
				document.getElementById("light-circle-5").style.color="#616161" ;
				document.getElementById("output-5").innerText="Off"
			}else{
				temperatura_5 = data.temp5;
				humidade_5 = data.hum5;
				document.getElementById("temp_value5").innerHTML = temperatura_5;
				document.getElementById("hum_value5").innerHTML = humidade_5;
				document.getElementById("light-circle-5").style.color="#66bb6a" ;
				document.getElementById("output-5").innerText="On"
			}
			
			if(sensorInputErrorDHT_21){
				temperatura_21 = data.temp21;
				humidade_21 = data.hum21;
				document.getElementById("temp_value21").innerHTML = temperatura_21;
				document.getElementById("hum_value21").innerHTML = humidade_21;
				document.getElementById("light-circle-21").style.color="#616161" ;
				document.getElementById("output-21").innerText="Off"					
			}else{
				temperatura_21 = data.temp21;
				humidade_21 = data.hum21;
				document.getElementById("temp_value21").innerHTML = temperatura_21;
				document.getElementById("hum_value21").innerHTML = humidade_21;
				document.getElementById("light-circle-21").style.color="#66bb6a" ;
				document.getElementById("output-21").innerText="On"
			}	

			switch(rssi_sinal){
				case (0):{
					document.getElementById("output-rssi_sinal").innerText="Excelente";
					break;
				}
				case (1):{
					document.getElementById("output-rssi_sinal").innerText="Bom";
					break;
				}
				case (2):{
					document.getElementById("output-rssi_sinal").innerText="Razoável";
					break;
				}
				case (3):{
					document.getElementById("output-rssi_sinal").innerText="Franco";
					break;
				}	
				case (4):{
					document.getElementById("output-rssi_sinal").innerText="n.d";
					break;
				}
					default:
					document.getElementById("output-rssi_sinal").innerText="Undefined";
					break					
			}			
		}
		
	connection.onmessage = function(event){
		var data_sensores = event.data;
		var data = JSON.parse(data_sensores);
			estado_mqtt = data.estMQTT;
			sensorInput_6 = data.Input6;
			sensorInput_7 = data.Input7;
			sensorInput_8 = data.Input8;
			sensorInput_9 = data.Input9;
			sensorInput_10 = data.Input10;
			sensorInput_11 = data.Input11;
			sensorInput_12 = data.Input12;
			sensorInput_13 = data.Input13;
			sensorInput_14 = data.Input14;
			sensorInput_15 = data.Input15;
			sensorInput_16 = data.Input16;
			sensorInput_17 = data.Input17;
			sensorInput_19 = data.Input19;
			sensorInput_20 = data.Input20;
			sensorInput_37 = data.Input37;
			sensorInput_38 = data.Input38;
			
			sensorOutput_33 = data.Output33;
			sensorOutput_34 = data.Output34;
			sensorOutput_35 = data.Output35;
			sensorOutput_36 = data.Output36;
			sensorOutput_39 = data.Output39;
			
				
				switch(estado_mqtt){
				case (0):{
					document.getElementById("output-estado-mqtt").innerText="Ligado";
					document.getElementById("light-estado-mqtt").style.color="#66bb6a" ;
					break;
				}
				case (-1):{
					document.getElementById("output-estado-mqtt").innerText="A tentar ligar...";
					document.getElementById("light-estado-mqtt").style.color="#e8f5e9" ;
					break;
				}
				case (-2):{
					document.getElementById("output-estado-mqtt").innerText="Falhou";
					document.getElementById("light-estado-mqtt").style.color="#f44336" ;
					break;
				}
				case (-4):{
					document.getElementById("output-estado-mqtt").innerText="A ligar...";
					document.getElementById("light-estado-mqtt").style.color="#ffca28" ;
					break;
				}
				case (8):{
					document.getElementById("output-estado-mqtt").innerText="Desligado";
					document.getElementById("light-estado-mqtt").style.color="#616161" ;
					break;
				}
					default:
					document.getElementById("output-estado-mqtt").innerText="Undefined";
					break	
				}

			if(sensorInput_6){
				document.getElementById("light-circle-6").style.color="#66bb6a" ;
				document.getElementById("output-6").innerText="Ligado";
			}else{
				document.getElementById("light-circle-6").style.color="#616161" ;
				document.getElementById("output-6").innerText="Desligado";
			}
			
			if(sensorInput_7){
				document.getElementById("light-circle-7").style.color="#66bb6a" ;
				document.getElementById("output-7").innerText="Ligado";
			}else{
				document.getElementById("light-circle-7").style.color="#616161" ;
				document.getElementById("output-7").innerText="Desligado";
			}
			
			if(sensorInput_8){
				document.getElementById("light-circle-8").style.color="#66bb6a" ;
				document.getElementById("output-8").innerText="Ligado";
			}else{
				document.getElementById("light-circle-8").style.color="#616161" ;
				document.getElementById("output-8").innerText="Desligado";
			}
			
			if(sensorInput_9){
				document.getElementById("light-circle-9").style.color="#66bb6a" ;
				document.getElementById("output-9").innerText="Aberta";
			}else{
				document.getElementById("light-circle-9").style.color="#616161" ;
				document.getElementById("output-9").innerText="Fechada";
			}
		
			if(sensorInput_10){
				document.getElementById("light-circle-10").style.color="#66bb6a" ;
				document.getElementById("output-10").innerText="Ligado";
			}else{
				document.getElementById("light-circle-10").style.color="#616161" ;
				document.getElementById("output-10").innerText="Desligado";
			}

			if(sensorInput_11){
				document.getElementById("light-circle-11").style.color="#66bb6a" ;
				document.getElementById("output-11").innerText="Ligado";
			}else{
				document.getElementById("light-circle-11").style.color="#616161" ;
				document.getElementById("output-11").innerText="Desligado";
			}	

			if(sensorInput_12){
				document.getElementById("light-circle-12").style.color="#66bb6a" ;
				document.getElementById("output-12").innerText="Ligado";
			}else{
				document.getElementById("light-circle-12").style.color="#616161" ;
				document.getElementById("output-12").innerText="Desligado";
			}

			if(sensorInput_13){
				document.getElementById("light-circle-13").style.color="#66bb6a" ;
				document.getElementById("output-13").innerText="Aberta";
			}else{
				document.getElementById("light-circle-13").style.color="#616161" ;
				document.getElementById("output-13").innerText="Fechada";
			}

			if(sensorInput_14){
				document.getElementById("light-circle-14").style.color="#66bb6a" ;
				document.getElementById("output-14").innerText="Ligado";
			}else{
				document.getElementById("light-circle-14").style.color="#616161" ;
				document.getElementById("output-14").innerText="Desligado";
			}	

			if(sensorInput_15){
				document.getElementById("light-circle-15").style.color="#66bb6a" ;
				document.getElementById("output-15").innerText="Ligado";
			}else{
				document.getElementById("light-circle-15").style.color="#616161" ;
				document.getElementById("output-15").innerText="Desligado";
			}

			if(sensorInput_16){
				document.getElementById("light-circle-16").style.color="#66bb6a" ;
				document.getElementById("output-16").innerText="Ligado";
			}else{
				document.getElementById("light-circle-16").style.color="#616161" ;
				document.getElementById("output-16").innerText="Desligado";
			}

			if(sensorInput_17){
				document.getElementById("light-circle-17").style.color="#66bb6a" ;
				document.getElementById("output-17").innerText="Aberta";
			}else{
				document.getElementById("light-circle-17").style.color="#616161" ;
				document.getElementById("output-17").innerText="Fechada";
			}	

			if(sensorInput_19){
				document.getElementById("light-circle-19").style.color="#66bb6a" ;
				document.getElementById("output-19").innerText="Ligado";
			}else{
				document.getElementById("light-circle-19").style.color="#616161" ;
				document.getElementById("output-19").innerText="Desligado";
			}

			if(sensorInput_20){
				document.getElementById("light-circle-20").style.color="#66bb6a" ;
				document.getElementById("output-20").innerText="Ligado";
			}else{
				document.getElementById("light-circle-20").style.color="#616161" ;
				document.getElementById("output-20").innerText="Desligado";
			}		

			if(sensorInput_37){
				document.getElementById("light-circle-37").style.color="#66bb6a" ;
				document.getElementById("output-37").innerText="Ligado";
			}else{
				document.getElementById("light-circle-37").style.color="#616161" ;
				document.getElementById("output-37").innerText="Desligado";
			}

			if(sensorInput_38){
				document.getElementById("light-circle-38").style.color="#66bb6a" ;
				document.getElementById("output-38").innerText="Ligado";
			}else{
				document.getElementById("light-circle-38").style.color="#616161" ;
				document.getElementById("output-38").innerText="Desligado";
			}



			if(sensorOutput_33){
				document.getElementById("light-circle-33").style.color="#66bb6a" ;
				document.getElementById("output-33").innerText="Ligado";
			}else{
				document.getElementById("light-circle-33").style.color="#616161" ;
				document.getElementById("output-33").innerText="Desligado";
			}

			if(sensorOutput_34){
				document.getElementById("light-circle-34").style.color="#66bb6a" ;
				document.getElementById("output-34").innerText="Ligado";
			}else{
				document.getElementById("light-circle-34").style.color="#616161" ;
				document.getElementById("output-34").innerText="Desligado";
			}			
						
			if(sensorOutput_35){
				document.getElementById("light-circle-35").style.color="#66bb6a" ;
				document.getElementById("output-35").innerText="Ligado";
			}else{
				document.getElementById("light-circle-35").style.color="#616161" ;
				document.getElementById("output-35").innerText="Desligado";
			}			
						
			if(sensorOutput_36){
				document.getElementById("light-circle-36").style.color="#66bb6a" ;
				document.getElementById("output-36").innerText="Ligado";
			}else{
				document.getElementById("light-circle-36").style.color="#616161" ;
				document.getElementById("output-36").innerText="Desligado";
			}			

			if(sensorOutput_39){
				document.getElementById("light-circle-39").style.color="#66bb6a" ;
				document.getElementById("output-39").innerText="Ligado";
			}else{
				document.getElementById("light-circle-39").style.color="#616161" ;
				document.getElementById("output-39").innerText="Desligado";
			}

	}
		