// Basisprogramma (template) voor een Arduino Nano ESP32
//
// Bevat de bouwstenen die de lijnvolger gebruikt:
//  - instelbare parameters via seriële commando's (zie "help")
//  - parameters bewaard in het niet-vluchtige geheugen (NVS, het EEPROM van de ESP32)
//  - start/stop via een drukknop met een hardware-interrupt
//  - een vaste regelcyclus, hier gebruikt om een LED te laten knipperen
//  - draadloze communicatie via WiFi: een webpagina met een /ping-knop
//
// Board: Arduino Nano ESP32, "Arduino Nano ESP32" in de Arduino IDE.
// Het finale programma is uitgebreid vanuit dit template: zie code/finaal.

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>


// ---------- Pinnen ----------
const uint8_t BUTTON_PIN = D4;     // drukknop, monostabiel, andere kant naar GND
const uint8_t LED_PIN = D10;       // indicator-LED (knippert als het programma loopt)

// ---------- Vaste instellingen ----------
const unsigned long CYCLE_US = 10000;        // vaste cyclus: 10 ms
const unsigned long BUTTON_DEBOUNCE_MS = 200;
const unsigned long SERIAL_LEER_MS = 0;      // 0 = geen periodieke uitvoer
const char* AP_SSID = "LineFollower-basis";
const char* AP_PASS = "basis1234";            // vervang door een eigen wachtwoord (minimaal 8 tekens)

// ---------- Instelbare parameters (opgeslagen in NVS) ----------
struct Params {
  int   blinkMs;   // knippersnelheid van de LED in ms (halve periode)
  bool  debug;     // true = meer uitvoer naar de Serial Monitor
};
const Params DEFAULTS = {250, false};
Params P = DEFAULTS;

// ---------- Toestand ----------
volatile bool buttonFlag = false;     // gezet door de interrupt, verwerkt in loop()
bool running = false;
unsigned long lastButtonMs = 0;
unsigned long nextCycleUs = 0;
unsigned long lastBlinkMs = 0;
bool ledOn = false;
unsigned long pingCount = 0;

WebServer server(80);
Preferences prefs;

// ---------- Opslag ----------
void loadParams() {
  prefs.begin("basis", true);
  P.blinkMs = prefs.getInt("blink", DEFAULTS.blinkMs);
  P.debug = prefs.getBool("debug", DEFAULTS.debug);
  prefs.end();
}

void saveParams() {
  prefs.begin("basis", false);
  prefs.putInt("blink", P.blinkMs);
  prefs.putBool("debug", P.debug);
  prefs.end();
}

// ---------- Start/stop ----------
void setRunning(bool r) {
  running = r;
  if (!running) {
    digitalWrite(LED_PIN, LOW);
    ledOn = false;
  }
  Serial.println(running ? "STATUS: gestart" : "STATUS: gestopt");
}

// Interrupt-routine: alleen een vlag zetten, geen Serial of delay hier
void IRAM_ATTR onButton() {
  buttonFlag = true;
}

// ---------- Seriële commando's ----------
void printHelp() {
  Serial.println("Commando's:");
  Serial.println("  help                  toon deze lijst");
  Serial.println("  start / stop          start of stop het programma");
  Serial.println("  get                   toon alle parameters");
  Serial.println("  set blink <ms>        knippersnelheid LED (50..2000)");
  Serial.println("  set debug <0|1>       meer uitvoer aan of uit");
  Serial.println("  reset                 terug naar de standaardwaarden");
  Serial.println("  save                  parameters bewaren in het geheugen");
}

void printParams() {
  Serial.print("blink="); Serial.print(P.blinkMs);
  Serial.print(" debug="); Serial.println(P.debug ? 1 : 0);
}

void handleCommand(String line) {
  line.trim();
  if (line.length() == 0) return;

  if (line == "help") { printHelp(); return; }
  if (line == "start") { setRunning(true); return; }
  if (line == "stop") { setRunning(false); return; }
  if (line == "get") { printParams(); return; }
  if (line == "reset") { P = DEFAULTS; saveParams(); Serial.println("Teruggezet."); printParams(); return; }
  if (line == "save") { saveParams(); Serial.println("Opgeslagen."); return; }

  if (line.startsWith("set ")) {
    int spatie = line.indexOf(' ', 4);
    if (spatie < 0) { Serial.println("Gebruik: set <naam> <waarde>"); return; }
    String naam = line.substring(4, spatie);
    String waarde = line.substring(spatie + 1);
    if (naam == "blink") {
      int v = waarde.toInt();
      if (v < 50 || v > 2000) { Serial.println("blink moet tussen 50 en 2000 liggen"); return; }
      P.blinkMs = v;
    } else if (naam == "debug") {
      P.debug = waarde.toInt() != 0;
    } else {
      Serial.println("Onbekende parameter.");
      return;
    }
    Serial.println("Ingesteld. Typ 'save' om te bewaren.");
    return;
  }

  Serial.println("Onbekend commando. Typ 'help'.");
}

// ---------- Draadloos: webpagina met /ping ----------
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

void handleRoot() {
  server.send(200, "text/html", PAGE);
}

void handlePing() {
  pingCount++;
  server.send(200, "text/plain", "pong " + String(pingCount));
  Serial.print("Ping ontvangen, teller: ");
  Serial.println(pingCount);
}

// ---------- Setup en loop ----------
void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButton, FALLING);

  loadParams();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("WiFi aan: "); Serial.print(AP_SSID);
  Serial.print(", open http://"); Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/ping", handlePing);
  server.begin();

  Serial.println("Klaar. Typ 'help' voor de commando's.");
  printParams();
  nextCycleUs = micros();
}

void loop() {
  // Drukknop (interrupt), met debounce
  if (buttonFlag) {
    buttonFlag = false;
    if (millis() - lastButtonMs > BUTTON_DEBOUNCE_MS) {
      lastButtonMs = millis();
      setRunning(!running);
    }
  }

  // Seriële commando's
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    handleCommand(line);
  }

  // Webserver bedienen terwijl we op de volgende cyclus wachten
  while ((long)(micros() - nextCycleUs) < 0) {
    server.handleClient();
  }
  nextCycleUs += CYCLE_US;
  if ((long)(micros() - nextCycleUs) > (long)CYCLE_US) {
    nextCycleUs = micros();   // te laat: opnieuw synchroniseren
  }

  // Regelcyclus (hier: LED laten knipperen als het programma loopt)
  if (running && millis() - lastBlinkMs >= (unsigned long)P.blinkMs) {
    lastBlinkMs = millis();
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    if (P.debug) Serial.println("tik");
  }
}
