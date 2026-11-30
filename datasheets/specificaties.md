# Specificaties van onderdelen zonder datasheet

Deze onderdelen hebben in het project geen datasheet. Hier staan de specificaties die we gebruiken, met de bron. Waar de bron de projectdocumentatie is, staat dat erbij. Vul de waarden aan met het datasheet zodra je het hebt.

| component | specificatie | bron |
|-----------|--------------|------|
| 18650-cel, BAK N18650CL-29 | 2900 mAh, 8,25 A maximale ontlaadstroom (de nominale celspanning is nog niet uit het datasheet gehaald) | [bill of materials](../bill%20of%20materials/readme.md) |
| 2 cellen in serie (2S) | 7,4 V nominaal, 8,4 V volledig geladen (niet onder ±3,0 V per cel laten zakken) | [gebruiksaanwijzing](../gebruiksaanwijzing/readme.md) |
| batterijhouder 18650 voor printplaat | 1 cel per houder, 2 houders in serie | [bill of materials](../bill%20of%20materials/readme.md) |
| zekering 5x20 mm | 250 V, 0,5 A, traag of normaal volgens de BOM (type niet vermeld: controleer de aanduiding op de zekering) | [bill of materials](../bill%20of%20materials/readme.md) |
| zekeringhouder 5x20 mm, printplaat | 5 A (de houder is gekozen voor printmontage, de zekering zelf bepaalt de stroom) | [bill of materials](../bill%20of%20materials/readme.md) |
| 8x IR lijn-tracking module | 8 analoge uitgangen (OUT1 t/m OUT8), voeding 3,3 V, IR-leds aan/uit via EN, HIGH = aan | [schema.svg](../technische%20tekeningen/elektronisch/schema.svg) en [finaal readme](../code/finaal/readme.md) |
| drukknop start/stop | monostabiel: geeft alleen een signaal bij indrukken | [interrupt proof](../code/proof%20of%20concepts/interrupt/readme.md) |
| aan/uit-schakelaar | 1 polig, 2 standen | [schema.svg](../technische%20tekeningen/elektronisch/schema.svg) |
| LED | rood, 3 mm, Vf ongeveer 2 V bij ±10 mA (typische waarde; bevestig met het datasheet van de gekozen LED) | [schema.svg](../technische%20tekeningen/elektronisch/schema.svg) |
| weerstanden | 220 Ω (indicator-LED), 1 kΩ (power-LED) | [schema.svg](../technische%20tekeningen/elektronisch/schema.svg) |
| condensator | 100 µF, 16 V of hoger, op VM van de DRV8833 | [schema.svg](../technische%20tekeningen/elektronisch/schema.svg) |

Let op: de waarden met "typische waarde" zijn ingeschat en nog niet uit een datasheet gehaald. Vervang ze door het datasheet van het gekozen onderdeel.
