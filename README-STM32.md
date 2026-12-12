# WordClock – STM32-/ESP8266-Variante

**English version:** This documentation is also available in English: [README-STM32-eng.md](README-STM32-eng.md)

[Zurück zur Übersicht](README.md)

## Inhalt

- [Software für STM32-Boards](#software-für-stm32-boards)
  - [WordClock-Varianten](#wordclock-varianten)
  - [Software für Windows](#software-für-windows)
  - [WordClock-Quellcode selbst übersetzen](#wordclock-quellcode-selbst-übersetzen)
- [Hardware](#hardware)
  - [STM32F103C8T6 BluePill](#stm32f103c8t6-bluepill)
  - [STM32F401CC BlackPill und_STM32F411CE BlackPill](#stm32f401cc-blackpill-und_stm32f411ce-blackpill)
  - [STM32F401RE Nucleo und STM32F411RE Nucleo](#stm32f401re-nucleo-und-stm32f411re-nucleo)
  - [STM32F4x1 BlackPill Board](#stm32f4x1-blackpill-board)
  - [ESP8266](#esp8266)
  - [User-Taste](#user-taste)
  - [WPS-Taste](#wps-taste)
  - [RTC und EEPROM](#rtc-und-eeprom)
  - [AMS1117-3,3V-Spannungsregler-Modul](#ams1117-33v-spannungsregler-modul)
  - [Anschluss USB-UART-Adapter](#anschluss-usb-uart-adapter)
  - [Anschlusstabelle](#anschlusstabelle)
  - [Teileliste für WC12h oder WC24h und Bezugsquellen](#teileliste-für-wc12h-oder-wc24h-und-bezugsquellen)
- [Start](#start)
  - [Ablauf](#ablauf)
  - [Flashen des STM32 MiniDevBoards](#flashen-des-stm32-minidevboards)
  - [Logging](#logging)
  - [Flash des WLAN-Moduls](#flash-des-wlan-moduls)
- [FAQ](#faq)
  - [OTA](#ota)
- [Shields für STM32 MiniDev und Nucleo Board](#shields-für-stm32-minidev-und-nucleo-board)
  - [Shield für STM32 MiniDevBoard](#shield-für-stm32-minidevboard)
  - [Shield für STM32F411 Nucleo Board](#shield-für-stm32f411-nucleo-board)
- [Historie der Hardware-Versionen](#historie-der-hardware-versionen)
  - [Shield für STM32 MiniDevBoard (ältere Versionen)](#shield-für-stm32-minidevboard-ältere-versionen)
  - [Shield für STM32 Nucleo-Board (ältere Versionen)](#shield-für-stm32-nucleo-board-ältere-versionen)
- [Anschluss ESP8266 ESP-01](#anschluss-esp8266-esp-01)
- [Umbau von ESP-01 auf ESP-12F](#umbau-von-esp-01-auf-esp-12f)

---

## Software für STM32-Boards

### WordClock-Varianten

Es werden folgende Hardware-Varianten unterstützt:

- Uhrenanzeige WC24h und WC12h
- Mikrocontroller: STM32F103 (Mini-Development Board aka BluePill), STM32F401 (Nucleo und BlackPill) und STM32F411 (Nucleo und BlackPill)
- LED-Streifen: WS2812-GRB, WS2812-RGB, SK6812-RGB, SK6812-RGBW und APA102

Für jede dieser Kombinationen gibt es eine spezielle Hex-Datei zum Flashen des STM32. Der Dateiname setzt sich aus den oben genannten drei Teilen zusammen.

#### 1. Teil - WordClock

- wc12h - WordClock 12H
- wc24h - WordClock 24H

#### 2. Teil - Mikrocontroller Board

- stm32f103 für STM32F103 BluePill
- stm32f401 für STM32F401 Nucleo
- stm32f411 für STM32F411 Nucleo
- stm32f401cc-8 für STM32F401CC BlackPill mit 8MHz Quarz
- stm32f401cc-25 für STM32F401CC BlackPill mit 25MHz Quarz
- stm32f411ce-8 für STM32F411CE BlackPill mit 8MHz Quarz
- stm32f411ce-25 für STM32F411CE BlackPill mit 25MHz Quarz

#### 3. Teil - LEDs

- ws2812-grb für WS2812 in der Farbreihenfolge GRB (Standard)
- ws2812-rgb für WS2812 in der Farbreihenfolge RGB
- sk6812-rgb für SK6812 in der Farbreihenfolge RGB
- sk6812-rgbw für SK6812 in der Farbreihenfolge RGBW
- apa102 für APA102 LEDs

Damit ergeben sich folgende Dateinamen:

**Firmware Varianten**

| **Controller** | **Dateiname** | **Eigenschaften** |
|---|---|---|
| **WordClock12h STM32F103 BluePill** |   |   |
|   | wc12h-stm32f103-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc12h-stm32f103-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc12h-stm32f103-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc12h-stm32f103-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc12h-stm32f103-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F401 Nucleo** |   |   |
|   | wc12h-stm32f401-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc12h-stm32f401-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc12h-stm32f401-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc12h-stm32f401-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc12h-stm32f401-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F401 BlackPill 8MHz** |   |   |
|   | wc12h-stm32f401cc-8-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc12h-stm32f401cc-8-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc12h-stm32f401cc-8-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc12h-stm32f401cc-8-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc12h-stm32f401cc-8-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F401 BlackPill 25MHz** |   |   |
|   | wc12h-stm32f401cc-8-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc12h-stm32f401cc-25-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc12h-stm32f401cc-25-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc12h-stm32f401cc-25-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc12h-stm32f401cc-25-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F411 Nucleo** |   |   |
|   | wc12h-stm32f411-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc12h-stm32f411-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc12h-stm32f411-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc12h-stm32f411-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc12h-stm32f411-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F411 BlackPill 8MHz** |   |   |
|   | wc12h-stm32f411ce-8-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc12h-stm32f411ce-8-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc12h-stm32f411ce-8-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc12h-stm32f411ce-8-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc12h-stm32f411ce-8-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F411 BlackPill 25MHz** |   |   |
|   | wc12h-stm32f411ce-8-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc12h-stm32f411ce-25-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc12h-stm32f411ce-25-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc12h-stm32f411ce-25-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc12h-stm32f411ce-25-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F103 BluePill** |   |   |
|   | wc24h-stm32f103-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f103-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f103-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f103-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f103-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F401 Nucleo** |   |   |
|   | wc24h-stm32f401-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f401-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f401-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f401-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f401-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411 Nucleo** |   |   |
|   | wc24h-stm32f411-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f411-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f411-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f411-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f411-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F401 BlackPill 8MHz** |   |   |
|   | wc24h-stm32f401cc-8-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f401cc-8-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f401cc-8-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f401cc-8-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f401cc-8-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F401 BlackPill 25MHz** |   |   |
|   | wc24h-stm32f401cc-25-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f401cc-25-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f401cc-25-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f401cc-25-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f401cc-25-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411** |   |   |
|   | wc24h-stm32f411-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f411-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f411-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f411-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f411-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411 BlackPill 8MHz** |   |   |
|   | wc24h-stm32f411ce-8-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f411ce-8-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f411ce-8-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f411ce-8-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f411ce-8-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411 BlackPill 25MHz** |   |   |
|   | wc24h-stm32f411ce-8-ws2812-grb.hex | WS2812 mit Farb-Reihenfolge GRB (**Standard**) |
|   | wc24h-stm32f411ce-25-ws2812-rgb.hex | WS2812 mit abweichender Farb-Reihenfolge RGB |
|   | wc24h-stm32f411ce-25-sk6812-rgb.hex | SK6812 RGB ohne weiße LED |
|   | wc24h-stm32f411ce-25-sk6812-rgbw.hex | SK6812 RGBW mit zusätzlicher weißer LED |
|   | wc24h-stm32f411ce-25-apa102.hex | APA RGB LEDs |

**Zu beachten: Die normalen WS2812-LED-Streifen benutzen die Farbreihenfolge GRB (Grün-Rot-Blau)!**

### Software für Windows

Die Software zum Flashen des Programms:

- ST-Link/V2 , siehe: http://www.st.com/web/catalog/tools/FM146/CL1984/SC724/SS1677/PF251168

Alternativ kann das **STM32MiniBoard** (nicht Nucleo!) auch über UART geflashed werden. Dann braucht man keinen ST-Link und verwendet folgende Software: http://www.st.com/web/en/catalog/tools/PF257525

Alternativer Link:

http://www2.st.com/content/st_com/en/products/development-tools/software-development-tools/stm32-software-development-tools/stm32-programmers/flasher-stm32.html

Zum Flashen des **STM32MiniBoard** über **UART** muss beim Einschalten des STM Boot0 über einen Jumper auf „1“ gesetzt sein. Bei Verwendung eines ESP8266-ESP12F-WLAN-Moduls ist aber der mittlere Anschluss von Boot0 schon durch eine Drahtverbindung für das OTA-Flashen belegt – deshalb wird für das Flashen ein **ST-Link-Adapter** über die SWD-Schnittstelle des STM32MiniBoard **empfohlen**.

Die Software für das Flashen über UART wird auch zum Aufspielen der ESP8266 Firmware des WLAN-Moduls benötigt.

Möchte man die Sources selber übersetzen:

- EmBitz IDE, siehe https://www.embitz.org/

Möchte man die Debug- und Log-Meldungen als Entwickler oder zur Diagnose verfolgen, braucht man noch

- STM32 Virtual COM Port Driver: http://www.st.com/web/en/catalog/tools/PF257938 für das Nucleo-Board
- oder einen zusätzlichen USB-UART Adapter nebst Treiber für das STM32F103 Mini Development Board
- PuTTY (http://www.chiark.greenend.org.uk/~sgtatham/putty/download.html) oder andere Terminal-Emulation

### WordClock-Quellcode selbst übersetzen

Dieser Vorgang ist nur notwendig, wenn man an den Quellen etwas ändern möchte. Im Normalfall braucht man lediglich eine der oben im [Download](README.md#download)-Kapitel angegebenen Hex-Dateien auszuwählen und diese auf den Prozessor flashen.

Wenn man an dem Programm etwas ändern oder erweitern möchte, dann startet man die zuvor installierte EmBitz-IDE. Aus dem SVN lädt man sich den Tarball (Link siehe Kapitel [Download](README.md#download)) und entpackt diesen unter C:\EmBitzProjects.

Nach dem Entpacken findet man dann im Unterverzeichnis wclock24h die Projekt-Datei **wclock24h.ebp**, um den Quellcode für ein [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo) zu compilieren. In der EmBitz-Ide kann man nun mit **File -> Open** die Projekt-Datei laden.

Möchte man jedoch den Quellcode für das [BluePill](#stm32f103c8t6-bluepill) übersetzen, dann lädt man die Projektdatei **wclock24h-F103.ebp** aus dem Unterverzeichnis **wclock24h-F103**.

Anschließend wählt man in der oberen Zeile in der Mitte das Ziel aus, wofür man den Quellcode übersetzen möchte.

Beim [Nucleo](#stm32f401re-nucleo-und-stm32f411re-nucleo)-Projekt werden folgende Alternativen angeboten:

WC24h:

- WC24h-Nucleo401-Debug
- WC24h-Nucleo401-Release

- WC24h-Nucleo411-Debug
- WC24h-Nucleo411-Release

WC12h:

- WC12h-Nucleo401-Debug
- WC12h-Nucleo401-Release

- WC12h-Nucleo411-Debug
- WC12h-Nucleo411-Release

In der F103-Projektdatei können folgende Varianten ausgewählt werden:

WC24h:

- WC24h-STM32F103-Debug
- WC24h-STM32F103-Release

WC12h:

- WC12h-STM32F103-Debug
- WC12h-STM32F103-Release

Die Debug-Varianten sind lediglich für die Bugsuche im Programm vonnöten. Es empfiehlt sich daher im Normalfall, die entsprechende Release-Variante auszuwählen.

Nach der Auswahl kann man dann unter **Build -> Rebuild all target files** den Übersetzungsvorgang starten. Danach findet man im Unterverzeichnis bin\\Release die dazugehörige Hex-Datei mit dem ST-Link-Programm dann auf dem Ziel geflasht werden kann. Das wars!

---

## Hardware

### STM32F103C8T6 BluePill

**Dieses Board wird nicht mehr empfohlen.**

Leider sind oftmals Fakes im Umlauf, so dass dieses Board nicht mehr empfohlen wird. Stattdessen sollte ein [STM32F4x1 BlackPill](#stm32f401cc-blackpill-und_stm32f411ce-blackpill) verwendet werden.

**Achtung: Das BlackPill-Board ist nicht pinkompatibel mit dem BluePill. Es sind daher speziell an das BlackPill-Board angepasste Shields notwendig.**

Während die [Nucleo-Boards](#stm32f401re-nucleo-und-stm32f411re-nucleo) bereits den "Programmer" ST-Link-V2 zum Programmieren des Flashs on-Board haben, ist dies hier nicht der Fall. Hier muss ein separates ST-Link-V2 zum einmaligen Programmieren verwendet werden. Hat man schon ein [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo) zuhause, kann der darauf befindliche ST-Link verwendet werden. Oder man beschafft sich einen eigenen Programmer. Bei eBay erhält man sie bereits im einstelligen Euro-Bereich, wenn man nach "ST-Link V2" sucht.

Der Vorteil dieses Boards gegenüber dem Nucleo ist der geringe Platzbedarf: Das Board passt zusammen mit dem Shield in die Aussparungen der Zwischenplatte für die WC12h (siehe [Sammelbestellungen](README.md#sammelbestellung-led-stripes-zwischenböden-shields)).

Rechts sind der Anschluss eines ST-Link V2-Clones zum Flashen und die Anschluss-Skizze der WordClock an das [BluePill](#stm32f103c8t6-bluepill) zu sehen.

Bei den Shields ab V3 für das STM32-BluePill Board muss noch eine Drahtbrücke eingelötet werden: Vom STM32 wird der obere Jumper abgezogen und der mittlere Anschluss über eine Drahtbrücke mit dem BOOT0 Pin auf dem Shield verbunden.

<img src="images/STM32F103C8T6.png" alt="STM32F103C8T6 BluePill Board" width="400"><br><em>STM32F103C8T6 BluePill Board</em><br>
<img src="images/STM32F103C8T6_MiniDevBoard_Schematic.png" alt="MiniDevBoard Schaltplan"><br><em>MiniDevBoard Schaltplan</em><br>
<img src="images/STM32F103_MiniBoard_STLink.jpg" alt="Flashen per ST-Link V2-Clone" width="400"><br><em>Flashen per ST-Link V2-Clone</em><br>
<img src="images/WC_MiniDev_Shield_v4_Drahtbruecke.jpg" alt="Drahtbrücke zu BOOT0" width="400"><br><em>Drahtbrücke zu BOOT0</em>

### STM32F401CC BlackPill und_STM32F411CE BlackPill

**Dieses Board wird für zukünftige WordClock-Projekte empfohlen.**

Dies ist ein kleines, platzsparendes Board mit schnellem 32Bit-Mikrocontroller. Der STM32F401 hat 64 KB Flash und 20KB RAM. Bei Aliexpress ist er für ca. 4 EUR zu haben: Einfach dort nach "STM32 BlackPill" suchen. Bei eBay ist er ein wenig teurer.

**Achtung: Das BlackPill-Board ist nicht pinkompatibel mit dem BluePill. Es sind daher speziell an das BlackPill-Board angepasste Shields notwendig.**

Während die [Nucleo-Boards](#stm32f401re-nucleo-und-stm32f411re-nucleo) bereits den "Programmer" ST-Link-V2 zum Programmieren des Flashs on-Board haben, ist dies hier nicht der Fall. Hier muss ein separates ST-Link-V2 zum einmaligen Programmieren verwendet werden. Hat man schon ein [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo) zuhause, kann der darauf befindliche ST-Link verwendet werden. Oder man beschafft sich einen eigenen Programmer. Bei eBay oder Aliexpress erhält man sie bereits im einstelligen Euro-Bereich, wenn man nach "ST-Link V2" sucht.

Der Vorteil dieses Boards gegenüber dem Nucleo ist der geringe Platzbedarf: Das Board passt zusammen mit dem Shield in die Aussparungen der Zwischenplatte für die WC12h (siehe [Sammelbestellungen](README.md#sammelbestellung-led-stripes-zwischenböden-shields)).

Rechts wird demnächst der Anschluss eines ST-Link V2-Clones zum Flashen und die Anschluss-Skizze der WordClock an das [BlackPill](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) zu sehen sein.

Bei den Shields muss noch eine Drahtbrücke eingelötet werden, nämlich von der BOOT0-Taste zum BOOT0-Pin auf dem Shield, siehe Bild rechts. Dafür empfiehlt sich ein möglichst dünner, isolierter Draht.

Hinweis, die Taste "User" welche bisher auf dem Shield war &lt;V.5 ist nun auf dem Blackpill selbst vorhanden (Taste "Key")

<img src="images/BlackPill-Boot0.png" alt="Drahtbrücke zu BOOT0" width="400"><br><em>Drahtbrücke zu BOOT0</em>

### STM32F401RE Nucleo und STM32F411RE Nucleo

Es kann sowohl das 401er als auch das 411er [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo) verwendet werden. Beide werden identisch genutzt.

Damit das Board später für den Einbau nur noch (incl. Shield) 2cm hoch ist, sollte man die überstehenden Enden der Steckerleisten auf der **Unterseite** mit einer Kneifzange kürzen. Die beiden Jumper auf der Unterseite (beim ST-Link-Device-Teil) können dabei auf die Oberseite gesteckt werden.

Es gibt mittlerweile vier verschiedene Revisionen von den Nucleo-Boards:

- "MB1136 C01": Der STM32F4x1 läuft nur mit dem ungenauen internen Oszillator
- "MB1136 C02 bis C04": Der STM32F4x1 erhält seinen 8MHz Takt vom ST-Link-Device

Damit auch das Board mit der Revision "MB1136 C01" zuverlässig im HSE-Modus mit 84MHz läuft, sind folgende Hardware-Änderungen notwendig:

- Lötbrücken SB54 und SB55 entfernen (mit Lötkolben erhitzen und wegschnippen)
- Lötbrücken SB16 und SB50 entfernen (dito)
- R35 und R37 jeweils mit einem Stück Draht oder 0R-Widerstand bestücken
- Quarz X3 (8 MHz) einlöten
- C33 und C34 mit jeweils 22pF bestücken.

C33 und C34 können auch normale THT-Bauteile sein, wenn man die Drähte vorher kürzt. Ich habe sie auf der Unterseite direkt an den Quarz-Anschlüssen angebracht und mit einem Draht zu CN6, Pin7 (GND) die nötige Masseverbindung hergestellt, siehe Foto rechts.

Es geht aber auch auf der Oberseite direkt an den dafür vorgesehenen Lötstellen - dann aber vorzugsweise mit 0603 SMD-Kondensatoren. In diesem Falle ist die Masseverbindung bereits im PCB Layout vorhanden und die Drahtbrücke nach CN6, Pin7 (GND) entfällt.

**Man sollte auf jeden Fall erst die beiden Drahtbrücken R35 & R37 einlöten, bevor man den Quarz bestückt. Dann hat man wesentlich mehr Platz für den Lötkolben ;-)**

Es empfiehlt sich jedoch, diese Änderungen auch mit dem Board der Revision "MB1136 C02" und höher durchzuführen, da wir später für die endgültige Uhr den ST-Link-Teil der Platine absägen werden. Dafür ist extra eine Bruchstelle vorgesehen. Nur so ist das Board dann schmal genug, damit es hinter den 7,5cm schmalen Rand der Frontplatte passt.

Nicht wundern: Je nach Revision des Boards sind einige der oben genannten Lötbrücken erst gar nicht bestückt. Dann braucht da auch nichts entfernt zu werden. Das hier beschriebene stellt also den gewünschten Endzustand dar.

Diese Arbeit ist in ca. 10 Minuten erledigt. Besondere SMD-Lötkenntnisse benötigt man dafür nicht.

Damit das Board (nach dem Abtrennen des ST-Link) über die Stiftleiste mit Spannung versorgt werden kann (z.B. durch das Nucleo-Shield), muss "JP5" noch von "U5V" auf "E5V" umgesteckt werden.
(Zusätzlich auf dem ST-Link "JP1" entfernen, falls noch nicht abgetrennt.)

**Bevor man den ST-Link-Teil abtrennt**, sollte man den **STM32F4xx und das ESP8266-Modul flashen** und auch testen. Nach dem Abtrennen werden dann Updates über OTA geflasht.

<img src="images/WC24h-Nucleo-Oberseite.jpg" alt="Nucleo: Zusätzliche Drahtbrücken R35 + R37 + 8MHz Quarz" width="400"><br><em>Nucleo: Zusätzliche Drahtbrücken R35 + R37 + 8MHz Quarz</em><br>
<img src="images/WC24h-Nucleo-Unterseite.jpg" alt="Nucleo: Zu entfernende Lötbrücken + anzulötende 22pf Kondensatoren" width="400"><br><em>Nucleo: Zu entfernende Lötbrücken + anzulötende 22pf Kondensatoren</em><br>
<img src="images/WC24h-Nucleo-Shield.jpg" alt="Prototyp-Shield für das Nucleo-Board mit TSOP, ESP8266 und 3,3V Spannungsregler, später noch Anschluss für EEPROM/RTC" width="400"><br><em>Prototyp-Shield für das Nucleo-Board mit TSOP, ESP8266 und 3,3V Spannungsregler, später noch Anschluss für EEPROM/RTC</em>

Wenn das STM32F411 Nucleo-64 geflasht ist, muß der ST-Link Teil
des Nucleo Boards abgetrennt werden,damit die Shield / Nucleo Board Kombination
in den Zwischenrahmen der WC24h passt.
Folgendes ist dafür zu tun:

<img src="images/STM32_nucleo_F411RE_Best%C3%BCckungsseite_ST-Link.jpg" alt="ST-Link" width="400"><br><em>ST-Link</em>

**A.**
ST Link absägen

**B.**
die Brücken SB62/SB63 auf dem Nucleo Board einlöten. Damit werden RX/D0 und TX/D1 auf der
einreihigen Arduino Pfostenbuchse C9 und die Pins 35 und 37 auf CN10 (Morpho Connector)
angebunden.

**C.**
Auf dem ST Link sind die beiden Jumper CN2 zu entfernen. Damit wird der ST Link von interner
auf externe Programmierung umgestellt.

<img src="images/STM32_Nucleo_F411RE_R%C3%BCckseite_ST-Link.jpg" alt="ST-Link Rückseite" width="400"><br><em>ST-Link Rückseite</em>

**D.**
Die Brücken Brücken SB12-SB15 auf dem ST Link sind zu entfernen. Dies dient zum Schutz des ST Links
falls beim Absägen die Verbindungsleitungen ST Link - Nucleo Board kurzgeschlossen wurden.

Wie der ST Link wieder an die Shield/Nucleo Board Kombination angeschlossen wird, wird später beschrieben.

### STM32F4x1 BlackPill Board

**Dieses Board wird empfohlen.**

Da mittlerweile die BluePills mehr und mehr mit Fakes oder Clones bestückt werden, wurde die WordClock-Software auf die moderneren BlackPills mit STM32F401CC bzw. STM32F411CE portiert.

Die BlackPills sind bei eBay oder AliExpress für wenig Geld zu haben. Die BlackPills wurden von WeAct entwickelt, daher ist https:// weactstudio.de.aliexpress.com/store/910567080 die beste Bezugsquelle. Mittlerweile bietet WeAct die BlackPills mit STM32F411 sowohl mit 8MHz-Quarz als auch mit 25MHz-Quarz an. Wichtig ist die Quarzfrequenz dann für die Auswahl der STM32-Hex-Datei, die sowohl für 8MHz als auch für 25MHz verfügbar ist. Weitere Infos zum BlacPill-Board findet man auch bei github unter https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1. Natürlich kann man das BlackPillBoard auch aus anderen Quellen beziehen. Man sollte aber darauf achten, dass das Layout der Platine den rechts stehenden Bildern entspricht.

**Achtung: Das BlackPill-Board ist nicht pinkompatibel mit dem BluePill. Es sind daher speziell an das BlackPill-Board angepasste Shields notwendig.**

Zum Flashen der Hex-Datei benötigt man ein separates ST-Link-V2. Hat man bereits ein [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo) zur Verfügung, kann der darauf befindliche ST-Link verwendet werden. Oder man beschafft sich einen eigenen Programmer. Bei eBay oder AliExpress erhält man sie bereits im einstelligen Euro-Bereich, wenn man nach "ST-Link V2" sucht.

Der Vorteil dieses Boards gegenüber dem Nucleo ist der geringe Platzbedarf: Das Board passt zusammen mit dem Shield in die Aussparungen der Zwischenplatte für die WC12h (siehe [Sammelbestellungen](README.md#sammelbestellung-led-stripes-zwischenböden-shields)). Von daher wird dieses Board präferiert.

Bei den Shields für das STM32-BlackPill Board muss noch eine Drahtbrücke eingelötet werden, siehe Bild rechts.

Fortsetzung folgt.

<img src="images/Blackpill-weAct.png" alt="STM32F4x1 BlackPill Board" width="400"><br><em>STM32F4x1 BlackPill Board</em><br>
<img src="images/Blackpill-schematic.png" alt="BlackPill Schaltplan"><br><em>BlackPill Schaltplan</em><br>
<img src="images/BlackPill-Boot0.png" alt="Drahtbrücke zu BOOT0" width="400"><br><em>Drahtbrücke zu BOOT0</em>

### ESP8266

Ab der Software-Version 2.5.0 ist das Aktualisieren der ESP- und STM32-Firmware auch über OTA ("over the air", also WLAN) möglich. Damit entfällt ein erneutes Anschließen der Uhr an entsprechende Programmiergeräte bei einem Update. Allerdings müssen dafür die bisher eingesetzten ESP8266 ESP-01 durch ein ESP-12F ersetzt werden. Deshalb wird generell ab der Version v3 der Nucleo- bzw. Mini-Shields das ESP8266 ESP-12F Modul statt ESP-01 verwendet.

Es werden nun 2 USARTs vom STM32 benutzt: Das erste für die Kommunikation der beiden µCs zum Datenaustausch, das zweite zum Flashen des STM32 über OTA. Die Bedienung von 2 USARTs des STM32 geschieht durch eine Software-Umschaltung der ESP-UART-Pins.

<img src="images/WC-Schaltplan-Nucleo-Shield-ESP-12F.png" alt="ESP-12F an Nucleo-Shield"><br><em>ESP-12F an Nucleo-Shield</em>

<img src="images/WC-Schaltplan-Mini-Shield-ESP-12F.png" alt="ESP-12F an Mini-Shield"><br><em>ESP-12F an Mini-Shield</em>

### User-Taste

Die User-Taste wird für mehrere Funktionen genutzt.

Auf dem **Nucleo-Board** ist sie bereits vorhanden. Sie ist blau und mit "User" beschriftet.

Wird das **BluePill** benutzt, ist die Taste auf dem dazugehörenden Shield (ab v3). Bei älteren [Mini-Shields](#shield-für-stm32-minidevboard) ist die Taste nicht vorhanden, sondern lediglich als Jumper-Pin mit der Bezeichnung "Flash" (PA6) vorhanden. Hier kann man entweder eine Taste anschließen oder mit einem Jumper den Flash-Pin mit dem danebenliegenden Pin "GND" kurzschließen, was derselben Funktion entspricht.

Wird das **BlackPill** verwendet, ist die USER-Taste auf dem BlackPill selbst zu finden. Sie ist hier mit "KEY" beschriftet.

Die User-Taste wird für zwei Fälle benutzt:

- Im Reset-Zustand des STM32 zum Flashen des ESP8266 über UART
- Im Betriebszustand zum Versetzen des ESP8266 in den AP-Modus mit SSID "wordclock"

Diese beiden Funktionen werden in den Kapiteln **[Flash des WLAN-Moduls](#flash-des-wlan-moduls)** und **[Start als Access-Point](README-Bedienung.md#start-als-access-point)** näher erläutert.

<img src="images/WC-Mini-Shield-User-WPS.png" alt="User- und WPS-Taste" width="400"><br><em>User- und WPS-Taste</em>

### WPS-Taste

Ab Software-Version 2.6.0 wird auch WPS unterstützt. Dann kann die Verbindung des ESP8266 über diese Taste vorgenommen werden. Ab der Shield-Version v3 ist dafür eine eigene Taste auf den Shields vorgesehen. Ältere Shields kann man aber auch nachrüsten.

Dazu schließt man an:

[STM32F4xx Nucleo](#stm32f401re-nucleo-und-stm32f411re-nucleo):

- Taste Pin1 an GND
- Taste Pin2 an PC5

[STM32F103C8T6 BluePill Board](#stm32f103c8t6-bluepill):

- Taste Pin1 an GND
- Taste Pin2 an PA7

Wie dann die Verbindung zum WLAN-Gateway aufgebaut wird, ist hier beschrieben: [Start per WPS-Button](README-Bedienung.md#start-per-wps-button).

<img src="images/WC-Mini-Shield-User-WPS.png" alt="User- und WPS-Taste" width="400"><br><em>User- und WPS-Taste</em>

### RTC und EEPROM

I2C-Modul mit DS3231 als RTC und EEPROM

Dieses Modul (siehe auch Foto rechts) findet man bei eBay oder Amazon ab ca. 2 EUR, wenn man als Suchbegriff "DS3231 EEPROM" eingibt. Es wird als Echtzeituhr und für die Speicherung der Konfigurationsparameter verwendet. Ist kein DS18xx als Temperatursensor angeschlossen, wird die RTC auch zur Temperaturmessung genutzt.

Anschlüsse am Shield:

- 32K Anschluss auf Pin-Header, z. Z. nicht beschaltet
- SQW Anschluss auf Pin-Header, z. Z. nicht beschaltet
- SCL an SCL
- SDA an SDA
- VCC an 3V3
- GND an GND

Von der Software werden auch ältere [RTC/EEPROM](#rtc-und-eeprom)-Module mit DS1307 erkannt, dennoch sollte man aus Kompatibilitätsgründen auf die Verwendung dieser älteren Module verzichten.

Da die Module aus China teilweise auch ohne bestückte Batterien gesendet werden, sollte man sich
genau überlegen, ob man die Batterie CR2032 oder den Akku LiR2032 einbaut.

Sind sowohl die Diode 1N4148 als auch der Widerstand neben dem [RTC](#rtc-und-eeprom)-IC bestückt, dann kann man auch den Akku (relativ teuren) LiR2032 einsetzen. In diesem Fall muss das Modul aber mit +5V statt 3,3V betreiben, damit der Akku überhaupt geladen wird. Sonst ist er aufgrund der Selbstendladung irgendwann leer.

Sinnvollerweise sollte man das Modul eher mit einer CR2032 Batterie betreiben. **Dann sollte man aber sicherheitshalber die Diode oder den Widerstand (neben der Diode) auf dem Modul entfernen (falls vorhanden, siehe Bild), damit keine Ladung (und Überhitzung) der Batterie passiert**. Das ist zwar eigentlich erst ab einer Betriebsspannung von ca. 3,7V möglich, aber sicher ist sicher. Im Normalfall reicht eine CR2032 Batterie für 5-10 Jahre.

<img src="images/WC24h-DS3231-EEPROM.png" alt="DS3231 RTC + EEPROM" width="400"><br><em>DS3231 RTC + EEPROM</em><br>
 <img src="images/WC-Mini-Shield-I2C.png" alt="Anschluss am Mini-Shield" width="400"><br><em>Anschluss am Mini-Shield</em>

### AMS1117-3,3V-Spannungsregler-Modul

Zur 3,3V-Versorgung des ESP8266-WLAN- Moduls sowie weiterer Peripherie wird ein AMS1117-3,3V-Spannungsregler-Modul eingesetzt. Die Shields aus der Sammelbestellung sind für die Spannungsregler-Module wie in der Abbildung rechts ausgelegt. Beispiele für Bezugsquellen sind in der [Teileliste](#teileliste-für-wc12h-oder-wc24h-und-bezugsquellen) aufgeführt.

Die leuchtende rote LED (D1) zeigt an, das die Ausgangsspannung von 3,3V vorhanden ist.

<img src="images/AMS1117-Spannungsregler-Modul.jpg" alt="AMS1117-Spannungsregler-Modul" width="400"><br><em>AMS1117-Spannungsregler-Modul</em>

<img src="images/WC-Mini-Shield-AMS1117.png" alt="Anschluss am Mini-Shield" width="400"><br><em>Anschluss am Mini-Shield</em>

### Anschluss USB-UART-Adapter

Man benötigt in folgenden Fällen einen USB-UART-Adapter:

- Logging der Meldungen auf dem PC
- Flashen des ESP8266 über das verwendete STM32-Board

Beim Nucleo ist ein USB-UART-Adapter bereits integriert - und zwar im oberen ST-Link-V2-Teil des Boards. Hier ist also kein weiterer Anschluss notwendig. Erst wenn das ST-Link-V2-Teil vom Rest des Boards abgetrennt wird, müssen RX und TX wieder verbunden werden, wenn man den UART-Adapter nutzen will. Also einfach das Board mit dem PC über USB verbinden - fertig. Eventuell muss man noch den STM32 Virtual COM Port Driver installieren. Der entsprechende Link zum Herunterladen steht unter [Download](README.md#download).

Beim BluePill Board wird ein externer USB-UART-Adapter benötigt. Dabei schließt man ihn folgendermaßen an:

- USB-UART TX an PA10 (RX - Pin am Shield)
- USB-UART RX an PA9 (TX - Pin am Shield)
- USB-UART GND an GND (Pin am Shield)

Solche Adapter (am besten einen, der mit 3,3V-Pegeln arbeitet) gibt es bei eBay oder Amazon für unter 5 EUR. <br />
Bei USB-UART-Adaptern mit FTDI-Chip oder Prolific PL2303-Chip sind Fakes im Handel, die von der Original-Treibersoftware nicht korrekt unterstützt werden. **Besser sind Adapter mit CH340G- oder CP2102-Chip.**

### Anschlusstabelle

**Anschlüsse**

| **Device** | **[Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo)** | **[BluePill](#stm32f103c8t6-bluepill)** |
|---|---|---|
| [TSOP31238](README.md#tsop31238) ([IRMP](https://www.mikrocontroller.net/articles/IRMP)) | GPIO:   PC10 | GPIO:   PB3 |
| [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) | GPIO:   PD2 | GPIO:   PB5 |
| [LDR](README.md#ldr) | GPIO:   PC4 | GPIO:   PA5 |
| WordClock-Logger (USB) | USART2: TX=PA2  RX=PA3 (bereits integriert) | USART1: TX=PA9  RX=PA10 (externer USB-UART-Adapter) |
| User Button | GPIO: USER=PC13 (on-board) | GPIO: USER=PA6 (auf dem Shield ab v3) |
| WPS Button | GPIO: WPS=PC5  (auf dem Shield ab v3) | GPIO: WPS=PA7 (auf dem Shield ab v3) |
| [ESP8266](#esp8266) Rx/Tx | USART6: TX=PA11 RX=PA12 | USART2: TX=PA2  RX=PA3 |
| [ESP8266](#esp8266) RST/CH_PD | GPIO:   RST=PA7 CH_PD=PA6 | GPIO:   RST=PA0 CH_PD=PA1 |
| [ESP8266](#esp8266) GPIO0 | GPIO:   GPIO0=PA4 | GPIO: GPIO0=PA4 |
| [ESP8266](#esp8266) GPIO13/15 | USART1: GPIO13=PA9 GPIO15=PA10 | USART1: GPIO13=PA9 GPIO15=PA10 |
| [DCF77](README.md#dcf77) | GPIO:   DATA=PC11 PON=PC12 | GPIO:   DATA=PB8  PON=PB9 |
| [RTC / EEPROM](#rtc-und-eeprom) | I2C3:   SCL=PA8 SDA=PC9 | I2C1:   SCL=PB6 SDA=PB7 |
| [WS2812](README.md#ws2812) | DMA1:   PC6 | DMA1:   PA8 |
| WS2812 Power On/Off | PC8 | PB0 |

Auf dem Nucleo-Board ist USART2 bereits fest mit dem auf dem ST-Link-V2-Teil des Boards integrierten UART-USB-Adapter verbunden. Hier sind also keine extra Verbindungen mehr notwendig - erst wenn das ST-Link-V2-Teil abgesägt wird. Und auch dann kann man den USB-UART-Adapter vom ST-Link-V2 weiterverwenden.

Beim BluePill Board benötigt man allerdings einen externen USB-UART-Adapter - am besten einen, der mit 3,3V-Pegeln arbeitet. Diese findet man zuhauf bei Amazon oder eBay für ca. 5 EUR.

### Teileliste für WC12h oder WC24h und Bezugsquellen

| **Bezeichnung** | **Bezugsquelle** |
|---|---|
| Board | STM32 MiniBoard (empfohlen für WC12h)<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=STM32F103C8T6)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=STM32F103C8T6)<br>[Watterott](http://www.watterott.com/de/STM32F103C8T6-Minimum-System-Board)<br>**oder** <br>STM32 Nucleo<br>[Reichelt](https://www.reichelt.de/?ACTION=3;ARTICLE=154272;SEARCH=NUCLEO%20F411RE%20Nucleo-64,%20ARM%20Cortex%20M4F,%20STM32%20F4-Serie%20)<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=nucleo)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=STM32F411%20Nucleo)<br>[Watterott](http://www.watterott.com/de/Nucleo-STM32F411) |
| USB-UART-Adapter - NUR für Logging und (erstmaliges) Flashen des ESP8266-Moduls am MiniDevBoard notwendig | <br>[AliExpress](https://de.aliexpress.com/wholesale?SearchText=uart+CH340G)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=USB%20UART%20Adapter) |
| STM32 ST-Link - NUR für MiniBoard notwendig | <br>Prinzipiell reicht USB-UART-Adapter aus aber ein ST-Link wird zusätzlich empfohlen:<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=st-link+v2)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=ST-Link%20v2) |
| STM32 MiniBoard Shield v3 OTA<br>**NUR für MiniBoard notwendig** | <br>Das per [Sammelbestellung](README.md#sammelbestellung-led-stripes-zwischenböden-shields) erhältliche Shield enthält sämtliche Anschlüsse um alle benötigten Module mit einander zu verbinden. Der STM32F103 wird direkt in das Shield gesteckt und verlötet - er wird nicht gesockelt!<br>Die zusätzlich für den Aufbau des Shield benötigten Komponenten sind in einem Reichelt Warenkorb zusammengefasst - es empfiehlt sich aber nochmal ein Abgleich mit der Teileliste im Tutorial (https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812#Best.C3.BCckung_des_Mini-Dev-Board-Shields_v3.2Fv4_f.C3.BCr_STM32F103):<br><br>[Reichelt Warenkorb](https://www.reichelt.de/my/1321201)<br>Zusätzlich wird ca. 1 m 16-poliges Flachbandkabel benötigt. Es empfiehlt sich auch noch eine Buchsenleiste im Warenkorb zu ergänzen.<br><br>ohne IRMP (TSOP31238) wird folgender Widerstand als PullUp empfohlen:<br>[Reichelt Widerstand 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>ohne DCF wird folgender Widerstand als PullUp benötigt:<br>[Reichelt Widerstand 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>ohne LDR wird folgender Widerstand als PullUp benötigt:<br>[Reichelt Widerstand 10 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1338;SEARCH=1/4w%2010k)<br><br>**Bitte auch die optionalen Warenkörbe / Teileliste am Ende dieser Tabelle beachten!**<br> |
| STM32 Nucleo Shield v3 OTA<br>**NUR für Nucleo-Board notwendig** | <br>Diese per [Sammelbestellung](README.md#sammelbestellung-led-stripes-zwischenböden-shields) erhältliche Adapterplatine wird auf das Nucleo-Board aufgesteckt. Sie enthält sämtliche Anschlüsse für alle vorgesehen Module.<br>Die zusätzlich für den Aufbau des Shield benötigten Komponenten sind in einem Reichelt Warenkorb zusammengefasst:<br>[Reichelt Warenkorb](https://www.reichelt.de/my/1321193)<br><br>ohne IRMP (TSOP31238) wird folgender Widerstand als PullUp empfohlen:<br>[Reichelt Widerstand 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>ohne DCF wird folgender Widerstand als PullUp benötigt:<br>[Reichelt Widerstand 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>ohne LDR wird folgender Widerstand als PullUp benötigt:<br>[Reichelt Widerstand 10 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1338;SEARCH=1/4w%2010k)<br><br>**Bitte auch die optionalen Warenkörbe / Teileliste am Ende dieser Tabelle beachten!**<br> |
| WS2812 LED Stripes | <br>Für die WC12h sind Stripes mit einem Sonderformat über die [Sammelbestellung](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) erhältlich.<br>Für die WC24h können Standard Stiles mit 60 LEDs / Meter verwendet werden.<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ws2812+60+ip30)<br><br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=WS2812%2060%20ip30) |
| Zwischenboden | <br>Für die WC12h und WC24h sind Zwischenböden über eine [Sammelbestellung](README.md#sammelbestellung-led-stripes-zwischenböden-shields) erhältlich.<br><br> |
| Alu-Platte | <br>Aluminiumblech,  1 mm Stärke. Für WC24h mit neuem Zwischenbodens ("V2") und alle WC12h Maße 310mmx310mm, für WC24h mit "altem" Zwischenboden 300mmx300mm <br>[ebay](http://www.ebay.de/sch/(aluminium%2C+alu)+(blech%2C+platte))<br><br> |
| DS3231 [RTC und EEPROM](#rtc-und-eeprom) | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ds3231)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=DS3231)<br><br>Falls bei dem Modul keine Batterie mitgeliefert wird, wird zusätzlich folgende Knopfzelle benötigt:<br>[Reichelt CR2032](http://www.reichelt.de/directlink/CR2032/index.html?&ACTION=3&ARTICLE=26550&GROUPID=4241&ARTNR=CR+2032&&SHOW=1&SID=12UXp5iH8AAAIAAAE-gdod799e4cf62d5cd255e52464fe671b8ea) |
| Netzteil | <br>[Pollin Netzteil 5V 4A](http://www.pollin.de/shop/dt/MDY0ODQ2OTk-/Stromversorgung/Netzgeraete/Steckernetzgeraete/Steckernetzteil_QUATPOWER_PSN5_4000H5_5_5_V_4_A_5_5_2_1_mm.html)<br>[Pollin Netzteil 5V 1A](https://www.pollin.de/p/stecker-schaltnetzteil-quatpower-ksas0050500100ved-5-v-1-a-350830)<br><br> |
| ESP8266 ESP-01 (WLAN-Modul) bis Shield V2 | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=esp8266%20esp-01)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=esp8266%20ESP-01)<br>[Watterott](http://www.watterott.com/de/ESP8266-WiFi-Serial-Transceiver-Modul)<br><br>Zum Anschließen des ESP8266 ESP-01 wird zusätzlich ein AMS1117 3,3 V Drop Down Spannungsregler benötigt:<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ams1117%203.3V)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=AMS1117%203.3V) |
| ESP8266 ESP-12F (WLAN-Modul) ab Shield V3 (OTA) | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=esp8266%20esp-12F)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=esp8266%20ESP-12F)<br>[Watterott](http://www.watterott.com/de/ESP8266-ESP-12F-WiFi/WLAN-Modul)<br><br>Zum Anschließen des ESP8266 ESP-12 wird zusätzlich ein AMS1117 3,3 V Drop Down Spannungsregler benötigt:<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ams1117%203.3V)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=AMS1117%203.3V) |
| Optional: DF Player mini (Pins sind ab Shield V5 mit auf dem Shield, sonst separat zu verdrahten) | Es gibt verschiedene Versionen/Replika des Originals. Hier sind einige Erfahrungen gesammelt worden bzgl. der verbauten Chips: [Welche verschiedenen Versionen gibt es vom „DFPlayer Mini“?](https://discourse.voss.earth/t/haeufige-fragen-faq/13282)<br><br>Original DFRobot DFPlayer bei Reichelt:<br><br>[Reichelt](https://www.reichelt.de/arduino-dfplayer-mini-mp3-wav-microsd-karte-ard-dfpayer-mini-p289897.html?utm_source=psuma&utm_medium=idealo.de&PROVID=2378)<br><br>Replika:<br><br>[AliExpress](https://www.aliexpress.com/wholesale?catId=0&initiative_id=SB_20180108040311&SearchText=df+player+mini)<br>[eBay](https://www.ebay.de/sch/i.html?_from=R40&_sacat=0&_blrs=spell_check&_nkw=dfplayer+mini&LH_PrefLoc=2&_sop=15)<br><br>Zusätzlich werden benötigt:<br>1 Kleinlautsprecher 8 Ohm, z. B. [Reichelt](https://www.reichelt.de/Miniaturlautsprecher/LSF-28M-NT-B/3/index.html?ACTION=3&LA=446&ARTICLE=145884&GROUPID=6559&artnr=LSF-28M%2FNT-B&SEARCH=kleinlautsprecher) oder Visaton K40 SQ<br>[Reichelt Widerstand 1,0k](https://www.reichelt.de/1-4W-5-1-0-k-Ohm-9-1-k-Ohm/1-4W-1-0K/3/index.html?ACTION=3&LA=2&ARTICLE=1315&GROUPID=3065&artnr=1%2F4W+1%2C0K&SEARCH=%252A) |
| Optional: Infrarot-Decoder (IRMP) | <br>mit IRMP Fernbedienungsensor werden folgende Teile benötigt:<br>[Reichelt Warenkorb](https://www.reichelt.de/my/1321194)<br>Zusätzlich wird noch eine [IR-Fernbedienung](http://www.dx.com/p/24-key-wireless-infrared-ir-remote-controller-for-rgb-led-light-bulb-1-cr2025-47019#.V0CsuCFgfs0) benötigt, die optional mit einer [Folie](README-Bedienung.md#ir-fernbedienung) versehen werden kann.<br> |
| Optional: Rahmen | <br>Innenmaße 450x450 mm<br>Funktioniert nicht zusammen mit Ambilight<br>Z. B. [Alurahmen](https://www.alutech.de/alu---zuschnitt-profil-18.html) |
| Optional: Ambilight | <br>Mittels zusätzlicher WS2812 LED Stripes per <br>[Sammelbestellung](README.md#sammelbestellung-led-stripes-zwischenböden-shields)<br>Funktioniert nicht zusammen mit einem Rahmen. Erfordert Zwischenboden mit entsprechender Ausfräsung (bisher nur für WC12 per Sammelbestellung verfügbar) |
| Optional: Fotowiderstand (LDR) zur Lichtmessung | <br>[Reichelt LDR07](https://www.reichelt.de/Fotodioden-etc-/LDR-07/3/index.html?ACTION=3&LA=446&ARTICLE=10208&GROUPID=3045&artnr=LDR+07&SEARCH=ldr07), noch [hier](https://www.musikding.de/LDR07-Foto-Widerstand-16k-50k-2M) oder [hier](https://csd-electronics.de/ICs/Sensoren/Licht/LDR07::1844.html) verfügbar.<br> Ersatz 1: [Reichelt A906011](https://www.reichelt.de/Fotodioden-etc-/A-906011/3/index.html?ACTION=3&LA=446&ARTICLE=47506&GROUPID=3045&artnr=A+906011&SEARCH=fotowiderstand)<br> Ersatz 2: [Reichelt M996011A](https://www.reichelt.at/index.html?ACTION=3;ARTICLE=47514;SEARCH=M996011)<br>Ersatz 3: Als weitere Alternative wird im Forum mittlerweile auch ein GL5506, GL5516 oder GL5528 genannt (aufgrund der zahlreichen Angebote bitte selbst zu suchen auf Ebay/Aliexpress/Amazon).<br>[Reichelt Widerstand 1,0k](https://www.reichelt.de/1-4W-5-1-0-k-Ohm-9-1-k-Ohm/1-4W-1-0K/3/index.html?ACTION=3&LA=2&ARTICLE=1315&GROUPID=3065&artnr=1%2F4W+1%2C0K&SEARCH=%252A) (bei Verwendung von LDR07, A906011, M996011A, GL5506, GL5516 oder GL5528)<br>[Reichelt Widerstand 10k](https://www.reichelt.de/1-4W-5-10-k-Ohm-91-k-Ohm/1-4W-10K/3/index.html?ACTION=3&LA=2&ARTICLE=1338&GROUPID=3066&artnr=1%2F4W+10K&SEARCH=%252A) (bei Verwendung des zwischenzeitlich empfohlenen A906032 und auch bei Nicht-Anschluss des LDRs) |
| Optional: Temperatur-Sensor | <br>mit DS1820 Temperatur-Sensor werden folgende Teile benötigt:<br>[Reichelt Warenkorb](https://www.reichelt.de/my/1321196) |
| Optional: DCF77-Empfänger | <br>mit DCF werden folgende Teile benötigt:<br>[Pollin DCF77 Empfänger](http://www.pollin.de/shop/dt/NTQ5OTgxOTk-/Bausaetze_Module/Module/DCF_Empfangsmodul_DCF1.html)<br>[Reichelt Warenkorb](https://www.reichelt.de/my/1321191)<br><br> ggf. IC-Sockel für den OP (Reichelt GS 8P) |
| Optional: WS2812 Spannungsabschaltung | <br>mit WS2812 Spannungsabschaltung werden folgende Teile benötigt:<br>[Reichelt Warenkorb](https://www.reichelt.de/my/1321190)<br><br>Alternative Lieferanten für dieses Bauteil sind: [Darisus GmbH](https://www.darisusgmbh.de/shop/advanced_search_result.php?keywords=irf9310) oder auch bei Aliexpress. |

---

## Start

Dieses Kapitel beschreibt den Download der Software auf das verwendete Board und die erstmalige Prüfung und Konfiguration.

Geflasht wird mit dem ST-Link-Programm, siehe oben.

Zur Überprüfung sämtlicher Funktionen und zur Konfiguration dient die [Web-Oberfläche](README-Bedienung.md#web-interface). Dazu nimmt man eine WLAN-Verbindung mit dem ESP8266-Modul auf. Für die erste Konfiguration wird das ESP8266 zunächst als eigener Access-Point gestartet. Anschließend kann man über das [Web-Interface](README-Bedienung.md#web-interface) die Zugangsdaten zu dem eigenen WLAN-Router einstellen. Im Folgenden läuft das ESP8266-Modul dann als WLAN-Client.

Für Entwickler und zur Diagnose kann man ein Terminal-Emulationsprogramm (wie zum Beispiel PuTTY) verwenden, um über ein Mini-USB-Kabel Debug- und Log-Meldungen mitzuschneiden. Laut http://www.mikrocontroller.net/topic/356203#3979181 sollte man dabei die "blauen" USB3.0-Buchsen möglichst meiden.

### Ablauf

- [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo) und PC mit Mini-USB-Kabel verbinden (zum Flashen, Debuggen und als COM-Schnittstelle)
- Wenn man die EmBitz-IDE einsetzt: Nach [Anleitung: WordClock-Quellcode selbst übersetzen](#wordclock-quellcode-selbst-übersetzen) vorgehen
- Die entsprechende Hex-Datei (aus dem Ordner wclock24h\bin\Release oder direkt hier herunterladen) flashen

### Flashen des STM32 MiniDevBoards

Hier eine ausführliche Schritt für Schritt Anleitung um die Software vom .HEX File aus dem Artikel in das STM32 MiniDevBoard zu bekommen:

Benötigt werden neben dem STM32 MiniDevBoard:

- Hardware: ST-Link V2 (z. B. von [Aliexpress](https://www.aliexpress.com/wholesale?ltype=wholesale&d=y&origin=y&isViewCP=y&SearchText=st-link+v2&blanktest=0&tc=af) oder [eBay](http://www.ebay.de/sch/i.html?&_nkw=ST-Link%20v2))
- Software: STM32 ST-Link Utility, siehe: http://www.st.com/en/development-tools/st-link-v2.html
- Installation der Software "STM32 ST-Link Utility": https://www.youtube.com/watch?v=ONzRL06Umfo

Danach im Geräte-Manager von Windows unter „USB-Geräte“ kontrollieren, ob die Installation erfolgreich war.

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_1.PNG" alt="Gerätemanager" width="400"><br><em>Gerätemanager</em>

ST-Link v2 mit STM32 MiniDevBoard verbinden (Achtung: Die Anschlussbelegung an ST-Link v2 und die Beschriftung am MiniDevBoard ist nicht immer einheitlich, daher bitte immer auf die Beschriftung achten!). Verbunden werden folgende Pins:

- St-Link v2 "VCC" mit "3.3" oder "3.3V" des MiniDevBoard
- St-Link v2 "SWDIO" mit "DIO" oder "SWDIO" des MiniDevBoard
- St-Link v2 "SWCLK" mit "CLK" oder "SWCLK" des MiniDevBoard
- St-Link v2 "GND" mit "GND" des MiniDevBoard

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_2.PNG" alt="Anschluss des ST-Link v2 Adapters" width="400"><br><em>Anschluss des ST-Link v2 Adapters</em>

Das STM32 ST-Link Utility öffnen und im Reiter „Target“ den Punkt „Connect“ anklicken, damit die Software eine Verbindung zum ST-Link v2 USB Modul herstellen kann.

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_3.PNG" alt="Verbindung zum STM Board im STM32 ST-Link Utility herstellen" width="400"><br><em>Verbindung zum STM Board im STM32 ST-Link Utility herstellen</em>

Im STM32 ST-Link Utility im Reiter „Target“ den Punkt „Program & Verify“ anklicken. Dadurch wird automatisch kontrolliert, ob die Daten im STM32 MiniDevBoard konsistent zu den Informationen im .HEX File sind

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_4.PNG" alt="Reiter 'Target'" width="400"><br><em>Reiter "Target"</em>

Die gewünschte Hex-Datei passend zur Hardware auswählen (im Beispiel: WordClock 12h mit „Standard“-WS2812) und auf „Öffnen“ klicken

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_5.PNG" alt="Auswahl der Firmware / des .HEX Files" width="400"><br><em>Auswahl der Firmware / des .HEX Files</em>

Den Flashvorgang mit „Start“ beginnen. An den standardmäßig gesetzten Optionen muss nichts weiter verändert werden

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_6.PNG" alt="Start des Flashvorgangs" width="400"><br><em>Start des Flashvorgangs</em>

Erfolgreiches Flashen wird anschließend im Logbereich des STM32 ST-Link Utility (unten im Fenster) angezeigt. Sollten im Log Fehlermeldungen auftauchen ist beim Flashen etwas schiefgelaufen. Verkabelung prüfen (z.B. DIO und CLK vertauscht?) und wenn das Problem weiterhin besteht im Forum (https://www.mikrocontroller.net/topic/385955) nach Hilfe fragen.

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_7.PNG" alt="Logbeispiel: Flashen erfolgreich!" width="400"><br><em>Logbeispiel: Flashen erfolgreich!</em>

Zum Abschluss noch in der Software unter „Target“ die Verbindung der Software zum ST-Link v2 mit „Disconnect“ trennen. Jetzt kannst du auch das ST-Link V2 USB Modul aus dem Port entfernen und die Verkabelung vom STM32 MiniDevBoard trennen. Im Speicher des Boards ist jetzt die zuvor ausgewählte Software und du hast dein Modul erfolgreich geflasht!

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_8.PNG" alt="ST-Link v2 trennen" width="400"><br><em>ST-Link v2 trennen</em>

##### Upgrade der Firmware des ST-Link v2 - DFU mode

Wenn versucht wird die Firmware des ST-Link v2 zu aktualisieren und dies scheitert mit der Meldung "Not in DFU Mode", so kann folgende Vorgehensweise helfen:

1. ST-Link Utility schließen und ST-Link v2 vom USB Port entfernen.
1. Miniboard vom ST-Link trennen.
1. ST-Link Utility starten aber noch nichts anschließen.
1. Firmware Upgrade Dialog öffnen.
1. Nun ST-Link am USB Port anschließen. MiniBoard nicht anschließen.
1. Update starten.

### Logging

**Dieser Ablauf ist nur notwendig, wenn man die Log-Meldungen aus Diagnose-Zwecken mitschneiden möchte.**

- PuTTY starten
- PuTTY einstellen: Auswahl "Serial", Serial Line: COM11 (kann abweichen, s.u.), Speed: 115200
- Einen Session-Namen eingeben, z.B. "Nucleo"
- Auf SAVE klicken, dann kann man die Session später wieder auswählen
- Open anklicken
- RESET-Button am [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo) drücken

**Wichtig für [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo):** Die COM-Schnittstelle ist immer aktiv, egal, ob das Programm gerade läuft oder nicht. Wird PuTTY erst nach dem Programmstart gestartet, sieht man im Terminal nicht die bereits ausgegebenen Log-Meldungen. Um den Ablauf des Programms von Anfang an zu verfolgen, drückt man auf dem Board einfach den Reset-Knopf. Dann beginnt die Ausgabe ganz von vorn.

**Wichtig für [BluePill](#stm32f103c8t6-bluepill):** Für das Logging sollten lediglich RX und GND des externen USB-UART-Adapters angeschlossen werden. TX vom Adapter bzw. RX auf dem [BluePill](#stm32f103c8t6-bluepill) sollten offen bleiben. Sonst kann es bei Verwendung des ESP8266 ESP-12F dazu kommen, dass dieser nicht mehr bootet.

Sollte man Probleme mit dem Finden der richtigen COM-Schnittstelle haben, hilft der Geräte-Manager aus der Systemsteuerung weiter.

Der Hintergrund im PuTTY ist normalerweise schwarz. Möchte man lieber eine Ausgabe in schwarz auf weiß, kann man das folgendermaßen umstellen:

```text
  Change Settings -> Window -> Colours:

     Default Foreground: 2 2 2
     Default Bold Foreground: 0 0 0
     Default Background: 245 245 245
     Default Bold Background: 255 255 255
     Cursor Text: 0 0 0
     Cursor Color: 255 0 0
     (Rest kann man so lassen)
```

Anschließend zurück über "Session" oben links und: "Save".

### Flash des WLAN-Moduls

Für das ESP8266-Wlan-Modul wird eine spezielle auf die WordClock-Anwendung abgestimmte Firmware benutzt (siehe [Download](README.md#download)), die über das STM32-Board geflasht werden kann. Das ESP8266 kann also während des Flashens in der WordClock-Schaltung verbleiben.

Das erstmalige Flashen des ESP8266 über UART ist zwingend notwendig. Spätere Updates können über [OTA-Flash](#ota-flash) eingespielt werden, d.h. über WLAN aus der Web-Oberfläche heraus. Siehe dazu: **[OTA-Flash](#ota-flash)**.

Beim Nucleo wird zum Flash über UART der integrierte USB-UART-Adapter verwendet. Beim Anschluss des Nucleo-Board per USB an den PC wird automatisch ein COM-Device angelegt, z.B. COM12. Dafür braucht man aber den entsprechenden Virtual COM Port Driver, siehe [Software für Windows](#software-für-windows).

Beim [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill) wird ein externer USB-UART-Adapter verwendet. Wie er angeschlossen wird, sieht man in der [Anschluss-Skizze](#stm32f103c8t6-bluepill) und auch in obiger [Anschlusstabelle](#anschlusstabelle). Das Shield muss außerdem extern mit +5V versorgt werden. Anderenfalls ist zumindest das ESP-Modul ohne Spannungsversorgung.

**Wichtig: Handelt es sich hier um ein ESP8266 ESP-12F am [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill), darf TX vom USB-UART-Wandler erst dann angeschlossen werden, wenn der ESP8266 sich bereits im Flash-Modus befindet - nicht früher. Siehe Beschreibung unten.**

#### esp8266_flasher.exe

Zum eigentlichen Flashen lädt man am besten das sehr einfach gehaltene Programm **[esp8266_flasher.exe](https://github.com/Stadslab/ESP8266_example/raw/master/ESP8266_flasher_V00170901_00_Cloud%20Update%20Ready/esp8266_flasher.exe)** herunter.

<img src="images/WordClock-ESP-Flasher.png" alt="esp8266_flasher.exe für das ESP8266-Modul" width="400"><br><em>esp8266_flasher.exe für das ESP8266-Modul</em>

#### Online Flasher im Browser

#### Flash Download Tool des Chipherstellers

**Achtung: Vom Gebrauch des Flash Download Tools des Chipherstellers ist abzuraten! Wie bereits mehrfach von Anwendern berichtet wurde, ist nach dem Flash des ESP8266 mit diesem Programm die OTA-Update-Fähigkeit nicht mehr gegeben. Auch lässt sich dann der SPIFFS-Speicherbereich für Overlays und Anzeigetabellen nicht nutzen!**

<img src="images/WC-ESP8266-FLASH.png" alt="**NICHT VERWENDEN**: ESP FLASH DOWNLOAD TOOL" width="400"><br><em>**NICHT VERWENDEN**: ESP FLASH DOWNLOAD TOOL</em>

#### NODEMCU Firmware Flasher

Alternativprogramm NODEMCU Firmware Flasher von (https://github.com/nodemcu/nodemcu-flasher) herunter laden. Es steht in den Unterordnern ein WIN32 oder Win64 Bit Programm zur Verfügung.
1. Zuerst sollte nach dem Start unter Advanced die Baudrate eingestellt werden.

2. Danach folgt die Auswahl der zu flashenden Firmware unter Config
3. Dann den COM-Port auswählen und
4. Flashen drücken.
Ist die Anzeige nicht wie im letzten Teiles des Bildes half bei mir (MockUp) nur das zurücksetzen der Einstellungen auf Default und wieder setzen der Parameter. Das Programm ist auf alle fälle nicht so stabil wie die anderen was den Verbindungsaufbau anbelangt.

<img src="images/WordClock-NODEMCU-Flasher.png" alt="NODEMCU Firmware Programmer" width="400"><br><em>NODEMCU Firmware Programmer</em>

#### esptool.py

Für Linux oder Mac OS (aber auch Windows) bietet sich das Platform-unabhängige Utility esptool.py von der GitHub Seite des ESP8266 Herstellers Espressif.
Download / Installation https://github.com/espressif/esptool/

esptool.py --port /dev/[Dein UART Adapter] write_flash -fs 4MB -fm dio 0x0 ESP-WordClock-4M.bin

#### Flash-Vorgang

- Eventuell gestartetes PuTTY beenden, um COM-Schnittstelle freizugeben
- Speziell beim ESP-12F am [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill):
  - Shield < v3: TX vom USB-USART-Adapter (geht an PA10) abziehen!
  - Shield >= v3: Jumper PROG/RUN auf PROG stellen
- Reset-Taste drücken und **festhalten**
- [User-Taste](#user-taste) auf dem Nucleo-Board bzw. [Mini-Shield](#shield-für-stm32-minidevboard) (v3), Blackpill v6, Taste "Key" auf dem Board, drücken und **festhalten**. Auf älteren [Mini-Shields](#shield-für-stm32-minidevboard) gibt es diese Taste nicht, sondern ist lediglich als Jumper-Pin "Flash" (PA6) bezeichnet. Hier muss man mittels eines Jumpers eine Verbindung zu GND daneben herstellen.
- Reset-Taste loslassen
- [User-Taste](#user-taste) nach 2 Sekunden loslassen bzw. Jumper ziehen
- Speziell beim ESP-12F am [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill) < v3: TX vom USB-USART-Adapter (geht an PA10) wieder anschließen.

Das WordClock-Programm auf dem STM32 versetzt dann das [ESP8266](#esp8266)-Modul in den Flash-Modus und verbindet dann die beiden UARTs softwaremäßig 1:1, d.h. die Daten werden vom USB-Anschluss transparent an das [ESP8266](#esp8266)-Modul weitergegeben.

Nun startet man das Flash-Programm **esp8266_flasher.exe** (bzw. NODEMCU Firmware Flasher) und wählt durch Klick auf die Schaltfläche **Bin** die Datei **ESP-WordClock.bin** aus - siehe [Download](README.md#download). Außerdem muss der COM-Port an den tatsächlichen Anschluss angepasst werden. Beim ESP-01 stellt man die Flash-Size auf 4MBit (=512KB), beim ESP-12F auf 32MBit (=4MB).

Nach Drücken auf **Download** (bzw. **Start** beim Alternativprogramm) sollte nun das Flashen des [ESP8266](#esp8266)-Moduls beginnen. **Eine eventuell am Ende auftretende Fehlermeldung "Failed to leave Flash mode" kann dabei ignoriert werden.** Anschließend startet den STM32 (und damit auch das WLAN-Modul) neu durch kurzes Drücken der Reset-Taste (beim Mini Shield >= v3 stellt man vorher den Jumper PROG/RUN wieder auf RUN).

#### OTA-Flash

Wurde der ESP8266 einmal über UART geflasht, kann er bei späteren Update über das Netzwerk geflasht werden ("OTA-Flash"). Ein Firmware-Update ist dann möglich ohne erneuten Anschluss der Uhr an irgendwelche Programmier-Module.

Erklärt wird der komplette Vorgang hier: [Update](README-Bedienung.md#update)

---

## FAQ

### OTA

#### Bootloader

STM32F103 Mini-Dev-Board, Flash STM32 über OTA: Es kommt die Meldung: "Trying to enter Bootloader Mode... Failed!"

Beachte [Shield für STM32 MiniDevBoard](#shield-für-stm32-minidevboard):

"Vom STM32 wird der obere Jumper abgezogen und der mittlere Anschluss mit dem BOOT0 Pin auf dem Shield verbunden."
Außerdem sollte der Pulldown-Widerstand R14 (10K) eingelötet sein.

#### HEX-Datei

Flash STM32 über OTA: Es kommt die Meldung: "Checking HEX file... Error: no EOF record found. HEX file may be incomplete."

Entweder hat der Up-/Download der Hex-Datei nicht funktioniert oder das SPIFFS des ESP8266 ist nicht korrekt formatiert. Letzteres kann man über die Schaltfläche "Format ESP866 SPIFFS" auf der Web-Seite "SPIFFS" formatieren.

---

## Shields für STM32 MiniDev und Nucleo Board

Hier werden nur die aktuellen Versionen der Shields beschrieben.<br>
[Ältere HW Versionen sind im Anhang aufgeführt](#historie-der-hardware-versionen)<br>

### Shield für STM32 MiniDevBoard

Vorgestellt wird hier das Shield für das MiniDevBoard (BluePill) in der aktuellen Version 5 - OTA - DPF.<br>

Die v5 enthält folgende Anpassungen:

- DFP, R17, JP14 und JP15 wurde neu hinzugefügt
- Über JP14 dann direkt ein Lautsprecher an den Ausgang des DFPlayer angeschlossen werden
- Über JP15 kann ein Stereo Verstärker an den Low-Ausgang des DFPlayer angeschlossen werden

<br>

<img src="images/WC_MiniDev_Shield_v5_Bestueckung.png" alt="WC_MiniDev_Shield_v5_Bestueckung.png" width="100%">

Das bestückte MiniDev Shield:<br>
Das MiniDev Shield V5 ohne bestückten STM.

<img src="images/20180428_085916%282%29.jpg" alt="20180428_085916(2).jpg" width="800">

Vom STM32 wird der obere Jumper abgezogen und der mittlere Anschluss mit dem BOOT0 Pin auf dem Shield verbunden. Das Bild zeigt die V5 mit AMS1117, ESP12, Spannungsabschaltung und DF-Player mini.

<img src="images/MiniDev_V5_bestueckt.jpg" alt="MiniDev_V5_bestueckt.jpg" width="800">

Im Lieferzustand ist die Abschaltschaltung **nicht mehr** gebrückt. Daher ist nun folgendes zu beachten:<br>

- Wird die Abschaltschaltung eingebaut, muss nur die zusätzlich notwendigen Bauteile bestückt werden. Hierbei zeigt die abgeflachte Kante des IRF9310 zum Stromstecker (Pin 1 ist durch den Punkt markiert im Bestückungsdruck).
- Wird die Abschaltschaltung nicht eingebaut, muss eine Drahtbrücke gesetzt werden (als Draht kann z.B. das abgeknipste Ende eines Widerstandes genutzt werden, für die WC24h dann ggf. zwei Drähte nutzen).
- Beim Neuen Shield v6 gibt es die Löcher für die Drahtbrücke nicht mehr. Hier müssen einfach die beiden gegenüberliegenden Pins verbunden werden.

<img src="images/MiniDev_v3_03.jpg" alt="MiniDev_v3_03.jpg" width="400">

Der Schaltplan des MiniDev Shields als v5:

<img src="images/WC_MiniDev_Shield_v5_Schaltplan.png" alt="WC_MiniDev_Shield_v5_Schaltplan.png">

Die Gerber Dateien des MiniDev Shield als v5 liegen hier:

[WC MiniDev Shield v5 20180226.zip](https://www.mikrocontroller.net/wikifiles/e/eb/WC_MiniDev_Shield_v5_20180226.zip)

Der Schaltplan des MiniDev Shields als v6 (Blackpill Variante):

<img src="images/WC_MiniDev_Shield_v6_Schaltplan.png" alt="WC MiniDev Shield v6 Schaltplan.png">

Die Gerber Dateien des MiniDev Shield als v6 liegen hier:

[WC MiniDev Shield v6 v5 2023-10-18.zip](https://www.mikrocontroller.net/wikifiles/4/48/WC_MiniDev_Shield_v6_v5_2023-10-18.zip)

### Shield für STM32F411 Nucleo Board

Vorgestellt wird hier das Shield für das Nucleo Board in der aktuellen Version 5 - OTA - DPF.<br>

Die v5 enthält folgende Anpassungen:

- DFP, R16, JP8 und JP12 wurde neu hinzugefügt
- JP13 für SWD wurde neu hinzugefügt
- Über JP8 dann direkt ein Lautsprecher an den Ausgang des DFPlayer angeschlossen werden
- Über JP12 kann ein Stereo Verstärker an den Low-Ausgang des DFPlayer angeschlossen werden

<br>

<img src="images/WC_Nucleo_Shield_v5_Bestueckung.png" alt="WC_Nucleo_Shield_v5_Bestueckung.png" width="800">

Das bestückte Board:<br>
Das Nucleo Shield ohne bestückten STM. Bild folgt noch<br>

BILD FOLGT

Das Nucleo Shield mit bestücktem Nucleo-Board. Bild zeigt noch die v3

<img src="images/Nucleo_v3_02.jpg" alt="Nucleo_v3_02.jpg" width="800">

Im Lieferzustand ist die Abschaltschaltung **nicht mehr** gebrückt. Daher ist nun folgendes zu beachten:<br>

- Wird die Abschaltschaltung eingebaut, müssen nur die zusätzlich notwendigen Bauteile bestückt werden. Hierbei zeigt die abgeflachte Kante des IRF9310 zur Platinenkante (Pin 1 ist durch den Punkt markiert im Bestückungsdruck).
- Wird die Abschaltschaltung nicht eingebaut, muss eine Drahtbrücke gesetzt werden.

<img src="images/Nucleo_v3_03.jpg" alt="Nucleo_v3_03.jpg" width="800">

Der Schaltplan des Nucleo Shields als V5:

<img src="images/WC_Nucleo_Shield_v5_Schaltplan.png" alt="WC_Nucleo_Shield_v5_Schaltplan.png">

Die Gerber Dateien des Nucleo Shields als V5 liegen hier:

[WC_Nucleo_Shield_v5_20180206.zip](https://www.mikrocontroller.net/wikifiles/9/90/WC_Nucleo_Shield_v5_20180206.zip)

---

## Historie der Hardware-Versionen

### Shield für STM32 MiniDevBoard (ältere Versionen)

Vorgestellt werden hier ältere Versionen des MiniDev Shields.
<br><hr>**Version 1:**

Das Board ist 38x110mm und verbindet alle Komponenten miteinander.<br>Dieses Board ist die optimale Variante für die klassische 10x11 WordClock. Es enthält alle Schnittstellen für die WordClock und ist für die WC12 als auch für die WC24 Variante geeignet.
**Bei dieser Version (März 2016) sind die Anschlüsse für den UART auf dem Shield so beschriftet, dass (ausnahmsweise) TX -> TX und RX -> RX verbunden werden müssen.**

<img src="images/MiniShield_Vorderseite.jpg" alt="MiniShield Vorderseite.jpg" width="400">

Das Board von der Rückseite

<img src="images/MiniShield_Rueckseite.jpg" alt="MiniShield Rueckseite.jpg" width="400">

Das Board soweit bestückt - es fehlt hier noch das STM32. Das STM32 MiniDevBoard sollte direkt ohne weiteren Sockel auf das Shield gelötet werden.

<img src="images/MiniShield_Bestueckt.jpg" alt="MiniShield Bestueckt.jpg" width="400">

Hier nun das vollbestückte Shield, incl STM32, ESP8266, RTC, DS1820, AMS1117

<img src="images/MiniShield_Bestueckt_incl_STM32.jpg" alt="MiniShield Bestueckt incl STM32.jpg" width="400">

Der Schaltplan des MiniDevBoards:<br>Einzige Abweichung: +5V ist an die UART Schnittstelle mit raus geführt.

<img src="images/MiniShield_Schaltplan.jpg" alt="MiniShield Schaltplan.jpg">

<br><hr>**Version 2:**

Die v2 enthält folgende Anpassungen:

- am UART ist nun auch +5V ausgeführt
- Rastabstand bei DS3231, TSOP, LDR, Data sind nun einheitlich und können somit mit einem durchgehenden PinHeader bestückt werden
- die Pins für das DS3231 sind gespiegelt. Damit liegt die Batterie nun oben und steht nicht mehr nach unten über
- Es wurde die Abschaltschaltung für die 5V Versorgung der WS2812 Streifen eingebaut. Somit kann optional die Versorgungsspannung geschaltet werden.<br>

<img src="images/MiniDev_v2_TOP.jpg" alt="MiniDev v2 TOP.jpg" width="400">

Das Board von der Rückseite.<br>
**Im Lieferzustand ist die Abschaltschaltung gebrückt. Wird die Abschaltschaltung eingebaut, muss auf der Unterseite eine Leiterbahn durchtrennt werden! Diese ist hier rot umrandet!**

<img src="images/MiniDev_v2_BOTTOM.jpg" alt="MiniDev v2 BOTTOM.jpg" width="400">

Bestückte Bilder folgen noch.

Der Schaltplan des MiniDevBoards als V2:

<img src="images/MiniDev_v2_Schematic.jpg" alt="MiniDev v2 Schematic.jpg">

<br><hr>**Version 3:**

Die v3 enthält folgende Anpassungen:

- Es wurden CI / DI für APA102 Stripes rausgeführt
- Es wurden zwei Taster (WPS / User) hinzugefügt
- Im Bestückungsdruck sind nun auch die Bauteilbezeichnungen aufgeführt
- Wechsel auf ESP12-F

<br>

<img src="images/WC_MiniDev_Shield_v3_Bestueckung.png" alt="WC_MiniDev_Shield_v3_Bestueckung.png" width="400">

Das bestückte MiniDev Shield:<br>
Das MiniDev Shield ohne bestückten STM. Auf dem Bild sind die Bauteile für folgenden Ausbau bestückt:<br>

- ohne TSOP
- ohne LDR
- ohne DCF

<img src="images/MiniDev_v3_01.jpg" alt="MiniDev_v3_01.jpg" width="400">

Bei bestückten STM32 kann man gut erkennen, dass leider der 4-Pin-Header für den UART Anschluss sowie der 3-Pin-Header für PROG/RUN jeweils mit einem Pin unter dem Shield liegen.

- Beim UART Anschluss wird einfach nur ein 3-Pin-Header verwendet und +5V nicht angeschlossen. Was keine Funktionsbeeinträchtigung bedeutet.
- Der 3-Pin-Header für PROG/RUN kann **nicht direkt** bestückt werden. Stattdessen muss hier mit einer 3-adrigen-Verlängerung gearbeitet werden.

Vom STM32 wird der obere Jumper abgezogen und der mittlere Anschluss mit dem BOOT0 Pin auf dem Shield verbunden.

<img src="images/MiniDev_v3_02.jpg" alt="MiniDev_v3_02.jpg" width="400">

Im Lieferzustand ist die Abschaltschaltung **nicht mehr** gebrückt. Daher ist nun folgendes zu beachten:<br>

- Wird die Abschaltschaltung eingebaut, muss nur die zusätzlich notwendigen Bauteile bestückt werden
- Wird die Abschaltschaltung nicht eingebaut, muss eine Drahtbrücke gesetzt werden (als Draht kann z.B. das abgeknipste Ende eines Widerstandes genutzt werden, für die WC24h dann ggf. zwei Drähte nutzen).

<img src="images/MiniDev_v3_03.jpg" alt="MiniDev_v3_03.jpg" width="400">

Der Schaltplan des MiniDev Shields als V3:

<img src="images/WC_MiniDev_Shield_v3_Schaltplan.png" alt="WC_MiniDev_Shield_v3_Schaltplan.png">

<br><hr>**Version 4:**

Die v4 enthält folgende Anpassungen:

- R16 wurde neu hinzugefügt - Pull-Up Widerstand wenn kein TSOP verbaut wird
- JP13 wurde neu hinzugefügt - Damit sind vom DS3231 die Pins 32K und SQW auf einen Pin-Header geführt und können so für ggf spätere Erweiterungen genutzt werden. Derzeit ohne Funktion und braucht nicht bestückt zu werden.
- JP6 (UART) und JP12 (Prog/Run) wurde um 90° gedreht
- ENIG Ausführung

<br>

<img src="images/WC_MiniDev_Shield_v4_Bestueckung.png" alt="WC_MiniDev_Shield_v4_Bestueckung.png" width="400">

Das bestückte MiniDev Shield:<br>

Bild fehlt noch

Vom STM32 wird der obere Jumper abgezogen und der mittlere Anschluss mit dem BOOT0 Pin auf dem Shield verbunden. Bild zeigt die v4 mit RTC, TSOP, AMS1117, ESP12, Spannungsabschaltung, LDR

<img src="images/MiniDev_v4_02.jpg" alt="MiniDev_v4_02.jpg" width="400">

Im Lieferzustand ist die Abschaltschaltung **nicht mehr** gebrückt. Daher ist nun folgendes zu beachten:<br>

- Wird die Abschaltschaltung eingebaut, muss nur die zusätzlich notwendigen Bauteile bestückt werden. Hierbei zeigt die abgeflachte Kante des IRF9310 zum Stromstecker (Pin 1 ist durch den Punkt markiert im Bestückungsdruck).
- Wird die Abschaltschaltung nicht eingebaut, muss eine Drahtbrücke gesetzt werden (als Draht kann z.B. das abgeknipste Ende eines Widerstandes genutzt werden, für die WC24h dann ggf. zwei Drähte nutzen).

<img src="images/MiniDev_v3_03.jpg" alt="MiniDev_v3_03.jpg" width="400">

Der Schaltplan des MiniDev Shields als V4:

<img src="images/WC_MiniDev_Shield_v4_Schaltplan.png" alt="WC_MiniDev_Shield_v4_Schaltplan.png">

### Shield für STM32 Nucleo-Board (ältere Versionen)

Vorgestellt werden hier ältere Versionen des Nucleo Shields.
<br><hr>**Version 1:**

Das Shield ist 90mm*55mm klein und wird auf das nucleo-Board aufgesteckt. Es enthält alle bekannten Schnittstellen für die WordClock (egal ob 12h oder 24h) und ist zusammengebaut ca 19mm hoch.
Es passt somit problemlos in eine Aussparung des Zwischenbodens.

<img src="images/Ns-Bild1.JPG" alt="Ns-Bild1.JPG" width="400">

Ebenfalls integriert sind Anschlüsse, um den abgesägten ST-Link zur Programmierung oder Kommunikation über UART mit dem PC zu verbinden. Dabei muss der abgesägte ST-Link von interner auf externe Programmierung umgestellt werden. Dazu zieht man beide Jumper an CN2 auf dem ST-Link (rechts neben dem SWD-Header) ab. Wichtig ist, auch noch eine Verbindung vom SWD-Header Pin1 (VDD ganz oben) zu 3V3 des Nucleo-Teils herzustellen. Das ST-Link misst über VDD -> 3V3 die Betriebsspannung des STM32.

<img src="images/STLink-to-Nucleo.png" alt="STLink-to-Nucleo.png" width="400">

Beschreibung der Schnittstellen:
Die Belegung der meisten Schnittstellen ergibt sich aus den nebenstehenden Bildern.
Um das RTC Modul, welches entweder ein DS3231 oder ein DS1307 sein kann, mit Spannung zu versorgen, gibt es die Stiftleiste St-07, welche mit einem Jumper die Spannung am RTC Modul auf 3,3V oder 5V einstellt.
Die Stiftleiste St-04 kann per Pfostenfeldbuchse und Flachbandkabel insgesamt 8 mal die Spannung in die WS2812 Streifen einspeisen (siehe Beispiel weiter oben im Artikel).

<img src="images/Ns-sh2.JPG" alt="Ns-sh2.JPG" width="400">

In dem nebenstehenden Bild ist das bestückte Nucleo Board zu sehen. Die einzelnen Module werden hier rechts und links an den überstehenden Pins angebracht.

<img src="images/Nucleo_bestueckt.JPG" alt="Nucleo_bestueckt.JPG" width="400">

<br><hr>**Version 2:**

Seit Juli 2016 wird das Nucleo-Shield in der Version V2.1a ausgeliefert.

Es enthält jetzt auch die Möglichkeit, die Abschaltung der WS2812 LEDs per Hardware vorzunehmen. Dazu wurden die entsprechenden Bauteile auf das Board gepackt.
Außer dem Leistungs MOSFET IRF9310 wurde alles in bedrahteter Technik ausgeführt.
Wer die Bauteile für die Abschaltung (T1, T2, D1, R7, R8 und R9) NICHT einbaut, muss, wie in nebenstehendem Bild gezeigt, vier Lötbrücken einbauen.

Analog dazu muss derjenige, der die Abschaltung einbaut, die Lötbrücken offen lassen (siehe unteres Bild, roter Kreis).

<img src="images/IMG_0366mod.jpg" alt="IMG 0366mod.jpg" width="400">

Der Anschluss der externen Komponenten erfolgt nach neben stehendem Schaltplan an das nucleo Board.

<img src="images/Nucleo-Shield.jpg" alt="Nucleo-Shield.jpg" width="400">

Leider haben sich zwei Bugs in den Platinenentwurf eingeschlichen.
Zum einen gibt es Kurzschlüsse an den Pluspolen der Kondensatoren C1 und C3. Der Workaround besteht darin, das Bohrloch etwas aufzuweiten, um die ungewünschte Verbindung zu Masse zu trennen (siehe Bild)

<img src="images/NS_Bug-1.jpg" alt="NS Bug-1.jpg" width="400">

Der zweite Bug betrifft nur diejenigen, die die hardwaremäßige Abschaltung der WS2812 LEDs einbauen.
Hier muss, wie im nebenstehenden Bild gezeigt, eine kleine Verbindung mit einem Stück Kabel hergestellt werden.

<img src="images/NS_Bug-2.jpg" alt="NS Bug-2.jpg" width="400">

Das Shield muss über St-08 mit 5V versorgt werden. Die für die Schnittstellen benötigten 3,3V wird auf dem Shield selbst mit einem LM3940-3.3 erzeugt.

Hier findet ihr die Stückliste zum Nucleo-Board und den Link zum öffentlichen Reichelt Warenkorb (noch ohne T1, T2, D1, R7, R8 und R9).
 [Wc24wk.pdf](https://www.mikrocontroller.net/wikifiles/b/b7/Wc24wk.pdf)
<br><hr>**Version 3:**

Die v3 enthält folgende Anpassungen:

- Es wurden CI / DI für APA102 Stripes rausgeführt
- Es wurde ein Taster (WPS) hinzugefügt
- Im Bestückungsdruck sind nun auch die Bauteilbezeichnungen aufgeführt
- Wechsel auf ESP12-F
- Komplettes Redesign

<br>

<img src="images/WC_Nucleo_Shield_v3_Bestueckung.png" alt="WC_Nucleo_Shield_v3_Bestueckung.png" width="400">

Das bestückte Board:<br>
Das Nucleo Shield ohne bestückten STM. Auf dem Bild sind die Bauteile für folgenden Ausbau bestückt:<br>

- ohne TSOP
- ohne LDR
- ohne DCF

<img src="images/Nucleo_v3_01.jpg" alt="Nucleo_v3_01.jpg" width="400">

Das Nucleo Shield mit bestücktem Nucleo-Board.

<img src="images/Nucleo_v3_02.jpg" alt="Nucleo_v3_02.jpg" width="400">

Im Lieferzustand ist die Abschaltschaltung **nicht mehr** gebrückt. Daher ist nun folgendes zu beachten:<br>

- Wird die Abschaltschaltung eingebaut, müssen nur die zusätzlich notwendigen Bauteile bestückt werden. Hierbei zeigt die abgeflachte Kante des IRF9310 zur Platinenkante (Pin 1 befindet sich also bei "IRF" des Bestückungsdrucks).
- Wird die Abschaltschaltung nicht eingebaut, muss eine Drahtbrücke gesetzt werden.

<img src="images/Nucleo_v3_03.jpg" alt="Nucleo_v3_03.jpg" width="400">

Der Schaltplan des Nucleo Shields als V3:

<img src="images/WC_Nucleo_Shield_v3_Schaltplan.png" alt="WC_Nucleo_Shield_v3_Schaltplan.png">

<br><hr>**Version 4:**

Die v4 enthält folgende Anpassungen:

- R15 wurde neu hinzugefügt - Pull-Up Widerstand wenn kein TSOP verbaut wird
- JP11 wurde neu hinzugefügt - Damit sind vom DS3231 die Pins 32K und SQW auf einen Pin-Header geführt und können so für ggf spätere Erweiterungen genutzt werden. Derzeit ohne Funktion und braucht nicht bestückt zu werden.
- JP6 (UART) wurde neu positioniert und liegt nun nicht mehr unter dem Nucleo Board
- JP8 (SWD) wurde neu hinzugefügt
- ENIG Ausführung

<br>

<img src="images/WC_Nucleo_Shield_v4_Bestueckung.png" alt="WC_Nucleo_Shield_v4_Bestueckung.png" width="400">

Das bestückte Board:<br>
Das Nucleo Shield ohne bestückten STM. Bild folgt noch<br>

BILD FOLGT

Das Nucleo Shield mit bestücktem Nucleo-Board. Bild zeigt noch die v3

<img src="images/Nucleo_v3_02.jpg" alt="Nucleo_v3_02.jpg" width="400">

Im Lieferzustand ist die Abschaltschaltung **nicht mehr** gebrückt. Daher ist nun folgendes zu beachten:<br>

- Wird die Abschaltschaltung eingebaut, müssen nur die zusätzlich notwendigen Bauteile bestückt werden. Hierbei zeigt die abgeflachte Kante des IRF9310 zur Platinenkante (Pin 1 ist durch den Punkt markiert im Bestückungsdruck).
- Wird die Abschaltschaltung nicht eingebaut, muss eine Drahtbrücke gesetzt werden.

<img src="images/Nucleo_v3_03.jpg" alt="Nucleo_v3_03.jpg" width="400">

Der Schaltplan des Nucleo Shields als V4:

<img src="images/WC_Nucleo_Shield_v4_Schaltplan.png" alt="WC_Nucleo_Shield_v4_Schaltplan.png">

---

## Anschluss ESP8266 ESP-01

Das ESP-01 Modul wurde lediglich bei den älteren Shields verwendet. Mittlerweile (ab Shield v3) wird es nicht mehr verwendet, weil es durch das ESP-12F ersetzt wurde.

|   |   |
|---|---|
| [ESP8266](#esp8266) ESP-01: WLAN Modul<br>**Anschlüsse [Nucleo-Board](#stm32f401re-nucleo-und-stm32f411re-nucleo):**<br>&bull; ESP8266 GND an GND<br>&bull; ESP8266 VCC   an **externe** 3,3V (Vorsicht: Modul zieht bis zu 200mA!)<br>&bull; ESP8266 CH_PD an PA6<br>&bull; ESP8266 RST   an PA7<br>&bull; ESP8266 GPIO0 an PA4 (**NEU!**)<br>&bull; ESP8266 TXD   an USART6 RX (PA12)<br>&bull; ESP8266 RXD   an USART6 TX (PA11)<br>**Anschlüsse [BluePill](#stm32f103c8t6-bluepill):**<br>&bull; ESP8266 GND an GND<br>&bull; ESP8266 VCC   an **externe** 3,3V (Vorsicht: Modul zieht bis zu 200mA!)<br>&bull; ESP8266 CH_PD an PA1<br>&bull; ESP8266 RST   an PA0<br>&bull; ESP8266 GPIO0 an PA4<br>&bull; ESP8266 GPIO2 via 10k an **externe** 3,3V<br>&bull; ESP8266 TXD   an USART2 RX (PA3)<br>&bull; ESP8266 RXD   an USART2 TX (PA2) | <img src="images/WC24h-ESP8266-ESP-01.png" alt="Anschlussbelegung ESP8266 ESP-01 - Bauteilseite!" width="400"><br><em>Anschlussbelegung ESP8266 ESP-01 - Bauteilseite!</em> |

**Ab der Software Version 2.1.0 sind der HTML-Codegenerator und die Schnittstelle zu Android-Geräten (Kommando-Interpreter) auf den ESP8266 ausgelagert. Deshalb ist ein ESP-Modul für das Betreiben der WordClock unbedingt erforderlich.**

---

## Umbau von ESP-01 auf ESP-12F

Die älteren Shields, welche noch den Anschluss für den ESP-01 haben, können auf das ESP-12F umgebaut werden. Dafür besorgt man sich zusätzlich zum ESP-12F einen Adapter wie diesen hier:

https://www.amazon.de/AZDelivery-ESP8266-ESP-12F-Parent/dp/B01NASA1MV

Dieser hat die Widerstände R2 und R3 auch schon direkt auf dem Adapter. Lediglich die Widerstände R1 und R4 (siehe Schaltbilder rechts) müssen beim BluePill zusätzlich angebracht werden, siehe unten. Beim Nucleo-Board ist der Pulldown an BOOT0 bereits auf der Nucleo-Platine integriert.

**Prinzipschaltbild für BluePill**

Steckverbinder K1 - Dieser entspricht dem bisherigen ESP-01-Steckverbinder:

- ESP8266 GND an GND
- ESP8266 VCC   an **externe** 3,3V (Vorsicht: Modul zieht bis zu 200mA!)
- ESP8266 CH_PD über 10k Pullup an 3,3V
- ESP8266 RST   an PA0
- ESP8266 GPIO0 an PA4
- ESP8266 TXD   an USART2 RX (PA3)
- ESP8266 RXD   an USART2 TX (PA2)

Steckverbinder K2 - Zusätzliche Verbindungen:

- ESP8266 GPIO13 an USART1 TX (Pa9)
- ESP8266 GPIO15 an USART1 RX (Pa10) und an Pulldown 10k
- ESP8266 GPIO14 an R (BluePill RESET)
- ESP8266 GPIO4 an BOOT0-Jumper (Mittlerer Anschluss) und an Pulldown 10k

Die Anschlüsse, die zu K1 im Prinzipschaltbild führen, können per Kabel an die 8-pol. Buchse, welche für den ESP-01 vorgesehen ist, herangeführt werden. Die Anschlüsse, die zu K2 im Schaltplan führen, müssen direkt an die entsprechenden Pins des BluePill-Shields per zusätzlichem Kabel gelötet werden.

<img src="images/ESP-12F-an-WC-STM32F103-2.6.0.png" alt="Prinzipschaltbild ESP8266 ESP-12F an MiniBoard STM32F103"><br><em>Prinzipschaltbild ESP8266 ESP-12F an MiniBoard STM32F103</em>

**Prinzipschaltbild für Nucleo**

Steckverbinder K1 - Dieser entspricht dem bisherigen ESP-01-Steckverbinder:

- ESP8266 GND an GND
- ESP8266 VCC   an **externe** 3,3V (Vorsicht: Modul zieht bis zu 200mA!)
- ESP8266 CH_PD über 10k Pullup an 3,3V
- ESP8266 RST   an PA7
- ESP8266 GPIO0 an PA4
- ESP8266 TXD   an USART6 RX (PA12)
- ESP8266 RXD   an USART6 TX (PA11)

Steckverbinder K2 - Zusätzliche Verbindungen:

- ESP8266 GPIO13 an USART1 TX (Pa9)
- ESP8266 GPIO15 an USART1 RX (Pa10) und an Pulldown 10k
- ESP8266 GPIO14 an Nucleo RESET
- ESP8266 GPIO4 an Nucleo BOOT0

Die Anschlüsse, die zu K1 im Prinzipschaltbild führen, können per Kabel an die 8-pol. Buchse, welche für den ESP-01 vorgesehen ist, herangeführt werden. Die Anschlüsse, die zu K2 im Schaltplan führen, müssen direkt an die entsprechenden Pins des Nucleo-Shields per zusätzlichem Kabel gelötet werden.

<img src="images/ESP-12F-an-WC-Nucleo-2.6.0.png" alt="Prinzipschaltbild ESP8266 ESP-12F an Nucleo STM32F4xx"><br><em>Prinzipschaltbild ESP8266 ESP-12F an Nucleo STM32F4xx</em>

Beim BluePill findet man den Pin BOOT0 verborgen unter dem oberen Jumper - siehe Bild rechts. Dieser muss entfernt werden. Anschließend verbindet man den ESP-12F-Anschluss D16 (GPIO16, ab Version 2.6.0: D4, also GPIO4) mit dem mittleren Pin des Jumper-Anschlusses. Bei der Gelegenheit kann dann auch der Pulldown-Widerstand R1 zwischen B00T0 und dem Nachbar-Pin ("0") angebracht werden.

Beim Nucleo-Board wird der Pin BOOT0 bereits per 10k Pulldown auf Low-Pegel gezogen. Hier kann der ESP-Pin GPIO16 (ab Version 2.6.0: GPIO4) direkt ohne zusätzlichen Pulldown an BOOT0 angeschlossen werden. Zu beachten ist hier lediglich, dass kein Jumper auf Pin5-7 von CN7 steckt. Dies ist aber standardmäßig sowieso nicht der Fall.

<img src="images/STM32F103-Bootloader-2.6.0.png" alt="Anschluss ESP8266 ESP-12F an BOOT0 des STM32F103-MiniBoards" width="400"><br><em>Anschluss ESP8266 ESP-12F an BOOT0 des STM32F103-MiniBoards</em>
