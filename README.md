# WordClock mit WS2812

**English version:** This documentation is also available in English: [README-eng.md](README-eng.md)

## Inhalt

- [Software](#software)
- [Hardware](#hardware)
  - [TSOP31238](#tsop31238)
  - [WS2812](#ws2812)
  - [DS18xx](#ds18xx)
  - [Mini-DFPlayer](#mini-dfplayer)
  - [LDR](#ldr)
  - [DCF77](#dcf77)
  - [Schalten der 5V-Versorgungsspannung für die LED-Stripes](#schalten-der-5v-versorgungsspannung-für-die-led-stripes)
  - [Netzteil](#netzteil)
- [Tutorial zum Aufbau](#tutorial-zum-aufbau)
- [Mechanik](#mechanik)
  - [Anbringung der WS2812-Streifen](#anbringung-der-ws2812-streifen)
  - [Zwischenböden](#zwischenböden)
  - [Frontplatten](#frontplatten)
  - [Tischversion der WC12h aus dem 3D Drucker](#tischversion-der-wc12h-aus-dem-3d-drucker)
- [Sammelbestellungen](#sammelbestellungen)
  - [Sammelbestellung LED Stripes, Zwischenböden, Shields](#sammelbestellung-led-stripes-zwischenböden-shields)
  - [WC12h Sammelbestellung Frontplatten](#wc12h-sammelbestellung-frontplatten)
  - [WC24h Sammelbestellung LED Stripes](#wc24h-sammelbestellung-led-stripes)
  - [WC24h Sammelbestellung Zwischenböden](#wc24h-sammelbestellung-zwischenböden)
  - [WC24h Sammelbestellung Frontplatten](#wc24h-sammelbestellung-frontplatten)

---

Mit diesem Projekt ist der Bau einer 12-Stunden WordClock und einer minutengenauen 24-Stunden WordClock möglich.

Um die beiden Varianten zu unterscheiden, wird die 12-Stunden-Variante im folgenden **WordClock12h** und die 24-Stunden-Variante **WordClock24h** genannt.

Zugehöriger Thread im Forum: https://www.mikrocontroller.net/topic/385955

Tutorial zum Aufbau der WordClock: **[Tutorial - Aufbau WordClock mit WS2812](https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812)** - im Moment noch in der Entstehung

**WordClock24h:**

<img src="images/WordClock24h-Frontplatte-800x800.png" alt="WordClock24h" width="400"><br><em>WordClock24h</em>

Das Layout der WordClock12h kann hier aus Markenrechtsgründen nicht gezeigt werden.

## Dokumentation

| Datei | Inhalt |
|---|---|
| [README-STM32.md](README-STM32.md) | STM32-Boards, Anschlüsse, Flashen, ESP8266, Shields, Hardware-Historie |
| [README-ESP32.md](README-ESP32.md) | Hardware, Firmware und Inbetriebnahme der ESP32-S3-Variante |
| [README-Bedienung.md](README-Bedienung.md) | WLAN-Einrichtung, Web-Interface, Timeserver, IR-Fernbedienung, Android App |
| [README-Anhang.md](README-Anhang.md) | Layouts, API, Ressourcen, Historie der Software-Versionen |

---

## Software

> **Neu:** Die WordClock gibt es auch als Variante mit einem einzigen ESP32-S3 statt STM32 und ESP8266, siehe [ESP32-Variante – Überblick](README-ESP32.md#esp32-variante--überblick).

Die Software ist lauffähig mit folgenden STM32-Boards:

- Nucleo STM32F401RE oder STM32F411RE [Nucleo-Board](README-STM32.md#stm32f401re-nucleo-und-stm32f411re-nucleo)
- BluePill STM32F103 [STM32F103-BluePill](README-STM32.md#stm32f103c8t6-bluepill)
- BlackPill STM32F401 oder STM32F411 [BlackPill-Board](README-STM32.md#stm32f401cc-blackpill-und_stm32f411ce-blackpill)

Empfohlen wird für zukünftige Projekte das BlackPill-Board. Die Nucleo-Boards benötigen viel Platz, auf den BluePill-Boards sind desöfteren STM32-Fakes oder Clones zu finden, die nicht kompatibel zur WordClock-Software sind.

#### Features

Die Software wird ständig weiterentwickelt. Folgende Punkte wurden bereits umgesetzt:

- Lauffähig auf [STM32F4x1 Nucleo](README-STM32.md#stm32f401re-nucleo-und-stm32f411re-nucleo), [STM32F4x1 BlackPill](README-STM32.md#stm32f4x1-blackpill-board), und [STM32F103 BluePill](README-STM32.md#stm32f103c8t6-bluepill)
- Anbindung eines [ESP8266](README-STM32.md#esp8266)-WLAN-Moduls mit speziell abgestimmter Firmware
- WPS-Button zum schnellen Anbinden des [ESP8266](README-STM32.md#esp8266)-WLAN-Moduls an das vorhandene Netzwerk
- Konfiguration über [Webserver-Interface](README-Bedienung.md#web-interface)
- Holen der Uhrzeit per NTP-Protokoll aus dem Internet
- Fernsteuerung über IR-Fernbedienung mittels [IRMP](https://www.mikrocontroller.net/articles/IRMP)
- Fernsteuerung per [Android App](README-Bedienung.md#android-app)
- Einstellen des Anzeigemodus ("Sprache"), Helligkeit und der Farbe per IR-Fernbedienung/App/Web
- Konfigurierbare Nachtschaltzeiten - d.h. automatisches Abschalten zur Nachtzeit, separat auch für das Ambilight
- Abspielen von MP3-Dateien zu bestimmten Ereignissen oder zu Alarmzeiten (Wecker) über optionalen Mini-DFPlayer
- Anbindung von LED-Stripes des Typs [WS2812](#ws2812), [WS2812B](#ws2812), APA102 und SK6812 (RGB- und RGBW-RLEDs)
- Sanftes Überblenden der Uhrzeiten oder verschiedene Animationen bei Uhrzeitwechsel, z.B. "Explode" oder "Matrix"
- Farbanimationen, z.B. Automatischer Farbverlauf durch alle Regenbogenfarben ("Rainbow")
- Einblendung von Overlays (Icons, Laufschriften) zu bestimmten festen oder beweglichen Kalenderdaten wie Geburtstag/Ostern/Weihnachten/Advent/Silvester etc.
- Erstellen von eigenen Overlays als dynamische Erweiterung
- **NEU:** Hochladen eigener Display-Layouts über das Webinterface
- Automatische Helligkeitsregelung mittels [LDR](#ldr) (optional)
- Anbindung einer externen DS3231-[RTC](README-STM32.md#rtc-und-eeprom)
- Anbindung eines externen I2C-[EEPROM](README-STM32.md#rtc-und-eeprom)
- Optionaler Anschluss eines [DCF77](#dcf77)-Moduls
- Manuelles Stellen der Uhrzeit per [Webserver-Interface](README-Bedienung.md#web-interface) oder [Android App](README-Bedienung.md#android-app), wenn kein Internet/DCF77 verfügbar
- Optionale Temperaturmessung und -Anzeige mit [DS18xxx-Sensor](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)
- Optionale Wetteranzeige über openweathermap.org, auch als Piktogramm (Overlay)
- Separate Farbauswahl für Display und Ambilight
- Separat einschaltbares Ambilight mit auswählbaren Animationen: Keine, "Clock" (Umlaufende Sekundenanzeige) und "Rainbow"
- Konfiguration einer "Zeitschaltuhr" für das Ambilight, um dieses zum Beispiel generell nachts abzuschalten
- Laufschriften - eigene Texte und Wettermeldungen
- Optionale Steuerung der Stromversorgung für die LED-Stripes
- Einspielen von [Updates](README-Bedienung.md#update) für ES8266 ESP-12F und STM32 über OTA ("over the air").
- Spiele: WCtris (Tetris Clone) und Snake zum Spielen auf der Uhranzeige

#### Features Version 3.x

- Unterstützung des STM32F407VET6 BlackBoards.
- BlackBoard: Unterstützung von 7" SSD1963 TFT-Displays.
- BlackBoard: Bedienung auch per Touch auf TFT-Display (geplant).
- BlackBoard: Simulation eines EEPROMs in eigenem Flash-Speicher auf dem Board.
- BlackBoard: Benutzung der CPU-internen RTC als RTC-Ersatz.
- Neues Layout-Tabellen-Format, alte Tabellen sind weiterhin verarbeitbar.
- Ein-/Abschalten von ES-IST nun auch möglich, wenn verschiedene Kombinationen vorliegen - momentan nur relevant für Spanisch ("ES LA" / "SON LAS") und Italienisch ("E L" / "SONO LE").
- Diverse neue Layouts wie Italienisch (WC12h 10x11), Spanisch (WC12h 10x11), Polnisch (WC24h 20x20).
- WC24h: Anzeige der Temperatur als Overlay nun auch mit großen Ziffern möglich.
- Bugfix: Automatische Helligkeitssteuerung bei Temperatur-Overlays abschalten.
- Einheitliches Programm für ESP8266, sowohl für [WordClock](README-STM32.md#esp8266) als auch für [uClock](https://www.mikrocontroller.net/articles/uClock).
- Unterstützung des STM32F4x1 BlackPill.

#### Weitere geplante Features

- Menü Ambilight: Zusätzlicher Haken "Use Display Brightness" für unterschiedliche Farben, aber gleiche Helligkeit
- Hintergrundfarbe/Helligkeit für Ambilight.
- Anzahl der leuchtenden LEDs beim Fading im Clock-Modus
- Daylight Color Animation: fließender Übergang.
- Timer-Tabelle für DFPlayer
- Negative Korrekturwerte für die Temperatur
- WC24h: Digitale Anzeige Uhrzeit und Temperatur
- Neues Overlay "Time", welches als Ticker "Es ist hh:mm Uhr" durchlaufen lässt...
- Wetter-Ticker: Mehrere Orte auswählbar.
- Automatisches Aktivieren eines Anzeigemodus zu einem bestimmten Datum, z.B. Jester am 1. April
- Overlays: Neben von-bis-Daten auch noch Uhrzeitbereiche, z.B. 10:00 - 12:30
- Bei Ticker-Texten einen Gong o.ä. per DFPLayer ausgeben.
- Daylight-Tabelle über Webinterface änderbar.
- STM32-Logbook im Web-Interface.
- Export/Import der (EEPROM-)Einstellungen.
- Optimierung der Rainbow-Animation für SK6812 (Weiß).
- Harlekin-Farbanimation (jeder Buchstabe hat eine eigene Farbe).
- Weitere Farbanimation: Jedes Wort hat eine eigene Farbe - evtl. mit Regenbogeneffekt.
- Neue Animation "Implode".
- Verschiedene Lautstärken für Alarme, Bell-Mode, Speak Mode, Overlay-DFPlayer
- Beim Ad-Hoc-Abspielen von MP3s über Web-Interface Lautstärke angebbar
- Mood-Light-Funktion.
- Hintergrundfarbe/Helligkeit für Display
- Demo-Modus: Abspielen aller Gimmicks
- Vereinfachtes Bedienkonzept für IR-Fernbedienung.
- WC24h: Einblendung der Punktmatrix "°C" (als Icon?) bei der Temperaturanzeige.
- Spiele wie TRON und PONG.

#### Download

**WICHTIG**

**Es ist unbedingt erforderlich, dass die passende ESP8266-Firmware zur STM32-Firmware eingespielt wird! Ältere ESP8266-Firmware-Versionen führen auf jeden Fall zu Fehlverhalten!**

Regel ist dabei: Die STM32-Version A.B.C muss mit der ESP8266-Firmware in den ersten beiden Ziffern A.B übereinstimmen, die dritte Ziffer C darf unterschiedlich sein.

Aktuelle STM32-Version: **3.1.5 vom 29.03.2026**<br />
Aktuelle ESP-Version: **3.1.5 vom 02.11.2025**

EmBitz-Projekt für STM32 und Sources für ESP8266: [Sources auf Github](https://github.com/ukw100/wordclock24h)

> **Achtung: Ab Version 2.9.0 müssen im [SPIFFS](README-Bedienung.md#spiffs) die Anzeigetabellen zwingend gespeichert werden, siehe [SPIFFS](README-Bedienung.md#spiffs). Bei einem Update von 2.8.x oder älter ist sicherzustellen, dass das SPIFFS im ESP8266 korrekt formatiert ist! Im Zweifel flasht man erst den ESP8266, formatiert dann das SPIFFS über das Web-Interface und flasht dann erst den STM32.**
>
> Läuft allerdings bereits eine Version 2.9.0 oder neuer, dann muss das SPIFFS nicht neu formatiert werden. Ab Version 3.0 wird LittleFS statt SPIFFS verwendet. Beim Wechsel von 2.x auf 3.x muss das SPIFFS (bzw. LittleFS) unter dem Menüpunkt "Files" neu formatiert werden.

Hex- und Bin-Dateien, wenn man - ohne zu compilieren - direkt flashen will:

| **Firmware** | **Version** | **Datum** | **Download** | **Alle Versionen** |
|---|---|---|---|---|
| **ESP32-S3 zero Firmware WC12h** | **[3.1.7](README-ESP32.md#firmware-update-ota)** | 12.12.2026 | [ESP32-wc12h.bin](http://uclock.de/update/ESP32-wc12h.bin) |   |
| **ESP32-S3 zero Firmware WC24h** | **[3.1.7](README-ESP32.md#firmware-update-ota)** | 12.12.2026 | [ESP32-wc24h.bin](http://uclock.de/update/ESP32-wc24h.bin) |   |
| **ESP32-S3 zero Bootloader** (nur für neue Boards) | **[3.1.7](README-ESP32.md#firmware-update-ota)** | 12.12.2026 | [ESP32-bootloader.bin](http://uclock.de/update/ESP32-bootloader.bin) |   |
| **ESP32-S3 zero Partitionstabelle** (nur für neue Boards) | **[3.1.7](README-ESP32.md#firmware-update-ota)** | 12.12.2026 | [ESP32-partitions.bin](http://uclock.de/update/ESP32-partitions.bin) |   |
| **ESP32-S3 zero boot_app0** (nur für neue Boards) | **[3.1.7](README-ESP32.md#firmware-update-ota)** | 12.12.2026 | [ESP32-boot_app0.bin](http://uclock.de/update/ESP32-boot_app0.bin) |   |
| **WordClock STM32 Firmware** alle Varianten | **[3.1.5](README-Anhang.md#stm32-wordclock-software)** | 29.03.2026 | [wordclock-hex.zip](http://uclock.de/update/wordclock-hex.zip) |   |
| **ESP8266 ESP-12F Firmware** | **[3.1.5](README-Anhang.md#esp8266-firmware)** | 02.11.2025 | [ESP-uclock-4M.bin](http://uclock.de/update/ESP-uclock-4M.bin) |   |
| **WordClock Icons** | **2.8.4** | 28.12.2017 | [wordclock-icons.zip](http://uclock.de/update/wordclock-icons.zip) |   |
| **WordClock Tables** | **3.1.12** | 02.11.2025 | [wordclock-tables.zip](http://uclock.de/update/wordclock-tables.zip) |   |
| **Quelltexte WordClock Tabellengenerator** | **3.1.12** | 02.11.2025 | [make-tables](https://github.com/ukw100/wordclock24h/tree/main/make-tables) |   |
| **[Android App](README-Bedienung.md#android-app)** | **[2.9.4](README-Anhang.md#android-app)** | 26.05.2018 | [WC24h.apk](https://www.mikrocontroller.net/wikifiles/6/6c/WC24h.apk) | [Versionshistorie](https://www.mikrocontroller.net/articles/Datei:WC24h.apk) |
| **WCTris Windows-/Linux-Console-Programm** | **2.9.4a** | 02.06.2018 | [Wctris.zip](https://www.mikrocontroller.net/wikifiles/0/01/Wctris.zip) | [Versionshistorie](https://www.mikrocontroller.net/articles/Datei:Wctris.zip) |
| **Icon Editor** | **2.9.4** | 26.05.2018 | [icon-editor.zip](https://www.mikrocontroller.net/wikifiles/b/b5/Icon-editor-2.9.zip) | [Versionshistorie](https://www.mikrocontroller.net/articles/Datei:Icon-editor-2.9.zip) |

**ESP32-S3:** Für ein Update genügt `ESP32-wc12h.bin` bzw. `ESP32-wc24h.bin` (Seite *Update* oder *Local Update*). Ein neues Board braucht zusätzlich Bootloader, Partitionstabelle und `boot_app0`. Alle vier Dateien werden mit [esptool](https://github.com/espressif/esptool) an diese Adressen geschrieben (Beispiel WC12h, COM-Port anpassen):

```text
esptool --chip esp32s3 --port COM8 write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB 0x0000 ESP32-bootloader.bin 0x8000 ESP32-partitions.bin 0x19000 ESP32-boot_app0.bin 0x20000 ESP32-wc12h.bin
```

Welche WordClock STM32 Firmware für die jeweilige Hardware zu verwenden ist, wird hier erklärt: [WordClock-Varianten](README-STM32.md#wordclock-varianten)

Um die App unter Android zu installieren (ausserhalb Google Play Store), muss man zunächst am Handy unter Android
die Installation von Apps "aus unbekannten Quellen" freigeben.  Über den Webbrowser auf dem Android-Gerät clickt man auf den [Download](#download)-Link und kann die Installation nach dem download durchführen.
Alternativ nutzt man ein APK Installations Programm. Einfach und gut ist **APKInstaller für Android**, welches man über den Google Play Store leicht installieren kann. Dies unterstützt den Installationsprozess (Informationen über die *.apk-Version, Installation von SD-Karte..), ist aber nicht unbedingt notwendig.

---

## Hardware

### TSOP31238

Zum optionalen Steuern per IR-Fernbedienung.

Anschlüsse am [Mini-Shield](README-STM32.md#shield-für-stm32-minidevboard) bzw. [Nucleo-Shield](README-STM32.md#shield-für-stm32f411-nucleo-board):

```text
  TSOP-Pin1 an GND, TSOP-Pin2 an 3V3, TSOP-Pin3 an Data
```

Dabei wird zusätzlich ein Tiefpassfilter (C/R) - wie auch im Datenblatt angegeben - verwendet.

Es kann auch der kleinere Bruder TSOP4838 angeschlossen werden. Dieser hat den Vorteil, dass er besser hinter einem "Loch" im Zwischenboden untergebracht werden kann, weil er einfach vom Gehäuse her kleiner ist. Allerdings ist dann die Anschlussreihenfolge anders:

```text
  TSOP-Pin1 an DATA, TSOP-Pin2 an GND, TSOP-Pin3 an 3V3
```

Der TSOP4838 kann also nicht direkt 1:1 an einem der beiden Shields angeschlossen werden. Da aber sowieso ein 3-poliges Kabel an die Pin-Header geführt wird, sollte das kein Problem sein.

<img src="images/WC-Schaltplan-Mini-Shield-TSOP.png" alt="Schaltplan"><br><em>Schaltplan</em>

<img src="images/WC-Mini-Shield-TSOP.png" alt="Anschluß des TSOP31238 am Mini-Shield" width="400"><br><em>Anschluß des TSOP31238 am Mini-Shield</em>

**Wird kein IRMP-Empfänger benutzt, sollte R5 (siehe Schaltplan rechts) mit 100k Ohm statt 100 Ohm auf dem Shield bestückt werden. Der zum Tiefpass gehörende Kondensator C1 entfällt dann. Zwischen den Pins 3V3 und Data wird schlussendlich eine Drahtbrücke eingelötet, um einen stabilen Zustand am Daten-Pin des µCs zu gewährleisten.**

<img src="images/WC-Schaltplan-Mini-Shield-TSOP-Ersatz.png" alt="Ersatz TSOP"><br><em>Ersatz TSOP</em>

<img src="images/WC-Mini-Shield-TSOP-Ersatz.png" alt="Ersatz des TSOP31238 am Mini-Shield" width="400"><br><em>Ersatz des TSOP31238 am Mini-Shield</em>

**Ab der Shield Version 4 wird ohne TSOP R5/C1 nicht bestückt und stattdessen R15 (NucleoShield) bzw R16 (MiniDevShield) mit 100k bestückt.**

<img src="images/TSOP_v4.png" alt="Ersatz TSOP" width="400"><br><em>Ersatz TSOP</em>

### WS2812

Bei der WordClock24h wird eine 16x18-Matrix verwendet plus eine Status LED, bei der WordClock12h eine 10x11-Matrix plus 4 Stück Minuten LED.

Die [WS2812](#ws2812)-LEDs werden dabei folgendermaßen verdrahtet:

##### Anschluss WS2812-Streifen für WordClock12h

Hier wird eine Spezialanfertigung von WS2812-Stripes eingesetzt - nämlich mit einem Rastermaß von 28,1mm. Damit ist die WordClock12h von den Maßen her kompatibel zum bisherigen [Word Clock](https://www.mikrocontroller.net/articles/Word_Clock)-Projekt. Das hat den Vorteil, dass bisherige Frontplatten und Zwischenböden weiterverwendet werden können.

Bei der Wordclock12h steht jeder zweite Streifen "auf dem Kopf". Folgende Zeichnung ist von der Vorderseite der Uhr aus gesehen, beim Verkabeln von Hinten muss man es natürlich gedanklich umdrehen.

```text
         M4                                                    M1
          O---------+              µC Data --------------------O
          |         |                                          |
          |         |                                          |
          |         1  2  3  4  ...              11            |
          |         O--O--O--O--O--O--O--O--O--O--O--+         |
          |                                          |         |
          |        22                            12  |         |
          |         O--O--O--O--O--O--O--O--O--O--O--+         |
          |         |                                          |
          |         |                                          |
          |         O--O--O--O--O--O--O--O--O--O--O--          |
          |       23 24 ....                                   |
          |                                                    |
          |                                                    |
          O----------------------------------------------------O
         M3                                                    M2
```

Dabei sind M1-M4 die 4 Minutenpunkte in den Ecken. Es wird keine Status-LED wie bei der WordClock24 verwendet. Tatsächlich werden hier dafür die Minutenpunkte zur zusätzlichen Statusausgabe mitbenutzt.

Beim Nucleo-Board und beim STM32-BluePill werden bis zu 120 weitere LEDs als Ambilight hinter der Buchstabenkette unterstützt (ab Software-Version 2.6.6). Diese müssen einfach hinter der LED für den letzten Buchstaben in der Kette angeschlossen werden. Am besten unten links beginnend (da ist man mit LED 114 ja eh) und dann im Uhrzeigersinn. Die Anzahl der Ambilight-LEDs ist variabel, maximal 120 sind möglich. Wegen des Ambilight-Modus' "Clock" (ab Software-Version 2.0.0) sind exakt 60 LEDs als Ambilight sinnvoll - auf jeder Seite 15. Dann können diese nämlich zur Sekunden-Anzeige verwendet werden.

Die zusätzlichen Ambilight LED müssen bei der Dimensionierung des Netzteils berücksichtigt werden.

<img src="images/LEDS-Datakabel.jpg" alt="LEDS-Datakabel.jpg" width="400">

##### Anschluss WS2812-Streifen für WordClock24h

Verwendet werden Standard-WS2812-Stripes mit **60 LEDs pro Meter**. Dabei steht - wie bei der WC12h - jeder zweite Streifen "auf dem Kopf":

```text
              +-------------------------------------------------------+
              |                                                       |
              1  2  3  4  ...                              18         |
              O--O--O--O--O--O--O--O--O--O--O--O--O--O--O--O--+       |
                                                              |       |
              36                                       20  19 |       |
              O--O--O--O--O--O--O--O--O--O--O--O--O--O--O--O--+       |
              |                                                       |
              |                                                       |
              O--O--O--O--O--O--O--O--O--O--O--O--O--O--O--O--        |
             37 38 ....                                               |
                                                                      |
                                                                      |
                                 Status-LED                           |
 µC Data -----------------------------O-------------------------------+
```

Auch für die WC24h gilt: Beim (für die WC24 primär empfohlenen) Nucleo-Board und beim (ebenfalls für die WC24h nutzbaren) BluePill werden ab Software-Version 2.6.6 bis zu 120 weitere LEDs als Ambilight hinter der Buchstabenkette unterstützt. Diese müssen einfach hinter der LED für den letzten Buchstaben in der Kette angeschlossen werden. Am besten unten links beginnend (da ist man mit LED 289 ja eh) und dann im Uhrzeigersinn. Die Anzahl der Ambilight-LEDs ist variabel, maximal 120 sind möglich. Wegen des Ambilight-Modus' "Clock" (ab Software-Version 2.0.0) sind exakt 60 LEDs als Ambilight sinnvoll - auf jeder Seite 15. Dann können diese nämlich zur Sekunden-Anzeige verwendet werden.

Die zusätzlichen Ambilight LED müssen bei der Dimensionierung des Netzteils berücksichtigt werden.

##### WS2812-Anschlüsse am Shield

Der DI-Eingang des LED-Streifens wird per möglichst kurzem Kabel am WS2812-Pin des Shields verbunden, siehe Bild rechts.

In seltenen Fällen kommen die WS2812-LEDs mit einem 3,3V-Pegel an ihrem Eingang nicht zurecht. Die Folge sind dann Falsch-Farben bzw. Ausfälle bei einzelnen LEDs. Für diesen Fall ist auf den Shields ab Version v3 zwischen DI und 5V ein 1k8 Pullup-Widerstand angebracht. Die STM32-Software erkennt beim Boot den Pullup-Widerstand automatisch und schaltet dann den Daten-Ausgang auf Open-Drain-Betrieb um. Damit ist dann der High-Pegel an der ersten angeschlossenen LED nahezu 5V statt 3,3V.

<img src="images/WC-Mini-Shield-WS2812.png" alt="Data Anschluss WS2812 auf Mini-Shield" width="400"><br><em>Data Anschluss WS2812 auf Mini-Shield</em>

Jede zweite Reihe (1., 3., 5. usw.) der Streifen wird per Flachbandkabel an die Spannungsversorgung der WS2812-Streifen angeschlossen. Dafür dient der Flachbandkabel-Stecker auf dem Shield. Hier werden 16 mal jeweils +5V und GND zur Verfügung gestellt, siehe nebenstehendes Bild.
Die 1 und damit die obere Reihe ist 5V, die 2 und damit untere Reihe GND.

Ambilight:

Werden zusätzlich Ambilight LED verwendet, wird ebenfalls jede Seite separat an die Spannungsversorgung angeschlossen um den Spannungsabfall entgegenzuwirken.

- Bei der WC12 können dazu die drei noch freien Pin-Pärchen des Pfostensteckers genutzt werden.
- Bei der WC24h muss die Spannung anderweitig abgegriffen werden.

<img src="images/WC-Mini-Shield-WS2812-Power.png" alt="Spannungsversorgung der WS2812 auf dem Mini-Shield" width="400"><br><em>Spannungsversorgung der WS2812 auf dem Mini-Shield</em>

### DS18xx

**Optional:** [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) als Temperatur-Sensor

Es werden unterstützt:

- DS1820
- DS18S20
- DS1822
- DS18B20

Anschlüsse am Shield:

- DS18xx-GND (Pin 1) an GND
- DS18xx-DQ  (Pin 2) an B5 (Mini) bzw. D2 (Nucleo)
- DS18xx-VDD (Pin 3) an 3V3

Ein 4,7k Pullup-Widerstand ist zum sicheren Betrieb des One-Wire-Busses auf den Shields vorgesehen.
Der DS18xx sollte nicht in der Nähe von Wärmequellen angebracht werden, am besten also nicht direkt an das Shield löten, sondern in der unteren Tasche des Zwischenbodens anbringen. Die Litze am DS18XX dabei, z.B. mit Hilfe von Schrumpfschlauch, isolieren, damit es nicht zum Kurzschluss am Kühlkörper kommen kann.
Weiterhin wird aufgrund der geringen Eigenerwärmung der DS18XX Sensoren empfohlen, den Sensor mit Wärmeleitpad/-kleber auf ein kleines Kühlblech zu kleben.

**Ist kein DS18xx Temperatur-Sensor angeschlossen, wird die Temperatur über die RTC (DS3231) ermittelt.**

<img src="images/WC-Mini-Shield-DS1820.png" alt="DS1820 am Mini-Shield" width="400"><br><em>DS1820 am Mini-Shield</em>

### Mini-DFPlayer

Mit dem optionalen Mini-DFPlayer können als Reaktion auf bestimmte Ereignisse oder zu bestimmten Uhrzeiten MP3-Dateien abgespielt werden.

|   |   |
|---|---|
| Anschlüsse am Shield:<br>**Nucleo:**<br>&bull; DFPlayer RX an PB6 (STM324xx TX ALT1)<br>&bull; DFPlayer TX an PB7 (STM324xx RX ALT1)<br>&bull; DFPlayer Vcc an 5V<br>&bull; DFPlayer GND an GND<br>**Mini-Shield:**<br>&bull; DFPlayer RX über 1K Widerstand an PB10 (STM32F103 TX)<br>&bull; DFPlayer TX an PB11 (STM32F103 RX)<br>&bull; DFPlayer Vcc an 5V<br>&bull; DFPlayer GND an GND<br>In Einzelfällen kann es zu Brummen bei der Versorgung mit 5V kommen. Deshalb sollte man zwischen TX des STM32 und RX des DFPlayers einen 1K-Widerstand zwischenschalten. Dieser ist bereits auf den neueren Shields vorgesehen.<br>Quelle: https://www.dfrobot.com/wiki/index.php/DFPlayer_Mini_SKU:DFR0299<br>Sollte der DFPlayer trotzdem noch im "Standby" durchgehend rauschen, hilft folgender Tipp aus dem Forum weiter: [Beitrag: WordClock mit WS2812](https://www.mikrocontroller.net/topic/385955?page=21#5314913)<br>Weitere Infos: **[Konfiguration DFPlayer](README-Bedienung.md#dfplayer)** | <img src="images/Anschluss-DFPlayer.png" alt="Anschluss-DFPlayer.png" width="400"><br><img src="images/DFPlayer-Pinout.png" alt="DFPlayer-Pinout.png" width="400"> |

### LDR

**Optional**: Fotowiderstand (LDR) zur Lichtstärkenmessung, welche die Leuchtstärke der LEDs in Abhängigkeit des Umgebungslichtes automatisch steuert.

Als LDR sollte der LDR07 von Reichelt, ggf. der Ersatz "A 906011" verwendet werden. Wird noch der zwischenzeitlich empfohlene "A 906032" von Reichelt eingesetzt, ist R1 = 10K besser.

**Wird kein [LDR](#ldr) benutzt, muss auf dem Shield der 10k-Pullup (R2) eingelötet werden, R1 wird dann nicht bestückt.**

**Wird der LDR benutzt, darf der Widerstand R2 nicht eingelötet werden!**

<img src="images/WC-Schaltplan-LDR.png" alt="Schaltplan LDR am Mini-Shield"><br><em>Schaltplan LDR am Mini-Shield</em>

<img src="images/WC-Mini-Shield-LDR.png" alt="LDR-Anschluss am Mini-Shield" width="400"><br><em>LDR-Anschluss am Mini-Shield</em>

### DCF77

**Optional**: DCF77 Modul

Anschlüsse am Shield:

- DCF77 GND an GND
- DCF77 V+ an 3,3V
- DCF77 Out an Data
- DCF77 PON an PON

Getestet wurde die Software mit dem Reichelt-DCF77-Modul, das aber lediglich ein befriedigendes Empfangsverhalten hat. PON kann beim Reichelt-Modul offen bleiben, beim Pollin DFCF77-1 sollte man PON jedoch anschließen.

Wird ein DCF77-Modul benutzt, welches einen Open-Collector-Ausgang verwendet, muss an Data noch ein 100k Pullup (zu 3,3V) angeschlossen werden.

**Neu ab Version 2.8.3: Der DCF77-Empfang wird nur noch ausgewertet, wenn das LED-Display abgeschaltet ist. Grund: Die WS2812-LEDs stören in den meisten Fällen den DCF77-Empfang.**

<img src="images/WC-Mini-Shield-DCF77.png" alt="DCF77 am Mini-Shield" width="400"><br><em>DCF77 am Mini-Shield</em>

**Wird KEIN DCF-Modul verwendet, muss der 100k Widerstand R3 eingelötet werden, um den µC-Eingang auf stabilem Niveau zu halten - aber nur dann! Die sonstigen Komponenten auf dem nebenstehenden Schaltplan entfallen ersatzlos.**

<img src="images/WC-Schaltplan-Mini-Shield-DCF77.png" alt="Schaltplan DCF77 am Mini-Shield"><br><em>Schaltplan DCF77 am Mini-Shield</em>

### Schalten der 5V-Versorgungsspannung für die LED-Stripes

Beim Abschalten der LED-Stripes kann neben den Daten, wenn gewünscht, auch die 5V-Versorgungsspannung abgeschaltet werden. Je nach Zahl des LEDs sinkt der Verbrauch um 1 W bis 2 W (--> ca. 3 - 5 EUR im Jahr). Ansonsten wird dem Controller auf den WS2812 nur mitgeteilt, dass gerade alle Kanäle aus sein sollen.

Die Abschaltung der Versorgungsspannung erfolgt dann mit Hilfe der im Schaltplanauszug rechts gezeigten Bauteile. Die Diode begrenzt die Spannung an D IN auf 0,3 V, falls bei abgeschalteter Versorgungsspannung Datenimpulse anliegen – das wird auch durch die Software verhindert.

Ab V3 der Shields muss bei Nichtverwendung der Spannungsabschaltung eine Drahtbrücke eingelötet werden.

<img src="images/WS2818_Schalten_1.png" alt="Schaltplanauszug: Schalten Versorgungsspannung"><br><em>Schaltplanauszug: Schalten Versorgungsspannung</em>

### Netzteil

Zur Spannungsversorgung der WordClock24h wird ein (Stecker-)Netzteil mit einer Ausgangsspannung von 5V und einer Belastbarkeit von 4A benötigt.

Ein Beispiel ist in der [Teileliste](README-STM32.md#teileliste-für-wc12h-oder-wc24h-und-bezugsquellen) aufgeführt – vergleichbare Netzteile anderer Lieferanten wie eBay oder AliExpress usw. können ebenfalls verwendet werden.

Wichtig ist, schon vor der Inbetriebnahme der WordClock die Ausgangsspannung des Netzteils zu messen, da in seltenen Fällen die Ausgangsspannung des Netzteils höher ist als die für die WS2812B-LEDs maximal zulässige Spannung von 5,3V.

Für eine Wordclock12h ohne Ambilight reicht ein Netzteil mit einer Belastbarkeit von 1A - 2A.

Der Querschnitt der Verkabelung vom Netzteil zur WordClock ist so zu wählen, dass an den Anschlussklemmen des Shields auch bei angeschalteten LEDs eine Spannung von mindestens 4,75V anliegt.

Bei einer WordClock12h ohne Ambilight und einer Kabellänge 2m reicht ein Querschnitt von 2x0,5mm².

Der für eine WordClock24h, ggf. mit Ambilight, notwendige Querschnitt kann mit einem Tool wie z. B.

https://www.opendcc.de/info/verdrahtung/wiring.html

abgeschätzt werden.

**Wer nicht über entsprechende Kenntnisse und Erfahrungen im Umgang mit 230V-Netzspannung verfügt, sollte unbedingt ein Stecker- oder Tischnetzteil verwenden.**

---

## Tutorial zum Aufbau

Ein Tutorial zum Aufbau der WordClock findet man hier: **[Tutorial - Aufbau WordClock mit WS2812](https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812)** - im Moment noch in der Entstehung.

---

## Mechanik

### Anbringung der WS2812-Streifen

**WordClock24h:**

Am besten verwendet man eine 1mm starke Alu-Platte (für WC24h mit neuem Zwischenbodens ("V2") Maße 310mmx310mm, für WC24h mit "altem" Zwischenboden 300mmx300mm). Darauf lassen sich nicht nur einfach die WS2812-LED-Streifen aufkleben, auch dient die Alu-Platte der Wärmeabfuhr. Die Alu-Platte kann man sich von einem der eBay-Händler entweder direkt erstehen oder für ca. 3,50 Euro zurechtschneiden lassen.

Den LED-Streifen schneidet man 16 Streifen à 18 LEDs. Bevor man sie auf die LED-Platte klebt, sollte man senkrecht je einen Tesa-Streifen links und rechts auf die Alu-Platte kleben, da sich gezeigt hat, dass die Schnittkanten der Streifen gern einen Kurzschluss mit der Alu-Platte bilden.

Die LED-Streifen werden dann im Ziehharmonika-Verfahren aufgeklebt. Dabei steht jeder 2. Streifen auf dem Kopf. Das hat den Vorteil, dass die Verbindungen zwischen den Streifen möglichst kurz sind. Auf der rechten Seite verbindet man dann die Anschlüsse +5V mit +5V, GND mit GND und DO mit DI - siehe Bild. Man verbindet also den ersten mit dem zweiten Streifen, den dritten mit dem vierten Streifen usw.

Auf der linken Seite verbindet man lediglich DO mit DI, also den zweiten Streifen mit dem dritten, den vierten mit dem fünften usw. An den verbleibenden Lötpunkten +5V und GND lötet man an jedem *zweiten* Streifen (1, 3, 5 usw.) die Spannungsversorgung  an. Praktisch ist die Verwendung eines 16-poligen Flachbandkabels, welches man auf einen Flachbandkabel-Stecker aufquetscht. Pin 1 und 2 gehen dann an 5V/GND des ersten Streifens, 3 und 4 an 5V/GND des dritten Streifens usw. Mit ca. 2 m Flachbandkabel kann die komplette Uhr verkabelt werden.

Dann kann man mittels 16-poligem Wannenstecker, den man auf eine Lochrasterplatine lötet, die Spannungsversorgung einfach verpolungssicher anstecken. Unter der Lochrasterplatine werden die geradzahligen Pins und die ungeraden Pins je mit einem Kupferdraht verbunden. Mit einer 2-poligen Schraubklemme auf der Lochrasterplatine kann dann das Netzteil angeschlossen werden - siehe Bild rechts. Bei Verwendung eines der Shields aus der Sammelbestellung wird die Lochrasterplatine **nicht** benötigt - die Spannungsversorgung für die Stripes ist auf den Shields mit eingeplant.

Beim Anschluss des Datensignals sollte beachtet werden, dass zuerst die Status-LED angeschlossen wird und das Signal dann von dieser weiter zur Platte geht, [s. Schema](#anschluss-ws2812-streifen-für-wordclock24h). Die angedachte Platzierung der Status-LED im Zwischenboden wird [im Zwischenboden-Kapitel gezeigt](#word-clock-24h).
Da bei der WC24h alle 8 Kabelpaare des Flachbandkabels bereits durch die Streifen belegt sind, kann man sich die Spannung für die Status-LED bequem von den freien +5V- und GND-Anschlüsse des letzten LED-Streifens der Platte holen.

<img src="images/Wclock24h-WS2812-auf-Alu-Platte.jpg" alt="16 WS2812-Streifen auf Alu-Platte" width="400"><br><em>16 WS2812-Streifen auf Alu-Platte</em><br>
<img src="images/Wclock24h-16-pol-Wanne.png" alt="16pol Wanne zum Verbinden des Netzteils und der Streifen" width="400"><br><em>16pol Wanne zum Verbinden des Netzteils und der Streifen</em><br>
<img src="images/Wclock24h-Spannungsvergung-Streifen.jpg" alt="Anschluss der Streifen an die Spannungsversorgung" width="400"><br><em>Anschluss der Streifen an die Spannungsversorgung</em>

**WordClock12h:**

Am besten verwendet man eine Alu-Platte (1mmx310mmx310mm).
Der Aufbau ist analog zu der WordClock 24h zu betrachten. Der Unterschied liegt darin, dass bei der WC12h die LED Streifen mit dem Sonderabstand benutzt werden und dieser in 10 Streifen a 11 LEDs geteilt wird. Sowie in 4 Einzel LEDs für die Minutenanzeigen in den Ecken.<br>
Die Verbindung der Streifen erfolgt dann analog zu der oben beschriebenen Weise.

<img src="images/Aufbau_WC12h_WS2812.jpg" alt="Aufbau WC12h WS2812.jpg" width="400">
Aufgebaute WC12h mit WS2812 Streifen.

**Alternativer Anschluss der LED-Streifen mittels Platinenstreifen:**

Deutlich schneller, einfacher und aufgeräumter ist der Anschluss der WS2812 LED-Streifen mit den Platinenstreifen aus diesem [GitHub Projekt](https://github.com/sauttefk/WordClockStripeConnector/).
Die Ausrichtung auf dem Aluminiumblech und die Abstände zwischen den LED-Streifen sind dabei automatisch vorgegeben.

<img src="images/WordClockStripeConnector12h-assembly.jpg" alt="Anschluss der LEDs der WordClock12h mit Platinenstreifen" width="400"><br><em>Anschluss der LEDs der WordClock12h mit Platinenstreifen</em>

### Zwischenböden

Es gibt insgesamt 4 Varianten der Zwischenböden.<br>
Zwei Varianten (mit und ohne Ambilight Aussparungen) für die WordClock 12h und für die WordClock 24h.

##### Word Clock 12h

Die Word Clock 12h verwendet 4 Eckpunkte für die Minutenanzeige und zeitgleich auch zur Statusanzeige.

Variante 1: WordClock 12h OHNE Ambilight Aussparungen

<img src="images/WC12h_Boden_ohne_Hinten.jpeg" alt="Rückseite" width="400"><br><em>Rückseite</em>

<img src="images/WC12h_Boden_ohne_Vorne.jpeg" alt="Vorderseite" width="400"><br><em>Vorderseite</em>

Variante 2: WordClock 12h MIT Ambilight Aussparungen

<img src="images/WC12h_Boden_mit_Hinten.jpeg" alt="Rückseite" width="400"><br><em>Rückseite</em>

<img src="images/WC12h_Boden_mit_Vorne.jpeg" alt="Vorderseite" width="400"><br><em>Vorderseite</em>

##### Word Clock 24h

Die WC24h-Frontplatte besitzt unten drei Punkte. Diese sind ursprünglich für folgende Bauteile vorgesehen (bei Betrachtung der Zwischenplatte von vorne):

- Links: LDR/Fotowiderstand zur Helligkeitsmessung (Optional)
- Mitte: (nur eine) Status-LED
- Rechts: IR-TSOP-Empfänger für die Steuerung per Infrarotfernbedienung (Optional).

Variante 1: WordClock 24h v2 OHNE Ambilight

<img src="images/WC24h_Boden_Rueckseite.jpeg" alt="Rückseite" width="400"><br><em>Rückseite</em>

<img src="images/WC24h_Boden_Vorderseite.jpeg" alt="Vorderseite" width="400"><br><em>Vorderseite</em>

<img src="images/WC24h_Boden_Rueckseite_schraeg.jpeg" alt="Rückseite schräg" width="400"><br><em>Rückseite schräg</em>

Variante 2: WordClock 24h v2 mit Ambilight

<img src="images/WC24h_MIT_Ambilight-innen.jpg" alt="Rückseite" width="400"><br><em>Rückseite</em>

<img src="images/WC24h_MIT_Ambilight-aussen.jpg" alt="Vorderseite" width="400"><br><em>Vorderseite</em>

### Frontplatten

#### WC12h Edelstahl Frontplatten

<img src="images/Edelstahl092.jpg" alt="Loch" width="400"><br><em>Loch</em><img src="images/Edelstahl116.jpg" alt="Buchstabe" width="400"><br><em>Buchstabe</em>

Für den Selbstnachbau hier die DXF-Datei [EdelstahlFrontV2.dxf](https://www.mikrocontroller.net/wikifiles/e/e9/EdelstahlFrontV2.dxf)
ACHTUNG: Diese Dateidaten müssen um Faktor 10 vergrössert werden!
Sonst kommt eine 45x45mm Platte an. 8-(

Eckdaten der Edelstahlblende:

- Abmessungen: ca. 450x450x1 mm
- gelasert gem. dxf Vorgabe
- Material 1.4301-2G
- eins. K320 geschliffen/gebürstet
- ohne weitere Nachbearbeitung
- Layout unterscheidet sich von der Originaluhr

Verwendet wird hierbei die Schriftart Lucida Console allerdings erweitert. Die Schriftart hat Stege, so dass freie Inselteile (z.&nbsp;B. Innenteil O) nicht lose sind. Jeder Steg hat eine Breite von mind. 2mm.

Die Buchstaben werden entsprechend ausgelasert und müssen von hinten noch mit einem Diffusor versehen werden. Der Diffusor ist nicht Bestandteil des Angebots.

Hinweise zum Diffusor findet ihr hier: <br />
http://christians-bastel-leben.blogspot.de/2012/04/diffusorfolien.html

Er hat die Folien mit der schwarzen Platte getestet. Er sagt die besten Ergebnisse hatte er mit folgender Folie:<br />
http://www.plexiglas-shop.com/DE/de/plexiglas-folie-5m9m5apyxic/plexiglas-folie-weiss-99532-gt-1-0-mm-iqq6a1wurpd~p.html

### Tischversion der WC12h aus dem 3D Drucker

<img src="images/WC12h_desk_printed.JPG" alt="WC12h_desk_printed.JPG" width="400">

Wer Zugriff auf einen 3D Drucker mit einem Druckbereich >= 180x190mm hat, der findet bei Thingiverse 3D Modelle für alle unterstützten Sprachversionen der Software. Die Modelle der WC12h sind recht einfach zu drucken und sollten sich eigentlich mit so ziemlich jedem Gerät realisieren lassen. Wenn eine Version mit eingebautem Diffusor gedruckt werden soll, steht und fällt das Vorhaben mit der Ausrichtung des Druckbetts. Schon ein Versatz von 0.1mm über die gesamte Fläche kann hier das Druckergebnis ziemlich negativ beeinträchtigen. Aber in der Regel kennen die Besitzer solcher Geräte ja die Stolpersteine. Falls euer Druckbett nicht wirklich gerade, oder nicht sauber ausgerichtet ist, könnt ihr zur Not einfach eine Version ohne Diffusor drucken und diesen dann in Eigenregie erstellen (Butterbrotpapier, Milchglasfolie, usw.).<br>
<img src="images/WC12h_desk_beleuchtet.jpg" alt="WC12h_desk_beleuchtet.jpg" width="400">
<br>
Die Displaymatrix der 3D Modelle ist wegen der kleinen Größe der Uhr für den Abstand eines 90LED/m Streifens (11.11mm) ausgelegt, die man z.B. bei eBay, Aliexpress und Konsorten kaufen kann. Ich habe Anfang des Jahres ca. 12 USD inkl. Versand für einen Meter WS2812B mit 90 LEDs pro Meter bei Aliexpress bezahlt, bei 2 Metern habt ihr also Kosten von etwas über 22 Euro für die Streifen.<br>
**Update 10/2017**: Wegen der mittlerweile schlechten Verfügbarkeit der 90LED/m habe ich Modelle für 96LED/m Streifen ergänzt.<br>
<br>
In Sachen Ambilight gibt es hier 2 verschiedene Deckel zur Auswahl, mit denen ihr z.B. den Sekundenzeiger der Uhr oder das Ambilight als Gehäusebeleuchtung benutzen könnt. Im Deckel ist jeweils ein Kreis für die Anbringung der Streifen vorhanden. Der Umfang der Kreise ist berechnet für den Einsatz von 30 LEDs eines 60 LED pro Meter Streifens, bzw. 60 LEDs eines 144 LED pro Meter Streifens. Achtet darauf hier nicht unterschiedliche LED Typen zu mischen (z.B. SK6812 für die Matrix und WS2812 für das Ambilight)! Ich persönlich habe gute Erfahrungen mit den LEDs von "BTF Lighting" bei Aliexpress gemacht.

Hier geht es zur [WordClock 12h (desk clock edition) bei Thingiverse](http://www.thingiverse.com/thing:2130830)<br>

---

## Sammelbestellungen

### Sammelbestellung LED Stripes, Zwischenböden, Shields

Aufgrund der Tatsache das die Anfragen zu Sammelbestellungen bzgl LED Stripes, Zwischenböden und Shields komplett weggefallen ist, werden keine neuen Sammelbestellungen mehr angeboten.

### WC12h Sammelbestellung Frontplatten

Die Patent- und Rechtsanwälte, welche die Biegert & Funk Product GmbH & Co KG vertreten, haben wegen möglicher Verletzung von angemeldeten Geschmacksmustern eine Unterlassungs- und Verpflichtungserklärung übersandt, die kurzfristig zu unterschreiben ist.

Daher werden keine Bestellungen mehr angenommen, d.h. es werden auch keine Frontplatten mehr angeboten.

### WC24h Sammelbestellung LED Stripes

Eine Sammelbestellung der LED-Stripes für die WC24h ist derzeit nicht geplant, da hier WS2812-Stripes mit dem Standard-Rastermaß von 60 LEDs/m benötigt werden. Diese sind sehr einfach bei eBay oder Amazon erhältlich.

### WC24h Sammelbestellung Zwischenböden

Auch für die WC24 Zwischenböden werden keine Sammelbestellungen mehr angeboten.

### WC24h Sammelbestellung Frontplatten

Die Patent- und Rechtsanwälte, welche die Biegert & Funk Product GmbH & Co KG vertreten, haben wegen möglicher Verletzung von angemeldeten Geschmacksmustern eine Unterlassungs- und Verpflichtungserklärung übersandt, die kurzfristig zu unterschreiben ist.

Daher werden keine Bestellungen mehr angenommen, d.h. es werden auch keine Frontplatten mehr angeboten.
