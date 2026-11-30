// Line follower robot, analoge sensoren
// Board:    Arduino Nano ESP32 (ESP32-S3, logica 3,3 V)
// Driver:   DRV8833 (2 motoren)
// Sensor:   8 analoge IR-sensoren op A7..A0 (sensor 1 links, sensor 8 rechts)
// Board in Arduino IDE: "Arduino Nano ESP32"
//
// Bestanden in deze map:
//   secrets.h  - wifi-wachtwoord (niet in git; kopieer secrets.example.h)
//   webpage.h  - de webpagina
//
// Bediening:
//  - Drukknop op D4 (tussen D4 en GND): start/stop
//  - Webpagina: verbind met WiFi "LineFollower" (wachtwoord uit secrets.h),
//    open http://192.168.4.1. Spatiebalk in de pagina = start/stop.
//  - Kalibratie (robot stil):
//      stap 1: alle sensoren boven wit papier, klik "Stap 1: wit"
//      stap 2: alle sensoren boven de zwarte lijn, klik "Stap 2: zwart"
//  - Instellingen worden in het flash-geheugen (NVS) opgeslagen.

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include "secrets.h"
#include "webpage.h"

// ---------- Voorwaartse declaraties ----------
// Nodig omdat de Arduino-voorverwerking de functies in volgorde leest.
bool setRunning(bool r);
bool allCalibrated();
bool sensorOk(uint8_t i);
String calibrationMessage();
void stopMotors();
void setMotor(uint8_t in1, uint8_t in2, int speed);
void calibrate(bool black);
void readSensors();
void saveParams();
void saveCalibration();
void loadParams();
void printCalibrationSerial();
void printSensorsSerial();
int normalise(int rawValue, uint8_t i);
void runControlCycle();
void handleRoot();
void handleSet();
void handleValues();
void handleReset();
void handleStatus();
void handleStart();
void handleStop();
void handleCalib();
void handleMotorTest();
String jsonArray(const int* v);

// ---------- WiFi ----------
const char* AP_SSID = "LineFollower";
const char* AP_PASS = WIFI_AP_PASS;   // wachtwoord staat in secrets.h
WebServer server(80);
Preferences prefs;

// ---------- Pinnen ----------
// Sensor 1 (links) t/m sensor 8 (rechts), kijkend vanaf achter de robot
// Volgorde: sensor 1 (links) op A7 t/m sensor 8 (rechts) op A0. Omgekeerd bedraad ten opzichte van de eerste opzet.
const uint8_t SENSOR_PINS[8] = {A7, A6, A5, A4, A3, A2, A1, A0};
const uint8_t IR_LED_PIN = D2;      // LED-aan pin van de sensorprint (HIGH = aan; controleer bij jouw sensor)

const uint8_t LEFT_IN1 = D3;        // DRV8833 IN1
const uint8_t LEFT_IN2 = D5;        // DRV8833 IN2
const uint8_t RIGHT_IN1 = D6;       // DRV8833 IN3
const uint8_t RIGHT_IN2 = D9;       // DRV8833 IN4

const uint8_t BUTTON_PIN = D4;      // start/stop drukknop (monostabiel), andere kant naar GND
const uint8_t RUN_LED_PIN = D10;    // indicator: brandt als de robot rijdt

// ---------- Vaste instellingen ----------
const unsigned long CYCLE_US = 5000;          // vaste regelcyclus: 5 ms
const unsigned long LOST_TIMEOUT_MS = 1500;   // stop als de lijn zo lang kwijt is
const unsigned long BUTTON_DEBOUNCE_MS = 200;
const int CAL_SAMPLES = 16;                   // metingen per sensor bij kalibratie
const bool CHECK_SPAN = true;                 // true = controleer of wit en zwart ver genoeg uit elkaar liggen
const int MIN_SPAN = 300;                     // minimaal verschil (ruw) tussen wit en zwart per sensor (alleen bij CHECK_SPAN = true)
const bool INVERT_LEFT = true;               // true = linker motor draait omgekeerd: draairichting omdraaien
const bool INVERT_RIGHT = false;             // true = rechter motor draait omgekeerd: draairichting omdraaien
const bool SERIAL_DEBUG = true;               // true = waarden per sensor naar de Serial Monitor
const unsigned long SERIAL_INTERVAL_MS = 500; // hoe vaak de waarden worden afgedrukt

