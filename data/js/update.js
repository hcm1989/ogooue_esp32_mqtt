		function updateProgressBar(progressBar, value) {
            value = Math.round(value);
            progressBar.querySelector('.progress__fill').style.width = `${value}%`;
            progressBar.querySelector('.progress__text').textContent = `${value}%`;
        }
        const myProgressBar = document.querySelector('.progress')
		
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
				document.getElementById("textUpdate").innerText="Atualização Completa";
				},
                error: function (data) {
                console.log('Faha!');
				document.getElementById("textUpdate").innerText="Falha";
                }
                });
        });	