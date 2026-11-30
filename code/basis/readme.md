# basis programma

Het template waarop de lijnvolger is gebouwd. De code staat in [basis/basis.ino](basis/basis.ino). De webpagina staat in [basis/webpage.h](basis/webpage.h), het wachtwoord in `secrets.h`. Het template bevat de volgende onderdelen:

- **instelbare parameters via seriële commando's (via USB).** Typ `help` in de Serial Monitor voor de lijst: `start`, `stop`, `get`, `set blink <ms>`, `set debug <0|1>`, `set cycle <ms>`, `reset` en `save`. De commando's werken alleen via USB, niet draadloos.
- **opslag in het niet-vluchtige geheugen.** De parameters blijven staan na uitschakelen. De ESP32 heeft geen EEPROM zoals de ATmega; de Nano ESP32 gebruikt daarom het NVS-geheugen via de bibliotheek `Preferences`, en daar staat dezelfde functie.
- **start/stop met een hardware-interrupt.** De drukknop op D4 zet alleen een vlag in de interrupt-routine; het wisselen gebeurt in `loop()`, met 200 ms debounce.
- **een instelbare regelcyclus.** De standaardcyclus is 10 ms en is in te stellen met `set cycle <ms>` (1 t/m 100 ms). Het commando `get` toont de ingestelde cyclus en de **rekentijd** van de laatste cyclus in microseconden. In het template knippert de LED op D10 zolang het programma loopt; de knippersnelheid is instelbaar.
- **draadloze communicatie.** Het toestel maakt een WiFi-access-point `LineFollower-basis`. Het wachtwoord staat in `secrets.h`. Op `http://192.168.4.1` staat een pagina met een Ping-knop die `/ping` aanroept en `pong <teller>` terugkrijgt.

## stappenplan

1. Kopieer `secrets.example.h` naar `secrets.h` en vul een eigen wachtwoord van minimaal 8 tekens in. Dat bestand komt niet in de publieke code.
2. Open `basis/basis.ino` in de Arduino IDE en kies het bord **Arduino Nano ESP32**.
3. Upload het programma en open de Serial Monitor op 115200 baud.
4. Typ `get` om de parameters en de rekentijd te zien. Typ `set blink 500` en daarna `save`.
5. Typ `set cycle 20`, `save` en `get`: de rekentijd verandert niet, alleen de cyclus.
6. Typ `start`: de LED knippert. Druk op de drukknop: die stopt en start het programma.
7. Verbind met WiFi `LineFollower-basis` en open `http://192.168.4.1`. Druk op **Ping**.

## verschil met het finale programma

De lijnvolger ([finaal](../finaal/readme.md)) gebruikt dezelfde opbouw, maar de parameters en de kalibratie worden via een WiFi-webpagina ingesteld in plaats van via seriële commando's. De sensor-test staat in [proof of concepts/sensor](../proof%20of%20concepts/sensor/readme.md).

## status

De code compileert voor de Nano ESP32. De werking op het bord is nog niet getest.
