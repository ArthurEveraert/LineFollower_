// Webpagina van het basisprogramma. Apart gehouden zodat PlatformIO en de Arduino IDE de sketch goed verwerken.
#ifndef WEBPAGE_H
#define WEBPAGE_H

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="nl"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Basis</title></head>
<body style="font-family:sans-serif;margin:16px">
<h1>Basisprogramma</h1>
<button id="ping" style="font-size:18px;padding:12px" onclick="ping()">Ping</button>
<p id="antwoord">-</p>
<script>
function ping() {
  fetch('/ping').then(r => r.text()).then(t => { document.getElementById('antwoord').textContent = t; });
}
</script>
</body></html>
)rawliteral";

#endif
