# Mechanische tekeningen

Deze map is nog leeg. Er staan nog geen chassis-, motorhouder- of wieltekeningen in de repo.

## wat het chassis moet dragen

Uit de rest van het project volgen deze eisen:

| onderdeel | eis | bron |
|-----------|-----|------|
| 2× N20-motor (6 V, 500 RPM) | motoren aan het chassis, aandrijving via wielen | [N20-6V datasheet](../../datasheets/N20-6V.pdf), [bill of materials](../../bill%20of%20materials/readme.md) |
| 2× 18650-batterijhouder (2S) | batterijen vast, makkelijk te vervangen | [bill of materials](../../bill%20of%20materials/readme.md), [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md) |
| printplaat met Nano ESP32 en DRV8833 | vaste montage, toegankelijk voor USB en de drukknop | [schema](../elektronisch/readme.md) |
| 8 IR-lijnsensoren | rij vooraan, dicht boven de vloer, op gelijke afstand van de lijn | [finaal readme](../../code/finaal/readme.md) |
| drukknop en indicator-LED | bereikbaar en zichtbaar | [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md) |

## nog in te vullen

Deze maten staan nergens in de repo. Zonder die maten kan ik geen tekening maken:

- breedte en lengte van het chassis
- wieldiameter en de breedte tussen de wielen
- hoogte van de sensorrij boven de vloer
- afmetingen van de printplaat en de batterijhouders
- of het chassis moet passen binnen een bepaald parcours (bijvoorbeeld de breedte van de lijn en het parcours)

## mogelijke bestanden

Zodra de maten er zijn, kan deze map bevatten:

- een OpenSCAD-bestand (`.scad`) voor het chassis, zodat het parametrisch aan te passen is
- een STL-export van de onderdelen voor 3D-printen
- een tekening van de sensorrij en de montage

Op de pc staan STL-downloads van een N20-motorhouder en een N20-wiel. Die zijn niet van jou, dus ik heb ze niet in de repo gezet. Als je ze wilt gebruiken, controleer dan eerst de licentie.
