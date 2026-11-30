# H-Bridge proof of concept

Minimale hard- & software + stappenplan dat aantoont dat 2 motoren onafhankelijk van elkaar kunnen draaien, en (traploos) regelbaar zijn in snelheid en draairichting.

## schema

[schema.svg](schema.svg) toont de aansluitingen: batterij (2× 18650, 2S) met zekering 0,5 A en condensator 100 µF, de DRV8833, de twee motoren en de Arduino Nano ESP32. De pinnen zijn dezelfde als in de finale robot.

De DRV8833 krijgt per motor twee ingangen: `IN1` en `IN2`. Door op de ene ingang PWM aan te bieden en de andere op 0 te zetten, draait de motor vooruit of achteruit. De snelheid is de PWM-duty cycle.

| Nano ESP32-pin | DRV8833-ingang | motor |
|:--------------:|----------------|-------|
| D3 | AIN1 | links, IN1 |
| D5 | AIN2 | links, IN2 |
| D6 | BIN1 | rechts, IN1 |
| D9 | BIN2 | rechts, IN2 |

## voeding en motoraansluitingen

| DRV8833-pin | aansluiting |
|-------------|-------------|
| VM | batterij + via zekering 0,5 A (7,4 V nominaal, 8,4 V vol; toegestaan 2,7 V tot 10,8 V) |
| GND | batterij − en GND van de Nano ESP32 (gemeenschappelijke massa) |
| nSLEEP | 3V3 van de Nano ESP32 (HIGH = driver actief) |
| AISEN / BISEN | direct naar GND (geen stroombegrenzing) |
| VINT | 2,2 µF naar GND |
| VCP | 0,01 µF naar VM |
| nFAULT | pull-up 10 kΩ naar 3V3 (open-drain uitgang, in deze test niet gebruikt) |
| AOUT1 / AOUT2 | motor links |
| BOUT1 / BOUT2 | motor rechts |

Condensator van 100 µF (minimaal 10 µF) tussen VM en GND. De Nano ESP32 wordt in deze test via USB gevoed. Zie [TI-DRV8833-datasheet.pdf](../../../datasheets/TI-DRV8833-datasheet.pdf), tabel 1.

## minimale code

[Hbrug/Hbrug.ino](Hbrug/Hbrug.ino)

Het programma:
- zet de vier pinnen als output
- laat motor links en daarna motor rechts elk vooruit en achteruit draaien, met de snelheid stapsgewijs van 50 tot 180 (en terug) in stappen van 5. Bij 8,4 V (volle accu) komt 180 overeen met ongeveer 6 V gemiddeld, de nominale spanning van de N20-motoren
- zet de andere motor tijdens elke test op stop
- logt de huidige stap via de seriële monitor (115200 baud)
- stopt na één volledige test; reset het bord om opnieuw te testen

## stappenplan

1. Sluit de H-brug aan volgens het schema hierboven. Let op dat de voeding van de motoren pas wordt ingeschakeld nadat alle verbindingen gecontroleerd zijn.
2. Sluit de Arduino Nano ESP32 aan op de laptop via USB.
3. Open `Hbrug/Hbrug.ino` in de Arduino IDE en kies het bord **Arduino Nano ESP32**.
4. Upload het programma.
5. Open de seriële monitor op 115200 baud.
6. Controleer dat de melding `Setup klaar! Motoren test start...` verschijnt.
7. Motor links moet eerst vooruit en daarna achteruit draaien, met toenemende snelheid. Motor rechts blijft dan stil.
8. Daarna moet motor rechts hetzelfde doen, terwijl motor links stil blijft.
9. Als een motor in de verkeerde richting draait, verwissel dan de twee motordraden, of de twee IN-pinnen in de code.
10. Als een motor niet draait bij lage snelheid, is de startwaarde van 50 mogelijk te laag. Pas `MIN_SPEED` dan aan.

## aandachtspunten

- De twee ingangen van dezelfde motor mogen nooit tegelijk een PWM-signaal krijgen. De code zet altijd één van beide op 0.
- De motoren zijn N20 6 V-motoren (zie [datasheets](../../../datasheets/readme.md)). Gebruik de batterijvoeding van de robot en houd de zekering van 0,5 A in het oog.
- Laat de motoren niet langdurig vastlopen. Een vastgelopen motor trekt veel stroom.
- Het programma draait één keer de test en stopt daarna. Reset het bord om opnieuw te testen.

## status

De aansluiting op de DRV8833-pinnen en de D-pinnen is nagelopen met het schema, maar de code is nog niet op hardware getest.