// Gewicht per sensor: links negatief, rechts positief
const int WEIGHT[8] = {-7, -5, -3, -1, 1, 3, 5, 7};

// ---------- Instelbare parameters (via webpagina, opgeslagen in NVS) ----------
struct Params {
  int   base;        // basissnelheid 0..255
  int   maxSpeed;    // maximale snelheid per motor 0..255
  float kp;          // proportioneel
  float ki;          // integraal
  float kd;          // differentieel
  int   threshold;   // gevoeligheid: vanaf deze genormaliseerde waarde (0..1000) ziet een sensor de lijn
  int   wOff;        // bijstelling van de witreferentie na kalibratie (ruwe eenheden)
  int   bOff;        // bijstelling van de zwartreferentie na kalibratie (ruwe eenheden)
  float sp;          // instelpunt: gewenste positie van de lijn (-7 links .. 0 midden .. +7 rechts)
};
const Params DEFAULTS = {150, 230, 12.0, 0.0, 6.0, 500, 0, 0, 0.0};
Params P = DEFAULTS;

// ---------- Kalibratie ----------
uint16_t whiteRaw[8] = {0, 0, 0, 0, 0, 0, 0, 0};
uint16_t blackRaw[8] = {0, 0, 0, 0, 0, 0, 0, 0};
bool whiteDone = false;   // stap 1 gedaan?
bool blackDone = false;   // stap 2 gedaan?

volatile bool running = false;
unsigned long motorTestEndMs = 0;   // einde van de motortest (0 = geen test actief)
volatile bool buttonFlag = false;   // gezet door de interrupt, verwerkt in loop()
unsigned long lastButtonMs = 0;
float lastPos = 0;          // gemeten positie van de lijn (zonder instelpunt)
float lastError = 0;        // fout = positie - instelpunt
float integral = 0;
float lastCorrection = 0;
int   lastLeft = 0;         // laatste snelheid linker motor (-255..255)
int   lastRight = 0;        // laatste snelheid rechter motor (-255..255)
int   raw[8] = {0, 0, 0, 0, 0, 0, 0, 0};   // ruwe analoge waarde (0..4095)
int   norm[8] = {0, 0, 0, 0, 0, 0, 0, 0};  // genormaliseerd: 0 = wit, 1000 = zwart
uint8_t lastBits = 0;                       // sensoren boven de drempel
unsigned long lastSeenMs = 0;
unsigned long nextCycleUs = 0;

// ---------- Opslag ----------
void loadParams() {
  prefs.begin("lf", true);
  P.base      = prefs.getInt("base", P.base);
  P.maxSpeed  = prefs.getInt("max", P.maxSpeed);
  P.kp        = prefs.getFloat("kp", P.kp);
  P.ki        = prefs.getFloat("ki", P.ki);
  P.kd        = prefs.getFloat("kd", P.kd);
  P.threshold = prefs.getInt("thr", P.threshold);
  P.wOff      = prefs.getInt("woff", 0);
  P.bOff      = prefs.getInt("boff", 0);
  P.sp        = prefs.getFloat("sp", 0.0);
  whiteDone   = prefs.getBool("wdone", false);
  blackDone   = prefs.getBool("bdone", false);
  for (uint8_t i = 0; i < 8; i++) {
    char key[6];
    snprintf(key, sizeof(key), "wh%u", i);
    whiteRaw[i] = prefs.getUShort(key, whiteRaw[i]);
    snprintf(key, sizeof(key), "bk%u", i);
    blackRaw[i] = prefs.getUShort(key, blackRaw[i]);
  }
  prefs.end();
}

void saveParams() {
  prefs.begin("lf", false);
  prefs.putInt("base", P.base);
  prefs.putInt("max", P.maxSpeed);
  prefs.putFloat("kp", P.kp);
  prefs.putFloat("ki", P.ki);
  prefs.putFloat("kd", P.kd);
  prefs.putInt("thr", P.threshold);
  prefs.putInt("woff", P.wOff);
  prefs.putInt("boff", P.bOff);
  prefs.putFloat("sp", P.sp);
  prefs.end();
}

