# Mechanische tekeningen

[chassis.scad](chassis.scad) is het parametrische model van het chassis van plan A. Alle maten staan bovenaan het bestand en zijn aan te passen. Open het in OpenSCAD. Met de keuze `part` exporteer je elk onderdeel apart als STL voor het 3D-printen.

## gekozen maten

De maten zijn door de ontwerper gekozen, niet gemeten op de echte onderdelen. Controleer ze met de motor, de batterijen en de sensoren voordat je print.

| onderdeel | maat | toelichting |
|-----------|------|-------------|
| chassis | 120 × 100 mm, plaat 3 mm | onderkant 5 mm boven de vloer |
| wielen | Ø 30 mm, breedte 10 mm | as op 15 mm hoogte, buiten het chassis |
| N20-motoren | houder 16 × 26 × 16 mm | motorhart op 35 mm van het midden, achteraan |
| 18650-cellen | 2 buizen, 65 mm lang | naast elkaar, 22,5 mm hart-op-hart |
| printplaat | 45 × 65 mm | op 4 pilaartjes van 6 mm, 8 mm boven het chassis |
| sensorbalk | 90 × 12 mm, 8 gaten op 10 mm | vooraan, ongeveer 2 mm boven de vloer |
| achterpaneel | 25 mm hoog | knop midden, 23 mm boven de vloer, LED 20 mm naast de knop |
| glijvoet | 10 × 20 mm | achteraan, zodat de robot niet kantelt |

De wieldiameter (30 mm) en de motormaten (12,5 mm diameter, 25 mm lang) zijn algemene N20-maten. De N20-datasheet in de repo bevat de tekening, maar die is niet als tekst leesbaar. Meet je eigen motor na voordat je print.

## nog niet getest

- Het model is niet gerenderd in OpenSCAD. Controleer het eerst in OpenSCAD voordat je print.
- De sensorbalk hoogte hangt af van de sensormodule. Pas `sensor_bar_z` aan als de module hoger of lager zit.
- De printplaat is ontworpen op basis van de maten in het schema. Controleer de gatenafstand op de echte printplaat en pas `pcb_w`, `pcb_l` en de pilaartjes aan.
