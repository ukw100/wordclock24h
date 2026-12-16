# WordClock – Bedienung

**English version:** This documentation is also available in English: [README-Bedienung-eng.md](README-Bedienung-eng.md)

[Zurück zur Übersicht](README.md)

## Inhalt

- [Konfiguration des WLAN-Moduls](#konfiguration-des-wlan-moduls)
  - [Start als Access-Point](#start-als-access-point)
  - [Start per WPS-Button](#start-per-wps-button)
  - [Start als WLAN-Client](#start-als-wlan-client)
- [Web-Interface](#web-interface)
  - [Main](#main)
  - [Network](#network)
  - [Temperature](#temperature)
  - [Weather](#weather)
  - [LDR](#ldr)
  - [Brightness](#brightness)
  - [Ambilight Brightness](#ambilight-brightness)
  - [Display](#display)
  - [Overlays](#overlays)
  - [Animations](#animations)
  - [Ambilight](#ambilight)
  - [Timers](#timers)
  - [Ambilight Timers](#ambilight-timers)
  - [DFPlayer](#dfplayer)
  - [SPIFFS](#spiffs)
  - [Update](#update)
  - [Local Update](#local-update)
- [Timeserver](#timeserver)
  - [Zeitzone](#zeitzone)
- [IR-Fernbedienung](#ir-fernbedienung)
- [Android App](#android-app)

---

## Konfiguration des WLAN-Moduls

### Start als Access-Point

Folgender Ablauf ist nur notwendig, wenn die Software-Version älter als 2.5.0 ist oder keine [WPS-Taste](README-STM32.md#wps-taste) (ab Shield v3) angeschlossen ist. Sonst kann direkt zu [Start per WPS-Button](#start-per-wps-button) gewechselt werden.

Um für die Konfiguration der WLAN-Daten (Zugang zum WLAN-Router oder -Gateway) mit dem ESP8266 Kontakt aufzunehmen, muss man zunächst dafür sorgen, dass das [ESP8266](README-STM32.md#esp8266)-Modul als Access-Point arbeitet. Dafür drückt man die [User-Taste](README-STM32.md#user-taste) auf dem Nucleo-Board (blau) bzw. die [User-Taste](README-STM32.md#user-taste) auf dem [Mini-Shield](README-STM32.md#shield-für-stm32-minidevboard) (v3). Bei älteren [Mini-Shields](README-STM32.md#shield-für-stm32-minidevboard) verbindet man den Jumper-Pin "Flash" (PA6) kurz mit dem danebenliegenden GND-Pin.

Unmittelbar nach dem Drücken der Taste erscheint die IP-Adresse des [ESP8266](README-STM32.md#esp8266)-Moduls als Laufschrift - und auch im Log. Nun sucht man auf dem PC oder Tablet nach dem WLAN-Netz mit dem Namen "wordclock" (kann beim allerersten Mal auch "ESPxxxx" oder "AI-Thinker_xxxxxx" heißen) und verbindet das Gerät mit diesem Netz. Als Netzwerkschlüssel gibt man "1234567890" ein (meldet sich das Modul als "AI-Thinker_xxxxxx" ist kein Passwort erforderlich). Sobald die Verbindung hergestellt ist, startet man einen Browser und gibt als URL die ausgegebene IP-Adresse ein, z.B. http://192.168.4.1/ .

Sobald die [Web-Oberfläche](#web-interface) erscheint, wählt man den Menüpunkt "Network" aus, wählt "Wlan-Client" aus und gibt die SSID ("AP") und den Key des WLAN-Routers ein und bestätigt die Eingabe mit "Save". Das [ESP8266](README-STM32.md#esp8266)-WLAN-Modul wird nun als WLAN-Client umkonfiguriert. War das erfolgreich, erscheint nun auf dem Display die neue IP-Adresse. Die Browser-Seite wird dann ungültig. Man kann seinen PC nun wieder mit dem bisherigen WLAN-Gateway verbinden und im Folgenden die neue IP-Adresse verwenden.

Gibt es an dem Ort, wo die Uhr betrieben werden soll, kein WLAN, kann das [ESP8266](README-STM32.md#esp8266)-WLAN-Modul auch weiterhin als Accesspoint ("AP") betrieben werden, damit man es über WLAN fernsteuern kann. In diesem Fall sollte nicht "WLAN-Client", sondern "AP" ausgewählt werden, eine entsprechende SSID und einen mindestens 10 Zeichen langen Key einstellen. Anschließend kann man sich mit PC/Handy/Tablet in das neue WLAN einklinken, um die Uhr per Browser oder Android-App fernzusteuern. Ein Zugriff auf einen externen Timeserver ist dann selbstverständlich nicht mehr möglich.

### Start per WPS-Button

Ab Software-Version 2.6.0 wird WPS unterstützt. Dazu drückt man die auf dem Shield (ab Shield-Version v3) befindliche [WPS-Taste](README-STM32.md#wps-taste) für einen kurzen Moment und anschließend auf dem WLAN-Gateway (bzw. Router). Bei der Fritzbox muss man die Taste solange drücken, bis die WLAN-LED blinkt. Im Normalfall wird dann die Verbindung innerhalb weniger Sekunden aufgenommen - erkennbar daran, dass auf dem LED-Display die vergebene IP-Adresse als Laufschrift ausgegeben wird.

Befindet der ESP8266 bereits im AP-Modus, kann WPS auch im Browser über den Klick auf die Schaltfläche "WPS" im Reiter [Network](#network) gestartet werden.

### Start als WLAN-Client

Bei jedem folgenden Start wird nur noch die Einstellung "WLAN-Client" verwendet. Sobald sich das [ESP8266](README-STM32.md#esp8266)-WLAN-Modul mit dem gewünschten Access-Point ("AP") verbunden hat, wird auf dem LED-Display die neue IP-Adresse des Moduls in Laufschrift ausgegeben.

**Tipp**: Viele WLAN-Router sorgen automatisch dafür, dass ein WLAN-Client auch noch nach Tagen dieselbe IP-Adresse hat. Wenn das nicht der Fall sein sollte, kann man meist in den Router-Einstellungen dafür sorgen, dass der Client mit der MAC-Adresse xx-xx-xx-xx-xx-xx immer dieselbe IP-Adresse vom WLAN-Router zugeteilt bekommt.

**Hinweis:** Ab der ESP-Software 2.9.5 sind ASCII-Sonderzeichen, die vom Browser anders behandelt werden wie z.B. "/", "+" und "&", in SSID oder im Key möglich. Umlaute funktionieren weiterhin nicht in der SSID oder im Key, weil die meisten Router mit UTF8 arbeiten, die WordClock aber nur mit dem ISO8859-Zeichensatz. Da werden Umlaute anders codiert.

---

## Web-Interface

### Main

Neben der Ausgabe der installierten Firmware-Version sieht man hier unter anderem auch, ob das EEPROM erkannt wurde. Es wird entweder "online" oder "offline" ausgegeben.

Hat man keine Verbindung zum Internet, kann man auf der Hauptseite Datum und Uhrzeit auch manuell eingeben. Außerdem kann man hier einen Ticker-Text angeben, welcher dann auf dem Display als Laufschrift ausgegeben wird.

Mit den Schaltflächen "Power on" bzw. "Power off" kann das LED-Display ein- und ausgeschaltet werden. Die Power-Buttons schalten erstmal generell auch das Ambilight ein bzw. aus. Es kann aber über die entsprechenden Schaltflächen separat ein- und ausgeschaltet werden. Diese wirken aber nur, wenn die Uhr selbst im eingeschalteten Zustand ("Power on") ist. Sonst werden sie ignoriert.

Mit dem Klick auf "Learn IR remote control" kann eine IR-Fernbedienung angelernt werden.

<img src="images/Wordclock24h-Web-Main.png" alt="Web-Interface: Hauptmenü" width="400"><br><em>Web-Interface: Hauptmenü</em>

### Network

Hier werden die aktuelle IP-Adresse und die Firmware-Version des ESP8266-Moduls angezeigt. Auch kann man hier die Verbindung zu einem WLAN-Gateway oder -Router angeben. In diesem Fall wählt man in der Zeile "WLAN-Client" den gewünschten Accesspoint aus und gibt dann noch den korrekten Key ein. Wichtig: Enthält der Key internationale Sonderzeichen wie zum Beispiel Umlaute, kann die WLAN-Anwendung fehlschlagen, weil das Web-Interface einen anderen Zeichensatz als der Accesspoint verwendet. In diesem Fall sollte man den Key im Accesspoint ändern oder die Möglichkeit einer Verbindung per WPS wählen. Nach erfolgter Einstellung wird die gewünschte Verbindung aufgebaut und die evtl. neue IP-Adresse auf dem LED-Display als Laufschrift eingeblendet.

**Neu** ist die alternative Möglichkeit, das ESP8266-Modul über WPS ins Netz einzubinden. Dafür drückt man zuerst die WPS-Taste am Router (bei der FritzBox solange, bis die WLAN-LED blinkt) und anschließend die [WPS-Taste](README-STM32.md#wps-taste) auf dem Shield - oder die WPS-Schaltfläche im Web-Interface.

Ebenso kann man hier den [Timeserver](#timeserver) und die [Zeitzone](#timeserver) konfigurieren, siehe entsprechendes [Kapitel](#timeserver).

Mit der Schaltfläche "Get net time" kann die aktuelle Uhrzeit von dem konfigurierten Timeserver ad hoc abgerufen werden. Das ist aber im Normalfall nicht notwendig, da dies ohnehin alle 3800 Sekunden automatisch geschieht.

<img src="images/Wordclock24h-Web-Network.png" alt="Web-Interface: Netzwerk-Konfiguration" width="400"><br><em>Web-Interface: Netzwerk-Konfiguration</em>

### Temperature

Hier wird die aktuelle Temperatur von RTC und DS18xx (sofern vorhanden) ausgegeben.

Wegen der Selbsterwärmung der Sensoren werden meist zu hohe Werte gemessen. Dagegen hilft beim DS18xx zum Beispiel ein Kühlkörper. Sollte das nicht möglich oder nicht gewünscht sein, kann hier sowohl für RTC als auch für DS18xx eine Korrektur in 0,5°C Schritten angegeben werden. Bei Eingabe von beispielsweise "5" werden 2,5°C von der Messung abgezogen. Die Korrekturwerte sollte man frühestens nach einigen Minuten Betrieb wählen, damit RTC/DS18xx auch die endgültige Betriebstemperatur erreicht haben.

Beim Betätigen der Schaltfläche "Display temperature" wird die aktuelle Temperatur auf dem LED-Display entweder als Laufschrift (WordClock12h) oder als Wort-Anzeige (Word-Clock24h) eingeblendet. Diese Anzeige kann in einem gewissen Zeitintervall auch automatisch erfolgen, siehe **[Display](#display)**.

<img src="images/Wordclock24h-Web-Temperature.png" alt="Web-Interface: Temperatur-Konfiguration" width="400"><br><em>Web-Interface: Temperatur-Konfiguration</em>

### Weather

Um Wetterdaten auf der Uhr ausgeben zu können, braucht man eine sogenannte APPID (auch API-Id genannt), die man durch eine Registrierung bei http://openweathermap.org kostenlos beziehen kann. Am einfachsten findet man sie über den Menü-Eintrag "Price". Dort kann man dann eine API-Id in der Free-Version generieren lassen.

Diese APPID wird dann hier eingetragen. Des Weiteren ist notwendig:

- entweder die Angabe eines Ortes
- oder die Angabe von Geo-Koordinaten (Longitude/Lattitude)

Gerade bei Großstädten ist es sinnvoll, die genauen Koordinaten des eigenen Wohnorts anzugeben, da das Wetter bereits lokal unterschiedlich sein kann. Werden sowohl Ort als auch die Geo-Koordinaten angegeben, haben die Koordinaten Priorität. Auch kann es sein, dass bei kleineren Ortschaften der Ort selbst bei openweathermap.org unbekannt ist. Im Zweifel sollte man sich besser für die Koordinaten-Variante entscheiden. Wichtig bei der Angabe eines Ortes ist es, die Stadt in der eigenen Landessprache anzugeben, also z.B. "Koeln" oder "Muenchen". Die Angabe von z.B. "Cologne" ist nicht zielführend, weil dies ein kleiner Ort in Italien ist ;-)

Kennt man die Geo-Koordinaten vom gewünschten Standort nicht, kann man sie über Google-Maps im Browser ermitteln. Ein Rechtsklick auf den eigenen Standort und dann "Was ist hier?" lässt dann die gewünschten Koordinaten erscheinen. Dabei ist die erste Zahl (irgendetwas um die 50) die Lattitude und die zweite Zahl (in der Größenordnung 7) die Longitude. Die Zahlen müssen mit Dezimalpunkt und nicht mit Dezimalkomma eingetragen werden.

Ein abschließender Klick auf die Schaltfläche "Get weather" bezieht dann von openweathermap.org das aktuelle Wetter vom gewünschten Standort. Die Wetterdaten (Temperatur und Wetterlage) werden dann als Laufschrift auf dem Display ausgegeben. Diese Anzeige kann über ein einstellbares Zeitintervall dann auch automatisch erfolgen (siehe [Overlays](#overlays)).

<img src="images/Wordclock24h-Web-Weather.png" alt="Web-Interface: Wetterdaten-Konfiguration" width="400"><br><em>Web-Interface: Wetterdaten-Konfiguration</em>

### LDR

Mittels Aktivierung von "Automatic Brightness" werden die automatische Helligkeitssteuerung scharf geschaltet und das erweiterte Menü sichtbar.

Die Seite zeigt den aktuellen Wert an, den der ADC am LDR misst, aber erst, wenn eine Kalibrierung des Min- und des Max-Wertes vorgenommen worden ist. Dazu betätigt man einmal die Minimum-Schaltfläche bei verdunkeltem Raum, einmal die Maximum-Schaltfläche bei maximaler Raumhelligkeit und speichert jeweils durch Drücken der Save-Schaltfläche. Die automatische Helligkeitssteuerung verwendet dann bei einer Helligkeitsmessung diese Min-/Max-Werte zum Vergleich. Somit kann der Helligkeitsbereich bei der automatischen Helligkeitssteuerung komplett ausgenutzt werden.

Hinweis: Es ist nicht sinnvoll, bei der Max-Messung einfach eine Taschenlampe direkt vor den LDR zu halten. Da der LDR normalerweise hinter der Frontplatte sitzt, wird so eine Helligkeit in der Praxis niemals erreicht. Die Folge wäre, dass die LEDs der Uhr dann zu dunkel leuchten würden.

Hinweis2: Der angezeigte LDR Wert wird auf die Min und Max-Werte begrenzt. Sind diese 0 wird auch der LDR-Wert als 0 angezeigt. Dann sollte wie beschrieben kalibriert werden.

<img src="images/Wordclock24h-Web-LDR.png" alt="Web-Interface: LDR-Kalibrierung" width="400"><br><em>Web-Interface: LDR-Kalibrierung</em>

### Brightness

Hier können die 16 vorhandenen Helligkeitsstufen an die Gegebenheiten angepasst werden. Je nach Transparenz der verwendeten Frontplatte bzw. des Diffusors kann man hier nachjustieren.

Standardmäßig sind die Helligkeitsstufen hier so gewählt, dass immer eine gewisse Grundhelligkeit eingestellt ist. Erscheinen die unteren Helligkeitsstufen zu hell, kann man das durch Verschieben der entsprechenden Regler nach links anpassen.

<img src="images/Wordclock24h-Web-Brightness.png" alt="Web-Interface: Helligkeitskurve" width="400"><br><em>Web-Interface: Helligkeitskurve</em>

### Ambilight Brightness

Für das Ambilight können ebenso die 16 vorhandenen Helligkeitsstufen an die Gegebenheiten angepasst werden.

**Da hier normalerweise kein Diffusor verwendet wird, wird empfohlen, die nebenan gezeigten Helligkeitsstufen zu wählen.**

<img src="images/Wordclock24h-Web-Ambilight-Brightness.png" alt="Web-Interface: Ambilight Helligkeitskurve" width="400"><br><em>Web-Interface: Ambilight Helligkeitskurve</em>

### Display

Unter "Display Mode" können unter anderem verschiedene Sprachvarianten, die regionale Unterschiede beim Gebrauch der Uhrzeit berücksichtigen, ausgewählt werden. Die Anzeige von "Es ist" kann hier generell ein- oder ausgeschaltet werden.

Mit dem Schieberegler "Brightness" kann die Grundhelligkeit eingestellt werden. Dieser wird deaktiviert, wenn die automatische Helligkeitssteuerung aktiviert wurde. Die eigentlichen Farben des Displays stellt man dann mit den Schiebereglern "R", "G" und "B" ein. Diese erscheinen jedoch nur dann, wenn nicht die Animation "Rainbow" eingestellt ist. Die Rainbow-Animation kontrolliert die Farben nämlich selbst.

Durch Wahl einer Ticker-Verzögerung kann die Geschwindigkeit der "Ticker-Messages" (Laufschriftanzeige) kontrolliert werden. 3 ist hier der Standardwert. Niedrigere Werte ergeben eine höhere Geschwindigkeit (bis zur Unleserlichkeit), höhere Werte verzögern die Geschwindigkeit der Laufschriften.

Stellt man für das Ambilight "Use Display Colors" ein, dann werden die Einstellungen für Helligkeit und Farben auch für das Ambilight verwendet, das heißt die Farben laufen synchron.

Auch hier gibt es nochmal die Schaltflächen zum Ein- und Ausschalten des LED-Displays. Mit der Schaltfläche "Test Display" werden sämtliche LEDs bei halber (subjektiver) Helligkeit eingeschaltet (benötigt ca. 1/4 des theoretisch möglichen Maximalstroms) und einige Farben zur Kontrolle der Funktionsfähigkeit aller LEDs durchprobiert.

<img src="images/Wordclock24h-Web-Display.png" alt="Web-Interface: Einstellungen des LED-Displays" width="400"><br><em>Web-Interface: Einstellungen des LED-Displays</em>

### Overlays

Overlays können in regelmäßigen Abständen eingeblendet werden. Wichtig hierfür sind die Zeitintervalle. Beim Wert 1 wird das Overlay jede Minute eingeblendet, nämlich immer um hh:mm:30 Uhr. Bei Angabe von beispielsweise "5" wird das Overlay dann nur noch alle 5 Minuten eingeblendet.

Folgende Overlays sind derzeit verfügbar:

- Icon - Einblenden eines Piktogramms
- Date - Anzeige des aktuellen Datums
- Temperature - Anzeige der momentanen Temperatur
- Weather Icon - Einblendung eine Piktogramms passend zum aktuellen Wetter
- Weather FC Icon - Einblendung eine Piktogramms passend zum Wetter morgen (FC = Forecast)
- Weather Ticker - Kurzer Wetterbericht als Lauftext (Ticker)
- Weather FC Ticker - Kurzer Wetterbericht als Lauftext (Ticker) zum Wetter morgen (FC = Forecast)
- Ticker - Einblenden eines festen Lauftextes (Ticker)
- DFPlayer - Abspielen eines MP3-Tracks unter der Angabe von Folder und Track

Als Icons sind verfügbar:

- Heart - Einblenden eines Herzens
- Xmas Tree - Tannenbaum
- Fireworks - Anzeige eines Feuerwerks, für Silvester besonders geeignet
- 1st Advent - Einblenden einer Adventskerze
- 2nd Advent - Einblenden von zwei Adventskerzen
- 3rd Advent - Einblenden von drei Adventskerzen
- 4th Advent - Einblenden von vier Adventskerzen
- Blue Star - Anzeige eines blauen Sterns (nur WC24h)

Diese Icons befinden sich im SPIFFS des ESP8266 und können durch Bearbeiten der Datei wc12h-icon.txt bzw. wc24h-icon.txt geändert bzw. selbst erweitert werden.

In der Spalte "Duration (sec)" kann angegeben werden, wieviele Sekunden lang ein Icon (Piktogramm) eingeblendet werden soll. Dieser Bereich lässt sich zwischen 5 und 9 Sekunden ändern.

Werden verschiedene Anzeigeintervalle ausgefüllt, gilt folgende Regel bei zeitgleicher Einblendung: Dasjenige Piktogramm, welches seltener erscheinen soll, hat eine höhere Priorität. Bei Overlays, die an beliebigen Tagen gezeigt werden sollen, lässt man Date Code und die Kalender-Tage MM und DD leer. Sobald aber ein Date-Code oder Kalenderdatum eingetragen wird, haben diese Overlays bei zutreffenden Kalender-Daten Vorrang vor denen ohne Kalenderdatum - wenn sie dasselbe Anzeigeinterval benutzen.

Zusätzlich kann man bei verwendeten Kalenderdaten auch eine Dauer in Tagen eingeben, also wieviele Tage lang das Overlay gültig ist. Zu beachten ist hierbei, dass ein Übertrag eines Kalenderzeitraums in das nächste Kalenderjahr (wie zum Beispiel "22.12. für 30 Tage") momentan als fehlerhafter Zeitraum eingestuft wird. In diesem Fall wird das Overlay dann nicht gezeigt. Ab Version 2.8.1 werden auch Überträge ins nächste Kalenderjahr berücksichtigt. Bis dahin kann man sich damit behelfen, zwei Einträge zu machen: den ersten gültig bis 31.12., den zweiten ab 1.1. für X Tage.

Als bewegliche Feiertage kann man auswählen:

- Rosenmontag
- Ostersonntag
- 1. bis 4. Advent

Einfaches Beispiel zur Erläuterung der Anzeigeintervalle:

- Temperature display interval = 10
- Icon "Heart" display interval = 1
- Icon "XMas tree" display interval 5

Dann ergibt sich:

- 09:01 Uhr bis 09:04 Uhr: Herz
- 09:05 Uhr: Tannenbaum
- 09:06 Uhr bis 09:09 Uhr: Herz
- 09:10 Uhr: Temperatur
- 09:11 Uhr bis 09:14 Uhr: Herz
- 09:15 Uhr: Tannenbaum

usw. Die Einblendungen geschehen grundsätzlich 30 Sekunden nach der vollen Minute. Gleiche Intervalle sollte man vermeiden, wenn sie ohne Kalenderdatum angegeben sind. Denn dann wird konsequent nur noch das erste der beiden definierten Overlays gezeigt.

Für das nebenstehende Beispiel gilt folgendes:

- Das Icon "Advent1" wird jede Minute ab dem 1. Advent für 7 Tage lang angezeigt.
- ....
- Das Icon "Advent4" wird jede Minute ab dem 4. Advent für 7 Tage lang angezeigt.
- Das Icon "Xmas Tree" wird jede Minute ab Heiligabend bis zum 2. Weihnachtstag angezeigt.
- Das Icon "Fireworks" wird zu Silvester jede Minute angezeigt.
- Der Ticker "Happy Birthday" wird jede Minute am 02.02. eines jeden Jahres angezeigt - ein Tag lang.
- Trifft keine der obigen Kalenderdaten zu, wird jede Minute das aktuelle Datum eingeblendet.
- Das Wetter-Icon wird jede 2. Minute eingeblendet und hat damit jede zweite Minute eine höhere Priorität als alle vorangehenden Overlays.
- Der Wetterbericht als Lauftext wird jede 5. Minute eingeblendet und hat dann eine höhere Priorität als alle vorher aufgeführten Overlays.

Speziell für das Jahr 2017 muss man hier noch anmerken, dass Heiligabend und der 4. Advent auf denselben Tag fallen. Hier hat dann das zuerst genannte Overlay Vorrang. Im obigen Beispiel ist das also die Adventsanzeige. Der Tannenbaum erscheint also speziell im Jahr 2017 erst am 1. Weihnachachtstag - jedenfalls, wenn man ebenso die obige Reihenfolge wählt.

<img src="images/Wordclock24h-Web-Overlays.png" alt="Web-Interface: Overlays" width="400"><br><em>Web-Interface: Overlays</em>

### Animations

Animationen werden immer dann ausgeführt, wenn sich die Anzeige ändert, zum Beispiel bei einem Uhrzeitwechsel. Hier kann man sich die gewünschte Animation aussuchen und auch die dazugehörige Geschwindigkeit eingestellt werden.

Folgende Animationen sind verfügbar:

- None - Keine Animation
- Fade - Langsames Überblenden der Buchstaben
- Roll - Rollen der Wörter von links/rechts/oben/unten
- Explode - Die Wörter wandern schnell vom Mittelpunkt sternförmig auf ihren Platz
- Snake - Eine Schlange "frisst" die zuletzt angezeigten Wörter weg
- Teletype - Die Wörter werden in "Schreibmaschinen-Geschwindigkeit" ausgegeben
- Cube - Ein Rahmen "fällt" von außen nach innen, um die Anzeige zu löschen
- Matrix - Matrix-Animation aus dem gleichnamigen Film - in der aktuellen Anzeigefarbe
- GreenMatrix - Matrix-Animation aus dem gleichnamigen Film - in der Farbe grün, also unabhängig von der aktuellen Anzeigefarbe
- Drop - Buchstaben alter Wörter fallen aus der Anzeige, Buchstaben neuer Wörter fallen von oben in die Anzeige hinein
- Squeeze - Die Wörter werden einmal kurz "gequetscht"
- Flicker - Die Wörter "flackern", danach erscheint die neue Anzeige

Außerdem gibt es:

- Sparkle - Die Buchstaben verlöschen und erscheinen einzeln in zufälliger Reihenfolge, neue blitzen weiß auf
- Wipe - Ein heller Balken läuft waagrecht, senkrecht oder diagonal über die Anzeige, dahinter steht die neue Zeit
- Implode - Die alten Wörter stürzen zur Mitte, die neuen kommen von außen
- Ripple - Ein Ring breitet sich von der Mitte aus und wechselt dabei die Wörter
- Morph - Die Leuchtpunkte wandern von den alten zu den neuen Buchstaben
- Firework - Eine Rakete steigt auf, zerplatzt, und die Funken werden zu den neuen Wörtern

Eine Besonderheit ist die Animation "Random". Hier wird mit Hilfe eines Zufallsgenerators jedes Mal eine andere Animation ausgewählt. Deklariert man eine Animation als Favoriten, dann wird diese von der Zufallsanimation "Random" genutzt. Anderenfalls wird sie von "Random" ignoriert.

Die Geschwindigkeit kann man in 15 Stufen einstellen. Bei Klick auf die Schaltfläche "Default" wird die Geschwindigkeit auf einen sinnvollen Standardwert gesetzt.

Als zusätzliche Farbanimation kann noch "Rainbow" ausgewählt und konfiguriert werden. Dann wechselt das Display fließend die Farben der LEDs.

Dazu kommen diese Farbanimationen. Bei allen bestimmt die eingestellte Farbe und Helligkeit, wie hell die LEDs leuchten:

- WordColors - Jedes Wort hat eine eigene Farbe
- Gradient - Ein Regenbogenverlauf wandert über die Anzeige
- Harlequin - Jeder Buchstabe hat eine eigene Farbe
- Breathing - Die eingestellte Farbe wird langsam heller und dunkler

Bei "WordColors" und "Harlequin" stehen die Farben bei "Deceleration" 0 still, bei höheren Werten wechseln sie.

<img src="images/Wordclock24h-Web-Animations.png" alt="Web-Interface: Einstellungen der Animationen" width="400"><br><em>Web-Interface: Einstellungen der Animationen</em>

### Ambilight

Hier kann eine separate Animation für das Ambilight eingestellt werden.

Bei dem Ambilight-Modus "Clock" werden 20, 30 oder 60 Ambilight-LEDs als umlaufende Sekundenanzeige verwendet. Mit "#LEDs" kann man einstellen, wie viele Ambilight-LEDs sich im "Kreis" befinden. Sinnvoll sind hier 20, 30 oder 60. Ausserdem lässt sich mit "Offset of second = 0" diejenige LED einstellen, die mittig oben als Sekunde 0 angebracht ist.

Beispiel: Beginnt das Ambilight mit 60 LEDs links unten und ist im Uhrzeigersinn angebracht, dann wäre die LED mit Sekunde 0 die Nr. 22. Diese Zahl ist dann hier einzutragen.

Der Ambilight-Modus "Clock2" entspricht dem Modus "Clock". Jedoch wird hier ein zu-/abnehmender Vollkreis dargestellt.

Bei dem Ambilight-Modus "Rainbow" durchlaufen die Ambilight-LEDs langsam (über mehrere Minuten hinweg) alle Farben des Regenbogens. Dieser läuft unabhängig von der Farbanimation "Rainbow" des Displays.

Außerdem gibt es diese Ambilight-Modi. "#LEDs" gibt an, wie viele LEDs dabei verwendet werden:

- Comet - Ein Lichtpunkt mit Schweif läuft um die Uhr
- Fireplace - Flackerndes Kaminfeuer in Orange und Rot
- MinuteBar - Der Ring füllt sich im Lauf der Stunde

Ist auf der Display-Webseite eingestellt, dass die Ambilight-Farben nicht synchronisiert werden sollen, dann kann man hier auch unabhängig von dem Display eine eigene Helligkeit und einen anderen RGB-Wert wählen.

<img src="images/Wordclock24h-Web-Ambilight.png" alt="Web-Interface: Ambilight" width="400"><br><em>Web-Interface: Ambilight</em>

### Timers

Mit bis zu acht Timern kann man einstellen, wann die Uhr aus- bzw. eingeschaltet werden soll. Die Einstellung kann in Abhängigkeit der Wochentage eingestellt werden.

Im Beispiel rechts wird in der Woche abends die Uhr um 22:30 Uhr abgeschaltet. Eingeschaltet wird dann morgens wieder um 07:00 Uhr. Nach dem Frühstück wird die Uhr dann um 08:00 Uhr wieder abgeschaltet, um dann abends um 17:00 Uhr wieder eingeschaltet zu werden.

Am Wochenende sieht das dann anders aus: Hier ist die Uhr abends länger eingeschaltet, nämlich bis 23:30 Uhr. Morgens geht es erst dann um 09:00 Uhr wieder weiter.

Abhängigkeiten Display-Timer und Ambilight-Timer:

| **Ereignis** | **Display** | **Ambilight** |
|---|---|---|
| Display Timer off | off | off |
| Display Timer on | on | --- |
| Ambi    Timer off | --- | off |
| Ambi    Timer on | --- | on |

Es gilt daher die Sonderregel: Wenn der Timer das Display ausschalten soll, wird beides ausgeschaltet.

Alle anderen Ereignisse sind unabhängig voneinander. Wenn man das Ambilight gesondert ausschalten will, sollte man den Ambi-Timer verwenden. So ist jedenfalls gewährleistet, dass das Ambilight nicht versehentlich die ganze Nacht brennt.

Siehe auch: [Ambilight Timers](#ambilight-timers)

<img src="images/Wordclock24h-Web-Timers.png" alt="Web-Interface: Timer" width="400"><br><em>Web-Interface: Timer</em>

### Ambilight Timers

Hier können Timer speziell für das Ambilight eingestellt werden, um zum Beispiel nachts das Ambilight separat abzuschalten. Umschaltzeiten, während die Uhr selbst abgeschaltet ist, werden ignoriert. Sonst gelten dieselben Bemerkungen wie im vorangehenden Kapitel.

Abhängigkeiten Display-Timer und Ambilight-Timer:

| **Ereignis** | **Display** | **Ambilight** |
|---|---|---|
| Display Timer off | off | off |
| Display Timer on | on | --- |
| Ambi    Timer off | --- | off |
| Ambi    Timer on | --- | on |

Es gilt daher die Sonderregel: Wenn der Timer das Display ausschalten soll, wird das Ambilight ebenso ausgeschaltet.

Siehe auch: [Timers](#timers)

<img src="images/Wordclock24h-Web-Ambilight-Timers.png" alt="Web-Interface: Ambilight Timer" width="400"><br><em>Web-Interface: Ambilight Timer</em>

### DFPlayer

Hier können MP3-Tracks konfiguriert werden, die zu bestimmten Zeiten oder Ereignissen von einem Mini-DFPlayer abgespielt werden.

Auf der SD-Card (FAT16 oder FAT32-Dateisystem, max. 32GB microSD(HC)-Card) müssen 3 Unterverzeichnisse angelegt werden:

- Ordner "01" - Bell-Mode: Hier werden MP3-Dateien abgelegt, die zu jeder vollen Stunde oder auch Viertelstunde abgespielt werden sollen.
- Ordner "02" - Speak-Mode: Hier können MP3-Dateien abgelegt werden, welche die auf der Uhr angezeigten Wörter "vorlesen".
- Ordner "03" - Alarm: Die hier gespeicherten MP3-Dateien werden zu den eingetragenen Weckzeiten abgespielt.

**Ordner "01"**

"Bell Mode"

- 000.mp3 - wird um 00:00 Uhr (Mitternacht) abgespielt
- 001.mp3 - wird um 01:00 und 13:00 Uhr abgespielt
- 002.mp3 - wird um 02:00 und 14:00 Uhr abgespielt
- ...
- 012.mp3 - wird um 12:00 Uhr mittags abgespielt
- 013.mp3 - wird jede Stunde um xx:15 Uhr abgespielt, falls xx:15 aktiviert wurde
- 014.mp3 - wird jede Stunde um xx:30 Uhr abgespielt, falls xx:30 aktiviert wurde
- 015.mp3 - wird jede Stunde um xx:45 Uhr abgespielt, falls xx:45 aktiviert wurde

Beispielsweise können das Aufnahmen von BigBen oder auch Zeitansagen sein.

Zu den angegebenen Ruhezeiten (von Silence Start bis Silence Stop, im Beispiel von 22:01 Uhr bis 7:00 Uhr) wird das Abspielen der MP3-Dateien unterdrückt.

**Ordner "02"**

"Speak Mode"

Ist der Speak Mode aktiviert, werden die Wörter auf dem Display einzeln vorgelesen. Wie oft, wird mit dem "Speak Cycle" eingestellt, z.B. 1 = jede Minute, 5 = alle 5 Minuten. Je nachdem, welche "Sprache" man für das Display eingestellt hat, wird dann auch die Uhrzeit vorgelesen - also z.B. "Es ist dreiviertel neun" (Ossi-Modus) vs. "Es ist viertel vor neun" (Wessi-Modus).

Dafür muss jedes mögliche Wort auf dem Display als MP3-Datei vorhanden sein.

Hier die Tabelle für die WC24h und WC12h:

| **Datei** | **Wort WC24h** | **Wort WC12h** |
|---|---|---|
| 001.mp3 | ES | ES |
| 002.mp3 | IT | IST |
| 003.mp3 | IST | FUENF |
| 004.mp3 | IS | ZEHN |
| 005.mp3 | VIERTEL | ZWANZIG |
| 006.mp3 | EIN | DREI |
| 007.mp3 | EINS | VIER |
| 008.mp3 | IN | VIERTEL |
| 009.mp3 | DREI | DREIVIERTEL |
| 010.mp3 | EIN | NACH |
| 011.mp3 | EINE | VOR |
| 012.mp3 | EINER | HALB |
| 013.mp3 | SECH | ZWOELF |
| 014.mp3 | SECHS | ZWEI |
| 015.mp3 | SIEB | EIN |
| 016.mp3 | SIEBEN | EINS |
| 017.mp3 | ELF | SIEBEN |
| 018.mp3 | FUENF | DREI |
| 019.mp3 | NEUN | FUENF |
| 020.mp3 | VIER | ELF |
| 021.mp3 | ACHT | NEUN |
| 022.mp3 | NULL | VIER |
| 023.mp3 | ZWEI | ACHT |
| 024.mp3 | ZWOELF | ZEHN |
| 025.mp3 | ZEHN | SECHS |
| 026.mp3 | UND | UHR |
| 027.mp3 | ZWANZIG |   |
| 028.mp3 | VIERZIG |   |
| 029.mp3 | DREISSIG |   |
| 030.mp3 | FUENFZIG |   |
| 031.mp3 | UHR |   |
| 032.mp3 | MINUTE |   |
| 033.mp3 | MINUTEN |   |
| 034.mp3 | VOR |   |
| 035.mp3 | UND |   |
| 036.mp3 | NACH |   |
| 037.mp3 | EIN |   |
| 038.mp3 | DREIVIERTEL |   |
| 039.mp3 | VIERTEL |   |
| 040.mp3 | HALB |   |
| 041.mp3 | SIEB |   |
| 042.mp3 | SIEBEN |   |
| 043.mp3 | NEUN |   |
| 044.mp3 | NULL |   |
| 045.mp3 | ZWEI |   |
| 046.mp3 | EIN |   |
| 047.mp3 | EINE |   |
| 048.mp3 | FUENF |   |
| 049.mp3 | SECH |   |
| 050.mp3 | SECHS |   |
| 051.mp3 | ACHT |   |
| 052.mp3 | VIER |   |
| 053.mp3 | DREI |   |
| 054.mp3 | EIN |   |
| 055.mp3 | EINS |   |
| 056.mp3 | UND |   |
| 057.mp3 | ELF |   |
| 058.mp3 | ZEHN |   |
| 059.mp3 | ZWANZIG |   |
| 060.mp3 | GRAD |   |
| 061.mp3 | DREISSIG |   |
| 062.mp3 | VIERZIG |   |
| 063.mp3 | ZWOELF |   |
| 064.mp3 | FUENFZIG |   |
| 065.mp3 | MINUTE |   |
| 066.mp3 | MINUTEN |   |
| 067.mp3 | UHR |   |
| 068.mp3 | FRUEH |   |
| 069.mp3 | VOR |   |
| 070.mp3 | ABENDS |   |
| 071.mp3 | MITTERNACHT |   |
| 072.mp3 | NACH |   |
| 073.mp3 | NACHTS |   |
| 074.mp3 | MORGENS |   |
| 075.mp3 | WARM |   |
| 076.mp3 | MITTAGS |   |

**Beispiel-Dateien** für das Verzeichnis 02 - sowohl für WC12h als auch WC24h: **[WordClock24-mp3.zip](https://www.mikrocontroller.net/wikifiles/e/ed/WordClock24-mp3.zip)**.

Der jeweils gewünschte Ordner muss auf die SD-Karte kopiert und dann das Verzeichnis 02-WC12h bzw. 02-WC24h in 02 umbenannt werden. Die MP3-Dateien wurden mit dem Programm **[Balabolka](http://www.cross-plus-a.com/de/balabolka.htm)** erzeugt.

(Kleiner Fehler im Ordner für die WC24: Datei 60.mp3 muss in 060.mp3 umbenannt werden).

Auch hier gilt: Zu den angegebenen Ruhezeiten (von Silence Start bis Silence Stop) wird das Abspielen der MP3-Dateien unterdrückt.

**Ordner "03"**

"Wecker"

Unabhängig von den oben angegebenen Modi und Ruhezeiten können bis zu acht Alarm-Zeiten (Wecker) eingestellt werden.

Dabei wird die auf der Webseite in der aufgeführten Tabelle angegebene MP3-Datei abgespielt. Im nebenstehenden Beispiel wird die Datei 001.mp3 im Verzeichnis 03 Montags bis Freitags morgens um 06:30 Uhr abgespielt. Die darüber angegebenen Ruhezeiten spielen hier ausnahmsweise **keine Rolle**.

Als letztes kann hier noch ein Track per Klick abgespielt werden. Auszuwählen sind hier das Unterverzeichnis, also z.B. "03" und die Tracknummer, z.B. "4" zum Abspielen von "004.mp3".

<img src="images/Wordclock24h-Web-DFPlayer.png" alt="Web-Interface: DFPlayer" width="400"><br><em>Web-Interface: DFPlayer</em>

### SPIFFS

Hier werden Kenndaten zum SPIFFS-Dateisystem des ESP8266 ausgegeben. Dies ist ein virtuelles Dateisystem im Flash des ESP8266.

Ab Version 2.9.0 müssen die Anzeige-Tabellen in das SPIFFS des ESP8266 geladen werden. Solange diese nicht geladen werden, leuchten die Minuten-LEDs bzw. die Status-LED blau und es wird nichts auf dem Display angezeigt.

**Wird die nebenstehende Dateisystem-Parameter-Übersicht im Bild rechts nicht gezeigt, muss das SPIFFS über die Schaltfläche "Format ESP8266 SPIFFS" zunächst formatiert werden.**

**Wichtig**: Es muss **genau eine** der folgenden Dateien in das SPIFFS des ESP8266 geladen werden.

Verfügbar sind

für WC12h:

```text
 wc12h-tables-de.txt   - Deutsches Layout
 wc12h-tables-de2.txt  - Deutsches Layout Variante 2 (Neu!)
 wc12h-tables-ch1.txt  - Schweizer Layout Variante 1
 wc12h-tables-ch2.txt  - Schweizer Layout Variante 2
 wc12h-tables-en1.txt  - Englisches Layout Variante 1
 wc12h-tables-en2.txt  - Englisches Layout Variante 2
 wc12h-tables-es.txt   - Spanisches Layout (Neu!)
 wc12h-tables-fr.txt   - Französisches Layout
 wc12h-tables-se.txt   - Schwedisches Layout
```

für WC24h:

```text
 wc24h-tables-de.txt   - Deutsches Layout 16x18
 wc24h-tables-de2.txt  - Deutsches Layout 15x15 (Neu!)
```

Die Layouts sind im Kapitel **[Layouts](README-Anhang.md#layouts)** einzeln aufgeführt.

Die gewünschte Datei kann entweder vom Update-Server herunter- oder vom lokalen PC aus hochgeladen werden.

Zum Einblenden von Icons und Wetter-Icons müssen zwei Dateien im SPIFFS des ESP8266 installiert werden:

**WordClock24h**:

- wc24h-icon.txt
- wc24h-weather.txt

**WordClock12h**:

- wc12h-icon.txt
- wc12h-weather.txt

Diese kann man entweder durch einfachen Download vom Update-Server installieren oder durch einen Upload vom lokalen PC. Die Icons können mit einem Text-Editor selbst geändert und erweitert werden. In diesem Fall muss man dann den Upload vom lokalen PC wählen.

Die Dokumentation des Formats der ICON-Dateien folgt demnächst.

<img src="images/Wordclock24h-Web-SPIFFS.png" alt="Web-Interface: SPIFFS" width="400"><br><em>Web-Interface: SPIFFS</em>

### Update

Updates für den ESP8266 als auch für den STM32 können über das WLAN eingespielt werden. Dazu ist eine Internet-Verbindung notwendig. Für OTA-Updates ("Over The Air") ist zwingend ein ESP8266 ESP-12F notwendig. **Mit den bisher eingesetzten ESP-01 kann kein OTA-Update eingespielt werden.** Jedoch können alte Shields mit ESP-01 auf ESP-12F umgebaut werden: [Umbau von ESP-01 auf ESP-12F](README-STM32.md#umbau-von-esp-01-auf-esp-12f)

Es wird jeweils die benutzte und die verfügbare Firmware-Version angezeigt. Sind diese gleich, ist ein Update nicht notwendig.

**Neu**: Durch Klick auf die Schaltfläche "Format ESP8266 SPIFFS" kann der Flash-Speicherbereich, wo der ESP8266 die Update-Images sowohl für ESP8266 als auch für STM32 ablegt, neu formatiert werden. Das kann dann notwendig werden, wenn die Images nur unvollständig heruntergeladen werden.

Wenn sowohl die ESP- als auch die STM32-Firmware abweichen, sollte immer zunächst der ESP8266 aktualisiert werden und danach der STM32. Durch Klick auf die Schaltfläche "Update ESP Firmware" wird das Update gestartet. Dieses dauert ca. 30 Sekunden.

Anschließend kann der STM32 aktualisiert werden. Dazu muss zunächst die richtige Firmware-Variante (HEX-Datei) ausgewählt werden. Welche WordClock STM32 Firmware für die jeweilige Hardware zu verwenden ist, ist hier erklärt: [WordClock-Varianten](README-STM32.md#wordclock-varianten). Ab installierter Version 2.6.0 ermittelt die Software selbst anhand der Hardware-Konfiguration den Namen der passenden HEX-Datei und schlägt diesen dann automatisch vor.

Durch Klick auf die Schaltfläche "Flash STM32" wird der STM32 zunächst in den Bootloader-Modus gebracht, danach wird er neu programmiert. Der STM32 verbleibt solange im Bootloader-Modus, bis die Schaltfläche "Reset STM32" betätigt wird.

**Fehler beim OTA Update:** In Einzelfällen kam es beim OTA Update zu einem Fehler, der auf ein Problem mit dem im ESP enthaltenen Dateisystem hinweist. Dieses Dateisystem wird normalerweise beim Flash der Software in das ESP Modul automatisch erstellt und kann dann z.B. als Zwischenspeicher für OTA Updates von ESP und STM32 genutzt werden. Taucht im OTA-Log ein Fehler wie z.B. **error: cannot open file** auf, dann hilft es ggf. die Software mit einem anderen Programm in das ESP Modul zu schreiben oder das vorhandene Programm in einer aktuelleren Version zu testen. **Alternativ dazu kann man den Flashspeicherbereich des ESP8266 durch Betätigen der Schaltfläche "Format ESP8266 SPIFFS" auf der Seite "SPIFFS" neu formatieren und das OTA-Update anschließend neu durchführen.**

Sollte die aktuelle Version der ESP8266 Flash Download Tools (http://espressif.com/en/support/download/other-tools) Probleme bereiten, könnte man z.B. den NodeMCU Flasher (https://github.com/nodemcu/nodemcu-flasher) testen. Dort einfach unter "Config" das .BIN File laden und dann im Reiter "Operation" den entsprechenden COM Port auswählen und auf "Flash" klicken.

**WICHTIG: Beim BluePill darf während des OTA-Updates der STM32-Firmware KEIN USB-UART-Adapter, welcher sonst zum Logging benutzt werden kann, angeschlossen sein!**

<img src="images/Wordclock24h-Web-Update.png" alt="Web-Interface: Update" width="400"><br><em>Web-Interface: Update</em><br>
 <img src="images/Wordclock24h-Web-Update-Flash-STM32.png" alt="Web-Interface: Update STM32" width="400"><br><em>Web-Interface: Update STM32</em>

### Local Update

Während das normale Update über einen Host im Internet durchgeführt wird, kann man über das lokale Update den STM32 vom lokalen PC aus flashen. Das lokale Flashen des ESP8266 ist noch nicht möglich, ist aber für ein späteres Release geplant. Sonst gelten dieselben Bemerkungen wie zum vorhergehenden Kapitel "Update".

**Auch hier gilt: Beim BluePill darf während des OTA-Updates der STM32-Firmware KEIN USB-UART-Adapter, welcher sonst zum Logging benutzt werden kann, angeschlossen sein!**

<img src="images/Wordclock24h-Web-Local-Update.png" alt="Web-Interface: Local Update" width="400"><br><em>Web-Interface: Local Update</em>

---

## Timeserver

Der Timeserver muss ein RFC 958 konformer NTP-Server sein. Voreingestellt ist ntp3.ptb.de (192.53.103.103). Alternative Timeserver sind zum Beispiel ntp1.ptb.de (192.53.103.108), ntp2.ptb.de (192.53.103.104) oder time.nist.gov (216.229.0.179).

Eine Liste von europäischen Timeservern findet man u.a. hier: http://www.pool.ntp.org/zone/europe

Den Timeserver konfiguriert man folgendermaßen:

Im Browser gibt man als URL die ausgegebene IP-Adresse ein, also z.B. http://192.168.10.1/ . Anschließend wählt man den Menüpunkt "Network" an und gibt in der entsprechenden Zeile die IP-Adresse des Wunsch-Timeservers ein und bestätigt mit "Save". Nun wird zunächst geprüft, ob der Timeserver das NTP-Protokoll unterstützt.

Die aktuelle Uhrzeit wird alle 3800 Sekunden vom Timeserver geholt. Im [Web-Interface](#web-interface) kann man die Übertragung auch jederzeit per Mausklick starten. Das funktioniert auch mit einer angelernten IR-Fernbedienung.

### Zeitzone

Im [Web-Interface](#web-interface) Menüpunkt "Network" auswählen, in der Zeile "Timezone" die Abweichung von GMT eingeben. Für die mitteleuropäische Zeitzone wäre das einfach eine 1. Dies entspricht dann GMT+1. Bei einer negativen Abweichung wie GMT-1 muss dann entsprechend -1 eingegeben werden.

---

## IR-Fernbedienung

In den ersten 3 Sekunden leuchtet die Status-LED mit der Farbe Weiß, um zu signalisieren, dass nun eine IR-Fernbedienung angelernt werden kann. Wird währenddessen irgendein gültiger IR-Code empfangen, wechselt die Status-LED für eine Sekunde auf rot (FB-Knopf loslassen!) und es wird in die Anlernroutine gesprungen. Wird kein IR-Signal empfangen, startet das Programm wie gewohnt. Die Anlernroutine kann auch über die [Web-Oberfläche](#web-interface) (Menü "Main") gestartet werden.

Man wird nun über eine Laufschrift auf dem LED-Display aufgefordert, folgende FB-Tasten zu drücken:

**Tasten für IR-Fernbedienung**

| **Taste** | **Funktion** | **Laufschrift** |
|---|---|---|
| Power | Anzeige ein/aus | power off/on |
| OK | Speichern der Einstellungen | ok |
| MODE- | Anzeigemodus erniedrigen | decrement display mode |
| MODE+ | Anzeigemodus erhöhen | increment display mode |
| ANIM- | Animation erniedrigen | decrement animation mode |
| ANIM+ | Animation erhöhen | increment animation mode |
| HOUR- | Stunde erniedrigen | decrement hour |
| HOUR+ | Stunde erhöhen | increment hour |
| MIN- | Minute erniedrigen | decrement minute |
| MIN+ | Minute erhöhen | increment minute |
| RED- | Helligkeit der Farbe Rot erniedrigen | decrement red brightness |
| RED+ | Helligkeit der Farbe Rot erhöhen | increment red brightness |
| GREEN- | Helligkeit der Farbe Grün erniedrigen | decrement green brightness |
| GREEN+ | Helligkeit der Farbe Grün erhöhen | increment green brightness |
| BLUE- | Helligkeit der Farbe Blau erniedrigen | decrement blue brightness |
| BLUE+ | Helligkeit der Farbe Blau erhöhen | increment blue brightness |
| BRIGHT- | Grundhelligkeit erniedrigen | decrement global brightness |
| BRIGHT+ | Grundhelligkeit erhöhen | increment global brightness |
| AUTO+ | Automatische Helligkeitsregelung ein/aus | toggle auto brightness |
| TEMP | Anzeige der Temperatur für 5 Sekunden | get temperature |

Sind die FB-Tasten angelernt, kann man die Uhrzeit, den Anzeigemodus und auch die Farben mittels IR-Fernbedienung einstellen.

Es sind nur die gebräuchlichsten IR-Protokolle aktiviert, nämlich:

- SIRCS (Sony)
- NEC (Viele Hersteller, sehr verbreitet)
- SAMSUNG
- MATSUSHITA
- KASEIKYO

[IRMP](https://www.mikrocontroller.net/articles/IRMP) "versteht" jedoch bis zu 40 Protokolle. Braucht man weitere - wie RC5 oder RC6 - kann man sie in irmp/irmp-config.h freischalten. Bei Problemen empfiehlt sich die Lektüre des [IRMP](https://www.mikrocontroller.net/articles/IRMP)-Artikels.

Eine passende Fernbedienung gibt es bei * [DX](http://www.dealextreme.com/p/24-key-wireless-infrared-ir-remote-controller-for-rgb-led-light-bulb-1-cr2025-47019) *.

Passend beschriftet werden kann die Fernbedienung mit einem der folgenden Labels <br>
[Fernbedienung Folie ZW.pdf](https://www.mikrocontroller.net/wikifiles/f/fa/Fernbedienung_Folie_ZW.pdf) <br>
[Fernbedienung Folie ZW2.pdf](https://www.mikrocontroller.net/wikifiles/c/ca/Fernbedienung_Folie_ZW2.pdf) <br>
(sie unterscheiden sich in der Anordnung des Power- und Save-Knopfes). Einfach auf eine selbstklebende Folie drucken, ausschneiden und aufkleben. Die unterste Reihe ist für weitere zusätzliche Optionen (z.B. Ambilight, usw.) noch offen.

Soll nur das Display an- und ausgeschaltet werden, können Einkanal-IR-Fernbedienungen eingesetzt werden.

Beispiele für geeignete Fernbedienungen sind:

FB1 verwendet den NEC Code und kann mit der aktuellen Software angelernt werden.

<img src="images/FB1.jpg" alt="FB1" width="100"><br><em>FB1</em>

FB2 verwendet den Nikon Code, dessen Aktivierung geplant ist.

<img src="images/FB2.jpg" alt="FB2" width="100"><br><em>FB2</em>

Zum Anlernen wird die Taste so oft gedrückt, bis am Ende der Anlernroutine „Thank you“ als Laufschrift erscheint.

Die Zweikanal-Fernbedienung (FB3, Sony Code) kann mit der aktuellen Software angelernt werden.<br> Auf die zweite Taste kann z. B. „get temperature“ gelegt werden.

<img src="images/FB3.jpg" alt="FB3" width="100"><br><em>FB3</em>

Bezugsquellen:
<br>[FB1](https://www.aliexpress.com/item/1-key-IR-38K-Remote-Control-Wireless-Controller-Transmission-Distance-8-meters-UDP6122-For-Device/32762489624.html)
<br>[FB2](https://www.ebay.de/sch/i.html?_from=R40&_sacat=0&_nkw=ir+remote+control+sony+alpha&LH_PrefLoc=2&_sop=15)
<br>[FB3](https://www.ebay.de/sch/Kamera-Fotozubehor/15200/i.html?_from=R40&_nkw=nikon+ml-l3&LH_PrefLoc=2&_sop=15)

---

## Android App

Ist ein [ESP8266](README-STM32.md#esp8266)-Modul angeschlossen und korrekt konfiguriert, kann die Uhr per [Android App](#android-app) ferngesteuert werden.

Momentan können folgende Einstellungen vorgenommen werden:

- Ein-/Ausschalten der Uhr
- Manuelles Stellen von Datum/Uhrzeit über Menü -> Synchronisieren
- Anzeige der WordClock-Temperatur
- Einstellen der Farben (**Neu**: nun auch RGBW)
- Manuelle Einstellung einer Grundhelligkeit
- Automatische Helligkeitsregelung per [LDR](README.md#ldr) ein/aus
- Einstellung des Anzeigemodus
- Einstellung der Farbanimation, z.B. "Rainbow" (**Neu**)
- Einstellung der Animation (Überblenden, Rollen, Explosion etc.)

Es können bis zu 4 Profile konfiguriert und damit auch bis zu 4 unterschiedliche WordClocks gesteuert werden. Den Wechsel der Profile nimmt man mit der Schaltfläche "Laden" vor, das Speichern der Profile mit dem Button "Speichern".

Bevor man mit der App Daten senden kann, muss man die IP-Adresse, die das [ESP8266](README-STM32.md#esp8266)-Modul bekommen hat, in der App einstellen. Dies geht über den Menü-Eintrag "Einstellungen". Bei älteren Android-Versionen ist dafür zunächst die spezielle Menü-Taste zu drücken, bei neueren Android-Versionen geht das auch über die Menüschaltfläche mit den drei übereinanderliegenden Punkten - siehe Bild rechts oben. Die IP-Adresse wird dann dem aktuell ausgewählten Profil zugeordnet.

Unter den Menüpunkten findet man nun auch die Einträge "Tetris" und "Snake". Damit wird eine Art "Gamepad" eingeblendet, mit dem man auf der Uhr WCtris - einen Tetris-Clone - bzw. den Spiele-Klassiker Snake spielen kann. Viel Spaß!

<img src="images/Wc24h-Android.png" alt="WC24h Android App" width="400"><br><em>WC24h Android App</em>
