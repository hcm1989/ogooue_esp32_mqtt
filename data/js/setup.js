			function button_save()
			{
				document.getElementById('admin_form').submit();
			}

			function button_save_network()
			{
				document.getElementById('network_wifi_form').submit();
			}	

			function button_save_connection()
			{
				document.getElementById('connection_form').submit();
			}

			
			function button_off_ipEstatico()
			{
				document.getElementById('ip').disabled = true;
				document.getElementById('subnet').disabled = true;
				document.getElementById('gateway').disabled = true;
				document.getElementById('dnsserver').disabled = true;
				
			}
			
			function button_on_ipEstatico()
			{
				document.getElementById('ip').disabled = false;
				document.getElementById('subnet').disabled = false;
				document.getElementById('gateway').disabled = false;
				document.getElementById('dnsserver').disabled = false;
			}