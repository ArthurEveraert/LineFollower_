# Elektronische tekeningen

## bedradingsschema

[schema.svg](schema.svg) toont alle verbindingen van de finale robot: batterij, zekering, aan/uit-schakelaar, de DRV8833 met zijn condensatoren, de motoren, de Arduino Nano ESP32, de sensormodule, de startknop en de twee LED's. Pinnen met dezelfde netnaam zijn met elkaar verbonden. De netlijst onderaan het schema is uit dezelfde bron gegenereerd.

De pinnen komen overeen met de code in [finaal](../../code/finaal/readme.md).

## netlijst

| net | van | naar |
|-----|-----|------|
| BAT+ | batterij + (2× 18650, 2S) | zekering F1 |
| F1_UIT | zekering F1 | aan/uit-schakelaar SW1 |
| VBAT | aan/uit-schakelaar SW1 | Nano ESP32 VIN, DRV8833 VM, C1 +, C3 2 |
| GND | batterij −, C1 −, C2 2 | Nano ESP32 GND, DRV8833 GND, AISEN, BISEN, sensormodule GND, startknop SW2 (2), LED-kathodes D1 K en D2 K |
| 3V3 | Nano ESP32 3V3 | sensormodule VCC, DRV8833 nSLEEP, R2 1, R3 2 |
| S1 t/m S8 | sensormodule OUT1 t/m OUT8 | Nano ESP32 A0 t/m A7 |
| IR_EN | Nano ESP32 D2 | sensormodule EN (HIGH = IR-leds aan) |
| IN_L1 / IN_L2 | Nano ESP32 D3 / D5 | DRV8833 AIN1 / AIN2 |
| IN_R1 / IN_R2 | Nano ESP32 D6 / D9 | DRV8833 BIN1 / BIN2 |
| M_L_A / M_L_B | DRV8833 AOUT1 / AOUT2 | motor links A / B |
| M_R_A / M_R_B | DRV8833 BOUT1 / BOUT2 | motor rechts A / B |
| BTN | Nano ESP32 D4 | startknop SW2 (interne pull-up, knop naar GND) |
| RUN_LED | Nano ESP32 D10 | weerstand R1 (220 Ω) |
| LED_RUN | R1 | LED "rijdt" D1 (anode) |
| LED_PWR | R2 (1 kΩ) | LED "power" D2 (anode), tussen 3V3 en GND |
| VINT | DRV8833 VINT | condensator C2 (2,2 µF) naar GND |
| VCP | DRV8833 VCP | condensator C3 (0,01 µF) naar VBAT |
| NFAULT | DRV8833 nFAULT | pull-up R3 (10 kΩ) naar 3V3 |

De kanaalnamen A en B van de H-brug zijn in de code gekoppeld aan links en rechts. Controleer bij het bouwen dat motor links op AOUT hangt, anders verwissel je de twee motoren in de code.

## keuzes in de voeding en de DRV8833

De schakeling is gebaseerd op de datasheet van de TI DRV8833 (tabel 1, aansluitingen en externe componenten) en op de datasheet van de Nano ESP32 (VIN-bereik en 3,3 V-rail).

- **Nano ESP32 via VIN.** Het VIN-bereik van de Nano is 6 tot 21 V. Twee cellen (7,4 V nominaal, 8,4 V vol) vallen daarbinnen. De Nano zet dat om naar 3,3 V.
- **3,3 V voor de sensoren en de logica.** De sensormodule, nSLEEP van de DRV8833 en de power-LED krijgen 3V3 van de Nano. De ADC-ingangen zijn niet 5 V-tolerant.
- **DRV8833 VM direct van de batterij.** De DRV8833 heeft geen aparte logica-voeding: de motorspanning (VM, 2,7 V tot 10,8 V) voedt ook de interne logica. Twee cellen in serie passen binnen dat bereik.
- **Condensator C1 (100 µF) op VM.** De datasheet vraagt minimaal 10 µF. Die vangt de stroompieken van de motoren op.
- **C2 (2,2 µF) op VINT** en **C3 (0,01 µF) tussen VCP en VM**. Beide zijn verplicht volgens tabel 1 van de datasheet: VINT voor de interne regelaar, VCP voor de gate-aansturing van de bovenste MOSFET's.
- **AISEN en BISEN naar GND.** Die worden alleen gebruikt voor stroombegrenzing via een meetweerstand. Zonder die regeling verbind je ze direct met GND.
- **R3 (10 kΩ) op nFAULT.** nFAULT is een open-drain uitgang en heeft een pull-up nodig. Het signaal wordt in de code nog niet gebruikt.
- **Zekering F1 (0,5 A) in de batterijlijn.** Die beschermt de batterij en de bedrading.

## EasyEDA-bestand

Het oude EasyEDA-bestand "plan B" is verwijderd. Het bevatte geen Nano ESP32, geen sensoren en geen zekeringhouder, en kon daardoor niet gebruikt worden om de robot na te bouwen. Het schema hierboven vervangt het.

## bronnen

- TI DRV8833, dubbele H-brug, tabel 1 en blokdiagram: [TI-DRV8833-datasheet.pdf](../../datasheets/TI-DRV8833-datasheet.pdf)
- Arduino Nano ESP32, VIN-bereik en 3,3 V-rail: [ABX00083-datasheet.pdf](../../datasheets/ABX00083-datasheet.pdf)

Het schema is een overzichtsschema voor het bouwen. Het is geen printplaat-layout: de printplaat ontwerp je op basis van dit schema.