void saveCalibration() {
  prefs.begin("lf", false);
  prefs.putBool("wdone", whiteDone);
  prefs.putBool("bdone", blackDone);
  for (uint8_t i = 0; i < 8; i++) {
    char key[6];
    snprintf(key, sizeof(key), "wh%u", i);
    prefs.putUShort(key, whiteRaw[i]);
    snprintf(key, sizeof(key), "bk%u", i);
    prefs.putUShort(key, blackRaw[i]);
  }
  prefs.end();
}

// ---------- Motoren ----------
void setMotor(uint8_t in1, uint8_t in2, int speed) {
  bool invert = (in1 == LEFT_IN1) ? INVERT_LEFT : INVERT_RIGHT;
  if (invert) speed = -speed;   // draairichting omdraaien als de motor omgekeerd is bedraad
  speed = constrain(speed, -P.maxSpeed, P.maxSpeed);
  if (speed >= 0) {
    analogWrite(in1, speed);
    analogWrite(in2, 0);
  } else {
    analogWrite(in1, 0);
    analogWrite(in2, -speed);
  }
}

void stopMotors() {
  setMotor(LEFT_IN1, LEFT_IN2, 0);
  setMotor(RIGHT_IN1, RIGHT_IN2, 0);
  lastLeft = 0;
  lastRight = 0;
}

// Start of stop de robot. Geeft false terug als starten niet mag (kalibratie niet in orde).
bool setRunning(bool r) {
  if (r && !allCalibrated()) {
    Serial.println("Start geweigerd: kalibreer eerst op wit en zwart.");
    return false;
  }
  running = r;
  integral = 0;              // iTerm altijd op 0 bij (her)start
  lastSeenMs = millis();
  if (!running) stopMotors();
  digitalWrite(RUN_LED_PIN, running ? HIGH : LOW);
  return true;
}

// ---------- Interrupt: drukknop ----------
void IRAM_ATTR onButton() {
  buttonFlag = true;
}

// ---------- Kalibratie-controle ----------
// Een sensor is in orde als wit en zwart beide gemeten zijn en ver genoeg uit elkaar liggen.
bool sensorOk(uint8_t i) {
  if (!whiteDone || !blackDone) return false;
  if (!CHECK_SPAN) return true;   // controle op verschil uit
  long span = (long)blackRaw[i] - (long)whiteRaw[i];
  if (span < 0) span = -span;
  return span >= MIN_SPAN;
}

bool allCalibrated() {
  for (uint8_t i = 0; i < 8; i++) {
    if (!sensorOk(i)) return false;
  }
  return true;
}

// Tekst die in de app en in de Serial Monitor getoond wordt.
String calibrationMessage() {
  if (!whiteDone) return "Stap 1: kalibreer op wit.";
  if (!blackDone) return "Stap 2: kalibreer op zwart.";
  if (allCalibrated()) return "Kalibratie OK. Je kunt starten.";
  return "";
}

void printCalibrationSerial() {
  Serial.println();
  Serial.println("--- Kalibratie ---");
  Serial.println("Sensor   wit    zwart  verschil  status");
  for (uint8_t i = 0; i < 8; i++) {
    Serial.print("  ");
    Serial.print(i + 1);
    Serial.print(" (A");
    Serial.print(i);
    Serial.print(")  ");
    Serial.print(whiteRaw[i]);
    Serial.print("  ");
    Serial.print(blackRaw[i]);
    Serial.print("  ");
    Serial.print((int)blackRaw[i] - (int)whiteRaw[i]);
    Serial.print("     ");
    Serial.println(sensorOk(i) ? "OK" : "FOUT");
  }
  Serial.println(calibrationMessage());
  Serial.println();
}

// ---------- Sensoren ----------
// Zet de ruwe waarde om naar 0 (wit) .. 1000 (zwart), op basis van de kalibratie.
int normalise(int rawValue, uint8_t i) {
  long wv = (long)whiteRaw[i] + P.wOff;   // witreferentie incl. bijstelling
  long bv = (long)blackRaw[i] + P.bOff;   // zwartreferentie incl. bijstelling
  long span = bv - wv;
  if (span == 0) span = 1;  // gelijk: voorkom delen door nul
  long n = 1000L * ((long)rawValue - wv) / span;
  return constrain((int)n, 0, 1000);
}

