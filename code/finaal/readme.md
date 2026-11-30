# finaal programma

Het programma van de lijnvolger robot: [line_follower_analoog/line_follower_analoog.ino](line_follower_analoog/line_follower_analoog.ino)

## wat het doet

- leest 8 analoge IR-sensoren uit (sensor 1 links op A7, sensor 8 rechts op A0)
- normaliseert de waarden met een witte en zwarte kalibratie: 0 = wit, 1000 = zwart
- berekent de positie van de lijn als gewogen gemiddelde van de sensoren boven de drempel
- stuurt de motoren met PID-regeling in een vaste cyclus van 5 ms
- stopt de robot als de lijn 1,5 s lang niet gezien wordt
- bevat een WiFi-webpagina om te starten, stoppen, kalibreren en instellingen aan te passen
- slaat de instellingen en kalibratie op in het flash-geheugen (NVS), zodat ze na het uitschakelen blijven staan

## pinnen

| functie | pin |
|---------|-----|
| sensoren 1 t/m 8 | A7, A6, A5, A4, A3, A2, A1, A0 |
| IR-LED van de sensorprint | D2 (HIGH = aan) |
| linker motor IN1 / IN2 | D3 / D5 |
| rechter motor IN1 / IN2 | D6 / D9 |
| start/stop drukknop | D4 (tegen GND, interrupt) |
| indicator LED "rijdt" | D10 |

## standaardwaarden

| parameter | standaard | betekenis |
|-----------|-----------|-----------|
| basissnelheid | 150 | snelheid waarmee de robot rijdt |
| maximale snelheid | 230 | begrenzing per motor |
| kp | 12 | proportionele factor |
| ki | 0 | integrerende factor |
| kd | 6 | differentiërende factor |
| drempel | 500 | vanaf deze genormaliseerde waarde ziet een sensor de lijn |
| instelpunt | 0 | gewenste positie van de lijn: -7 links, 0 midden, +7 rechts |
| cyclus | 5000 µs | vaste regelcyclus, niet instelbaar |

## bestanden

| bestand | inhoud |
|---------|--------|
| `line_follower_analoog.ino` | de regeling, de sensoren, de motoren en de webserver |
| `webpage.h` | de webpagina (HTML, CSS en JavaScript), apart gehouden zodat PlatformIO de sketch goed kan verwerken |
| `secrets.example.h` | sjabloon voor het wifi-wachtwoord |
| `secrets.h` | het eigen wifi-wachtwoord. Staat in `.gitignore` en komt niet in de publieke code |

Voor het eerste gebruik: kopieer `secrets.example.h` naar `secrets.h` en vul het wachtwoord in (minimaal 8 tekens). Het wachtwoord staat alleen in je eigen `secrets.h` en wordt niet in de publieke code gezet.

## uploaden

1. Installeer de Arduino IDE en het ESP32-boardpakket (Espressif).
2. Kies het bord **Arduino Nano ESP32**.
3. Open `line_follower_analoog.ino` en upload het programma.
4. Open de seriële monitor op 115200 baud: de sensorwaarden worden elke 500 ms afgedrukt.

De bibliotheken WiFi, WebServer en Preferences komen mee met het ESP32-boardpakket. Je hoeft er niets extra te installeren.

## bediening

Zie de [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md).

## opmerkingen

- Het programma start pas als alle sensoren gekalibreerd zijn. Kalibreer eerst op wit en daarna op zwart.
- Tijdens het kalibreren moet de robot stilstaan. Het programma weigert kalibreren terwijl de robot rijdt.
- De drukknop op D4 en de webpagina doen hetzelfde: de knop wisselt tussen start en stop.
