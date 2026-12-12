# WordClock – Anhang

**English version:** This documentation is also available in English: [README-Anhang-eng.md](README-Anhang-eng.md)

[Zurück zur Übersicht](README.md)

## Inhalt

- [Layouts](#layouts)
- [API](#api)
  - [API Kommandotabelle](#api-kommandotabelle)
  - [WEB-Fernsteuerung](#web-fernsteuerung)
- [Ressourcen (.DXF, CAD/.STEP)](#ressourcen-dxf-cadstep)
  - [WordClock 12h](#wordclock-12h)
  - [.DXF Vorlagen - Zwischenböden](#dxf-vorlagen---zwischenböden)
  - [.STEP Dateien - Zwischenböden](#step-dateien---zwischenböden)
- [Historie der Software-Versionen](#historie-der-software-versionen)
  - [STM32 WordClock Software](#stm32-wordclock-software)
  - [ESP8266 Firmware](#esp8266-firmware)
  - [Android App](#android-app)

---

## Layouts

Folgende Layouts werden unterstützt:

**WC12h (10x11):**

- wc12h-tables-de - Deutsches Layout

```text
     ESKISTLFÜNF
     ZEHNZWANZIG
     DREIVIERTEL
     TGNACHVORJM
     HALBQZWÖLFP
     ZWEINSIEBEN
     KDREIRHFÜNF
     ELFNEUNVIER
     WACHTZEHNRS
     BSECHSFMUHR
```

- wc12h-tables-de2 - Deutsches Layout Variante 2 (**Neu!**)

```text
     ES#IST#FÜNF
     ZEHNZWANZIG
     DREIVIERTEL
     VOR####NACH
     HALB#ELFÜNF
     EINS###ZWEI
     DREI###VIER
     SECHS##ACHT
     SIEBENZWÖLF
     ZEHN####UHR
```

- wc12h-tables-ch1 - Schweizer Layout Variante 1

```text
     ESKISCHAFÜF
     VIERTUBFZÄÄ
     ZWÄNZGSIVOR
     ABOHAUBIEPM
     EISZWÖISDRÜ
     VIERIFÜFIQT
     SÄCHSISIBNI
     ACHTINÜNIEL
     ZÄNIERBEUFI
     ZWÖUFIAMUHR
```

- wc12h-tables-ch2 - Schweizer Layout Variante 2

```text
     ESKESCHAZÄÄ
     FÖIFCVIERTU
     ZWÄNZGSIVOR
     ABOHAUBIEGE
     EISZWÖISDRÜ
     VIERITFÖIFI
     SÄCHSISEBNI
     ACHTIENÜNIL
     ZÄNIERBRLFI
     ZWÖLFINAUHR
```

- wc12h-tables-en1 - Englisches Layout Variante 1

```text
     ITLISASAMPM
     ACQUARTERDC
     TWENTYFIVEX
     HALFSTENFTO
     PASTERUNINE
     ONESIXTHREE
     FOURFIVETWO
     EIGHTELEVEN
     SEVENTWELVE
     TENSEOCLOCK
```

- wc12h-tables-en2 - Englisches Layout Variante 2

```text
     ITKISGHALFE
     TENYQUARTER
     DTWENTYFIVE
     TOPASTEFOUR
     FIVETWONINE
     THREETWELVE
     BELEVENONES
     SEVENWEIGHT
     ITENSIXTIES
     TINEOICLOCK
```

- wc12h-tables-es - Spanisches Layout (**Neu!**)

```text
     ESONELASUNA
     DOSITRESOAM
     CUATROCINCO
     SEISASIETEN
     OCHONUEVEPM
     LADIEZSONCE
     DOCELYMENOS
     OVEINTEDIEZ
     VEINTICINCO
     MEDIACUARTO
```

- wc12h-tables-fr - Französisches Layout

```text
     ILNESTODEUX
     QUATRETROIS
     NEUFUNESEPT
     HUITSIXCINQ
     MIDIXMINUIT
     ONZERHEURES
     MOINSOLEDIX
     ETRQUARTPMD
     VINGT-CINQU
     ETSDEMIEPAM
```

- wc12h-tables-se - Schwedisches Layout

```text
     KLOCKANTÄRK
     FEMYISTIONI
     KVARTQIENZO
     TJUGOLIVIPM
     ÖVERKAMHALV
     ETTUSVLXTVA
     TREMYKYFYRA
     FEMSFLORSEX
     SJUÄTTAINIO
     TIOELVATOLV
```

- wc12h-tables-it - Italienisches Layout (ab Version 3.0 verfügbar)

```text
     SONORLEBORE
     ERLUNASDUEZ
     TREOTTONOVE
     DIECIUNDICI
     DODICISETTE
     QUATTROCSEI
     CINQUEAMENO
     EKUNLQUARTO
     VENTICINQUE
     DIECILMEZZA
```

**WC24h:**

- wc24h-tables-de - Deutsches Layout 16x18

```text
     ES#IST#VIERTELEINS
     DREINERSECHSIEBEN#
     ELFÜNFNEUNVIERACHT
     NULLZWEI#ZWÖLFZEHN
     UND#ZWANZIGVIERZIG
     DREISSIGFÜNFZIGUHR
     MINUTEN#VORUNDNACH
     EINDREIVIERTELHALB
     SIEBENEUNULLZWEINE
     FÜNFSECHSNACHTVIER
     DREINSUND#ELF#ZEHN
     ZWANZIGGRADREISSIG
     VIERZIGZWÖLFÜNFZIG
     MINUTENUHR#FRÜHVOR
     ABENDSMITTERNACHTS
     MORGENSWARMMITTAGS
```

- wc24h-tables-de2 - Deutsches Layout 15x15

```text
     ES#IST#NULL#EIN
     ZWEI#DREI#VIER#
     #FÜNF###SECHS##
     SIEBEN###ACHT##
     NEUN##ZEHN##ELF
     #ZWÖLF###UND###
     ZWANZIG#UHR#UND
     EINE#ZWEI#DREI#
     VIER#FÜNF#SECHS
     ##SIEBEN#ACHT##
     #NEUN#ZEHN#ELF#
     ###ZWÖLF##UND##
     ZWANZIG#DREIßIG
     #VIERZIG##NULL#
     FÜNFZIG#MINUTEN
```

- wc24h-tables-pl - Polnisches Layout 18x18

```text
     JEST#TRZECIASZOSTA
     DZIEWIATADZIESIATA
     SIODMACZWARTAOSMA#
     PIATADRUGAPIERWSZA
     DWUNASTAJEDENASTA#
     #PIECDZIESIAT#####
     ####DWADZIESCIA###
     ZEROCZTERDZIESCI##
     #TRZYDZIESCI#ZERO#
     DZIESIECTRZYNASCIE
     JEDENASCIEDZIEWIEC
     #####SZESNASCIE###
     ###DZIEWIETNASCIE#
     CZTERNASCIE#SZESC#
     ######PIETNASCIE##
     OSIEMNASCIE#CZTERY
     PIECDWANASCIE#####
     SIEDEMNASCIE#PM#AM
```

- wc24h-tables-pl2 - Polnisches Layout 20x20 (**Neu!**)

```text
     JEST#SIEDEMNASTAZERO
     SIODMADZIESIATA#OSMA
     #CZWARTA#DWUDZIESTA#
     DRUGA#SZOSTA#TRZECIA
     TRZYNASTA##DWUNASTA#
     OSIEMNASTA#PIETNASTA
     JEDENASTA#SZESNASTA#
     #DZIEWIETNASTA#PIATA
     PIERWSZA#CZTERNASTA#
     DZIEWIATA#SZESNASCIE
     TRZYDZIESCI#DZIESIEC
     ZERO###DWADZIESCIA##
     PIETNASCIEJEDENASCIE
     ###CZTERDZIESCI#ZERO
     #PIECDZIESIAT##JEDEN
     OSIEMNASCIEPIECSZESC
     #CZTERY###TRZYNASCIE
     SIEDEMNASCIEDZIEWIEC
     CZTERNASCIEDWANASCIE
     ###DZIEWIETNASCIE#C#
```

---

## API

Die ESP8266-Firmware bietet eine API, über welche die Uhr konfiguriert werden kann. Diese API wird zum Beispiel von der Android-App genutzt, um die wichtigsten Einstellungen vorzunehmen. Allerdings ist die Kommunikation über die API momentan nur "One-Way", d.h. es können nur Befehle gesandt werden, aber keine momentanen Einstellungen abgerufen werden. Das wird zukünftig noch geändert, so dass auch sämtliche Konfigurationsparameter abgerufen und eingestellt werden können - analog zum Webinterface.

Der ESP8266 horcht auf UDP-Port 2424, die UDP-Messages sind zwischen 1 und 7 Bytes lang. Das erste Zeichen ist immer ein Buchstabe, z.B. 'C'. Die weiteren Parameter sind jeweils Bytes, welche binär codiert sind, also 1 Parameter = 1 Byte. Es wird KEIN Abschluss-Zeichen, etwa ein '\n' oder sonstiges gesandt.

### API Kommandotabelle

```text
C r g b [w]    - Farben (Colors) setzen
                   r =  0 ... 63        Rot
                   g =  0 ... 63        Grün
                   b =  0 ... 63        Blau
                   w =  0 ... 63        Weiß (nur bei SK6812-RGBW)

D m            - Anzeigemodus (Display-Mode) setzen
                 WC12h:
                   m =  0               Wessi
                   m =  1               Ossi
                   m =  2               Rhein-Ruhr
                   m =  3               Schwaben
                   m =  4               Schweizerdeutsch 1
                   m =  5               Schweizerdeutsch 2
                   m =  4               Englisch 1
                   m =  5               Englisch 2

                 WC24h:
                   m =  0               hh mm (12)
                   m =  1               hh mm (24)
                   m =  2               hh und mm (12)
                   m =  3               hh und mm (24)
                   m =  4               mm nach hh (12+)
                   m =  5               mm nach hh (24)
                   m =  6               Ossi/Berlin (12)
                   m =  7               Ossi/Berlin (12+)
                   m =  8               Oesi (12)
                   m =  9               Oesi (12+)
                   m = 10               Rhein/Ruhr (12)
                   m = 11               Rhein/Ruhr (12+)
                   m = 12               Schwaben (12)
                   m = 13               Schwaben (12+)
                   m = 14               Wessi (12)
                   m = 15               Wessi (12+)

A a            - Animation setzen
                   a =  0               Keine Animation
                   a =  1               Keine
                   a =  2               Fade
                   a =  3               Roll
                   a =  4               Explode
                   a =  5               Random
                   a =  6               Snake
                   a =  7               Teletype
                   a =  8               Cube
                   a =  9               Matrix
                   a = 10               Drop
                   a = 11               Squeeze
                   a = 12               Flicker

F f            - Farbanimation setzen
                   f =  0               Farbanimation aus
                   f =  1               Farbanimation Rainbow

B b            - Helligkeit (Britghtness) setzen
                   b =  0 ... 15        Helligkeit

L l            - Automatische Helligkeitsregelung
                   l =  0               Regelung aus
                   l =  1               Regelung an

P p            - Power
                   p =  0               Power off
                   p =  1               Power on

W              - Temperaturanzeige aktivieren

T y m d h i s  - Datum/Zeit (Time) setzen:
                   y =  0 ... 99        Jahr seit 2000
                   m =  1 ... 12        Monat
                   d =  1 ... 31        Tag im Monat
                   h =  0 ... 23        Stunde
                   i =  0 ... 59        Minute
                   s =  0 ... 59        Sekunde

gT x           - Tetris
                   x = s                Tetris starten
                   x = l                Links
                   x = r                Rechts
                   x = d                Unten
                   x = u                Hoch (hier: Drehen)
                   x = m                Fallenlassen
                   x = q                Quit: Beenden

Ab Version 2.9.4:
gS x           - Snake
                   x = s                Snake starten
                   x = l                Links
                   x = r                Rechts
                   x = d                Unten
                   x = u                Hoch
                   x = q                Quit: Beenden

f f t          - MP3-Track über DFPlayer abspielen
                   f = 0 ...  99        Ordner, 0 = 00, 1 = 01 usw.
                   t = 0 ... 255        Track, 0 = 000.mp3, 1 = 001.mp3 usw.

o n            - Overlay anzeigen
                   n = 0 ... 7          Overlay 0 bis 7 anzeigen
```

### WEB-Fernsteuerung

Die meisten Konfigurationen oder Kommandos, die per Webbrowser bedient werden, können auch durch einfache HTTP-Aufrufe ausgeführt werden. Anbei eine Liste der typischen Web-Kommandos - ohne Anspruch auf Vollständigkeit.

| **Funktion** | **URL** | **Bemerkungen** |
|---|---|---|
| Einschalten Display | http://x.x.x.x/?action=poweron |   |
| Ausschalten Display | http://x.x.x.x/?action=poweroff |   |
| Einschalten Ambilight | http://x.x.x.x/?action=apoweron |   |
| Ausschalten Ambilight | http://x.x.x.x/?action=apoweroff |   |
| Zeit holen vom Timeserver | http://x.x.x.x/network?action=nettime |   |
| Anzeigen Temperatur | http://x.x.x.x/temperature?action=displaytemperature |   |
| Wetter anzeigen | http://x.x.x.x/weather?action=getweather |   |
| Test Display | http://x.x.x.x/display?action=testdisplay |   |
| Overlay N anzeigen | http://x.x.x.x/overlays?action=dispN | (N=0,1,2...) |
| MP3-Track abspielen | http://x.x.x.x/dfplayer?plfolder=FF&pltrack=TTT&action=play | FF=folder, TTT=track |

---

## Ressourcen (.DXF, CAD/.STEP)

### WordClock 12h

### .DXF Vorlagen - Zwischenböden

- [450x450mm für LED Strips auf Blech ohne Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/4/4a/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_ohne_Ambilight.dxf)
- [450x450mm für LED Strips auf Blech und Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/b/bf/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_und_Ambilight.dxf)
- [450x450mm für Streifenplatinen ohne Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/2/24/450x450mm_f%C3%BCr_Streifenplatinen_ohne_Ambilight.dxf)
- [450x450mm für Streifenplatinen und Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/2/28/450x450mm_f%C3%BCr_Streifenplatinen_und_Ambilight.dxf)

### .STEP Dateien - Zwischenböden

- [450x450mm für LED Strips auf Blech ohne Ambilight.zip](https://www.mikrocontroller.net/wikifiles/c/cd/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_ohne_Ambilight.zip)
- [450x450mm für LED Strips auf Blech und Ambilight.zip](https://www.mikrocontroller.net/wikifiles/e/e4/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_und_Ambilight.zip)
- [450x450mm für Streifenplatinen ohne Ambilight.zip](https://www.mikrocontroller.net/wikifiles/2/27/450x450mm_f%C3%BCr_Streifenplatinen_ohne_Ambilight.zip)
- [450x450mm für Streifenplatinen und Ambilight.zip](https://www.mikrocontroller.net/wikifiles/0/0b/450x450mm_f%C3%BCr_Streifenplatinen_und_Ambilight.zip)

**Hinweis:**
Die Zwischenböden aus den Sammelbestellungen basieren auf einer anderen Zeichnung und sind nicht komplett identisch. Für jemanden mit CNC Fräse, Lasercutter oder 3D Drucker hier aber eine DIY Grundlage, mit der auch Anpassungen schnell umsetzbar sind.

---

## Historie der Software-Versionen

### STM32 WordClock Software

#### STM32 Version 3.1.3

- Bugfix: Fehlerhafte ADC-Wandlung des LDRs in BlackPill-Variante.

#### STM32 Version 3.1.2

- Bugfix: Umstellung auf Sommer-/Winterzeit

#### STM32 Version 3.1.0

- Portierung auf STM32F4x1 BlackPill

#### STM32 Version 3.0.1

- Bugfix Advent-Berechnung.
- Neues Webinterface.
- Neue Datenstruktur für WC-tables.
- Neue WC-Tabellen
- Diverse kleinere Bugfixes

#### STM32 Version 2.9.5

- Bugfix Speak-Modus: Temperatur wurde im Speak-Modus falsch vorgelesen.
- Bugfix Overlays: Monat und Tag waren in der Anzeige der Weboberfläche vertauscht.

#### STM32 Version 2.9.4b

- Neue Layout-Dateien, u.a. wc12h-tables-de2 als alternatives deutsches Layout für WC12h-Anzeigen

#### STM32 Version 2.9.4

- Neues Spiel: Snake
- Bugfix: Marker-Colors wurden nicht mehr berücksichtigt, wenn "Sync Display Colors" für Ambilight eingestellt war.
- Bugfix: Mitternachtsberechnung (nur relevant für französisches WC12-Layout)

#### STM32 Version 2.9.3

- Diverse Bugfixes in der Ambilight-Helligkeitsberechnung

#### STM32 Version 2.9.2

- Fading der Ambilight-LEDs im Clock- & Clock2-Modus ein- und ausschaltbar
- Marker Colors in der Clock-Animation: Zusätzliche Einstellung "Use Display Colors"
- Optimierung der SK6812-Timings für längere Zuleitungen
- WC12h: Fading der Minutenpunkte
- Umstellung der Wettervorhersage von Tages-Vorhersage ("daily forecast") auf 24h-Vorhersage ("hour forecast")
- Bugfix Timer: Display schaltet sich erst beim nächsten Overlay ein

#### STM32 Version 2.9.1

- Bugfix: Makefile: STM32F4xx-Varianten (2.9.0) waren nicht lauffähig.
- Bugfix: Berücksichtigung des Weiß-Kanals der SK6812 für Clock & Clock2
- Logging des Boot-Vorgangs ausführlicher
- Standard-Werte für Ambilight-Brightness auf lineare Werte 0-15 gesetzt.

#### STM32 Version 2.9.0

- Neu: Auslagerung der Display-Layouts in das SPIFFS des ESP8266.
- Neu: Hochladen eigener Display-Layouts über das Webinterface möglich.
- Neu: Ambilight Modes "CLOCK" und "CLOCK2": beliebige Anzahl von Ambilight-LEDs möglich.
- Neu: Ambilight Mode Clock: Farbe der 5-Sekunden-Marker einstellbar.
- Neu: Ambilight Mode Clock und Clock2: Fading der Ambilight-LEDs
- Neu: Ambilight-Helligkeitskurve.
- Neu: Icons in Overlays: Gezieltes Ausblenden von LEDs.
- Neu: Angabe eines Ausgabeformats für die Ticker-Datumsanzeige.
- Neu: Zusätzlicher Ambilight-Timer.
- Neu: Animation "Matrix" in aktueller Displayfarbe, bisherige Matrix-Animation: "GreenMatrix".
- Neu: Snake Animation: Schlange baut nun die neue Uhrzeit gleichzeitig wieder hinter sich auf.
- Neu: Display-Modus "Tirol": Anzeige von DREIVIERTEL um hh:45, jedoch VIERTEL NACH um hh:15 - wie Rhein/Ruhr.
- Neu: Display-Modus "Jester" (1. April): Unorthodoxe Anzeige für den 1. April oder andere Anlässe.
- Neu: Color- bzw. Ambilight-Animation "Daylight": gesteuert nach Uhrzeit (von morgens rot nach abends blau)
- Neu: Wetter: Unterscheidung aktuelles Wetter und Vorhersage - auch in den Overlays (FC = Forecast = Vorhersage).
- Neu: Wetterticker: Temperaturwerte werden nun gerundet.
- Neu: Webinterface: Neuer Button "Reset EEPROM" im Hauptmenü.
- Neu: Webinterface: Neuer Button "Reset STM32" im Hauptmenü - funktioniert nur mit ESP-12F.
- Bugfix: LDR-Startwerte für MIN und MAX auf sinnvolle Werte geändert.
- Bugfix: Ende-Kennung von DFPLayer mit Firmware 0008 statt 0005.

#### STM32 Version 2.8.4

- Bugfix: Icons wurden bei aktivierter Helligkeitsanpassung teilweise nach sehr kurzer Zeit wieder ausgeblendet.

#### STM32 Version 2.8.3

- Bugfix: Daten für openweather.org wurden beim Boot versehentlich gelöscht, wenn LON & LAT leer sind.

#### STM32 Version 2.8.2

- Neues Overlay "DFPlayer": Abspielen von MP3-Dateien.
- Overlays: Display-Button wieder eingebaut.
- WordClock24h: Countdown-Modus vervollständigt für Silvester.
- DCF77-Empfang wird nun abgeschaltet, solange das Display eingeschaltet ist.
- Daten für openweather.org werden bei nicht-initialisierten EEPROM-Speicherbereichen auf 0 zurückgesetzt.

#### STM32 Version 2.8.1

- Timer-Tabellen werden nun auf 0 zurückgesetzt bei nicht-initialisierten EEPROM-Speicherbereichen.
- Kommunikationsprobleme zwischen ESP8266 und STM32 bei automatischer Helligkeitsregelung beseitigt.
- Änderungen der Brightness Tabellen wirken sich nun unmittelbar auf die Anzeige aus.
- Automatische Helligkeitsregelung: Sprünge bei der Raumhelligkeit werden nun weich angepasst.

#### STM32 Version 2.8.0

- Neue Konfigurationsseiten im Webinterface: Overlays und SPIFFS
- Neu: Datumsabhängiges Einblenden von Overlays
- Neu: Einbindung von Wetter-Icons als Overlays
- Neu: Ticker-Text als Overlay
- Neu: Wetter-Ticker als Overlay
- Neu: Geänderte Menüanordnung der Weboberfläche
- Neu: Rotes Flackern der Status-LED bzw. der Minuten-LEDs beim Upgrade der EEPROM-Version
- Auslagerung der Overlay-Icons ins SPIFFS des ESP8266
- Diverse Optimierungen zwecks Einsparung von Flash
- Einige kleinere Bugfixes
- Neue Sprachvarianten für WC12h: Französisch und Schwedisch

#### STM32 Version 2.7.3

- Neu: Web-Interface: Abspielen eines Tracks per Button "Play".
- Neu: Neue API-Funktion über UDP: Abspielen eines Tracks.
- Neu: Einblenden eines Overlays per Button "Display".
- Neu: Neue API-Funktion über UDP: Einblenden eines Overlays.
- Bugfix: Im Bell-Modus wurden die Tracks zu jeder Viertelstunde unabhängig zur Einstellung abgespielt.

#### STM32 Version 2.7.2

- WC12h: Korrektur Englisch-Layout: Wort PAST fehlte um xx:30 Uhr.
- NEU: Reset des I2C-Bus, wenn EEPROM und RTC nicht erkannt werden.
- Bugfix: Wetterdaten wurden nicht mehr angezeigt.

#### STM32 Version 2.7.0

- Neu: Abspielen von MP3-Tracks über Mini DFPlayer bei ausgewählten Ereignissen.
- Neu: Sprechende Uhr.
- Neu: Bis zu acht Weckzeiten konfigurierbar.
- Neu: Advent (1-4) Overlays.
- Bugfix Timer-Tabellen: Bei gleichem Wochentag wurde der Timer nicht erkannt.
- Bugfix: Schweizerdeutsch-Layouts (WC12h)
- Bugfix: Board-LED leuchtet nun wieder, wenn ESP8266 über STM32 geflasht wird.
- Takt des STM32F411RE von 84MHz auf 100MHz erhöht.
- Webinterface: Neu: Power-Status Anzeige
- Webinterface: Neu: DFPlayer-Status-Anzeige
- Webinterface: Neu: Formatieren des ESP8266-SPIFFS Dateisystems
- ESP8266: Mehrere Bugfixes und mehr Fehlerbehandlungen im Source-Code.
- Vorbereitung Unterstützung der Interpretersprache NIC.
- Neu: Unterstützung für Nucleo STM32F446RE eingebaut - ungetestet.

#### STM32 Version 2.6.6

- Anzahl der möglichen Ambilight-LEDs einheitlich auf 120 erhöht.
- Bugfix: Ermittlung der Hardware-Konfiguration für HEX-Datei-Vorschlag beim OTA-Update korrigiert.
- Maximal möglichen Wert für Ticker-Verögerung ("Deceleration") auf 16 beschränkt.
- Bugfix I2C-Treiber (betrifft RTC & EEPROM): Busy-Condition nach StopBit-Generierung wurde bisher nicht beachtet.
- Plausibilitäts-Tests auf EEPROM-Werte verbessert.

#### STM32 Version 2.6.5

- Optimierung: Double-Buffering für SK6812-DMA-Transfer - analog zu WS2812 in Version 2.6.4.
- Bugfix: Update von undefinierten EEPROM-Inhalten, welche in 2.6.x zu Hangups führen konnten.
- Bugfix: Nach Spielen von Tetris wurde nicht immer die aktuelle Uhrzeit wieder eingeblendet

#### STM32 Version 2.6.4

- Verlängerung der Pausen für WS2812 auf 300us.
- Verschäfte Plausibilitätsprüfungen für EEPROM-Inhalte, ggfls. RESET auf Standardwerte.

#### STM32 Version 2.6.3

- Bugfix: Flackern bzw. versetztes Ausgabe der Display-LEDs durch Double-Buffering behoben.

#### STM32 Version 2.6.2

- Änderung: 5-Sekunden-Marker für Ambilight-Modus "Clock" ist nun ein-/abschaltbar.

#### STM32 Version 2.6.1

- Bugfix: Ein-/Ausschalten des Ambilights inkl. Timer funktioniert nun.
- Bugfix: Anzeige von Datum und Uhrzeit im Webinterface.
- Änderung: Schweizerdeutsch 2: Unterdrückung der Anzeige von "UHR".
- EmBitz: Compiler-Optimierung von -O2 auf -Os gesetzt

#### STM32 Version 2.6.0

- Neu: WPS Button, damit ESP8266 sich per WPS mit dem Router (AccessPoint) verbinden kann.
- Neu: Liste der verfügbaren Access-Points im Webinterface.
- Neu: Abschaltbares Ambilight per WebInterface.
- Neu: Ein-/Ausschalten des Ambilights über Timer.
- Neu: Ambilight-Animation "Clock" jetzt mit 5-Sekunden-Marker.
- Neu: Konfigurierbare Helligkeitskurve bei automatischer oder manueller Regelung.
- Neu: Geschwindigkeitsregelung der Ticker-Texte
- Neu: OTA-Update des STM32 nun auch mit Upload vom lokalen PC aus möglich.
- Neu: Konfigurierbarer Host und Pfad für OTA-Updates - geplant für die zukünftige Herausgabe von Pre-Testversionen im neuen Pfad "test".
- Optimierung der DS18xx/OneWire/Delay-Funktionen, um die Prozessorlast zu minimieren.
- Bugfix: Falsche Berechnung von Überläufen in CLOCK2-Animation für Ambilight (Anzahl Ambilight-LEDs = 30) korrigiert.
- Bugfix: Diverse Korrekturen in Layout English2 für WC12h.
- Neu: Zusätzliches Layout für WC12h: "Schweizerdeutsch 2".
- Neu: WCtris, noch ein Tetris-Clone ;-)
- Änderung Verbindung zwischen ESP-12F und STM32: GPIO4 (und nicht mehr GPIO16) muss nun mit BOOT0 des STM32 verbunden werden
- Umstellung der IDE von EmBlocks 2.3.0 auf EMBitz 1.11.

#### STM32 Version 2.5.0

- Neu: Einspielen von Updates für ES8266 und STM32 über OTA ("over the air").
- Bugfix: Eingabe einer negativen Temperatur-Korrektur wird in einen positiven Wert geändert.
- Optimierungen der LED-Treiber zwecks Minimierung des RAM-Speicherverbrauchs.

#### STM32 Version 2.4.2

- Neu: Hochauflösendes animiertes Piktogramm "Fireworks" für WC24h.
- Bugfix: Auftretendes Glimmen nach Anzeige eines Piktogramms eliminiert.
- Bugfix WC24h: Anzeige Ossi-Modus: ES IST EINE MINUTE(N) NACH NEUN.
- Bugfix WC24h: Nach Anzeige des Datums wurde die Uhrzeit nicht vollständig aktualisiert.

#### STM32 Version 2.4.1

- Bugfix: Date-Intervall wurde fälschlicherweise als Fireworks-Interval gespeichert.

#### STM32 Version 2.4.0

- Variable Größen der Piktogramme.
- Sanftes Ein- und Ausblenden (Fading) der Piktogramme.
- Piktogramme können nun animiert werden.
- Neues animiertes Piktogramm "Feuerwerk" für Silvester.
- Neue Animation "Flicker".
- Anzeige des aktuellen Datums als Laufschrift.
- Optimiertes Auslesen des DS18xx, um Verzögerungen in der Sekundenanzeige (Ambilight Clock) zu vermeiden.
- UART-Ringbuffer vergrößert zwecks Stabilisierung des ESP8266-Flashvorgangs.
- Unterstützung von neuen Layouts für Schweizerdeutsch und Englisch (nur WC12h).

#### STM32 Version 2.3.5

- Erkennung des (nicht existenten) externen Pullups verbessert durch Delay vor Messung.
- Piktogramme Heart und Xmas-Tree werden nun in einer höheren Auflösung (16x16) auf der WC24h angezeigt.

#### STM32 Version 2.3.4

- Bugfix: Piktogrammanzeige bei automatischer Helligkeitsregelung korrigiert.
- Bugfix: Piktogramme werden bei Power-Off nicht mehr angezeigt.

#### STM32 Version 2.3.3

- Bugfix: Compiler-Warnungen für SK6812-RGBW beseitigt.

#### STM32 Version 2.3.2

- Bugfix: Anzeigefehler von Piktogrammen auf WC24h behoben.

#### STM32 Version 2.3.1

- Bugfix: Anzeige von Piktogrammen bei gleichzeitiger Rainbow-Animation zu kurz.

#### STM32 Version 2.3.0

- Bugfix: Ineinanderschieben von Buchstaben bei Ticker-Anzeige behoben.
- Bugfix: Änderungen von Weiß-Werten bei SK6812-RGBW wurden nicht mehr übernommen.
- Piktogramme "Heart" und "Xmas Tree" eingebaut.
- Unterstützung für WS2812 mit Reihenfolge RGB statt GRB.
- Spezielle Compiler-Warnungen bei erhöhter Warnstufe beseitigt.

#### STM32 Version 2.2.4

- Automatische Umschaltung auf Open-Drain-Betrieb des LED-Ausgangs bei Anbringung eines 4k7 Pullups am WS2812-Eingang zur Erhöhung des LED-Eingangspegels von 3,3V auf 5V.

#### STM32 Version 2.2.3

- Bugfix: Unbedingtes Aktivieren des AP-Modus durch User-Button, auch wenn der ESP wegen Hersteller-Einstellungen bereits im AP-Modus ist.

#### STM32 Version 2.2.2

- Bugfix: Regeln der weißen SK6812-RGBW-LED im Browser funktionierte in Version 2.2.1 nicht mehr.

#### STM32 Version 2.2.1

- Bugfix: Wenn ausschließlich das RTC-Modul zur Temperaturmessung dient, wurde auf dem Display immer fälschlicherweise 12°C ausgegeben.
- Bugfix: Korrekturwert für DS18XX geht nach Reboot verloren.
- SK6812 wird nun auch in der RGB-Variante unterstützt - nicht nur RGBW.
- Verbesserung der automatischen Helligkeitsregelung (Sprungverhalten bei Unterschreiten der Helligkeits-Mindestwerts).
- DCF77-Empfänger-Problem bei Sekunde = 50 (gleichzeitige DS18xx-Temperaturmessung) behoben.

#### STM32 Version 2.2.0

- Bugfix: Die Anzeigedauer der Temperatur ist nun nicht mehr von der Dauer der Animation abhängig.
- Bugfix Ambilight: Nach "Test Display" wurde die ursprüngliche Helligkeit des Ambilight nicht wieder hergestellt.
- Bugfix AP-Mode: Durch einen Timeout bei der ESP8266-Kommmunikation wurden die Vorgabewerte fürs Web-Interface nicht übertragen.
- RX-Ringbuffer ESP8266 -> STM32 von 128 auf 256 vergrößert.
- Timeout-Behandlung bei der Kommunikation zwischen STM32 und ESP8266 verbessert.
- Web-Interface: Checkbox "Use display colors" wurde auf die Seite "Ambilight" verschoben.
- WC12h Bugfix: Umlaute werden in der Laufschrift immer als Großbuchstaben angezeigt.
- WC12h: Font zur Laufschriftanzeige durch besser lesbaren Font ersetzt.
- WC24h: Korrektur der Anzeige von "ES IST EINS UHR" nach "ES IST EIN UHR" in bestimmten Anzeigemodi.
- Bugfix SK6812: Rot und Grün vertauscht.
- Bugfix LDR: Nach dem Setzen eines neuen LDR-Max-Wertes wurde dieser nicht zurück an das Web-Interface übertragen und deshalb dort (bis zum nächsten Reboot) ein alter Max-Wert angezeigt.

#### STM32 Version 2.1.0

- Auslagerung des HTML-Codegenerators auf den ESP8266, damit Code-Ersparnis auf dem STM32 von 14KB Flash.
- Auslagerung der Schnittstelle zu Android-Geräten (Kommando-Interpreter) auf den ESP8266
- Optional: Laufschrift mit dem aktuellen Wetter (über openweathermap.org)
- Unterstützung SK6812 (optional, RGBW-LEDs)
- Verbesserungen bei der LDR-Umgebungshelligkeitsmessung
- Wegfall der Schaltfläche "Save all" im Web-Interface. Nun werden sämtliche geänderten Konfigurationsdaten sofort auch im EPROM neu gespeichert.
- Bugfix: DS18xx-Temperatur-Korrekturwert wurde bisher als RTC-Temperatur-Korrekturwert im EEPROM gespeichert.
- Bugfix: Bei der manuellen Eingabe des aktuellen Datums/Uhrzeit im Webinterface wurde das Jahr bisher als "Zufallszahl" gespeichert, wenn der ESP8266 im AP-Modus läuft, weil kein WLAN vorhanden ist.

#### STM32 Version 2.0.7

- URL-Fehler im Web-Interface korrigiert für Rainbow-Geschwindigkeit und Temperatur-Anzeige-Intervall
- Fehlende Berücksichtigung der Animation-Geschwindigkeiten in "Random" eingebaut
- Default-Werte für einstellbare Verzögerungen der Animationen auf WC12h verdoppelt

#### STM32 Version 2.0.6

- Neue Animation "Drop"
- Neue Animation "Squeeze"
- Geschwindigkeitsregler für sämtliche Animationen
- Angaben von Favoriten für die Animationen, die dann bei der Random-Animation ausgewählt werden sollen
- Geschwindigkeitsregler für Rainbow - sowohl für Display als auch für Ambilight
- Angabe von Temperaturkorrekturen für DS18xx als auch für RTC in Schritten von 0,5°C bei Selbsterwärmung
- LED-Kalibrierung durch Messen vom dunkelsten und hellsten Wert manuell im Web-Interface möglich - ungetestet!
- Clock und Clock2 auf dem Ambilight laufen nun je nach Einstellung in der Display-Farbe oder selbstständig in der Ambilight-Farbe
- Temperatur-Anzeige auf der WC12h nun nicht mehr als Laufschrift, sondern durch zwei große Ziffern auf dem Display. Wenn die Temperatur xx,5°C und nicht xx,0°C beträgt, wird das "standesgemäß" auf der WC12h durch zwei leuchtende Minuten-LEDs angezeigt. Die Anzeige der Minuten-LEDs ist ungetestet.
- Angabe eines Intervalls, wie oft die Temperatur automatisch eingeblendet werden soll. Bei "1" wird die Temperatur einmal pro Minute eingeblendet, nämlich immer um hh:mm:30. Bei Angabe von z.B. "5" passiert das dann halt nur noch alle 5 Minuten. Wird 0 oder nichts eingegeben, wird keine Temperatur automatisch eingeblendet.

#### STM32 Version 2.0.5

- Neue Animation: "Matrix".
- Bugfix: Fehler in Timerfunktion am Wochenende behoben.
- Bugfix: Fehlerhafte Offset-Berechnung in Ambilight-Animation "Clock2" korrigiert.

#### STM32 Version 2.0.4

- Bugfix: Ambilight leuchtete im Synchronmodus in Rainbow-Animation nach Abschalten durch Timer weiter. Die LEDs werden nun komplett abgeschaltet.
- Bugfix: Getrennte Helligkeitssteuerung des Ambilights wurde durch Helligkeitssteuerung des Displays beeinträchtigt. Nun sind beide Helligkeiten komplett unabhängig.
- Bugfix: Wenn die Uhr gem. Timer aus ist, liefen einige Animationen teilweise trotzdem alle 5 Minuten. Ist nun behoben.
- Bugfix: Keine Webserver-Kommunikation möglich, wenn der ESP-01 im AP-Modus ist und in der RTC die Uhrzeit noch nicht initialisiert wurde. Ist nun behoben.
- Neu: Anzeige von Laufschriften
- Ambilight: Sekundenzeiger nun auch für 20 oder 30 LEDs, die Zahl der Ambilight-LEDs ist nun im Webinterface konfigurierbar.
- Ambilight: Neue Sekundenanzeige mit zunehmendem/abnehmendem Vollkreis.
- Ambilight: Sekundenzeiger-Animationen: Start-LED nun über Webinterface konfigurierbar
- Web-Konfiguration: Erweiterung der Schieberegler um numerische Anzeige (zwecks besserer Reproduzierfähigkeit von RGB-Werten)

#### STM32 Version 2.0.3

- Bugfix: einminütiges Abschalten des Displays nach Cube-Animation behoben.

#### STM32 Version 2.0.2

- Um unnötige Animationen zur vollen Minute bei der WC12h zu vermeiden, wird die DCF77-Zeit nun um hh:mm:15 verzögert ausgeliefert. Timeserver-Zugriffe pendeln sich im Laufe der Zeit auf hh:mm:30 (alle 3780 Sekunden) ein, RTC-Zugriffe werden jede Minute um hh:mm:45 ausgeführt.
- Power-Taste auf der IR-Fernbedienung kann nun beim Anlernen als Skip-Taste verwendet werden.
- DCF77-Messung: Die Zeit der vorherigen Minute wird nun als zusätzliche Plausibilitätsprüfung herangezogen
- Snake-Animation: Es werden nun gezielt die Wörter der alten Uhrzeit "gefressen".

#### STM32 Version 2.0.1

- Konfiguration von "ES IST"-Anzeige korrigiert: nun auch jede halbe Stunde.
- Bugfix bei der "ES IST"-Anzeige auf WC12h: Die Anzeige wird nun 5 Minuten lang beibehalten - und nicht nur ein Minute.
- Bugfix: Farbanimationen bzw. Ambilight-Animationen verhinderten das Abschalten des Ambilights bei Power-Off.
- Umgebungs-Helligkeitsmessungen werden nun nur noch durchgeführt, wenn keine Übergangs-Animation läuft.
- Anzahl der möglichen Ambilight-LEDs nun bei Verwendung eines Nucleo-Board gleich 100, sonst 60.
- Power-Off-Signal, um LED-Spannungsversorgung abzuschalten, nun beim BluePill (STM32F103) auf Pin PB0.
- Fading-Effekt durch kleinere Farbänderungsschritte verstärkt.

#### STM32 Version 2.0.0

- Bugfix: Abschalten des Ambilights bei Power-Off-Befehl funktionierte bisher nicht.
- Bugfix: Ein-/Ausschalten der Spannungsversorgung für LED-Stripe.
- Anzeige des Wortes "UHR" zur vollen Stunde hinzugefügt - dort, wo es bisher fehlte. Betrifft nur WC24h.
- Neue Einstellung, ob "ES IST" permanent leuchten soll oder nur zur vollen Stunde.
- Verbesserung der Rainbow-Animation (Dank an Ralf Hammeran).
- Dynamische Anpassung der automatischen Helligkeitssteuerung an die Umgebungshelligkeit (Dank an Ralf Hammeran).
- Neue Übergangs-Animationen: "Snake", "Teletype" und "Cube".
- Anzahl der möglichen Ambilight-LEDs auf 60 Stück begrenzt, siehe auch Ambilight-Modus "Clock" (umlaufende Sekundenanzeige).
- Neue Seite "Ambilight" in der Web-Konfiguration.
- Neue Einstellung, ob Ambilight-Farben synchron zu den Display-Farben angepasst werden sollen oder separat gesteuert werden sollen.
- Neue separate Farbauswahl und Helligkeitssteuerung für Ambilight.
- Neuer Ambilight-Modus "Clock": Umlaufende Sekundenanzeige.
- Neuer Ambilight-Modus "Rainbow": Regenbogenfarben-Animation jetzt auch im Ambilight möglich.
- Diverse kleinere Bugfixes

#### STM32 Version 1.9.0

- Neu: Automatischer Farbwechselmodus: Rainbow

#### STM32 Version 1.8.9

- Stellen der Uhrzeit über Web-Interface
- Konfiguration über Web-Interface, ob ESP8266 im AP- oder WLan-Client-Modus arbeiten soll
- Einstellung SSID und Key für AP-Modus
- Steuerung der LED-Stripe-Spannungsversorgung (ungetestet)

#### STM32 Version 1.8.8

- Für WC12h kleineren Font (5x8) für Laufschriften zwecks besserer Lesbarkeit integriert
- Auswertung des Temperatur-Anzeige-Kommandos per Android App (ab Version 1.7.0)

#### STM32 Version 1.8.7

- Fehler in der Wochentagsberechnung korrigiert

#### STM32 Version 1.8.6

- Verzögerte Reaktion der Minuten-LEDs (WC12h) bei Farbwechsel behoben

#### STM32 Version 1.8.5

- STM32F103 Mini Development Board: Abschalten des JTAGS, um PB3 u.a. als GPIO für z.B. [IRMP](https://www.mikrocontroller.net/articles/IRMP) nutzen zu können (nicht relevant für Nucleo-Variante)

#### STM32 Version 1.8.4

- Korrektur der ESP8266 Flash-Pin-Definition für das STM32F103 Mini Development Board (nicht relevant für Nucleo-Variante)

#### STM32 Version 1.8.3

- Bugfix bei der Temperatur-Anzeige: Es wurde immer die DS3231-Temperatur statt der DS128xx-Temperatur gezeigt
- Falsche Temperatur-Anzeige im Modus "Temperatur"
- Bezeichnungen der Anzeigemodi für WC24 gekürzt
- Manuelle Aktivierung des LDRs aus Weboberfläche entfernt. LDR-Messung ist nun immer aktiv, egal ob angeschlossen oder nicht
- Unterstützung des DCF77-Moduls wieder eingebaut
- Anzahl der Nachtschaltzeiten auf 8 erhöht - unter Berücksichtigung der Wochentage

#### STM32 Version 1.8.2

- Hangup-Problem bei Aktivieren des LDRs beseitigt
- Neu: Nachtschaltzeiten in der Weboberfläche
- Optimierung des HTML-Code-Generators

#### STM32 Version 1.8.1

- Fehler bei HTTP-Get-Parameter-Übergabe von Leerzeichen in SSID behoben

#### STM32 Version 1.8.0

- Spezielle Firmware für ESP8266-Modul, da die Espressif-Firmware zu instabil ist und zu viele Varianten existieren
- Kommunikationsprotokoll an neue ESP-Firmware angepasst
- Direktes Flashen des ESP8266 in der WordClock-Schaltung über das verwendete STM32-Board
- Diverse kleinere Bugfixes

**Änderung: Damit das ESP8266-Modul direkt über das STM32-Board geflasht werden kann, ist die Verbindung ESP8266-GPIO0 zu STM32 PA4 herzustellen, siehe auch: [Anschluss ESP8266](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)**

#### STM32 Version 1.7.0

- [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor durch [WEB-Server](README-Bedienung.md#web-interface) ersetzt
- Laufschriften-Ausgabe der aktuellen IP-Adresse
- Kleinere Änderungen/Optimierungen
- DCF77-Decoder mangels Interesse/Notwendigkeit entfernt
- Laufschriften-Ausgabe auf dem LED-Display beim Anlernen einer IR-Fernbedienung

#### STM32 Version 1.6.3

- WordClock12h: Anzeige der Temperatur durch Laufschrift
- Neue Anschlusspins für TSOP und DS18xxx am STM32F103
- Optimierung des WS2812-DMA-Transfers für STM32F103
- Temperaturmessung mit DS3231, wenn kein DS18xx angeschlossen
- Umstrukturierung der C-Sources

#### STM32 Version 1.6.2

- Problem beim Verbindungsaufbau Android App -> WordClock behoben

#### STM32 Version 1.6.1

- Zusätzliche Unterstützung der "klassischen" WordClock12h mit 10x11 LEDs
- Anpassung der [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor-Oberfläche an WordClock12h-Variante
- Portierung auf STM32F103 abgeschlossen (IDE-Projekt folgt mit 1.6.2)
- Zusätzliche Unterstützung von neueren [ESP8266](README-STM32.md#esp8266)-Firmware-Versionen 1.0.1, 1.4.0 und 1.5.0.
- Optionales [ESP8266](README-STM32.md#esp8266)-Debugging auf zusätzlichem USART - nur für Entwickler

#### STM32 Version 1.6.0

- Neben dem TIME-Protokoll (TCP) wird nun auch NTP (UDP) unterstützt - für ESP-Firmware-Versionen ab 0018000902.

#### STM32 Version 1.5.9

- Unterstützung der neueren ESP Versionen 0020000903 und AT 0.21.0.0
- Vergrößerung der UART-FIFOs
- Verallgemeinerung der UART-Funktionen zwecks besserer Konfiguration
- Überarbeitung der [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor-Oberfläche

#### STM32 Version 1.5.8

- Bugfix: Fehler in 1.5.7 (Falsche Behandlung des DMA-Buffers) wurde behoben
- Neu: Bis zu 100 weitere LEDs hinter der Buchstabenkette werden als Ambilight angesteuert

#### STM32 Version 1.5.7

- Bug in uart-Code für STM32F103 beseitigt - irrelevant für Nucleo STM324xx
- Timing für WS2812B angepasst, es werden nun WS2812 und WS2812B unterstützt
- Anzahl der möglichen [WS2812](README.md#ws2812)-LEDs ist nun variabel gehalten. Das ist Voraussetzung für das demnächst verfügbare Ambilight.

#### STM32 Version 1.5.6

- Unterstützung von [ESP8266](README-STM32.md#esp8266) mit neuerer Firmware, welche \r\n statt \r erwartet
- Unterstützung von verschiedenen Baudraten des [ESP8266](README-STM32.md#esp8266)-Moduls
- Automatische Umschaltung von 9600Bd auf 115200Bd beim [ESP8266](README-STM32.md#esp8266)

#### STM32 Version 1.5.5

- Optimierungen im LED-Display-Code
- Diverse Anpassungen an STM32F103

#### STM32 Version 1.5.4

- Automatische IR-Anlernroutine in den ersten 3 Sekunden ab Programmstart
- Kleiner Bugfix bei den möglichen Helligkeitsstufen (Dimmer)

#### STM32 Version 1.5.2

- Anzeige der Firmware-Version des [ESP8266](README-STM32.md#esp8266)-Moduls im [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor
- Korrektur in den Worttabellen für die Wörter ACHT und VIER in der zehnten Reihe

#### STM32 Version 1.5.1

- Manuelle Helligkeitsregelung per [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor / IR-Fernbedienung / [Android App](README-Bedienung.md#android-app) eingebaut
- Automatische Helligkeitsregelung per [LDR](README.md#ldr) nun über [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor / IR-Fernbedienung / [Android App](README-Bedienung.md#android-app) ein-/ausschaltbar

#### STM32 Version 1.4.2

- Die geladenen aus dem [EEPROM](README-STM32.md#rtc-und-eeprom) RGB-Werte wurden nach dem Boot nicht mehr sofort übernommen. Ist korrigiert.

#### STM32 Version 1.4.1

- Initialisierung des ADC korrigiert
- Automatische Helligkeitsregelung dunkelt nicht mehr so stark ab.

#### STM32 Version 1.4.0

- Automatische Helligkeitsregelung mittels [LDR](README.md#ldr)
- Helligkeitsstufen von 32 auf 64 erhöht
- LED-Testprogramm eingebaut (Taste 'T' im [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor)
- Anzeige des [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)-Typs im [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor)
- Unterstützung für Status-LED **(beachte geändertes LED-Anschluss-Schema!)**
- [Android App](README-Bedienung.md#android-app) an 64 Helligkeitsstufen angepasst

#### STM32 Version 1.3.1

- Sporadisches Hangup-Problem nach Auslesen der Temperatur behoben
- Fehler bei der Erkennung des Family-Codes für [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) beseitigt
- Optimierung des Zeitverhaltens beim Zugriff auf OneWire-Bus
- Optimierung des [WS2812](README.md#ws2812)-Codes

#### STM32 Version 1.3.0

- Unterstützung von [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)-Temperatursensoren
- Temperatur-Anzeige innerhalb +10°C und 39,5°C
- Korrektur Sommerzeitumstellung
- Keine Unterstützung mehr von STM32F4-Discovery

#### STM32 Version 1.2.0

- IRMP-Konfigurationsfehler behoben

#### STM32 Version 1.1.0

- Animationen hinzugefügt
- Neue Tabellen für Uhrzeit und Temperatur

#### STM32 Version 1.0.0

- Test auf verschiedene Adressen des I2C-[EEPROMs](README-STM32.md#rtc-und-eeprom)
- [EEPROM](README-STM32.md#rtc-und-eeprom)-Speicherplatzverbrauch minimiert
- [RTC](README-STM32.md#rtc-und-eeprom) DS3231-Routinen auf DS1307 verallgemeinert
- Network Listener (UDP) zum Fernsteuern der Uhr über WLAN
- [Android App](README-Bedienung.md#android-app) zum Fernsteuern der Uhr (Ein/Aus, Farben, Anzeigemodus)

#### STM32 Version 0.9.1

- [EEPROM](README-STM32.md#rtc-und-eeprom)-Hexdump im [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor eingebaut
- Zusätzliche Waitstates beim Beschreiben des [EEPROMs](README-STM32.md#rtc-und-eeprom)

#### STM32 Version 0.9

- Zusätzlicher Anschluss von RST und CH_PD des [ESP8266](README-STM32.md#esp8266)-Moduls
- Verbesserung der [ESP8266](README-STM32.md#esp8266)-Konfiguration dank Hardware-Reset
- Nutzung des Stromsparmodus im [ESP8266](README-STM32.md#esp8266), wenn die Anzeige abgeschaltet wird
- Konfiguration der Zeitzone über [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor
- Test und Überarbeitung der [EEPROM](README-STM32.md#rtc-und-eeprom) und [RTC](README-STM32.md#rtc-und-eeprom)-Funktionen
- Synchronisation der [RTC](README-STM32.md#rtc-und-eeprom)-Zeit mit dem µC-Timer
- Speichern folgender Daten im [EEPROM](README-STM32.md#rtc-und-eeprom):

```text
    EEPROM-Version
    IRMP-Daten einer angelernten IR-Fernbedienung
    Aktuell eingestellte Farben und Anzeigemodus
    IP-Adresse des Timeservers
    Zeitzone
```

#### STM32 Version 0.8

- Neue IR-Fernbedienungs-Tasten POWER und OK
- Einbau einer konfigurierbaren "Nachtzeit", in der sich die Uhr selbstständig abschaltet
- Konfiguration des Timeservers über [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitor
- Speichern/Laden sämtlicher Konfigurations-Daten in externem EEPROM
- Initialisierung des [ESP8266](README-STM32.md#esp8266) verbessert (warten, bis nach PowerOn eine WLAN-Verbindung besteht)
- Aufteilung der Anzeige-Logik und des [MCURSES](https://www.mikrocontroller.net/articles/MCURSES)-Monitors auf dsp.c und monitor.c
- Aufteilung der [ESP8266](README-STM32.md#esp8266)-Routinen auf esp8266.c (low-level) und timeserver.c (high-level)
- Diverse Optimierungen - u.a. durch Einsatz von uint_fast8_t
- Diverse Bugfixes

#### STM32 Version 0.7.1

- Portierung der Software auf STM32F411RE [Nucleo-Board](README-STM32.md#stm32f401re-nucleo-und-stm32f411re-nucleo)

#### STM32 Version 0.7

- Portierung der Software auf STM32F401RE [Nucleo-Board](README-STM32.md#stm32f401re-nucleo-und-stm32f411re-nucleo)
- uart2.c generalisiert auf uart.c (verschiedene UARTs möglich)
- Bugfix im UART-Ringbuffer-Code (Interrupt-Sperre)
- Anzeige der Online-Devices ([ESP8266](README-STM32.md#esp8266), DCF77, EEPROM, [RTC](README-STM32.md#rtc-und-eeprom)) im Terminal
- Verschiedene Optimierungen

#### STM32 Version 0.6

- Konfiguration des WLAN-Moduls (SSID & Key) nun über Terminal statt fest im Code verdrahtet.
- Einstellung der Zeitzone möglich. Standard ist GMT+1, also mitteleuropäische Zeit.
- DCF77- und [ESP8266](README-STM32.md#esp8266)-Modul-Aktivierung automatisch - keine Einstellung mehr im Code notwendig.
- I2C-Lib hinzugefügt (noch ungetestet und daher noch nicht verwendet).
- I2C-[EEPROM](README-STM32.md#rtc-und-eeprom)-Modul hinzugefügt (noch ungetestet und daher noch nicht verwendet).
- I2C-[RTC](README-STM32.md#rtc-und-eeprom)-Modul (DS3231) hinzugefügt (noch ungetestet und daher noch nicht verwendet).

### ESP8266 Firmware

#### ESP Version 3.0.0T5

- Neues Web-Interface.
- Zahlreiche Änderungen gegenüber 2.9.x

#### ESP Version 2.9.5

- Behandlung von eingegebenen Sonderzeichen wie "&+/" in Web-Oberfläche. Relevant für SSID, KEY, Ticker-Texte.

#### ESP Version 2.9.2

- Fehlerbehandlung bei korrupter Anzeigetabelle im ESP-SPIFFS

#### ESP Version 2.9.0

- Webinterface: Auslagerung der Display-Layouts in das SPIFFS des ESP8266.
- Webinterface: Hochladen eigener Display-Layouts über das Webinterface möglich.
- Webinterface: Ambilight Mode Clock: Farbe der 5-Sekunden-Marker einstellbar.
- Webinterface: Ambilight-Helligkeitskurve.
- Webinterface: Angabe eines Ausgabeformats für die Ticker-Datumsanzeige.
- Webinterface: Zusätzlicher Ambilight-Timer.
- Webinterface: Animation "Matrix" in aktueller Displayfarbe, bisherige Matrix-Animation: "GreenMatrix".
- Webinterface: Wetter: Unterscheidung aktuelles Wetter und Vorhersage - auch in den Overlays (FC = Forecast = Vorhersage).
- Webinterface: Webinterface: Neuer Button "Reset EEPROM" im Hauptmenü.
- Webinterface: Webinterface: Neuer Button "Reset STM32" im Hauptmenü - funktioniert nur mit ESP-12F.

#### ESP Version 2.8.3

- Overlays: Display-Button wieder eingebaut.

#### ESP Version 2.8.2

- Änderungen der Brightness Tabellen wirken sich nun unmittelbar auf die Anzeige aus.

#### ESP Version 2.8.1

- Bugfix: Fehler bei Local Update behoben.

#### ESP Version 2.8.0

- Neue Konfigurationsseiten im Webinterface: Overlays und SPIFFS.
- Neu: Geänderte Menüanordnung der Weboberfläche.
- Auslagerung der Overlay-Icons ins SPIFFS des ESP8266.
- Einige kleinere Bugfixes.

#### ESP Version 2.7.3

- Neu: Web-Interface: Abspielen eines Tracks per Button "Play".
- Neu: Neue API-Funktion über UDP: Abspielen eines Tracks.
- Neu: Einblenden eines Overlays per Button "Display".
- Neu: Neue API-Funktion über UDP: Einblenden eines Overlays.
- Neu: Seite "SPIFFS" - Vorbereitung für Version 2.8.0

#### ESP Version 2.7.2

- Bugfix: Wetterdaten wurden nicht mehr ausgegeben.

#### ESP Version 2.7.1

- Bugfix: Formatieren des Flashs resultierte in Endlosschleife der Weboberfläche

#### ESP Version 2.7.0

- Neue Web-Seite: "DFPlayer" zum Abspielen von MP3-Tracks bei vordefinierten Ereignissen.
- Webinterface: Neu: Power-Status Anzeige
- Webinterface: Neu: DFPlayer-Status-Anzeige
- Webinterface: Neu: Formatieren des ESP8266-SPIFFS Dateisystems
- Mehrere Bugfixes und mehr Fehlerbehandlungen im Source-Code.

#### ESP Version 2.6.6

- OTA-Flash des STM32: Der Flash-Inhalt wird nun erst unmittelbar vor dem eigentlichen Flash-Vorgang gelöscht, d.h. nach allen Konsistenzprüfungen.

#### ESP Version 2.6.4

- Bugfix in Local Update über OTA: Es wurde in V2.6.3 immer diejenige Datei geflasht, die zuletzt über das Remote Update heruntergeladen wurde.

#### ESP Version 2.6.3

- Diverse Korrekturen in den STM32-OTA-Flash-Routinen.

#### ESP Version 2.6.2

- Anpassung des Bootloaders an Nucleo STM32F4xx.
- Ambilight-Mode Clock: 5 Sekunden Marker nun an- und abschaltbar.

#### ESP Version 2.6.1

- Bugfix: Das aktuelle Datum/Uhrzeit wurde im Webinterface nicht angezeigt.

#### ESP Version 2.6.0

- Neu: WPS Button im Webinterface
- Neu: Liste der verfügbaren Access-Points im Webinterface.
- Neu: Abschaltbares Ambilight per WebInterface - ungetestet.
- Neu: Ein-/Ausschalten des Ambilights über Timer - ungetestet.
- Neu: Konfigurierbare Helligkeitskurve bei automatischer oder manueller Regelung.
- Neu: Geschwindigkeitsregelung der Ticker-Texte
- Neu: OTA-Update des STM32 nun auch mit Upload vom lokalen PC aus möglich.
- Neu: Konfigurierbarer Host und Pfad für OTA-Updates - geplant für die zukünftige Herausgabe von Pre-Testversionen im neuen Pfad "test".

#### ESP Version 2.5.0

- Neu: Unterstützung des ESP8266 ESP-12F
- Neu: Einspielen von Updates für ES8266 und STM32 über OTA ("over the air").
- Bugfix: Eingabe einer negativen Temperatur-Korrektur wird in einen positiven Wert geändert.

#### ESP Version 2.4.0

- Neue Animation "Flicker"
- Neues Piktogramm "Fireworks"

#### ESP Version 2.3.0

- Auswahl der Piktogramme "Heart" und "Xmas Tree".

#### ESP Version 2.2.0

- Diverse Verbesserungen bei der Kommunikation zwischen STM32 und ESP8266

#### ESP Version 2.1.0b

- Bugfix - Umlaute in Wettertexten wurden nicht korrekt gezeigt. Konvertierung der Umlaute von openweathermap-Inhalten von UTF8 nach ISO8859 nachgeholt.

#### ESP Version 2.1.0a

- Bugfix - beim Wechseln in den AP-Modus wurde fälschlicherweise "0.0.0.0" als IP-Adresse statt 192.168.4.1 ausgegeben.

#### ESP Version 2.1.0

- Auslagerung des HTML-Codegenerators auf den ESP8266
- Auslagerung der Schnittstelle zu Android-Geräten (Kommando-Interpreter) auf den ESP8266

#### ESP Version 1.2.0

- Neu: Ausgabe des WLAN-Modus: WLAN-Client oder AP

#### ESP Version 1.1.0

- Fehler im NTP-Client behoben: Bei vorherigen Timeouts kann eine alte Uhrzeit ausgegeben werden

### Android App

#### APP Version 2.9.4

Änderungen:

- Snake-Steuerung hinzugefügt

#### APP Version 2.6.1

Behobene Fehler:

- Animations- und Anzeigelisten konnten nicht gescrollt werden
- Titel der Animations- und Modus-Dialoge war falsch (%d wählen)
- Display Ein und Aus zeigten als Meldung immer "Display Ein gesendet!"

Änderungen:

- Farbregler automatisch verbergen, wenn Regenbogen-Farbanimation gewählt wurde
- Automatische IP-Suche
- Laden und Speichern der Profile in einem Dialog zusammengefasst
- Info anzeigen, wenn beim Starten keine Netzwerkverbindung besteht

#### APP Version 2.6.0

- Neu: Beim Start (oder auf Knopfdruck) werden die aktuellen Einstellungen von der Uhr geladen.
- Neu: Es können bis zu vier Profile angelegt werden, um die Einstellungen für bis zu vier Uhren zu steuern.
- Neu: Gamepad für Spiele wie z.B. Tetris

#### APP Version 2.1.0

- Alle aktuell vorgesehenen Animationen können nun vollständig über die App ausgewählt werden
- RGBW-LED-Unterstützung: Unter dem Menü "Einstellungen" kann nun eingestellt werden, dass RGBW-LEDs eingesetzt werden.
- Die Oberfläche ist nun "scrollable", kann also bei kleineren Mobilgeräten, wo nicht alles draufpasst, gerollt werden.

#### APP Version 1.9.0

- Neue Animationen Snake, Teletype und Cube nun auch über die App einstellbar

#### APP Version 1.8.0

- Manuelles Stellen von Datum/Uhrzeit über Menü -> Synchronisieren
- Auswählen der Farbanimation "Rainbow"

#### APP Version 1.7.0

- Button für Temperaturanzeige eingebaut