// Leest alle sensoren uit. Vult raw[], norm[] en lastBits.
void readSensors() {
  uint8_t bits = 0;
  for (uint8_t i = 0; i < 8; i++) {
    raw[i] = analogRead(SENSOR_PINS[i]);
    norm[i] = normalise(raw[i], i);
    if (norm[i] > P.threshold) bits |= (1 << i);
  }
  lastBits = bits;
}

// Drukt per sensor de ruwe waarde en de genormaliseerde waarde af.
void printSensorsSerial() {
  for (uint8_t i = 0; i < 8; i++) {
    Serial.print("Sensor ");
    Serial.print(i + 1);
    Serial.print(" (A");
    Serial.print(i);
    Serial.print("): raw ");
    Serial.print(raw[i]);
    Serial.print("  norm ");
    Serial.print(norm[i]);
    Serial.println(norm[i] > P.threshold ? "  <- lijn" : "");
  }
  Serial.println();
}

// Kalibreert alle sensoren op wit of zwart (gemiddelde van CAL_SAMPLES metingen).
// Mag alleen als de robot stilstaat, want dit duurt even.
void calibrate(bool black) {
  for (uint8_t i = 0; i < 8; i++) {
    long acc = 0;
    for (int k = 0; k < CAL_SAMPLES; k++) {
      acc += analogRead(SENSOR_PINS[i]);
      delay(2);
    }
    uint16_t avg = acc / CAL_SAMPLES;
    if (black) blackRaw[i] = avg; else whiteRaw[i] = avg;
  }
  if (black) blackDone = true; else whiteDone = true;
  P.wOff = 0;   // nieuwe kalibratie: bijstellingen terug naar 0
  P.bOff = 0;
  saveParams();
  saveCalibration();
  printCalibrationSerial();
}

// ---------- Webserver-handlers ----------
void handleRoot() {
  server.send(200, "text/html", PAGE);
}

void handleSet() {
  if (server.hasArg("sp"))   P.sp = constrain(server.arg("sp").toFloat(), -7.0, 7.0);
  if (server.hasArg("base")) P.base = constrain(server.arg("base").toInt(), 0, 255);
  if (server.hasArg("max"))  P.maxSpeed = constrain(server.arg("max").toInt(), 0, 255);
  if (server.hasArg("thr"))  P.threshold = constrain(server.arg("thr").toInt(), 0, 1000);
  if (server.hasArg("woff")) P.wOff = constrain(server.arg("woff").toInt(), -800, 800);
  if (server.hasArg("boff")) P.bOff = constrain(server.arg("boff").toInt(), -800, 800);
  if (server.hasArg("kp"))   P.kp = server.arg("kp").toFloat();
  if (server.hasArg("ki"))   P.ki = server.arg("ki").toFloat();
  if (server.hasArg("kd"))   P.kd = server.arg("kd").toFloat();
  saveParams();
  server.send(200, "text/plain", "ok");
}

void handleValues() {
  String json = "{\"sp\":" + String(P.sp, 1) +
                ",\"base\":" + String(P.base) +
                ",\"max\":" + String(P.maxSpeed) +
                ",\"thr\":" + String(P.threshold) +
                ",\"kp\":" + String(P.kp, 2) +
                ",\"ki\":" + String(P.ki, 2) +
                ",\"kd\":" + String(P.kd, 2) +
                ",\"woff\":" + String(P.wOff) +
                ",\"boff\":" + String(P.bOff) + "}";
  server.send(200, "application/json", json);
}

void handleReset() {
  if (running) {
    server.send(409, "text/plain", "Stop de robot eerst voordat je terugzet.");
    return;
  }
  P = DEFAULTS;   // kalibratie (whiteRaw/blackRaw) blijft staan
  saveParams();
  server.send(200, "text/plain", "Instellingen teruggezet naar de standaardwaarden.");
}

String jsonArray(const int* v) {
  String s = "[";
  for (uint8_t i = 0; i < 8; i++) {
    if (i > 0) s += ",";
    s += String(v[i]);
  }
  return s + "]";
}

