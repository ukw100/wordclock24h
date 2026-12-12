# WordClock – Appendix

**Deutsche Version:** Diese Dokumentation gibt es auch auf Deutsch: [README-Anhang.md](README-Anhang.md)

[Back to overview](README-eng.md)

## Contents

- [Layouts](#layouts)
- [API](#api)
  - [API command table](#api-command-table)
  - [WEB remote control](#web-remote-control)
- [Resources (.DXF, CAD/.STEP)](#resources-dxf-cadstep)
  - [WordClock 12h](#wordclock-12h)
  - [.DXF templates - spacer boards](#dxf-templates---spacer-boards)
  - [.STEP files - spacer boards](#step-files---spacer-boards)
- [History of software versions](#history-of-software-versions)
  - [STM32 WordClock Software](#stm32-wordclock-software)
  - [ESP8266 Firmware](#esp8266-firmware)
  - [Android App](#android-app)

---

## Layouts

The following layouts are supported:

**WC12h (10x11):**

- wc12h-tables-de - German layout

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

- wc12h-tables-de2 - German layout variant 2 (**new!**)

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

- wc12h-tables-ch1 - Swiss layout variant 1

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

- wc12h-tables-ch2 - Swiss layout variant 2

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

- wc12h-tables-en1 - English layout variant 1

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

- wc12h-tables-en2 - English layout variant 2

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

- wc12h-tables-es - Spanish layout (**new!**)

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

- wc12h-tables-fr - French layout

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

- wc12h-tables-se - Swedish layout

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

- wc12h-tables-it - Italian layout (available from version 3.0)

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

- wc24h-tables-de - German layout 16x18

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

- wc24h-tables-de2 - German layout 15x15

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

- wc24h-tables-pl - Polish layout 18x18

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

- wc24h-tables-pl2 - Polish layout 20x20 (**new!**)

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

The ESP8266 firmware offers an API through which the clock can be configured. This API is used, for example, by the Android app to make the most important settings. However, communication via the API is currently only "one-way", i.e. commands can only be sent, but no current settings can be read. This will still be changed in the future so that all configuration parameters can also be read and set - analogous to the web interface.

The ESP8266 listens on UDP port 2424; the UDP messages are between 1 and 7 bytes long. The first character is always a letter, e.g. 'C'. The further parameters are each bytes which are binary coded, i.e. 1 parameter = 1 byte. NO terminating character, such as '\n' or the like, is sent.

### API command table

```text
C r g b [w]    - set colours
                   r =  0 ... 63        red
                   g =  0 ... 63        green
                   b =  0 ... 63        blue
                   w =  0 ... 63        white (only with SK6812-RGBW)

D m            - set display mode
                 WC12h:
                   m =  0               Wessi (West German)
                   m =  1               Ossi (East German)
                   m =  2               Rhine-Ruhr
                   m =  3               Swabian
                   m =  4               Swiss German 1
                   m =  5               Swiss German 2
                   m =  4               English 1
                   m =  5               English 2

                 WC24h:
                   m =  0               hh mm (12)
                   m =  1               hh mm (24)
                   m =  2               hh and mm (12)
                   m =  3               hh and mm (24)
                   m =  4               mm past hh (12+)
                   m =  5               mm past hh (24)
                   m =  6               Ossi/Berlin (12)
                   m =  7               Ossi/Berlin (12+)
                   m =  8               Austrian (12)
                   m =  9               Austrian (12+)
                   m = 10               Rhine/Ruhr (12)
                   m = 11               Rhine/Ruhr (12+)
                   m = 12               Swabian (12)
                   m = 13               Swabian (12+)
                   m = 14               Wessi (12)
                   m = 15               Wessi (12+)

A a            - set animation
                   a =  0               no animation
                   a =  1               none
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

F f            - set colour animation
                   f =  0               colour animation off
                   f =  1               colour animation Rainbow

B b            - set brightness
                   b =  0 ... 15        brightness

L l            - automatic brightness control
                   l =  0               control off
                   l =  1               control on

P p            - power
                   p =  0               power off
                   p =  1               power on

W              - activate temperature display

T y m d h i s  - set date/time:
                   y =  0 ... 99        year since 2000
                   m =  1 ... 12        month
                   d =  1 ... 31        day of month
                   h =  0 ... 23        hour
                   i =  0 ... 59        minute
                   s =  0 ... 59        second

gT x           - Tetris
                   x = s                start Tetris
                   x = l                left
                   x = r                right
                   x = d                down
                   x = u                up (here: rotate)
                   x = m                drop
                   x = q                quit

From version 2.9.4:
gS x           - Snake
                   x = s                start Snake
                   x = l                left
                   x = r                right
                   x = d                down
                   x = u                up
                   x = q                quit

f f t          - play MP3 track via DFPlayer
                   f = 0 ...  99        folder, 0 = 00, 1 = 01 etc.
                   t = 0 ... 255        track, 0 = 000.mp3, 1 = 001.mp3 etc.

o n            - show overlay
                   n = 0 ... 7          show overlay 0 to 7
```

### WEB remote control

Most configurations or commands operated via web browser can also be executed by simple HTTP requests. Here is a list of the typical web commands - without claim to completeness.

| **Function** | **URL** | **Remarks** |
|---|---|---|
| Switch display on | http://x.x.x.x/?action=poweron |   |
| Switch display off | http://x.x.x.x/?action=poweroff |   |
| Switch Ambilight on | http://x.x.x.x/?action=apoweron |   |
| Switch Ambilight off | http://x.x.x.x/?action=apoweroff |   |
| Fetch time from time server | http://x.x.x.x/network?action=nettime |   |
| Show temperature | http://x.x.x.x/temperature?action=displaytemperature |   |
| Show weather | http://x.x.x.x/weather?action=getweather |   |
| Test display | http://x.x.x.x/display?action=testdisplay |   |
| Show overlay N | http://x.x.x.x/overlays?action=dispN | (N=0,1,2...) |
| Play MP3 track | http://x.x.x.x/dfplayer?plfolder=FF&pltrack=TTT&action=play | FF=folder, TTT=track |

---

## Resources (.DXF, CAD/.STEP)

### WordClock 12h

### .DXF templates - spacer boards

- [450x450mm for LED strips on sheet metal without Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/4/4a/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_ohne_Ambilight.dxf)
- [450x450mm for LED strips on sheet metal and Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/b/bf/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_und_Ambilight.dxf)
- [450x450mm for strip PCBs without Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/2/24/450x450mm_f%C3%BCr_Streifenplatinen_ohne_Ambilight.dxf)
- [450x450mm for strip PCBs and Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/2/28/450x450mm_f%C3%BCr_Streifenplatinen_und_Ambilight.dxf)

### .STEP files - spacer boards

- [450x450mm for LED strips on sheet metal without Ambilight.zip](https://www.mikrocontroller.net/wikifiles/c/cd/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_ohne_Ambilight.zip)
- [450x450mm for LED strips on sheet metal and Ambilight.zip](https://www.mikrocontroller.net/wikifiles/e/e4/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_und_Ambilight.zip)
- [450x450mm for strip PCBs without Ambilight.zip](https://www.mikrocontroller.net/wikifiles/2/27/450x450mm_f%C3%BCr_Streifenplatinen_ohne_Ambilight.zip)
- [450x450mm for strip PCBs and Ambilight.zip](https://www.mikrocontroller.net/wikifiles/0/0b/450x450mm_f%C3%BCr_Streifenplatinen_und_Ambilight.zip)

**Note:**
The spacer boards from the group orders are based on a different drawing and are not completely identical. But for someone with a CNC mill, laser cutter or 3D printer, here is a DIY basis with which adaptations can also be implemented quickly.

---

## History of software versions

### STM32 WordClock Software

#### STM32 Version 3.1.3

- Bugfix: faulty ADC conversion of the LDR in the BlackPill variant.

#### STM32 Version 3.1.2

- Bugfix: switching to daylight saving / standard time

#### STM32 Version 3.1.0

- Port to STM32F4x1 BlackPill

#### STM32 Version 3.0.1

- Bugfix in Advent calculation.
- New web interface.
- New data structure for WC tables.
- New WC tables
- Various minor bugfixes

#### STM32 Version 2.9.5

- Bugfix speak mode: the temperature was read wrongly in speak mode.
- Bugfix overlays: month and day were swapped in the display of the web interface.

#### STM32 Version 2.9.4b

- New layout files, among others wc12h-tables-de2 as an alternative German layout for WC12h displays

#### STM32 Version 2.9.4

- New game: Snake
- Bugfix: marker colours were no longer taken into account when "Sync Display Colors" was set for Ambilight.
- Bugfix: midnight calculation (only relevant for the French WC12 layout)

#### STM32 Version 2.9.3

- Various bugfixes in the Ambilight brightness calculation

#### STM32 Version 2.9.2

- Fading of the Ambilight LEDs in Clock & Clock2 mode can be switched on and off
- Marker colours in the Clock animation: additional setting "Use Display Colors"
- Optimisation of the SK6812 timings for longer supply lines
- WC12h: fading of the minute dots
- Weather forecast changed from daily forecast to 24h forecast ("hour forecast")
- Bugfix timer: the display only switched on at the next overlay

#### STM32 Version 2.9.1

- Bugfix: makefile: STM32F4xx variants (2.9.0) did not run.
- Bugfix: the white channel of the SK6812 is taken into account for Clock & Clock2
- More detailed logging of the boot process
- Default values for Ambilight brightness set to linear values 0-15.

#### STM32 Version 2.9.0

- New: display layouts moved to the SPIFFS of the ESP8266.
- New: your own display layouts can be uploaded via the web interface.
- New: Ambilight modes "CLOCK" and "CLOCK2": any number of Ambilight LEDs possible.
- New: Ambilight mode Clock: colour of the 5-second markers adjustable.
- New: Ambilight modes Clock and Clock2: fading of the Ambilight LEDs
- New: Ambilight brightness curve.
- New: icons in overlays: selective hiding of LEDs.
- New: output format for the ticker date display can be specified.
- New: additional Ambilight timer.
- New: animation "Matrix" in the current display colour, previous Matrix animation: "GreenMatrix".
- New: Snake animation: the snake now builds up the new time behind itself at the same time.
- New: display mode "Tirol": shows DREIVIERTEL at hh:45 but VIERTEL NACH at hh:15 - like Rhine/Ruhr.
- New: display mode "Jester" (April 1st): unorthodox display for April 1st or other occasions.
- New: colour or Ambilight animation "Daylight": controlled by the time of day (from red in the morning to blue in the evening)
- New: weather: distinction between current weather and forecast - also in the overlays (FC = forecast).
- New: weather ticker: temperature values are now rounded.
- New: web interface: new button "Reset EEPROM" in the main menu.
- New: web interface: new button "Reset STM32" in the main menu - only works with ESP-12F.
- Bugfix: LDR start values for MIN and MAX changed to sensible values.
- Bugfix: end identifier of DFPlayer with firmware 0008 instead of 0005.

#### STM32 Version 2.8.4

- Bugfix: with brightness adjustment activated, icons were sometimes hidden again after a very short time.

#### STM32 Version 2.8.3

- Bugfix: data for openweather.org was accidentally deleted at boot if LON & LAT were empty.

#### STM32 Version 2.8.2

- New overlay "DFPlayer": playing MP3 files.
- Overlays: display button reinstated.
- WordClock24h: countdown mode completed for New Year's Eve.
- DCF77 reception is now switched off as long as the display is switched on.
- Data for openweather.org is reset to 0 for uninitialised EEPROM areas.

#### STM32 Version 2.8.1

- Timer tables are now reset to 0 for uninitialised EEPROM areas.
- Communication problems between ESP8266 and STM32 with automatic brightness control eliminated.
- Changes to the brightness tables now take effect immediately on the display.
- Automatic brightness control: jumps in room brightness are now adjusted smoothly.

#### STM32 Version 2.8.0

- New configuration pages in the web interface: Overlays and SPIFFS
- New: date-dependent showing of overlays
- New: weather icons as overlays
- New: ticker text as overlay
- New: weather ticker as overlay
- New: changed menu arrangement of the web interface
- New: red flickering of the status LED or minute LEDs during the upgrade of the EEPROM version
- Overlay icons moved to the SPIFFS of the ESP8266
- Various optimisations to save flash
- Some minor bugfixes
- New language variants for WC12h: French and Swedish

#### STM32 Version 2.7.3

- New: web interface: play a track with the "Play" button.
- New: new API function via UDP: play a track.
- New: show an overlay with the "Display" button.
- New: new API function via UDP: show an overlay.
- Bugfix: in bell mode the tracks were played every quarter hour regardless of the setting.

#### STM32 Version 2.7.2

- WC12h: correction of English layout: the word PAST was missing at xx:30.
- NEW: reset of the I2C bus if EEPROM and RTC are not detected.
- Bugfix: weather data was no longer shown.

#### STM32 Version 2.7.0

- New: playing MP3 tracks via Mini DFPlayer on selected events.
- New: talking clock.
- New: up to eight alarm times configurable.
- New: Advent (1-4) overlays.
- Bugfix timer tables: the timer was not detected for the same weekday.
- Bugfix: Swiss German layouts (WC12h)
- Bugfix: the board LED lights up again when the ESP8266 is flashed via the STM32.
- Clock of the STM32F411RE increased from 84 MHz to 100 MHz.
- Web interface: new: power status display
- Web interface: new: DFPlayer status display
- Web interface: new: formatting the ESP8266 SPIFFS file system
- ESP8266: several bugfixes and more error handling in the source code.
- Preparation for support of the interpreter language NIC.
- New: support for Nucleo STM32F446RE built in - untested.

#### STM32 Version 2.6.6

- Number of possible Ambilight LEDs uniformly increased to 120.
- Bugfix: determination of the hardware configuration for the HEX file suggestion at OTA update corrected.
- Maximum possible value for ticker delay ("Deceleration") limited to 16.
- Bugfix I2C driver (affects RTC & EEPROM): the busy condition after stop bit generation was not observed so far.
- Plausibility checks on EEPROM values improved.

#### STM32 Version 2.6.5

- Optimisation: double buffering for SK6812 DMA transfer - analogous to WS2812 in version 2.6.4.
- Bugfix: update of undefined EEPROM contents which could lead to hang-ups in 2.6.x.
- Bugfix: after playing Tetris the current time was not always shown again

#### STM32 Version 2.6.4

- Pauses for WS2812 extended to 300us.
- Stricter plausibility checks for EEPROM contents, RESET to default values if necessary.

#### STM32 Version 2.6.3

- Bugfix: flickering or offset output of the display LEDs fixed by double buffering.

#### STM32 Version 2.6.2

- Change: the 5-second marker for Ambilight mode "Clock" can now be switched on/off.

#### STM32 Version 2.6.1

- Bugfix: switching the Ambilight on/off including timers now works.
- Bugfix: display of date and time in the web interface.
- Change: Swiss German 2: display of "UHR" suppressed.
- EmBitz: compiler optimisation changed from -O2 to -Os

#### STM32 Version 2.6.0

- New: WPS button so that the ESP8266 can connect to the router (access point) via WPS.
- New: list of available access points in the web interface.
- New: Ambilight can be switched off via web interface.
- New: switching the Ambilight on/off via timer.
- New: Ambilight animation "Clock" now with 5-second marker.
- New: configurable brightness curve with automatic or manual control.
- New: speed control of the ticker texts
- New: OTA update of the STM32 now also possible with upload from the local PC.
- New: configurable host and path for OTA updates - planned for the future release of pre-test versions in the new path "test".
- Optimisation of the DS18xx/OneWire/delay functions to minimise processor load.
- Bugfix: wrong calculation of overflows in CLOCK2 animation for Ambilight (number of Ambilight LEDs = 30) corrected.
- Bugfix: various corrections in layout English2 for WC12h.
- New: additional layout for WC12h: "Swiss German 2".
- New: WCtris, yet another Tetris clone ;-)
- Changed connection between ESP-12F and STM32: GPIO4 (and no longer GPIO16) now has to be connected to BOOT0 of the STM32
- IDE changed from EmBlocks 2.3.0 to EMBitz 1.11.

#### STM32 Version 2.5.0

- New: installing updates for ES8266 and STM32 via OTA ("over the air").
- Bugfix: entering a negative temperature correction was changed into a positive value.
- Optimisations of the LED drivers to minimise RAM consumption.

#### STM32 Version 2.4.2

- New: high-resolution animated pictogram "Fireworks" for WC24h.
- Bugfix: glimmering occurring after showing a pictogram eliminated.
- Bugfix WC24h: display Ossi mode: ES IST EINE MINUTE(N) NACH NEUN.
- Bugfix WC24h: after showing the date, the time was not completely updated.

#### STM32 Version 2.4.1

- Bugfix: the date interval was wrongly saved as fireworks interval.

#### STM32 Version 2.4.0

- Variable sizes of the pictograms.
- Smooth fading in and out of the pictograms.
- Pictograms can now be animated.
- New animated pictogram "Fireworks" for New Year's Eve.
- New animation "Flicker".
- Display of the current date as scrolling text.
- Optimised reading of the DS18xx to avoid delays in the seconds display (Ambilight Clock).
- UART ring buffer enlarged to stabilise the ESP8266 flashing process.
- Support for new layouts for Swiss German and English (WC12h only).

#### STM32 Version 2.3.5

- Detection of the (non-existent) external pull-up improved by delay before measurement.
- Pictograms Heart and Xmas-Tree are now shown in a higher resolution (16x16) on the WC24h.

#### STM32 Version 2.3.4

- Bugfix: pictogram display with automatic brightness control corrected.
- Bugfix: pictograms are no longer shown at power-off.

#### STM32 Version 2.3.3

- Bugfix: compiler warnings for SK6812-RGBW removed.

#### STM32 Version 2.3.2

- Bugfix: display errors of pictograms on WC24h fixed.

#### STM32 Version 2.3.1

- Bugfix: display of pictograms too short with simultaneous rainbow animation.

#### STM32 Version 2.3.0

- Bugfix: letters sliding into each other in the ticker display fixed.
- Bugfix: changes of white values with SK6812-RGBW were no longer applied.
- Pictograms "Heart" and "Xmas Tree" built in.
- Support for WS2812 with order RGB instead of GRB.
- Special compiler warnings at increased warning level removed.

#### STM32 Version 2.2.4

- Automatic switch to open-drain operation of the LED output when a 4k7 pull-up is fitted at the WS2812 input, to raise the LED input level from 3.3V to 5V.

#### STM32 Version 2.2.3

- Bugfix: unconditional activation of AP mode by the user button, even if the ESP is already in AP mode because of manufacturer settings.

#### STM32 Version 2.2.2

- Bugfix: controlling the white SK6812-RGBW LED in the browser no longer worked in version 2.2.1.

#### STM32 Version 2.2.1

- Bugfix: if only the RTC module was used for temperature measurement, 12°C was always wrongly shown on the display.
- Bugfix: correction value for DS18XX is lost after reboot.
- SK6812 is now also supported in the RGB variant - not only RGBW.
- Improvement of the automatic brightness control (jump behaviour when falling below the minimum brightness value).
- DCF77 receiver problem at second = 50 (simultaneous DS18xx temperature measurement) fixed.

#### STM32 Version 2.2.0

- Bugfix: the display duration of the temperature no longer depends on the duration of the animation.
- Bugfix Ambilight: after "Test Display" the original brightness of the Ambilight was not restored.
- Bugfix AP mode: because of a timeout in the ESP8266 communication, the default values for the web interface were not transferred.
- RX ring buffer ESP8266 -> STM32 enlarged from 128 to 256.
- Timeout handling in the communication between STM32 and ESP8266 improved.
- Web interface: checkbox "Use display colors" moved to the "Ambilight" page.
- WC12h bugfix: umlauts are always shown as capital letters in the scrolling text.
- WC12h: font for the scrolling text display replaced by a more readable font.
- WC24h: display corrected from "ES IST EINS UHR" to "ES IST EIN UHR" in certain display modes.
- Bugfix SK6812: red and green swapped.
- Bugfix LDR: after setting a new LDR max value it was not transferred back to the web interface, which therefore showed an old max value (until the next reboot).

#### STM32 Version 2.1.0

- HTML code generator moved to the ESP8266, saving 14 KB of flash on the STM32.
- Interface to Android devices (command interpreter) moved to the ESP8266
- Optional: scrolling text with the current weather (via openweathermap.org)
- Support for SK6812 (optional, RGBW LEDs)
- Improvements in the LDR ambient brightness measurement
- The "Save all" button in the web interface has been dropped. All changed configuration data is now immediately saved in the EPROM as well.
- Bugfix: the DS18xx temperature correction value was saved as RTC temperature correction value in the EEPROM.
- Bugfix: with manual entry of the current date/time in the web interface, the year was saved as a "random number" if the ESP8266 was running in AP mode because no WLAN was available.

#### STM32 Version 2.0.7

- URL error in the web interface corrected for rainbow speed and temperature display interval
- Missing consideration of the animation speeds in "Random" added
- Default values for the adjustable animation delays on WC12h doubled

#### STM32 Version 2.0.6

- New animation "Drop"
- New animation "Squeeze"
- Speed control for all animations
- Favourites can be specified for the animations, which are then selected by the Random animation
- Speed control for Rainbow - both for display and Ambilight
- Temperature corrections for DS18xx and RTC can be specified in steps of 0.5°C for self-heating
- LED calibration by manually measuring the darkest and brightest value possible in the web interface - untested!
- Clock and Clock2 on the Ambilight now run, depending on the setting, in the display colour or independently in the Ambilight colour
- Temperature display on the WC12h no longer as scrolling text but as two large digits on the display. If the temperature is xx.5°C rather than xx.0°C, this is shown "properly" on the WC12h by two lit minute LEDs. The display of the minute LEDs is untested.
- An interval can be specified for how often the temperature is to be shown automatically. With "1" the temperature is shown once per minute, always at hh:mm:30. If e.g. "5" is specified, this only happens every 5 minutes. If 0 or nothing is entered, no temperature is shown automatically.

#### STM32 Version 2.0.5

- New animation: "Matrix".
- Bugfix: error in the timer function at weekends fixed.
- Bugfix: faulty offset calculation in Ambilight animation "Clock2" corrected.

#### STM32 Version 2.0.4

- Bugfix: in synchronous mode the Ambilight kept lighting in Rainbow animation after being switched off by timer. The LEDs are now switched off completely.
- Bugfix: separate brightness control of the Ambilight was impaired by the brightness control of the display. Now both brightnesses are completely independent.
- Bugfix: when the clock was off according to the timer, some animations still ran every 5 minutes. This is now fixed.
- Bugfix: no web server communication possible if the ESP-01 is in AP mode and the time has not yet been initialised in the RTC. This is now fixed.
- New: display of scrolling texts
- Ambilight: second hand now also for 20 or 30 LEDs, the number of Ambilight LEDs is now configurable in the web interface.
- Ambilight: new seconds display with waxing/waning full circle.
- Ambilight: second hand animations: start LED now configurable via web interface
- Web configuration: sliders extended by a numeric display (for better reproducibility of RGB values)

#### STM32 Version 2.0.3

- Bugfix: one-minute switch-off of the display after Cube animation fixed.

#### STM32 Version 2.0.2

- To avoid unnecessary animations at the full minute on the WC12h, the DCF77 time is now delivered delayed at hh:mm:15. Time server accesses settle over time at hh:mm:30 (every 3780 seconds), RTC accesses are executed every minute at hh:mm:45.
- The power button on the IR remote control can now be used as skip button during teach-in.
- DCF77 measurement: the time of the previous minute is now used as an additional plausibility check
- Snake animation: the words of the old time are now "eaten" specifically.

#### STM32 Version 2.0.1

- Configuration of the "ES IST" display corrected: now also every half hour.
- Bugfix in the "ES IST" display on WC12h: the display is now kept for 5 minutes - and not only one minute.
- Bugfix: colour animations or Ambilight animations prevented switching off the Ambilight at power-off.
- Ambient brightness measurements are now only carried out when no transition animation is running.
- Number of possible Ambilight LEDs now 100 when using a Nucleo board, otherwise 60.
- Power-off signal for switching off the LED supply voltage now on pin PB0 with the BluePill (STM32F103).
- Fading effect enhanced by smaller colour change steps.

#### STM32 Version 2.0.0

- Bugfix: switching off the Ambilight on power-off command did not work so far.
- Bugfix: switching the supply voltage for the LED stripe on/off.
- Display of the word "UHR" on the full hour added where it was missing so far. Affects WC24h only.
- New setting whether "ES IST" should be lit permanently or only on the full hour.
- Improvement of the rainbow animation (thanks to Ralf Hammeran).
- Dynamic adaptation of the automatic brightness control to the ambient brightness (thanks to Ralf Hammeran).
- New transition animations: "Snake", "Teletype" and "Cube".
- Number of possible Ambilight LEDs limited to 60, see also Ambilight mode "Clock" (circling seconds indicator).
- New page "Ambilight" in the web configuration.
- New setting whether Ambilight colours are to be adjusted synchronously with the display colours or controlled separately.
- New separate colour selection and brightness control for Ambilight.
- New Ambilight mode "Clock": circling seconds indicator.
- New Ambilight mode "Rainbow": rainbow colour animation now also possible in the Ambilight.
- Various minor bugfixes

#### STM32 Version 1.9.0

- New: automatic colour change mode: Rainbow

#### STM32 Version 1.8.9

- Setting the time via web interface
- Configuration via web interface whether the ESP8266 should work in AP or WLAN client mode
- Setting SSID and key for AP mode
- Control of the LED stripe supply voltage (untested)

#### STM32 Version 1.8.8

- Smaller font (5x8) for scrolling texts integrated for WC12h for better readability
- Evaluation of the temperature display command via Android app (from version 1.7.0)

#### STM32 Version 1.8.7

- Error in the weekday calculation corrected

#### STM32 Version 1.8.6

- Delayed reaction of the minute LEDs (WC12h) on colour change fixed

#### STM32 Version 1.8.5

- STM32F103 Mini Development Board: JTAG switched off in order to use PB3 among others as GPIO for e.g. [IRMP](https://www.mikrocontroller.net/articles/IRMP) (not relevant for the Nucleo variant)

#### STM32 Version 1.8.4

- Correction of the ESP8266 flash pin definition for the STM32F103 Mini Development Board (not relevant for the Nucleo variant)

#### STM32 Version 1.8.3

- Bugfix in the temperature display: the DS3231 temperature was always shown instead of the DS128xx temperature
- Wrong temperature display in "Temperature" mode
- Names of the display modes for WC24 shortened
- Manual activation of the LDR removed from the web interface. LDR measurement is now always active, whether connected or not
- Support for the DCF77 module built in again
- Number of night switching times increased to 8 - taking weekdays into account

#### STM32 Version 1.8.2

- Hang-up problem when activating the LDR eliminated
- New: night switching times in the web interface
- Optimisation of the HTML code generator

#### STM32 Version 1.8.1

- Error in HTTP GET parameter passing of spaces in SSID fixed

#### STM32 Version 1.8.0

- Special firmware for the ESP8266 module, since the Espressif firmware is too unstable and too many variants exist
- Communication protocol adapted to the new ESP firmware
- Direct flashing of the ESP8266 in the WordClock circuit via the STM32 board used
- Various minor bugfixes

**Change: so that the ESP8266 module can be flashed directly via the STM32 board, the connection from ESP8266 GPIO0 to STM32 PA4 has to be made, see also: [Connecting the ESP8266](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)**

#### STM32 Version 1.7.0

- [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor replaced by [web server](README-Bedienung-eng.md#web-interface)
- Scrolling text output of the current IP address
- Minor changes/optimisations
- DCF77 decoder removed for lack of interest/need
- Scrolling text output on the LED display when teaching in an IR remote control

#### STM32 Version 1.6.3

- WordClock12h: temperature shown as scrolling text
- New connection pins for TSOP and DS18xxx on the STM32F103
- Optimisation of the WS2812 DMA transfer for STM32F103
- Temperature measurement with DS3231 if no DS18xx is connected
- Restructuring of the C sources

#### STM32 Version 1.6.2

- Problem when establishing the connection Android app -> WordClock fixed

#### STM32 Version 1.6.1

- Additional support for the "classic" WordClock12h with 10x11 LEDs
- [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor interface adapted to the WordClock12h variant
- Port to STM32F103 completed (IDE project follows with 1.6.2)
- Additional support for newer [ESP8266](README-STM32-eng.md#esp8266) firmware versions 1.0.1, 1.4.0 and 1.5.0.
- Optional [ESP8266](README-STM32-eng.md#esp8266) debugging on an additional USART - for developers only

#### STM32 Version 1.6.0

- Besides the TIME protocol (TCP), NTP (UDP) is now also supported - for ESP firmware versions from 0018000902.

#### STM32 Version 1.5.9

- Support for the newer ESP versions 0020000903 and AT 0.21.0.0
- Enlargement of the UART FIFOs
- Generalisation of the UART functions for better configuration
- Revision of the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor interface

#### STM32 Version 1.5.8

- Bugfix: error in 1.5.7 (wrong handling of the DMA buffer) has been fixed
- New: up to 100 further LEDs behind the letter chain are driven as Ambilight

#### STM32 Version 1.5.7

- Bug in the uart code for STM32F103 eliminated - irrelevant for Nucleo STM324xx
- Timing for WS2812B adapted, WS2812 and WS2812B are now supported
- The number of possible [WS2812](README-eng.md#ws2812) LEDs is now kept variable. This is the prerequisite for the Ambilight available soon.

#### STM32 Version 1.5.6

- Support for [ESP8266](README-STM32-eng.md#esp8266) with newer firmware which expects \r\n instead of \r
- Support for different baud rates of the [ESP8266](README-STM32-eng.md#esp8266) module
- Automatic switch from 9600Bd to 115200Bd for the [ESP8266](README-STM32-eng.md#esp8266)

#### STM32 Version 1.5.5

- Optimisations in the LED display code
- Various adaptations to STM32F103

#### STM32 Version 1.5.4

- Automatic IR teach-in routine in the first 3 seconds after program start
- Minor bugfix in the possible brightness levels (dimmer)

#### STM32 Version 1.5.2

- Display of the firmware version of the [ESP8266](README-STM32-eng.md#esp8266) module in the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Correction in the word tables for the words ACHT and VIER in the tenth row

#### STM32 Version 1.5.1

- Manual brightness control via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor / IR remote control / [Android app](README-Bedienung-eng.md#android-app) built in
- Automatic brightness control by [LDR](README-eng.md#ldr) can now be switched on/off via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor / IR remote control / [Android app](README-Bedienung-eng.md#android-app)

#### STM32 Version 1.4.2

- The RGB values loaded from the [EEPROM](README-STM32-eng.md#rtc-and-eeprom) were no longer applied immediately after boot. This is corrected.

#### STM32 Version 1.4.1

- Initialisation of the ADC corrected
- Automatic brightness control no longer dims so strongly.

#### STM32 Version 1.4.0

- Automatic brightness control by [LDR](README-eng.md#ldr)
- Brightness levels increased from 32 to 64
- LED test program built in (key 'T' in the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor)
- Display of the [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) type in the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor)
- Support for status LED **(note the changed LED wiring diagram!)**
- [Android app](README-Bedienung-eng.md#android-app) adapted to 64 brightness levels

#### STM32 Version 1.3.1

- Sporadic hang-up problem after reading the temperature fixed
- Error in detecting the family code for [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) eliminated
- Optimisation of the timing when accessing the OneWire bus
- Optimisation of the [WS2812](README-eng.md#ws2812) code

#### STM32 Version 1.3.0

- Support for [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) temperature sensors
- Temperature display within +10°C and 39.5°C
- Correction of the daylight saving time changeover
- STM32F4-Discovery no longer supported

#### STM32 Version 1.2.0

- IRMP configuration error fixed

#### STM32 Version 1.1.0

- Animations added
- New tables for time and temperature

#### STM32 Version 1.0.0

- Test for different addresses of the I2C [EEPROMs](README-STM32-eng.md#rtc-and-eeprom)
- [EEPROM](README-STM32-eng.md#rtc-and-eeprom) memory consumption minimised
- [RTC](README-STM32-eng.md#rtc-and-eeprom) DS3231 routines generalised to DS1307
- Network listener (UDP) for remote-controlling the clock via WLAN
- [Android app](README-Bedienung-eng.md#android-app) for remote-controlling the clock (on/off, colours, display mode)

#### STM32 Version 0.9.1

- [EEPROM](README-STM32-eng.md#rtc-and-eeprom) hex dump built into the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Additional wait states when writing the [EEPROM](README-STM32-eng.md#rtc-and-eeprom)

#### STM32 Version 0.9

- Additional connection of RST and CH_PD of the [ESP8266](README-STM32-eng.md#esp8266) module
- Improvement of the [ESP8266](README-STM32-eng.md#esp8266) configuration thanks to hardware reset
- Use of the power-saving mode in the [ESP8266](README-STM32-eng.md#esp8266) when the display is switched off
- Configuration of the time zone via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Test and revision of the [EEPROM](README-STM32-eng.md#rtc-and-eeprom) and [RTC](README-STM32-eng.md#rtc-and-eeprom) functions
- Synchronisation of the [RTC](README-STM32-eng.md#rtc-and-eeprom) time with the µC timer
- Saving the following data in the [EEPROM](README-STM32-eng.md#rtc-and-eeprom):

```text
    EEPROM version
    IRMP data of a taught-in IR remote control
    Currently set colours and display mode
    IP address of the time server
    Time zone
```

#### STM32 Version 0.8

- New IR remote control buttons POWER and OK
- Configurable "night time" during which the clock switches itself off
- Configuration of the time server via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Saving/loading all configuration data in external EEPROM
- Initialisation of the [ESP8266](README-STM32-eng.md#esp8266) improved (wait until a WLAN connection exists after power-on)
- Display logic and [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor split into dsp.c and monitor.c
- [ESP8266](README-STM32-eng.md#esp8266) routines split into esp8266.c (low-level) and timeserver.c (high-level)
- Various optimisations - among others by using uint_fast8_t
- Various bugfixes

#### STM32 Version 0.7.1

- Port of the software to the STM32F411RE [Nucleo board](README-STM32-eng.md#stm32f401re-nucleo-and-stm32f411re-nucleo)

#### STM32 Version 0.7

- Port of the software to the STM32F401RE [Nucleo board](README-STM32-eng.md#stm32f401re-nucleo-and-stm32f411re-nucleo)
- uart2.c generalised to uart.c (different UARTs possible)
- Bugfix in the UART ring buffer code (interrupt lock)
- Display of the online devices ([ESP8266](README-STM32-eng.md#esp8266), DCF77, EEPROM, [RTC](README-STM32-eng.md#rtc-and-eeprom)) in the terminal
- Various optimisations

#### STM32 Version 0.6

- Configuration of the WLAN module (SSID & key) now via terminal instead of hard-wired in the code.
- Setting the time zone possible. Default is GMT+1, i.e. Central European Time.
- DCF77 and [ESP8266](README-STM32-eng.md#esp8266) module activation automatic - no setting in the code necessary any more.
- I2C lib added (still untested and therefore not yet used).
- I2C [EEPROM](README-STM32-eng.md#rtc-and-eeprom) module added (still untested and therefore not yet used).
- I2C [RTC](README-STM32-eng.md#rtc-and-eeprom) module (DS3231) added (still untested and therefore not yet used).

### ESP8266 Firmware

#### ESP Version 3.0.0T5

- New web interface.
- Numerous changes compared with 2.9.x

#### ESP Version 2.9.5

- Handling of entered special characters such as "&+/" in the web interface. Relevant for SSID, KEY, ticker texts.

#### ESP Version 2.9.2

- Error handling for a corrupt display table in the ESP SPIFFS

#### ESP Version 2.9.0

- Web interface: display layouts moved to the SPIFFS of the ESP8266.
- Web interface: your own display layouts can be uploaded via the web interface.
- Web interface: Ambilight mode Clock: colour of the 5-second markers adjustable.
- Web interface: Ambilight brightness curve.
- Web interface: output format for the ticker date display can be specified.
- Web interface: additional Ambilight timer.
- Web interface: animation "Matrix" in the current display colour, previous Matrix animation: "GreenMatrix".
- Web interface: weather: distinction between current weather and forecast - also in the overlays (FC = forecast).
- Web interface: web interface: new button "Reset EEPROM" in the main menu.
- Web interface: web interface: new button "Reset STM32" in the main menu - only works with ESP-12F.

#### ESP Version 2.8.3

- Overlays: display button reinstated.

#### ESP Version 2.8.2

- Changes to the brightness tables now take effect immediately on the display.

#### ESP Version 2.8.1

- Bugfix: error in Local Update fixed.

#### ESP Version 2.8.0

- New configuration pages in the web interface: Overlays and SPIFFS.
- New: changed menu arrangement of the web interface.
- Overlay icons moved to the SPIFFS of the ESP8266.
- Some minor bugfixes.

#### ESP Version 2.7.3

- New: web interface: play a track with the "Play" button.
- New: new API function via UDP: play a track.
- New: show an overlay with the "Display" button.
- New: new API function via UDP: show an overlay.
- New: page "SPIFFS" - preparation for version 2.8.0

#### ESP Version 2.7.2

- Bugfix: weather data was no longer output.

#### ESP Version 2.7.1

- Bugfix: formatting the flash resulted in an endless loop of the web interface

#### ESP Version 2.7.0

- New web page: "DFPlayer" for playing MP3 tracks on predefined events.
- Web interface: new: power status display
- Web interface: new: DFPlayer status display
- Web interface: new: formatting the ESP8266 SPIFFS file system
- Several bugfixes and more error handling in the source code.

#### ESP Version 2.6.6

- OTA flash of the STM32: the flash content is now only erased immediately before the actual flashing process, i.e. after all consistency checks.

#### ESP Version 2.6.4

- Bugfix in Local Update via OTA: in V2.6.3 the file last downloaded via Remote Update was always flashed.

#### ESP Version 2.6.3

- Various corrections in the STM32 OTA flash routines.

#### ESP Version 2.6.2

- Adaptation of the bootloader to Nucleo STM32F4xx.
- Ambilight mode Clock: 5-second marker can now be switched on and off.

#### ESP Version 2.6.1

- Bugfix: the current date/time was not shown in the web interface.

#### ESP Version 2.6.0

- New: WPS button in the web interface
- New: list of available access points in the web interface.
- New: Ambilight can be switched off via web interface - untested.
- New: switching the Ambilight on/off via timer - untested.
- New: configurable brightness curve with automatic or manual control.
- New: speed control of the ticker texts
- New: OTA update of the STM32 now also possible with upload from the local PC.
- New: configurable host and path for OTA updates - planned for the future release of pre-test versions in the new path "test".

#### ESP Version 2.5.0

- New: support for the ESP8266 ESP-12F
- New: installing updates for ES8266 and STM32 via OTA ("over the air").
- Bugfix: entering a negative temperature correction was changed into a positive value.

#### ESP Version 2.4.0

- New animation "Flicker"
- New pictogram "Fireworks"

#### ESP Version 2.3.0

- Selection of the pictograms "Heart" and "Xmas Tree".

#### ESP Version 2.2.0

- Various improvements in the communication between STM32 and ESP8266

#### ESP Version 2.1.0b

- Bugfix - umlauts in weather texts were not shown correctly. Conversion of the umlauts of openweathermap content from UTF8 to ISO8859 added.

#### ESP Version 2.1.0a

- Bugfix - when switching to AP mode, "0.0.0.0" was wrongly output as IP address instead of 192.168.4.1.

#### ESP Version 2.1.0

- HTML code generator moved to the ESP8266
- Interface to Android devices (command interpreter) moved to the ESP8266

#### ESP Version 1.2.0

- New: output of the WLAN mode: WLAN client or AP

#### ESP Version 1.1.0

- Error in the NTP client fixed: after previous timeouts an old time could be output

### Android App

#### APP Version 2.9.4

Changes:

- Snake control added

#### APP Version 2.6.1

Fixed errors:

- Animation and display lists could not be scrolled
- Title of the animation and mode dialogs was wrong (select %d)
- Display On and Off always showed the message "Display On sent!"

Changes:

- Colour sliders are hidden automatically when rainbow colour animation is selected
- Automatic IP search
- Loading and saving of profiles combined in one dialog
- Show info if there is no network connection at startup

#### APP Version 2.6.0

- New: at startup (or at the push of a button) the current settings are loaded from the clock.
- New: up to four profiles can be created to control the settings for up to four clocks.
- New: gamepad for games such as Tetris

#### APP Version 2.1.0

- All currently intended animations can now be selected completely via the app
- RGBW LED support: under the "Settings" menu it can now be set that RGBW LEDs are used.
- The interface is now "scrollable", i.e. it can be scrolled on smaller mobile devices where not everything fits.

#### APP Version 1.9.0

- New animations Snake, Teletype and Cube can now also be set via the app

#### APP Version 1.8.0

- Manually setting date/time via Menu -> Synchronise
- Selecting the colour animation "Rainbow"

#### APP Version 1.7.0

- Button for temperature display built in
