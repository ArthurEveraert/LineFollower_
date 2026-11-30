# Sensoren met webinterface (Arduino Nano ESP32)

Proof of concept: de acht analoge IR-sensoren van de finale lijnvolger uitlezen op de **Arduino Nano ESP32** en de waarden tonen op een webpagina die de robot zelf aanbiedt. Geen kalibratie en geen motoren: alleen de ruwe waarden.

Dit is de sensortest voor het [finale programma](../../finaal/readme.md) (acht sensoren, WiFi-webpagina, regeling).

## schema

[schema.svg](schema.svg) toont de aansluitingen. Ze zijn dezelfde als in het finale programma:

| functie | pin |
|---------|-----|
| sensoren 1 t/m 8 | A0, A1, A2, A3, A4, A5, A6, A7 |
| IR-LED van de sensorprint (EN) | D2 (HIGH = aan) |
| voeding sensormodule | 3V3 van de Nano ESP32 |

De sensoren gebruiken 11 dB-attenuatie (meetbereik ongeveer 0 tot 3,1 V). De motoren en de drukknop zijn niet nodig voor deze test.

## minimale code

[sensor_web/sensor_web.ino](sensor_web/sensor_web.ino)

Het programma:
- start een WiFi-access-point met dezelfde naam en wachtwoord als de lijnvolger: `LineFollower` / `lijnvolger-2026`
- leest de acht sensoren elke 50 ms uit, als gemiddelde van vier metingen
- toont op `http://192.168.4.1` een balk per sensor met de ruwe waarde (0 tot 4095)
- geeft de waarden ook als JSON op `http://192.168.4.1/data`, zodat je ze in een eigen programma kunt gebruiken
- print elke 500 ms de acht waarden naar de Serial Monitor (115200 baud)

## stappenplan

1. Sluit de acht sensoren aan op A0 t/m A7, de IR-LED-pin op D2, en de voeding op 3V3 en GND (zie het schema).
2. Open `sensor_web/sensor_web.ino` in de Arduino IDE en kies het bord **Arduino Nano ESP32**.
3. Upload het programma.
4. Verbind de laptop of telefoon met het WiFi-netwerk **LineFollower** (wachtwoord `lijnvolger-2026`).
5. Open `http://192.168.4.1`. Er staan acht balken.
6. Houd een wit vlak voor de sensoren. Noteer de waarden.
7. Houd een zwarte lijn voor de sensoren. De balken van de sensoren boven de lijn moeten duidelijk veranderen.
8. Geeft een sensor geen verandering, controleer dan de aansluiting op de pin.

## aandachtspunten

- Het programma kalibreert niet. Het toont alleen de ruwe waarden, zodat je ziet of de sensoren werken.
- Het verschil tussen wit en zwart is de belangrijkste controle. Is dat klein, dan moet je de afstand tot het vlak of de voedingsspanning van de sensoren controleren.
- De webpagina werkt alleen als je verbonden bent met het netwerk van de robot. Een gewone internetverbinding op de laptop is niet nodig.
- De 3V3-voeding moet de sensoren kunnen leveren. Meet de spanning op de 3V3-pin onder belasting voordat je verder gaat.

## status

Het programma is op de Arduino Nano ESP32 geüpload en compileert zonder fouten. Het verschil tussen wit en zwart is nog niet getest.