void handleStatus() {
  // Sensor 1 t/m 8 van links naar rechts
  char sensors[9];
  int white[8], black[8], ok[8], line[8];
  for (uint8_t i = 0; i < 8; i++) {
    sensors[i] = ((lastBits >> i) & 1) ? '1' : '0';
    white[i] = whiteDone ? whiteRaw[i] + P.wOff : -1;   // effectieve referentie (incl. bijstelling)
    black[i] = blackDone ? blackRaw[i] + P.bOff : -1;
    ok[i] = sensorOk(i) ? 1 : 0;
    line[i] = norm[i] > P.threshold ? 1 : 0;
  }
  sensors[8] = '\0';
  bool seen = (millis() - lastSeenMs) < LOST_TIMEOUT_MS;

  String json = "{\"running\":" + String(running ? "true" : "false") +
                ",\"seen\":" + String(seen ? "true" : "false") +
                ",\"calOk\":" + String(allCalibrated() ? "true" : "false") +
                ",\"calMsg\":\"" + calibrationMessage() + "\"" +
                ",\"sensors\":\"" + String(sensors) + "\"" +
                ",\"raw\":" + jsonArray(raw) +
                ",\"norm\":" + jsonArray(norm) +
                ",\"white\":" + jsonArray(white) +
                ",\"black\":" + jsonArray(black) +
                ",\"ok\":" + jsonArray(ok) +
                ",\"line\":" + jsonArray(line) +
                ",\"thr\":" + String(P.threshold) +
                ",\"pos\":" + String(lastPos, 2) +
                ",\"sp\":" + String(P.sp, 1) +
                ",\"error\":" + String(lastError, 2) +
                ",\"integral\":" + String(integral, 1) +
                ",\"correction\":" + String(lastCorrection, 1) +
                ",\"left\":" + String(lastLeft) +
                ",\"right\":" + String(lastRight) + "}";
  server.send(200, "application/json", json);
}

void handleStart() {
  if (!setRunning(true)) {
    server.send(409, "text/plain", "Kalibreer eerst op wit en zwart voordat je start.");
    return;
  }
  server.send(200, "text/plain", "ok");
}

void handleStop() {
  setRunning(false);
  server.send(200, "text/plain", "ok");
}

// Motortest: /motortest?m=L|R|B&d=f|b&s=0..255
// Draait de gekozen motor(en) 1,5 seconde via dezelfde setMotor-functie als de regeling.
void handleMotorTest() {
  if (running) {
    server.send(409, "text/plain", "Stop de robot eerst voordat je de motoren test.");
    return;
  }
  String m = server.arg("m");
  String d = server.arg("d");
  int s = server.hasArg("s") ? constrain(server.arg("s").toInt(), 0, 255) : 150;
  if (d == "b") s = -s;
  else if (d != "f") {
    server.send(400, "text/plain", "Richting moet f (vooruit) of b (achteruit) zijn.");
    return;
  }
  bool left = (m == "L" || m == "B");
  bool right = (m == "R" || m == "B");
  if (!left && !right) {
    server.send(400, "text/plain", "Kies L, R of B.");
    return;
  }
  setMotor(LEFT_IN1, LEFT_IN2, left ? s : 0);
  setMotor(RIGHT_IN1, RIGHT_IN2, right ? s : 0);
  motorTestEndMs = millis() + 1500;
  server.send(200, "text/plain", "Motortest gestart.");
}

void handleCalib() {
  if (running) {
    server.send(409, "text/plain", "Stop de robot eerst voordat je kalibreert.");
    return;
  }
  String side = server.arg("side");
  String msg;
  if (side == "white") {
    calibrate(false);
    msg = "Wit opgeslagen. " + calibrationMessage();
  } else if (side == "black") {
    calibrate(true);
    msg = "Zwart opgeslagen. " + calibrationMessage();
  } else {
    server.send(400, "text/plain", "Onbekende kalibratie.");
    return;
  }
  server.send(200, "text/plain", msg);
}

