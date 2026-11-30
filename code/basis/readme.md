# basis programma

Het template waarop de lijnvolger is gebouwd. De code staat in [basis/basis.ino](basis/basis.ino). Het template bevat de volgende onderdelen:

- **instelbare parameters via seriële commando's.** Typ `help` in de Serial Monitor voor de lijst: `start`, `stop`, `get`, `set blink <ms>`, `set debug <0|1>`, `reset` en `save`.
- **opslag in het niet-vluchtige geheugen.** De parameters blijven staan na uitschakelen. De ESP32 heeft geen EEPROM zoals de ATmega; de Nano ESP32 gebruikt daarom het NVS-geheugen via de bibliotheek `Preferences`, en daar staat dezelfde functie.
- **start/stop met een hardware-interrupt.** De drukknop op D4 zet alleen een vlag in de interrupt-routine; het wisselen gebeurt in `loop()`, met 200 ms debounce.
- **een vaste regelcyclus.** Elke 10 ms wordt de cyclus uitgevoerd. In het template knippert de LED op D10 zolang het programma loopt; de knippersnelheid is instelbaar.
- **draadloze communicatie.** Het toestel maakt een WiFi-access-point `LineFollower-basis` (wachtwoord in de code, te vervangen). Op `http://192.168.4.1` staat een pagina met een Ping-knop die `/ping` aanroept en `pong <teller>` terugkrijgt.

## stappenplan

1. Open `basis/basis.ino` in de Arduino IDE en kies het bord **Arduino Nano ESP32**.
2. Vervang het wachtwoord in `AP_PASS` door een eigen wachtwoord van minimaal 8 tekens.
3. Upload het programma en open de Serial Monitor op 115200 baud.
4. Typ `get` om de parameters te zien, en `set blink 500` gevolgd door `save`.
5. Typ `start`: de LED knippert. Druk op de drukknop: die stopt en start het programma.
6. Verbind met WiFi `LineFollower-basis` en open `http://192.168.4.1`. Druk op **Ping**.

## verschil met het finale programma

De lijnvolger ([finaal](../finaal/readme.md)) gebruikt dezelfde opbouw, maar de parameters en de kalibratie worden via een WiFi-webpagina ingesteld in plaats van via seriële commando's. De sensor-test staat in [proof of concepts/sensor](../proof%20of%20concepts/sensor/readme.md).

## status

De code compileert voor de Nano ESP32. De werking op het bord is nog niet getest.
