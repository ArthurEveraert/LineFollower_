## Bill of materials
<br />

Alle onderdelen die in [technische tekeningen/elektronisch/schema.svg](../technische%20tekeningen/elektronisch/schema.svg) staan. Per robot, tenzij anders vermeld.

| volgnummer | naam | omschrijving | nieuw/recup | kostprijs/stuk | aantal | subtotaal |
|:----------:|------|--------------|:-----------:|---------------:|:------:|----------:|
| 1 | Aslong JGA12-N20-30 DC-transmissiemotor 6V, 500 RPM | Aandrijving (M1, M2) | nieuw | € 4,50 | 2 | € 9,00 |
| 2 | DRV8833 dubbele H-brug (TI) | Motoraansturing (U2) | nieuw | € 3,00 | 1 | € 3,00 |
| 3 | Arduino Nano ESP32 (ESP32-S3) | Microcontroller (U1) | nieuw | € 21,00 | 1 | € 21,00 |
| 4 | 8x IR lijn-tracking module | Lijndetectie (SM1) | nieuw | € 3,50 | 1 | € 3,50 |
| 5 | 1x 18650 batterijhouder voor printplaat | Voeding (BT1) | nieuw | € 1,50 | 2 | € 3,00 |
| 6 | BAK 18650 Li-ion batterij 2900 mAh, 8,25 A (N18650CL-29) | Voeding (BT1) | nieuw | € 3,25 | 2 | € 6,50 |
| 7 | Zekeringhouder 5x20 mm, 5 A, printplaat | Beveiliging (F1) | nieuw | € 0,50 | 1 | € 0,50 |
| 8 | Zekering 5x20 mm, 250 V, 0,5 A | Beveiliging (F1) | nieuw | € 0,40 | 1 | € 0,40 |
| 9 | Aan/uit-schakelaar, 1 polig 2 standen | Voeding (SW1) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 10 | Drukknop, monostabiel, 1 contact | Start/stop (SW2) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 11 | LED rood, 3 mm | Power-LED (D2) en indicator "rijdt" (D1) | nieuw | nog op te zoeken | 2 | nog op te zoeken |
| 12 | Weerstand 220 Ω | Stroombeperking indicator-LED (R1) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 13 | Weerstand 1 kΩ | Stroombeperking power-LED (R2) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 14 | Condensator 100 µF, 16 V of hoger (minimaal 10 µF) | Buffer op de motorvoeding VM (C1) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 15 | Condensator 2,2 µF, keramisch, 10 V of hoger | VINT van de DRV8833 naar GND (C2) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 16 | Condensator 0,01 µF, keramisch, 16 V of hoger | VCP van de DRV8833 naar VM (C3) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 17 | Weerstand 10 kΩ | Pull-up van nFAULT naar 3V3 (R3) | nieuw | nog op te zoeken | 1 | nog op te zoeken |
| 18 | Lader voor 18650 Li-ion (2 cellen) | Opladen van de batterijen, buiten de robot | nieuw | nog op te zoeken | 1 | nog op te zoeken (eenmalig) |

Totaal van de items met bekende prijs (1 t/m 8): **€ 46,90** per robot. De items 9 t/m 17 hebben nog geen prijs; de totaalprijs wordt bijgewerkt zodra die bekend zijn. De lader (18) is eenmalig en zit niet in de prijs per robot.

De zekeringhouder van 5x20 mm die op de printplaat wordt gemonteerd (7) is de enige zekeringhouder in de BOM. De eerdere panelhouder (Goobay 25503) is verwijderd omdat het schema geen tweede zekering bevat.

<br />

### Overzicht

| | bedrag |
|---|---:|
| Componenten besteld (incl. BTW), bestelling van de eerste versie | € 62,40 |
| Verzending PostNL (incl. BTW) | € 8,75 |
| **Totaal factuur (eerste versie)** | **€ 71,15** |
| Budget opdracht | € 50,00 |

*De bestelling is van de eerste versie van de BOM, die nog de panelhouder bevat. De bijgewerkte kosten per robot en de bestelling zelf staan in [BOM_line_follower.xlsx](BOM_line_follower.xlsx). Dat bestand moet nog bijgewerkt worden met de items 9 t/m 18. Alle prijzen incl. 21 % BTW. Leverancier: TinyTronics.*