// ---------- Regelcyclus (wordt elke CYCLE_US uitgevoerd) ----------
void runControlCycle() {
  // 1. Sensoren uitlezen en normaliseren
  readSensors();

  // 2. Positie van de lijn: gewogen gemiddelde van de sensoren boven de drempel
  long sumW = 0;   // som van (waarde * gewicht)
  long sumN = 0;   // som van waarden
  int count = 0;   // aantal sensoren boven de drempel
  // Sensor 1 en 8 (de buitenste) doen niet mee aan de positieberekening: i = 1 t/m 6
  for (uint8_t i = 1; i < 7; i++) {
    if (norm[i] > P.threshold) {
      sumW += (long)norm[i] * WEIGHT[i];
      sumN += norm[i];
      count++;
    }
  }

  float prevError = lastError;
  if (count == 0) {
    // Lijn kwijt: blijf sturen op de laatst bekende positie
  } else {
    // Gewogen positie. Alle sensoren op de lijn (kruising) geeft 0: midden
    lastPos = (float)sumW / (float)sumN;
    lastSeenMs = millis();
  }

  // 3. Fout ten opzichte van het instelpunt, dan PID-sturing
  float error = lastPos - P.sp;
  lastError = error;
  integral = constrain(integral + error, -200, 200);
  float derivative = error - prevError;
  float correction = P.kp * error + P.ki * integral + P.kd * derivative;
  lastCorrection = correction;

  // 4. Motoren aansturen
  // Lijn links (error < 0): linkerwiel langzamer, rechterwiel sneller
  if (!running || millis() - lastSeenMs > LOST_TIMEOUT_MS) {
    stopMotors();
    integral = 0;
  } else {
    lastLeft = constrain(P.base + (int)correction, -P.maxSpeed, P.maxSpeed);
    lastRight = constrain(P.base - (int)correction, -P.maxSpeed, P.maxSpeed);
    setMotor(LEFT_IN1, LEFT_IN2, lastLeft);
    setMotor(RIGHT_IN1, RIGHT_IN2, lastRight);
  }
}

// ---------- Setup en loop ----------
void setup() {
  pinMode(IR_LED_PIN, OUTPUT);
  digitalWrite(IR_LED_PIN, HIGH);

  // Zelfde aanpak als de QTR-8A PoC: vaste 11 dB-attenuatie (meetbereik 0..3,1 V)
  for (uint8_t i = 0; i < 8; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
    analogSetPinAttenuation(SENSOR_PINS[i], ADC_11db);
  }

  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);
  pinMode(RIGHT_IN1, OUTPUT);
  pinMode(RIGHT_IN2, OUTPUT);
  stopMotors();

  pinMode(RUN_LED_PIN, OUTPUT);
  digitalWrite(RUN_LED_PIN, LOW);

  // Drukknop: monostabiel, dus INPUT_PULLUP en reageren op de daling naar LOW
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButton, FALLING);

  loadParams();

  Serial.begin(115200);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("WiFi aan, verbind met ");
  Serial.print(AP_SSID);
  Serial.print(" en open http://");
  Serial.println(WiFi.softAPIP());

  // Toon de opgeslagen kalibratie direct bij het opstarten
  if (whiteDone && blackDone) printCalibrationSerial();
  else Serial.println(calibrationMessage());

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.on("/values", handleValues);
  server.on("/status", handleStatus);
  server.on("/start", handleStart);
  server.on("/stop", handleStop);
  server.on("/calib", handleCalib);
  server.on("/reset", handleReset);
  server.on("/motortest", handleMotorTest);
  server.begin();

  lastSeenMs = millis();
  nextCycleUs = micros();
}

void loop() {
  // Drukknop verwerken (met debounce)
  if (buttonFlag) {
    buttonFlag = false;
    if (millis() - lastButtonMs > BUTTON_DEBOUNCE_MS) {
      lastButtonMs = millis();
      setRunning(!running);
    }
  }

  // Wacht tot de volgende cyclus, en blijf intussen de webserver bedienen
  while ((long)(micros() - nextCycleUs) < 0) {
    server.handleClient();
  }
  nextCycleUs += CYCLE_US;
  if ((long)(micros() - nextCycleUs) > (long)CYCLE_US) {
    nextCycleUs = micros();  // te laat: opnieuw synchroniseren
  }

  runControlCycle();

  // Motortest na 1,5 seconde weer stoppen (niet als de robot intussen is gestart)
  if (motorTestEndMs && millis() > motorTestEndMs) {
    motorTestEndMs = 0;
    if (!running) stopMotors();
  }

  // Serial-uitvoer staat buiten de regelcyclus, zodat de regeling niet vertraagt
  if (SERIAL_DEBUG) {
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint >= SERIAL_INTERVAL_MS) {
      lastPrint = millis();
      printSensorsSerial();
    }
  }
}
