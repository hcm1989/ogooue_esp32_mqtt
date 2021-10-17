
	
			function button_on_33(){
				if(!clicked_33){
					clicked_33 = true;
					estado_button_33 = 1;
					send_data();
					document.getElementById("light-circle-33").style.color="#66bb6a" ;
					document.getElementById("output-33").innerText="Ligado";
				}else{
					clicked_33 = false;
					estado_button_33 = 0;
					send_data();
					document.getElementById("light-circle-33").style.color="#616161" ;
					document.getElementById("output-33").innerText="Desligado";
				}
			}

			function button_on_34(){
				if(!clicked_34){
					clicked_34 = true;
					estado_button_34 = 1;
					send_data();
					document.getElementById("light-circle-34").style.color="#66bb6a" ;
					document.getElementById("output-34").innerText="Ligado";
				}else{
					clicked_34 = false;
					estado_button_34 = 0;
					send_data();
					document.getElementById("light-circle-34").style.color="#616161" ;
					document.getElementById("output-34").innerText="Desligado";
				}
			}

			function button_on_35(){
				if(!clicked_35){
					clicked_35 = true;
					estado_button_35 = 1;
					send_data();
					document.getElementById("light-circle-35").style.color="#66bb6a" ;
					document.getElementById("output-35").innerText="Ligado";
				}else{
					clicked_35 = false;
					estado_button_35 = 0;
					send_data();
					document.getElementById("light-circle-35").style.color="#616161" ;
					document.getElementById("output-35").innerText="Desligado";
				}
			}			
						
			function button_on_36(){
				if(!clicked_36){
					clicked_36 = true;
					estado_button_36 = 1;
					send_data();
					document.getElementById("light-circle-36").style.color="#66bb6a" ;
					document.getElementById("output-36").innerText="Ligado";
				}else{
					clicked_36 = false;
					estado_button_36 = 0;
					send_data();
					document.getElementById("light-circle-36").style.color="#616161" ;
					document.getElementById("output-36").innerText="Desligado";
				}
			}	

			function button_on_39(){
				if(!clicked_39){
					clicked_39 = true;
					estado_button_39 = 1;
					send_data();
					document.getElementById("light-circle-39").style.color="#66bb6a" ;
					document.getElementById("output-39").innerText="Ligado";
				}else{
					clicked_39 = false;
					estado_button_39 = 0;
					send_data();
					document.getElementById("light-circle-39").style.color="#616161" ;
					document.getElementById("output-39").innerText="Desligado";
				}
			}				
			function send_data(){
				var led_estado= '{"Output33" :'+estado_button_33+' ,"\Output34\" :'+estado_button_34+' ,"\Output35\" :'+estado_button_35+' ,"\Output36\" :'+estado_button_36+' ,"\Output39\" :'+estado_button_39+'}';
				connection.send(led_estado);
					console.log("SEND Led 33 value: "); 
					console.log(estado_button_33);
					console.log("SEND Led 34 value: "); 
					console.log(estado_button_34);
					console.log("SEND Led value: "); 
					console.log(led_estado);
			}