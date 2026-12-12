# WordClock – ESP32-Variante

**English version:** This documentation is also available in English: [README-ESP32-eng.md](README-ESP32-eng.md)

[Zurück zur Übersicht](README.md)

## Inhalt

- [ESP32-Variante – Überblick](#esp32-variante--überblick)
  - [Was ist anders?](#was-ist-anders)
  - [Nicht enthalten](#nicht-enthalten)
  - [Stand der Erprobung](#stand-der-erprobung)
- [ESP32-Variante – Hardware](#esp32-variante--hardware)
  - [Board](#board)
  - [Pinbelegung](#pinbelegung)
  - [Schaltplan](#schaltplan)
  - [Stückliste](#stückliste)
  - [Vorgaben für die Platine](#vorgaben-für-die-platine)
  - [IR-Empfänger (IRMP)](#ir-empfänger-irmp)
  - [Hinweis zum Pegelwandler](#hinweis-zum-pegelwandler)
- [ESP32-Variante – Software und Inbetriebnahme](#esp32-variante--software-und-inbetriebnahme)
  - [PlatformIO installieren](#platformio-installieren)
  - [Firmware bauen](#firmware-bauen)
  - [Flashen über USB](#flashen-über-usb)
  - [Log über USB](#log-über-usb)
  - [Erster Start](#erster-start)
  - [Web-Interface der ESP32-Variante](#web-interface-der-esp32-variante)
  - [Firmware-Update (OTA)](#firmware-update-ota)
  - [Partitionen und Dateisystem](#partitionen-und-dateisystem)
  - [Architektur](#architektur)
  - [Bekannte Punkte](#bekannte-punkte)

---

## ESP32-Variante – Überblick

Neben der klassischen Variante (STM32 + ESP8266) gibt es einen Port der WordClock auf **einen einzigen ESP32-S3**. Die gesamte Uhr-Logik (bisher im STM32) und der Netzwerkteil (bisher im ESP8266) laufen dabei auf einem Chip. Beide Varianten, **WC12h** und **WC24h**, sind vorhanden. Der Quelltext liegt im Ordner [ESP32](ESP32/).

### Was ist anders?

| Merkmal | STM32 + ESP8266 | ESP32-S3 |
|---|---|---|
| Controller | STM32F103 / F401 / F411 und ESP8266 | ein ESP32-S3 (4 MB Flash) |
| Verbindung der beiden Teile | UART, Textprotokoll | zwei FreeRTOS-Tasks, Textprotokoll unverändert über Stream-Buffer |
| LED-Ansteuerung | Timer + DMA | SPI-DMA (WLAN-fest) |
| IR-Fernbedienung | IRMP, 15-kHz-Timer | IRMP unverändert, eigener 15-kHz-Hardware-Timer |
| Einstellungen (EEPROM) | externes I2C-EEPROM 24Cxx | Abbild im NVS-Flash des ESP32 |
| Firmware aufspielen | ST-Link bzw. Bootloader, ESP8266 per esptool | USB-C (PlatformIO oder esptool), danach OTA über das Web-Interface |
| Firmware-Update im Betrieb | STM32 über ESP8266 (Hex-Datei), ESP8266 per OTA | eine Firmware, Update über *Update* oder *Local Update* |
| Version | getrennt für STM32 und ESP8266 | **eine** Version für die ganze Firmware |

### Nicht enthalten

* **TFT-Display** (SSD1963, Touch XPT2046, TFT-LED-Simulation) und das zugehörige Web-Menü
* **DCF77**-Empfänger. Die Zeit kommt per NTP, optional aus der RTC DS3231.
* **APA102**-LEDs (ergibt einen Compile-Fehler mit Hinweis). Unterstützt werden WS2812 (GRB/RGB) und SK6812 (RGB/RGBW).
* Die STM32-Boardvarianten (BluePill, Nucleo, BlackPill) und das Flashen eines STM32 über das Web-Interface.

Alle übrigen Funktionen sind unverändert vorhanden, auch die **IR-Fernbedienung mit IRMP** (siehe [IR-Empfänger](#ir-empfänger-irmp)): Anzeigemodi, Animationen, Overlays, Ambilight, Timer, Wecker, Wetter, Temperatur (DS18B20), LDR, DFPlayer, Spiele, Android-App und die Web-Oberfläche.

### Stand der Erprobung

An einem **Waveshare ESP32-S3-Zero** wurden bisher erfolgreich geprüft: Flashen über USB, Start, USB-Log, Web-Interface (mit Layout-Dateien und Icons), WLAN als Client und als Access-Point, NTP-Zeit, die WC12h mit angeschlossenem LED-Band, Firmware-Update über den Server und über *Local Update*, Neustart über das Web-Interface, Ticker-Text.

Noch **nicht an Hardware geprüft** sind: IR-Fernbedienung (IRMP), DS3231 (RTC), DS18B20, DFPlayer, WPS-Taste, LDR, Taster, Power-MOSFET und die WC24h-Variante. Der Schaltplan wurde noch nicht als Platine aufgebaut.

---

## ESP32-Variante – Hardware

### Board

Ausgelegt ist die Schaltung für ein kleines Board vom Typ **Waveshare ESP32-S3-Zero** (23,5 × 18 mm, USB-C, 4 MB Flash) oder kompatible „Zero/SuperMini“-Boards. Die Pinbelegung des Boards zeigt das Waveshare-Wiki: <https://www.waveshare.com/wiki/ESP32-S3-Zero>.

Bei der Wahl der Pins wurden die Strapping-Pins (0, 3, 45, 46), die USB-Pins (19, 20) und die Flash/PSRAM-Pins (26–37) vermieden. Analoge Eingänge liegen auf ADC1.

### Pinbelegung

Die Belegung steht in `ESP32/src/hal/pins.h` und kann beim Übersetzen per `-DPIN_xxx=n` geändert werden.

| Funktion | GPIO | Bemerkung |
|---|---|---|
| LED-Daten (WS2812/SK6812) | 5 | über Pegelwandler SN74LVC1G17 auf 5 V, 330 Ω in Serie |
| I2C SDA / SCL (DS3231) | 8 / 9 | 4k7 Pull-ups |
| LDR (ADC1_CH0) | 1 | Spannungsteiler LDR / 10 k, 100 nF |
| Taster „AP“ | 2 | gegen GND, intern Pull-up; 5 s halten: Access-Point-Modus |
| Taster „WPS“ | 6 | gegen GND, intern Pull-up |
| Power (LED-Versorgung) | 7 | active high, steuert den MOSFET |
| 1-Wire (DS18B20) | 10 | 4k7 Pull-up gegen 3,3 V |
| DFPlayer TX / RX | 11 / 12 | ESP-TX über 1 kΩ an DFPlayer-RX (Störunterdrückung) |
| Onboard-RGB-LED | 21 | WS2812 auf dem Board, siehe unten |
| IR-Empfänger (TSOP4838 oder TSOP31238) | 4 | IRMP, Ausgang des TSOP (active low) |

**Onboard-RGB-LED (GPIO 21)** des Waveshare ESP32-S3-Zero (WS2812, Treiber `hal/rgb-led.cpp`): zeigt den WLAN-Zustand in Farbe und blitzt bei IR-Empfang weiß auf:

| Onboard-LED | Bedeutung |
|---|---|
| grün, dauerhaft | mit dem Router verbunden |
| blau, blinkt langsam | Access-Point-Modus |
| orange, blinkt schnell | Verbindung wird aufgebaut oder ist verloren |
| kurzes weißes Aufblitzen (150 ms) | IR-Telegramm empfangen (nützlich beim Test mit dem TSOP) |

Die Farben sind absichtlich gedimmt. Der Pin kann mit `-DPIN_RGB_LED=n` geändert werden (andere Boards haben die RGB-LED an anderer Stelle).

Ohne angeschlossenen DFPlayer läuft die Uhr normal weiter; das Modul wird dann nicht initialisiert.

### Schaltplan

Schaltplan und Platine liegen in der Revision 4 vor.

![Schaltplan ESP32-Variante](images/ESP32-Schaltplan.png)

![Platine Rev. 4, Layout](images/wclock-esp32-rev4-platine.png)

![Platine Rev. 4, bestückt](images/wclock-esp32-rev4-bestueckt.png)

Auf der Platine sitzen das ESP32-S3-Zero (U1), der DFPlayer (U2) mit Lautsprecheranschluss K3, der Pegelwandler SN74LVC1G17 (U3) für die LED-Daten, die Taster AP und WPS, die Schraubklemme K1 (5 V) und die Wanne K2 für die LED-Versorgung. RTC-Modul, IR-Empfänger, DS18B20 und LDR werden extern an die Stiftleiste K7 angeschlossen. Eine Abschaltung der LED-Versorgung (GPIO 7) ist auf dieser Platine nicht vorgesehen.

### Stückliste

Bauteile auf der Platine Rev. 4:

| Bezeichnung | Anzahl | Wert / Typ | Bemerkung |
|---|---|---|---|
| U1 | 1 | Waveshare ESP32-S3-Zero | Mikrocontroller-Board, 4 MB Flash |
| U2 | 1 | DFPlayer Mini (DFR0299) | MP3-Modul, optional |
| U3 | 1 | SN74LVC1G17DBVR (SOT-23-5) | Pegelwandler für die LED-Daten |
| D1 | 1 | SS14 | Schottky-Diode zwischen 5-V-Versorgung und Board |
| R1 | 1 | 330 Ω (SMD 0805) | Serienwiderstand der LED-Datenleitung |
| R2 | 1 | 10 kΩ (SMD 0805) | Spannungsteiler für den LDR |
| R3 | 1 | 10 kΩ (SMD 0805) | Pull-up an der Sendeleitung des DFPlayers |
| R4 | 1 | 1 kΩ (SMD 0805) | Serienwiderstand am DFPlayer-RX |
| C1 | 1 | 100 nF (SMD 0805) | Filter am LDR-Eingang |
| S1 | 1 | Taster (SMD) | AP (Access-Point) |
| S2 | 1 | Taster (SMD) | WPS |
| K1 | 1 | Schraubklemme, 2-polig | 5-V-Versorgung |
| K2 | 1 | Wannenstecker, 2 × 8-polig | Versorgung der LEDs |
| K3 | 1 | Stiftleiste, 2-polig | Lautsprecher |
| K7 | 1 | Stiftleiste, 13-polig, abgewinkelt | Anschluss der externen Komponenten |

Extern anzuschließen bzw. zusätzlich benötigt:

| Bauteil | Anschluss | Bemerkung |
|---|---|---|
| RTC-Modul DS3231 mit CR2032 | K7: SCL, SDA, 3V3, GND | 1:1 Verbindung |
| IR-Empfänger TSOP4838 | K7: GP4, 3V3, GND | dazu 100 Ω und 4,7 µF als Filter der Versorgung |
| Temperatursensor DS18B20 | K7: GP10, 3V3, GND | dazu 4,7 kΩ Pull-up von GP10 nach 3V3 |
| LDR | K7: LDR, 3V3 | R2 und C1 sind auf der Platine |
| LED-Daten | K7: DIN | Ausgang des Pegelwandlers |
| Lautsprecher | K3 | nur mit DFPlayer |
| microSD-Karte | DFPlayer | nur mit DFPlayer, mit den Sounddateien |

### Vorgaben für die Platine

* **Versorgung** 5 V (USB-C oder Schraubklemme) für LEDs und das ESP32-Board (5-V-Pin, LDO auf dem Board). Hängen gleichzeitig USB am Board und die Platinenversorgung am 5-V-Pin, verhindert die Schottky-Diode D1 (SS14) zwischen Platinen-5-V und Board-5-V-Pin, dass Strom in den USB-Port zurückfließt (D1 muss bestückt sein). Zum Testen am PC das LED-Band abziehen, USB liefert nur 500 mA.
* **LED-Versorgung** schaltbar über einen P-MOSFET (z. B. AO3401, Gate über N-MOSFET/Transistor von GPIO 7), Elko ≥ 1000 µF direkt am LED-Anschluss.
* **LED-Datenleitung:** SN74LVC1G17 als Pegelwandler 3,3 V → 5 V, 330 Ω Serienwiderstand, kurze Leitung.
* **RTC:** DS3231-Modul oder DS3231M (SOIC-8) mit CR2032, I2C-Pull-ups 4k7. Der DS3231M ist zum DS3231 kompatibel.
* **Sonstiges:** LDR + 10 k + 100 nF, DS18B20-Anschluss (3-polig, 4k7), DFPlayer-Mini-Stiftleiste (5 V, TX/RX, 1 k in Serie am DFPlayer-RX), zwei Taster, IR-Empfänger TSOP4838 (3-polig: OUT an GPIO 4, GND, VS = 3,3 V über 100 Ω mit 4,7 µF nach GND; der TSOP31238 geht auch, hat aber eine andere Pin-Anordnung).
* **Strom:** Eine WC24h mit 288 + 120 LEDs kann mehrere Ampere ziehen. Leiterbahnbreiten und Einspeisung entsprechend auslegen.

### IR-Empfänger (IRMP)

Vorgesehen ist der IR-Empfänger **TSOP4838** (siehe [TSOP31238](README.md#tsop31238), dort ist auch der Ersatz beschrieben). Er hängt mit GND, 3,3 V und dem Datenausgang an **GPIO 4**. Als Versorgung genügen die 3,3 V des Boards; der Ausgang ist active low. Die Schaltung mit Ersatz-TSOP kann unverändert übernommen werden.

Der **TSOP31238** funktioniert ebenfalls, hat aber eine **andere Pin-Anordnung** (Achtung beim Verdrahten, sonst werden GND, 3,3 V und Daten vertauscht):

| Pin | TSOP4838 | TSOP31238 |
|-----|-----------------------|-----------|
| 1   | OUT (Daten, GPIO 4)   | GND       |
| 2   | GND                   | VS (3,3 V) |
| 3   | VS (3,3 V)            | OUT (Daten, GPIO 4) |

Die Fernbedienung wird wie bisher angelernt (siehe [IR-Fernbedienung](README-Bedienung.md#ir-fernbedienung)): in den ersten 3 Sekunden nach dem Einschalten oder im Web-Interface auf der Seite *Main* mit „Learn IR remote control“. Aktive Protokolle sind SIRCS, NEC (inkl. Apple), Samsung und Kaseikyo. Die Codes werden im gleichen EEPROM-Bereich wie bei der STM32-Variante gespeichert.

IRMP benötigt 15000 Interrupts pro Sekunde und läuft deshalb mit einem eigenen Hardware-Timer. Während eines Flash-Schreibzugriffs (Speichern der Einstellungen, Update) kann ein genau dann gesendetes Telegramm verloren gehen. Die Wiederholung der Taste wird wieder erkannt.

### Hinweis zum Pegelwandler

Wird die LED-Datenleitung zum Test direkt mit 3,3 V betrieben, erscheint die erste LED etwas „gelber“ als die folgenden. Ursache ist der zu niedrige High-Pegel (WS2812 erwarten bei 5 V mindestens ca. 3,5 V). Mit dem SN74LVC1G17 aus dem Schaltplan sollte das verschwinden.

---

## ESP32-Variante – Software und Inbetriebnahme

### PlatformIO installieren

Am einfachsten über [Visual Studio Code](https://code.visualstudio.com/): in der Erweiterungs-Ansicht **PlatformIO IDE** installieren und VS Code neu starten. Wer keine IDE möchte, installiert nur die Kommandozeile (PlatformIO Core), siehe <https://docs.platformio.org/en/latest/core/installation/>. Compiler, Arduino-Framework und `esptool` lädt PlatformIO beim ersten Bauen selbst herunter, dafür ist eine Internetverbindung nötig.

### Firmware bauen

Der Quelltext wird mit **PlatformIO** (Platform `espressif32@6.4.0`, Arduino-ESP32 2.0.11) übersetzt. Im Projektordner `ESP32` (enthält `platformio.ini`):

```text
pio run -e wc24h                            # bauen (WC24h)
pio run -e wc12h                            # bauen (WC12h)
pio run -e wc24h -t upload                  # flashen über USB
pio run -e wc12h -t upload --upload-port COM8
pio device monitor --port COM8 --dtr 0 --rts 0
```

Unter Windows liegt `pio` meist unter `%USERPROFILE%\.platformio\penv\Scripts\pio.exe` und ist nicht im PATH.

| Environment | Display |
|---|---|
| `wc24h` | WC24h: 16 × 18 LEDs + Ambilight |
| `wc12h` | WC12h: 10 × 11 LEDs + 4 Minuten-LEDs + Ambilight |

Die Firmware belegt ca. 65 % des Flashs und ca. 22 % des RAMs.

### Flashen über USB

1. Board per USB-C mit dem PC verbinden. Es erscheint ein neuer COM-Port. Eine BOOT-Taste ist normalerweise nicht nötig. Nur wenn nach einem Absturz kein COM-Port erscheint: BOOT beim Einstecken des Kabels gedrückt halten.
2. `pio run -e wc12h -t upload` bzw. `-e wc24h` ausführen.
3. Ein Terminalprogramm (z. B. PuTTY) auf dem COM-Port schließen, bevor geflasht wird, da es den Port belegt.

Hinweise zu den Einstellungen in `platformio.ini`:

* **Upload-Adresse:** PlatformIO flasht die App fest nach `0x10000`, die App-Partition liegt in `partitions-4M.csv` aber bei `0x20000`. Deshalb steht dort `board_upload.offset_address = 0x20000` sowie `board_upload.flash_size = 4MB`. Ohne beides startet das Board in einer Boot-Schleife.
* **`boot_app0.bin` gehört nach `0x19000`:** Arduino/PlatformIO schreiben diese Datei standardmäßig nach `0xe000`. Diese Adresse liegt hier mitten im NVS (`0x9000`–`0x19000`), ein Flash könnte also die Einstellungen zerstören. `post_upload_reset.py` ersetzt die Adresse beim Upload automatisch. Wer `esptool` selbst aufruft, muss `0x19000` angeben.
* **Flashen ohne PlatformIO-Upload:** Unter Windows schreiben `flash-wc12h.bat` bzw. `flash-wc24h.bat` die zuvor gebaute Firmware direkt mit `esptool`. Den COM-Port (`--port COM8`) in der Datei vorher anpassen.
* **Nach dem Upload** (`post_upload_reset.py`): Das Skript löscht die Partition `otadata`. Sonst startet der Bootloader nach einem OTA-Update weiter den OTA-Slot (`app1`) und ignoriert die per USB geflashte App. Danach startet es die App mit `esptool run`.

### Log über USB

Das Log läuft über USB-CDC (`Serial`), ein externer UART-Adapter wird nicht benötigt (vgl. [Anschluss USB-UART-Adapter](README-STM32.md#anschluss-usb-uart-adapter) bei der STM32-Variante). Beim Öffnen **und Schließen** eines Terminals (DTR/RTS) wird der Chip zurückgesetzt. Beim Debuggen das Terminal offen lassen oder mit `--dtr 0 --rts 0` arbeiten. Ohne Terminal wird die Ausgabe verworfen, die Uhr blockiert nie. Beim Start wartet die Firmware bis zu 3 Sekunden auf ein Terminal, damit die Startmeldungen nicht verloren gehen.

### Erster Start

1. Ohne gespeicherte Zugangsdaten öffnet die Uhr einen **Access-Point `wordclock`** (Standard-Passwort laut Log `1234567890`). Das Web-Interface erreicht man unter `http://192.168.4.1`. Die [Onboard-LED](#esp32-variante--hardware) blinkt dabei langsam blau.
2. Auf der Seite *Network* das Heim-WLAN eintragen. Die Uhr verbindet sich, holt die Zeit per NTP (Zeitzone und Sommerzeit ebenfalls unter *Network*) und meldet die neue IP-Adresse im Log. Die Onboard-LED blinkt während des Verbindungsaufbaus schnell orange und leuchtet nach erfolgreicher Verbindung dauerhaft grün.
3. Die Layout-Datei (`wc12h-tables-*.txt` bzw. `wc24h-tables-*.txt`) und die Icons über *Update* bzw. *Files* von `uclock.de` einspielen (siehe [SPIFFS](README-Bedienung.md#spiffs)).
4. Mit der **WPS-Taste** (GPIO 6) kann die Uhr wie bei der ESP8266-Variante an den Router angemeldet werden. Nach erfolgreichem WPS werden SSID und Schlüssel dauerhaft gespeichert. Diese Funktion ist noch nicht an Hardware geprüft.

### Web-Interface der ESP32-Variante

Das Web-Interface stammt aus dem ESP8266-Code (siehe [Web-Interface](README-Bedienung.md#web-interface)) und wurde angepasst:

* **Responsives Layout:** Dunkles Menü links, auf schmalen Displays (unter 760 px) oben, moderne Buttons, Eingabefelder und Tabellen.
* **Seite *Network*:** Während des WLAN-Scans erscheint eine Sanduhr. Jedes WLAN wird nur einmal aufgelistet (Repeater liefern sonst mehrere Einträge). Es werden nur die Netze angezeigt, die der ESP32 beim Scan findet.
* **Seite *Main*:** Datum/Uhrzeit und Ticker stehen in einer gemeinsamen Tabelle, die „Save“-Buttons liegen untereinander. Es gibt eine einzige Zeile „Version“.
* **Restart WordClock** (statt „Reset STM32“): Vor dem Neustart werden Einstellungen in den Flash geschrieben, das WLAN sauber abgemeldet und die Verbindung geschlossen. Die Seite fragt danach per JavaScript, ob die Uhr wieder antwortet, und springt zur Hauptseite. Ein Neustart dauert ca. 4–7 Sekunden.
* **EEPROM dump** (Seite *Main*): Hexdump der Einstellungen der Uhr-Logik.
* Entfernt: das TFT-Menü. „Learn IR remote control“ ist vorhanden.

### Firmware-Update (OTA)

Die Menüs *Update* und *Local Update* aktualisieren hier die **gesamte** Firmware (es gibt keine getrennten Teile für STM32 und ESP8266).

* **Update über den Server** (Menü *Update*): Standard-Host `uclock.de`, Pfad `update` (einstellbar). Der Server muss je Variante zwei Dateien bereitstellen:

  | Datei | Inhalt |
  |---|---|
  | `ESP32-wc12h.bin` / `ESP32-wc24h.bin` | Firmware (`.pio/build/<env>/firmware.bin`) |
  | `ESP32-wc12h.txt` / `ESP32-wc24h.txt` | Versionsnummer in einer Zeile |

  Optional kann eine `releasenote.html` vorhanden sein. „Update Firmware“ lädt die `.bin`, schreibt sie in den freien OTA-Slot und startet die Uhr neu (ca. 1 Minute).
* **Lokales Update** (Menü *Local Update*): Die Datei `firmware.bin` aus `.pio/build/<env>/` im Browser auswählen und hochladen. Es werden nur `.bin`-Dateien akzeptiert. Während des Uploads dreht sich eine Sanduhr, danach startet die Uhr neu.
* **Neue Version bereitstellen:** `VERSION` in `src/wc-version.h` erhöhen, mit `pio run -e wc12h` bzw. `-e wc24h` bauen und `firmware.bin` als `ESP32-wc12h.bin` bzw. `ESP32-wc24h.bin` mit der passenden `.txt` auf den Server legen. Im Ordner [ESP32/ota](ESP32/ota/) liegen die fertigen Dateien.
* Es gibt nur **eine** Version (`VERSION` in `src/wc-version.h`). Sie steht auf den Seiten *Main*, *Network*, *Update* und *Local Update*, im Log und im Versionsfile des Servers.

### Partitionen und Dateisystem

Die Partitionstabelle `partitions-4M.csv` (4 MB Flash):

| Name | Adresse | Größe | Inhalt |
|---|---|---|---|
| nvs | 0x9000 | 64 KB | WLAN-Daten, EEPROM-Abbild |
| otadata | 0x19000 | 8 KB | Auswahl des aktiven OTA-Slots |
| app0 | 0x20000 | 1,44 MB | Firmware (USB-Flash) |
| app1 | 0x190000 | 1,44 MB | Firmware (OTA-Slot) |
| spiffs (LittleFS) | 0x300000 | 1 MB | Layout-Tabellen, Icons |

Bei Boards mit 8 MB Flash muss die Tabelle angepasst werden. Die App-Adresse muss zu `board_upload.offset_address` in `platformio.ini` passen. Layout- und Tabellendateien (`wc*-tables`, `wc*-display-*.txt`, Icons) liegen wie bisher im Dateisystem und werden über das Web-Interface hochgeladen.

### Architektur

Die alte Zwei-Chip-Aufteilung bleibt als **Zwei-Task-Aufteilung** erhalten. Das Textprotokoll zwischen STM32-Teil und ESP8266-Teil (`CMD …`, `TIME …`, `HTTP GET …`, `FILE …`) ist unverändert, es läuft aber über zwei FreeRTOS-Stream-Buffer statt über eine UART (`src/net/link.cpp`). Dadurch konnten die Uhr-Logik und das Web-Interface nahezu unverändert übernommen werden.

```text
 Task "wc"  (Core 1)  src/app/   Uhr-Logik, Display, Animationen, Alarm, Nachtzeiten
      |  esp8266_uart_putc/getc            ^
      v                                    |  HostSerial.print/read
 Task "net" (Core 0)  src/net/   WLAN, Webserver, NTP, Wetter, UDP, LittleFS

 src/hal/   ESP32-spezifische Ersatz-Treiber für die bisherige STM32-Hardware
```

| Original (STM32) | ESP32-S3 |
|---|---|
| `ws2812.c`, `sk6812.c` (TIM3 + DMA) | `hal/leds.cpp`: SPI-DMA (2,4 MHz, 3 SPI-Bit je LED-Bit), WLAN-fest |
| `eeprom.c` (I2C 24Cxx) | `hal/eeprom.cpp`: RAM-Abbild, als NVS-Blob gespeichert (verzögert nach 2 s) |
| `TIM2` 15 kHz ISR | `esp_timer` mit 1 kHz für die Uhr-Logik (Animationstakt 64 Hz), eigener 15-kHz-Hardware-Timer für IRMP (`hal/ir-timer.cpp`) |
| `i2c.c`, `rtc.c` | `hal/i2c.cpp` (Wire), DS3231 unverändert (DS3231M ist kompatibel) |
| `adc.c`, `ldr.c` | `hal/gpio-modules.cpp` (ADC1, 12 Bit, 8-fach gemittelt) |
| `onewire.c` (DS18B20) | `hal/onewire.cpp` (Bitbang) |
| `uart`, `log`, `dfplayer-uart` | USB-CDC (`Serial`) als Log, `Serial1` für den DFPlayer |
| `esp8266.c` und UART | `esp8266.c` unverändert bis auf GPIO/Flash-Modus, UART ersetzt durch `net/link.cpp` |
| `stm32flash.cpp` | entfällt, stattdessen OTA über *Update* und *Local Update* |

Das **EEPROM-Layout ist unverändert**, die IR-Codes liegen im gleichen Bereich wie bei der STM32-Variante.

### Bekannte Punkte

* IR-Fernbedienung (TSOP31238 an GPIO 4, Anlernen und Erkennung), DS3231, DS18B20, DFPlayer, WPS, LDR und Taster an echter Hardware prüfen, ebenso die WC24h-Variante.
* Verhalten nach Stromausfall prüfen: Uhr vor dem Router einschalten, sie sollte sich später selbst verbinden.
* Pegelwandler SN74LVC1G17 einbauen und die erste LED erneut beurteilen.
* Gelegentlich erscheint nach dem Neustart nichts im Log, wenn kein Terminal verbunden war (der Sendepuffer des USB-CDC ist klein).
* Die Platine Rev. 4 ist noch zu prüfen.
* Auch die ESP8266-Firmware hat Verbesserungen aus dieser Arbeit erhalten (responsives Layout, WPS-Speicherung, Update des ESP8266 über *Local Update*).
