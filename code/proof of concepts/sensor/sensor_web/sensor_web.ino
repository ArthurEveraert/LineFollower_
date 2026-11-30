// PoC: 8 analoge IR-sensoren uitlezen en tonen op een webpagina
// Board:  Arduino Nano ESP32 (ESP32-S3, logica 3,3 V)
// Sensor: 8 analoge IR-sensoren op A0..A7 (sensor 1 links, sensor 8 rechts)
//
// Verbinding:
//  - Verbind met WiFi "LineFollower" (wachtwoord "lijnvolger-2026")
//  - Open http://192.168.4.1 in de browser
//
// Geen kalibratie en geen motoren: alleen de ruwe waarden (0..4095).

#include <WiFi.h>
#include <WebServer.h>

// ---------- WiFi (zelfde access point als de finale lijnvolger) ----------
const char* AP_SSID = "LineFollower";
const char* AP_PASS = "lijnvolger-2026";   // minimaal 8 tekens
WebServer server(80);

// ---------- Pinnen ----------
const uint8_t SENSOR_PINS[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
const uint8_t IR_LED_PIN = D2;          // LED-aan pin van de sensorprint (HIGH = aan)

// ---------- Instellingen ----------
const unsigned long SAMPLE_MS = 50;     // hoe vaak alle sensoren worden uitgelezen
const int AVERAGE = 4;                  // metingen per sensor die gemiddeld worden
const unsigned long SERIAL_MS = 500;    // hoe vaak de waarden naar de Serial Monitor gaan

int raw[8] = {0, 0, 0, 0, 0, 0, 0, 0};  // laatste gemiddelde waarde per sensor (0..4095)
unsigned long lastSampleMs = 0;
unsigned long lastSerialMs = 0;

// ---------- Sensoren ----------
void readSensors() {
  for (uint8_t i = 0; i < 8; i++) {
    long acc = 0;
    for (int k = 0; k < AVERAGE; k++) {
      acc += analogRead(SENSOR_PINS[i]);
    }
    raw[i] = acc / AVERAGE;
  }
}

// ---------- Webpagina ----------
const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="nl">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Sensoren</title>
<style>
  body { font-family: sans-serif; margin: 16px; background: #f4f4f4; color: #222; }
  h1 { font-size: 22px; margin: 0 0 12px; }
  .card { background: #fff; border-radius: 10px; padding: 14px; box-shadow: 0 1px 3px rgba(0,0,0,.1); }
  .row { display: flex; align-items: center; gap: 8px; margin: 8px 0; font-size: 15px; }
  .label { width: 90px; }
  .bar { flex: 1; height: 18px; background: #ddd; border-radius: 9px; overflow: hidden; }
  .bar > div { height: 100%; background: #345; width: 0%; transition: width .15s; }
  .val { width: 60px; text-align: right; font-variant-numeric: tabular-nums; }
  .small { font-size: 14px; color: #555; margin-top: 12px; }
</style>
</head>
<body>
<h1>Sensoren</h1>
<div class="card">
  <div id="rows"></div>
  <p class="small">Ruwe waarde 0 (laag) tot 4095 (hoog). Sensor 1 is links, sensor 8 is rechts.</p>
</div>
<script>
const rows = document.getElementById('rows');
let html = '';
for (let i = 0; i < 8; i++) {
  html += '<div class="row"><span class="label">Sensor ' + (i + 1) + ' (A' + i + ')</span>' +
          '<span class="bar"><div id="b' + i + '"></div></span>' +
          '<span class="val" id="v' + i + '">-</span></div>';
}
rows.innerHTML = html;

setInterval(function () {
  fetch('/data').then(function (r) { return r.json(); }).then(function (v) {
    for (let i = 0; i < 8; i++) {
      document.getElementById('b' + i).style.width = (v[i] / 4095 * 100) + '%';
      document.getElementById('v' + i).textContent = v[i];
    }
  }).catch(function () {});
}, 200);
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", PAGE);
}

void handleData() {
  String json = "[";
  for (uint8_t i = 0; i < 8; i++) {
    if (i > 0) json += ",";
    json += String(raw[i]);
  }
  json += "]";
  server.send(200, "application/json", json);
}

// ---------- Setup en loop ----------
void setup() {
  Serial.begin(115200);

  pinMode(IR_LED_PIN, OUTPUT);
  digitalWrite(IR_LED_PIN, HIGH);

  // Zelfde instelling als de finale lijnvolger: 11 dB, meetbereik ongeveer 0..3,1 V
  for (uint8_t i = 0; i < 8; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
    analogSetPinAttenuation(SENSOR_PINS[i], ADC_11db);
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("WiFi aan, verbind met ");
  Serial.print(AP_SSID);
  Serial.print(" en open http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastSampleMs >= SAMPLE_MS) {
    lastSampleMs = millis();
    readSensors();
  }

  if (millis() - lastSerialMs >= SERIAL_MS) {
    lastSerialMs = millis();
    for (uint8_t i = 0; i < 8; i++) {
      Serial.print(raw[i]);
      Serial.print(i < 7 ? "\t" : "\n");
    }
  }
}
