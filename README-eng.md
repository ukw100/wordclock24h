# WordClock with WS2812

**Deutsche Version:** Diese Dokumentation gibt es auch auf Deutsch: [README.md](README.md)

## Contents

- [Software](#software)
- [Hardware](#hardware)
  - [TSOP31238](#tsop31238)
  - [WS2812](#ws2812)
  - [DS18xx](#ds18xx)
  - [Mini-DFPlayer](#mini-dfplayer)
  - [LDR](#ldr)
  - [DCF77](#dcf77)
  - [Switching the 5 V supply of the LED stripes](#switching-the-5-v-supply-of-the-led-stripes)
  - [Power supply](#power-supply)
- [Assembly tutorial](#assembly-tutorial)
- [Mechanics](#mechanics)
  - [Mounting the WS2812 stripes](#mounting-the-ws2812-stripes)
  - [Spacer boards](#spacer-boards)
  - [Front panels](#front-panels)
  - [3D-printed desktop version of the WC12h](#3d-printed-desktop-version-of-the-wc12h)
- [Group orders](#group-orders)
  - [Group order LED stripes, spacer boards, shields](#group-order-led-stripes-spacer-boards-shields)
  - [WC12h group order front panels](#wc12h-group-order-front-panels)
  - [WC24h group order LED stripes](#wc24h-group-order-led-stripes)
  - [WC24h group order spacer boards](#wc24h-group-order-spacer-boards)
  - [WC24h group order front panels](#wc24h-group-order-front-panels)

---

This project lets you build a 12-hour WordClock and a 24-hour WordClock that is accurate to the minute.

To distinguish the two variants, the 12-hour variant is called **WordClock12h** and the 24-hour variant **WordClock24h** below.

Forum thread (German): https://www.mikrocontroller.net/topic/385955

Tutorial for building the WordClock (German): **[Tutorial - Aufbau WordClock mit WS2812](https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812)** - still work in progress

**WordClock24h:**

<img src="images/WordClock24h-Frontplatte-800x800.png" alt="WordClock24h" width="400"><br><em>WordClock24h</em>

The layout of the WordClock12h cannot be shown here for trademark reasons.

## Documentation

| File | Contents |
|---|---|
| [README-STM32-eng.md](README-STM32-eng.md) | STM32 boards, wiring, flashing, ESP8266, shields, hardware history |
| [README-ESP32-eng.md](README-ESP32-eng.md) | Hardware, firmware and commissioning of the ESP32-S3 variant |
| [README-Bedienung-eng.md](README-Bedienung-eng.md) | Wi-Fi setup, web interface, time server, IR remote control, Android app |
| [README-Anhang-eng.md](README-Anhang-eng.md) | Layouts, API, resources, software version history |

---

## Software

> **New:** The WordClock is also available as a variant with a single ESP32-S3 instead of STM32 and ESP8266, see [ESP32 variant – Overview](README-ESP32-eng.md#esp32-variant--overview).

The software runs on the following STM32 boards:

- Nucleo STM32F401RE or STM32F411RE [Nucleo board](README-STM32-eng.md#stm32f401re-nucleo-and-stm32f411re-nucleo)
- BluePill STM32F103 [STM32F103 BluePill](README-STM32-eng.md#stm32f103c8t6-bluepill)
- BlackPill STM32F401 or STM32F411 [BlackPill board](README-STM32-eng.md#stm32f401cc-blackpill-and-stm32f411ce-blackpill)

The BlackPill board is recommended for future projects. The Nucleo boards need a lot of space, and among the BluePill boards there are often STM32 fakes or clones which are not compatible with the WordClock software.

#### Features

The software is under continuous development. The following items have been implemented:

- Runs on [STM32F4x1 Nucleo](README-STM32-eng.md#stm32f401re-nucleo-and-stm32f411re-nucleo), [STM32F4x1 BlackPill](README-STM32-eng.md#stm32f4x1-blackpill-board) and [STM32F103 BluePill](README-STM32-eng.md#stm32f103c8t6-bluepill)
- Connection of an [ESP8266](README-STM32-eng.md#esp8266) WLAN module with specially adapted firmware
- WPS button to quickly connect the [ESP8266](README-STM32-eng.md#esp8266) WLAN module to the existing network
- Configuration via [web server interface](README-Bedienung-eng.md#web-interface)
- Fetching the time from the internet via NTP
- Remote control with an IR remote control using [IRMP](https://www.mikrocontroller.net/articles/IRMP)
- Remote control via [Android app](README-Bedienung-eng.md#android-app)
- Setting the display mode ("language"), brightness and colour via IR remote control/app/web
- Configurable night times - i.e. automatic switching off at night, also separately for the Ambilight
- Playing MP3 files on certain events or at alarm times (alarm clock) using an optional Mini-DFPlayer
- Support for LED stripes of type [WS2812](#ws2812), [WS2812B](#ws2812), APA102 and SK6812 (RGB and RGBW LEDs)
- Smooth cross-fading of the time or various animations on time changes, e.g. "Explode" or "Matrix"
- Colour animations, e.g. automatic cycling through all rainbow colours ("Rainbow")
- Overlays (icons, scrolling text) on certain fixed or movable calendar dates such as birthday/Easter/Christmas/Advent/New Year's Eve etc.
- Creating your own overlays as a dynamic extension
- **NEW:** Uploading your own display layouts via the web interface
- Automatic brightness control with an [LDR](#ldr) (optional)
- Connection of an external DS3231 [RTC](README-STM32-eng.md#rtc-and-eeprom)
- Connection of an external I2C [EEPROM](README-STM32-eng.md#rtc-and-eeprom)
- Optional connection of a [DCF77](#dcf77) module
- Manual setting of the time via [web server interface](README-Bedienung-eng.md#web-interface) or [Android app](README-Bedienung-eng.md#android-app) if no internet/DCF77 is available
- Optional temperature measurement and display with a [DS18xxx sensor](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)
- Optional weather display via openweathermap.org, also as a pictogram (overlay)
- Separate colour selection for display and Ambilight
- Separately switchable Ambilight with selectable animations: none, "Clock" (circling seconds indicator) and "Rainbow"
- Configuration of a "time switch" for the Ambilight, for example to switch it off at night
- Scrolling text - your own messages and weather reports
- Optional control of the power supply of the LED stripes
- Installing [updates](README-Bedienung-eng.md#update) for ESP8266 ESP-12F and STM32 via OTA ("over the air").
- Games: WCtris (Tetris clone) and Snake, played on the clock display

#### Features of version 3.x

- Support for the STM32F407VET6 BlackBoard.
- BlackBoard: support for 7" SSD1963 TFT displays.
- BlackBoard: operation also by touch on the TFT display (planned).
- BlackBoard: emulation of an EEPROM in the on-board flash memory.
- BlackBoard: use of the CPU-internal RTC as RTC replacement.
- New layout table format, old tables can still be processed.
- ES-IST ("it is") can now also be switched on/off if different combinations exist - currently only relevant for Spanish ("ES LA" / "SON LAS") and Italian ("E L" / "SONO LE").
- Various new layouts such as Italian (WC12h 10x11), Spanish (WC12h 10x11), Polish (WC24h 20x20).
- WC24h: the temperature overlay can now also be shown with large digits.
- Bugfix: switch off automatic brightness control during temperature overlays.
- A common program for the ESP8266, for both [WordClock](README-STM32-eng.md#esp8266) and [uClock](https://www.mikrocontroller.net/articles/uClock).
- Support for the STM32F4x1 BlackPill.

#### Further planned features

- Ambilight menu: additional checkbox "Use Display Brightness" for different colours but the same brightness
- Background colour/brightness for the Ambilight.
- Number of lit LEDs when fading in clock mode
- Daylight colour animation: smooth transition.
- Timer table for the DFPlayer
- Negative correction values for the temperature
- WC24h: digital display of time and temperature
- New overlay "Time" which scrolls "It is hh:mm o'clock" as a ticker...
- Weather ticker: several locations selectable.
- Automatically activating a display mode on a certain date, e.g. Jester on April 1st
- Overlays: time ranges in addition to from-to dates, e.g. 10:00 - 12:30
- Play a gong or similar on the DFPlayer for ticker messages.
- Daylight table editable via the web interface.
- STM32 log book in the web interface.
- Export/import of the (EEPROM) settings.
- Optimisation of the rainbow animation for SK6812 (white).
- Harlequin colour animation (each letter has its own colour).
- Another colour animation: each word has its own colour - possibly with a rainbow effect.
- New animation "Implode".
- Different volumes for alarms, bell mode, speak mode, overlay DFPlayer
- Selectable volume for ad-hoc playback of MP3s via the web interface
- Mood light function.
- Background colour/brightness for the display
- Demo mode: playing all gimmicks
- Simplified operating concept for the IR remote control.
- WC24h: showing the dot matrix "°C" (as an icon?) with the temperature display.
- Games such as TRON and PONG.

#### Download

**IMPORTANT**

**It is essential to install the ESP8266 firmware that matches the STM32 firmware! Older ESP8266 firmware versions will definitely cause malfunctions!**

The rule is: the first two digits A.B of the STM32 version A.B.C must match those of the ESP8266 firmware, the third digit C may differ.

Current STM32 version: **3.1.5 of 29.03.2026**<br />
Current ESP version: **3.1.5 of 02.11.2025**

EmBitz project for STM32 and sources for ESP8266: [Sources on Github](https://github.com/ukw100/wordclock24h)

> **Attention: from version 2.9.0 on, the display tables must be stored in the [SPIFFS](README-Bedienung-eng.md#spiffs), see [SPIFFS](README-Bedienung-eng.md#spiffs). When updating from 2.8.x or older, make sure that the SPIFFS in the ESP8266 is formatted correctly! If in doubt, flash the ESP8266 first, then format the SPIFFS via the web interface and only then flash the STM32.**
>
> If version 2.9.0 or newer is already running, the SPIFFS does not have to be reformatted. From version 3.0 on, LittleFS is used instead of SPIFFS. When changing from 2.x to 3.x, the SPIFFS (or LittleFS) has to be reformatted under the menu item "Files".

Hex and bin files if you want to flash directly - without compiling:

| **Firmware** | **Version** | **Date** | **Download** | **All versions** |
|---|---|---|---|---|
| **ESP32-S3 zero Firmware WC12h** | **[3.1.7](README-ESP32-eng.md#firmware-update-ota)** | 12.12.2026 | [ESP32-wc12h.bin](http://uclock.de/update/ESP32-wc12h.bin) |   |
| **ESP32-S3 zero Firmware WC24h** | **[3.1.7](README-ESP32-eng.md#firmware-update-ota)** | 12.12.2026 | [ESP32-wc24h.bin](http://uclock.de/update/ESP32-wc24h.bin) |   |
| **ESP32-S3 zero Bootloader** (only for new boards) | **[3.1.7](README-ESP32-eng.md#firmware-update-ota)** | 12.12.2026 | [ESP32-bootloader.bin](http://uclock.de/update/ESP32-bootloader.bin) |   |
| **ESP32-S3 zero partition table** (only for new boards) | **[3.1.7](README-ESP32-eng.md#firmware-update-ota)** | 12.12.2026 | [ESP32-partitions.bin](http://uclock.de/update/ESP32-partitions.bin) |   |
| **ESP32-S3 zero boot_app0** (only for new boards) | **[3.1.7](README-ESP32-eng.md#firmware-update-ota)** | 12.12.2026 | [ESP32-boot_app0.bin](http://uclock.de/update/ESP32-boot_app0.bin) |   |
| **WordClock STM32 firmware** all variants | **[3.1.5](README-Anhang-eng.md#stm32-wordclock-software)** | 29.03.2026 | [wordclock-hex.zip](http://uclock.de/update/wordclock-hex.zip) |   |
| **ESP8266 ESP-12F Firmware** | **[3.1.5](README-Anhang-eng.md#esp8266-firmware)** | 02.11.2025 | [ESP-uclock-4M.bin](http://uclock.de/update/ESP-uclock-4M.bin) |   |
| **WordClock Icons** | **2.8.4** | 28.12.2017 | [wordclock-icons.zip](http://uclock.de/update/wordclock-icons.zip) |   |
| **WordClock Tables** | **3.1.12** | 02.11.2025 | [wordclock-tables.zip](http://uclock.de/update/wordclock-tables.zip) |   |
| **Source code WordClock table generator** | **3.1.12** | 02.11.2025 | [make-tables](https://github.com/ukw100/wordclock24h/tree/main/make-tables) |   |
| **[Android app](README-Bedienung-eng.md#android-app)** | **[2.9.4](README-Anhang-eng.md#android-app)** | 26.05.2018 | [WC24h.apk](https://www.mikrocontroller.net/wikifiles/6/6c/WC24h.apk) | [Version history](https://www.mikrocontroller.net/articles/Datei:WC24h.apk) |
| **WCTris Windows/Linux console program** | **2.9.4a** | 02.06.2018 | [Wctris.zip](https://www.mikrocontroller.net/wikifiles/0/01/Wctris.zip) | [Version history](https://www.mikrocontroller.net/articles/Datei:Wctris.zip) |
| **Icon Editor** | **2.9.4** | 26.05.2018 | [icon-editor.zip](https://www.mikrocontroller.net/wikifiles/b/b5/Icon-editor-2.9.zip) | [Version history](https://www.mikrocontroller.net/articles/Datei:Icon-editor-2.9.zip) |

**ESP32-S3:** For an update, `ESP32-wc12h.bin` or `ESP32-wc24h.bin` is sufficient (page *Update* or *Local Update*). A new board additionally needs bootloader, partition table and `boot_app0`. All four files are written to these addresses with [esptool](https://github.com/espressif/esptool) (example WC12h, adjust the COM port):

```text
esptool --chip esp32s3 --port COM8 write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB 0x0000 ESP32-bootloader.bin 0x8000 ESP32-partitions.bin 0x19000 ESP32-boot_app0.bin 0x20000 ESP32-wc12h.bin
```

Which WordClock STM32 firmware to use for which hardware is explained here: [WordClock variants](README-STM32-eng.md#wordclock-variants)

To install the app on Android (outside the Google Play Store), you first have to allow the installation of apps "from unknown sources" on the phone.
In the web browser on the Android device, click the [Download](#download) link; after the download you can carry out the installation.
Alternatively you can use an APK installation program. **APKInstaller for Android** is simple and good and can easily be installed via the Google Play Store. It supports the installation process (information about the *.apk version, installation from SD card..), but is not strictly necessary.

---

## Hardware

### TSOP31238

For optional control with an IR remote control.

Connections on the [Mini shield](README-STM32-eng.md#shield-for-stm32-minidevboard) or [Nucleo shield](README-STM32-eng.md#shield-for-stm32f411-nucleo-board):

```text
  TSOP pin 1 to GND, TSOP pin 2 to 3V3, TSOP pin 3 to Data
```

A low-pass filter (C/R) is additionally used, as also stated in the data sheet.

The smaller brother TSOP4838 can also be connected. Its advantage is that it can be placed better behind a "hole" in the spacer board because its case is simply smaller. However, the pin order is different then:

```text
  TSOP pin 1 to DATA, TSOP pin 2 to GND, TSOP pin 3 to 3V3
```

So the TSOP4838 cannot be connected 1:1 to either of the two shields. But since a 3-wire cable is run to the pin headers anyway, this should not be a problem.

<img src="images/WC-Schaltplan-Mini-Shield-TSOP.png" alt="Schematic"><br><em>Schematic</em>

<img src="images/WC-Mini-Shield-TSOP.png" alt="Connection of the TSOP31238 to the Mini shield" width="400"><br><em>Connection of the TSOP31238 to the Mini shield</em>

**If no IRMP receiver is used, R5 (see schematic) on the shield should be fitted with 100k ohms instead of 100 ohms. Capacitor C1 of the low-pass filter is then omitted. Finally a wire bridge is soldered between the pins 3V3 and Data to ensure a stable state at the data pin of the µC.**

<img src="images/WC-Schaltplan-Mini-Shield-TSOP-Ersatz.png" alt="TSOP replacement"><br><em>TSOP replacement</em>

<img src="images/WC-Mini-Shield-TSOP-Ersatz.png" alt="Replacement of the TSOP31238 on the Mini shield" width="400"><br><em>Replacement of the TSOP31238 on the Mini shield</em>

**From shield version 4 on, without TSOP R5/C1 are not fitted and R15 (NucleoShield) or R16 (MiniDevShield) is fitted with 100k instead.**

<img src="images/TSOP_v4.png" alt="TSOP replacement" width="400"><br><em>TSOP replacement</em>

### WS2812

The WordClock24h uses a 16x18 matrix plus one status LED, the WordClock12h a 10x11 matrix plus 4 minute LEDs.

The [WS2812](#ws2812) LEDs are wired as follows:

##### Connecting the WS2812 stripes for WordClock12h

A custom version of WS2812 stripes is used here - with a pitch of 28.1 mm. This makes the WordClock12h dimensionally compatible with the earlier [Word Clock](https://www.mikrocontroller.net/articles/Word_Clock) project. The advantage is that existing front panels and spacer boards can still be used.

In the WordClock12h every second stripe is "upside down". The following drawing is seen from the front of the clock; when wiring from the back you of course have to mirror it in your mind.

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

M1-M4 are the 4 minute dots in the corners. There is no status LED as in the WordClock24h. Instead, the minute dots are also used for additional status output.

With the Nucleo board and the STM32 BluePill, up to 120 further LEDs are supported as Ambilight behind the letter chain (from software version 2.6.6). They simply have to be connected behind the LED for the last letter in the chain. It is best to start at the bottom left (you are there with LED 114 anyway) and then go clockwise. The number of Ambilight LEDs is variable, at most 120 are possible. Because of the Ambilight mode "Clock" (from software version 2.0.0), exactly 60 LEDs make sense for the Ambilight - 15 on each side. Then they can be used to display the seconds.

The additional Ambilight LEDs have to be taken into account when dimensioning the power supply.

<img src="images/LEDS-Datakabel.jpg" alt="LEDS-Datakabel.jpg" width="400">

##### Connecting the WS2812 stripes for WordClock24h

Standard WS2812 stripes with **60 LEDs per metre** are used. As with the WC12h, every second stripe is "upside down":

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
                                 Status LED                           |
 µC Data -----------------------------O-------------------------------+
```

The same applies to the WC24h: with the Nucleo board (primarily recommended for the WC24h) and with the BluePill (also usable for the WC24h), up to 120 further LEDs are supported as Ambilight behind the letter chain from software version 2.6.6. They simply have to be connected behind the LED for the last letter in the chain. It is best to start at the bottom left (you are there with LED 289 anyway) and then go clockwise. The number of Ambilight LEDs is variable, at most 120 are possible. Because of the Ambilight mode "Clock" (from software version 2.0.0), exactly 60 LEDs make sense for the Ambilight - 15 on each side. Then they can be used to display the seconds.

The additional Ambilight LEDs have to be taken into account when dimensioning the power supply.

##### WS2812 connections on the shield

The DI input of the LED stripe is connected to the WS2812 pin of the shield with as short a cable as possible, see picture.

In rare cases the WS2812 LEDs cannot cope with a 3.3 V level at their input. The result is wrong colours or failures of individual LEDs. For this case the shields from version v3 on have a 1k8 pull-up resistor between DI and 5V. The STM32 software detects the pull-up resistor automatically at boot and then switches the data output to open-drain operation. The high level at the first connected LED is then almost 5 V instead of 3.3 V.

<img src="images/WC-Mini-Shield-WS2812.png" alt="WS2812 data connection on the Mini shield" width="400"><br><em>WS2812 data connection on the Mini shield</em>

Every second row (1st, 3rd, 5th etc.) of the stripes is connected by ribbon cable to the power supply of the WS2812 stripes. The ribbon cable connector on the shield serves this purpose. It provides +5V and GND 16 times each, see picture.
The 1, and thus the upper row, is 5V, the 2, and thus the lower row, GND.

Ambilight:

If Ambilight LEDs are used additionally, each side is also connected separately to the power supply to counteract the voltage drop.

- With the WC12 the three still unused pin pairs of the box header can be used for this.
- With the WC24h the voltage has to be tapped elsewhere.

<img src="images/WC-Mini-Shield-WS2812-Power.png" alt="Power supply of the WS2812 on the Mini shield" width="400"><br><em>Power supply of the WS2812 on the Mini shield</em>

### DS18xx

**Optional:** [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) as temperature sensor

Supported are:

- DS1820
- DS18S20
- DS1822
- DS18B20

Connections on the shield:

- DS18xx GND (pin 1) to GND
- DS18xx DQ  (pin 2) to B5 (Mini) or D2 (Nucleo)
- DS18xx VDD (pin 3) to 3V3

A 4.7k pull-up resistor for reliable operation of the One-Wire bus is provided on the shields.
The DS18xx should not be placed near heat sources, so it is best not to solder it directly to the shield, but to mount it in the lower pocket of the spacer board. Insulate the leads of the DS18XX, e.g. with heat-shrink tubing, so that no short circuit to the heat sink can occur.
Furthermore, because of the low self-heating of the DS18XX sensors, it is recommended to glue the sensor with a thermal pad/adhesive onto a small heat sink.

**If no DS18xx temperature sensor is connected, the temperature is determined by the RTC (DS3231).**

<img src="images/WC-Mini-Shield-DS1820.png" alt="DS1820 on the Mini shield" width="400"><br><em>DS1820 on the Mini shield</em>

### Mini-DFPlayer

With the optional Mini-DFPlayer, MP3 files can be played in response to certain events or at certain times.

|   |   |
|---|---|
| Connections on the shield:<br>**Nucleo:**<br>&bull; DFPlayer RX to PB6 (STM324xx TX ALT1)<br>&bull; DFPlayer TX to PB7 (STM324xx RX ALT1)<br>&bull; DFPlayer Vcc to 5V<br>&bull; DFPlayer GND to GND<br>**Mini shield:**<br>&bull; DFPlayer RX via 1K resistor to PB10 (STM32F103 TX)<br>&bull; DFPlayer TX to PB11 (STM32F103 RX)<br>&bull; DFPlayer Vcc to 5V<br>&bull; DFPlayer GND to GND<br>In individual cases there may be humming when supplied with 5V. Therefore a 1K resistor should be inserted between TX of the STM32 and RX of the DFPlayer. It is already provided on the newer shields.<br>Source: https://www.dfrobot.com/wiki/index.php/DFPlayer_Mini_SKU:DFR0299<br>If the DFPlayer still hisses continuously in "standby", the following hint from the forum helps: [Post: WordClock mit WS2812](https://www.mikrocontroller.net/topic/385955?page=21#5314913)<br>More information: **[DFPlayer configuration](README-Bedienung-eng.md#dfplayer)** | <img src="images/Anschluss-DFPlayer.png" alt="DFPlayer connection" width="400"><br><img src="images/DFPlayer-Pinout.png" alt="DFPlayer pinout" width="400"> |

### LDR

**Optional**: photoresistor (LDR) for measuring the light intensity, which automatically controls the brightness of the LEDs depending on the ambient light.

The LDR07 from Reichelt, or the replacement "A 906011", should be used as LDR. If the "A 906032" from Reichelt, recommended at one time, is still used, R1 = 10K is better.

**If no [LDR](#ldr) is used, the 10k pull-up (R2) has to be soldered in on the shield; R1 is then not fitted.**

**If the LDR is used, resistor R2 must not be soldered in!**

<img src="images/WC-Schaltplan-LDR.png" alt="Schematic LDR on the Mini shield"><br><em>Schematic LDR on the Mini shield</em>

<img src="images/WC-Mini-Shield-LDR.png" alt="LDR connection on the Mini shield" width="400"><br><em>LDR connection on the Mini shield</em>

### DCF77

**Optional**: DCF77 module

Connections on the shield:

- DCF77 GND to GND
- DCF77 V+ to 3.3V
- DCF77 Out to Data
- DCF77 PON to PON

The software was tested with the Reichelt DCF77 module, which however only has moderate reception. PON can be left open with the Reichelt module; with the Pollin DCF77-1, PON should be connected.

If a DCF77 module with an open-collector output is used, a 100k pull-up (to 3.3V) additionally has to be connected to Data.

**New from version 2.8.3: DCF77 reception is only evaluated when the LED display is switched off. Reason: in most cases the WS2812 LEDs disturb DCF77 reception.**

<img src="images/WC-Mini-Shield-DCF77.png" alt="DCF77 on the Mini shield" width="400"><br><em>DCF77 on the Mini shield</em>

**If NO DCF module is used, the 100k resistor R3 has to be soldered in to keep the µC input at a stable level - but only then! The other components in the schematic are omitted without replacement.**

<img src="images/WC-Schaltplan-Mini-Shield-DCF77.png" alt="Schematic DCF77 on the Mini shield"><br><em>Schematic DCF77 on the Mini shield</em>

### Switching the 5 V supply of the LED stripes

When the LED stripes are switched off, the 5 V supply voltage can be switched off in addition to the data, if desired. Depending on the number of LEDs, the consumption drops by 1 W to 2 W (--> about 3 - 5 EUR per year). Otherwise the controller on the WS2812 is only told that all channels should currently be off.

The supply voltage is then switched off with the components shown in the schematic excerpt. The diode limits the voltage at D IN to 0.3 V in case data pulses are present while the supply voltage is switched off – which the software also prevents.

From V3 of the shields on, a wire bridge has to be soldered in if the voltage switch-off is not used.

<img src="images/WS2818_Schalten_1.png" alt="Schematic excerpt: switching the supply voltage"><br><em>Schematic excerpt: switching the supply voltage</em>

### Power supply

The WordClock24h needs a (plug-in) power supply with an output voltage of 5 V and a current rating of 4 A.

An example is listed in the [parts list](README-STM32-eng.md#parts-list-for-wc12h-or-wc24h-and-sources-of-supply) – comparable power supplies from other suppliers such as eBay or AliExpress etc. can also be used.

It is important to measure the output voltage of the power supply before putting the WordClock into operation, because in rare cases the output voltage of the power supply is higher than the maximum of 5.3 V permitted for the WS2812B LEDs.

For a WordClock12h without Ambilight, a power supply with a rating of 1 A - 2 A is sufficient.

The cross-section of the wiring from the power supply to the WordClock has to be chosen such that at least 4.75 V are present at the terminals of the shield even with the LEDs switched on.

For a WordClock12h without Ambilight and a cable length of 2 m, a cross-section of 2x0.5 mm² is sufficient.

The cross-section needed for a WordClock24h, possibly with Ambilight, can be estimated with a tool such as

https://www.opendcc.de/info/verdrahtung/wiring.html

**If you do not have the appropriate knowledge and experience in handling 230 V mains voltage, you should definitely use a plug-in or desktop power supply.**

---

## Assembly tutorial

A tutorial (German) for building the WordClock can be found here: **[Tutorial - Aufbau WordClock mit WS2812](https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812)** - still work in progress.

---

## Mechanics

### Mounting the WS2812 stripes

**WordClock24h:**

It is best to use a 1 mm thick aluminium plate (for WC24h with the new spacer board ("V2") 310 mm x 310 mm, for WC24h with the "old" spacer board 300 mm x 300 mm). The WS2812 LED stripes can not only be glued onto it easily, the aluminium plate also serves to dissipate heat. You can either buy the plate directly from one of the eBay dealers or have it cut to size for about 3.50 euros.

Cut the LED strip into 16 stripes of 18 LEDs each. Before gluing them onto the LED plate, you should stick one strip of adhesive tape vertically on the left and one on the right of the aluminium plate, since it has turned out that the cut edges of the stripes tend to form a short circuit with the aluminium plate.

The LED stripes are then glued on in a zigzag (accordion) pattern. Every 2nd stripe is upside down. The advantage is that the connections between the stripes are as short as possible. On the right side you then connect +5V to +5V, GND to GND and DO to DI - see picture. So you connect the first stripe to the second, the third to the fourth and so on.

On the left side you only connect DO to DI, i.e. the second stripe to the third, the fourth to the fifth etc. At the remaining solder points +5V and GND, solder the power supply to every *second* stripe (1, 3, 5 etc.). It is practical to use a 16-wire ribbon cable crimped onto a ribbon cable connector. Pins 1 and 2 then go to 5V/GND of the first stripe, 3 and 4 to 5V/GND of the third stripe and so on. With about 2 m of ribbon cable the complete clock can be wired.

Then, with a 16-pin box header soldered onto a perfboard, the power supply can simply be plugged in without any risk of reverse polarity. Under the perfboard the even pins and the odd pins are each connected with a copper wire. The power supply can then be connected with a 2-pin screw terminal on the perfboard - see picture. If one of the shields from the group order is used, the perfboard is **not** needed - the power supply for the stripes is included on the shields.

When connecting the data signal, note that the status LED is connected first and the signal then goes from it on to the plate, [see diagram](#connecting-the-ws2812-stripes-for-wordclock24h). The intended placement of the status LED in the spacer board is [shown in the spacer board chapter](#word-clock-24h).
Since with the WC24h all 8 wire pairs of the ribbon cable are already occupied by the stripes, the voltage for the status LED can conveniently be taken from the free +5V and GND pads of the last LED stripe of the plate.

<img src="images/Wclock24h-WS2812-auf-Alu-Platte.jpg" alt="16 WS2812 stripes on an aluminium plate" width="400"><br><em>16 WS2812 stripes on an aluminium plate</em><br>
<img src="images/Wclock24h-16-pol-Wanne.png" alt="16-pin box header for connecting the power supply and the stripes" width="400"><br><em>16-pin box header for connecting the power supply and the stripes</em><br>
<img src="images/Wclock24h-Spannungsvergung-Streifen.jpg" alt="Connecting the stripes to the power supply" width="400"><br><em>Connecting the stripes to the power supply</em>

**WordClock12h:**

It is best to use an aluminium plate (1 mm x 310 mm x 310 mm).
The assembly is analogous to the WordClock 24h. The difference is that the WC12h uses the LED stripes with the special pitch, cut into 10 stripes of 11 LEDs, plus 4 single LEDs for the minute indicators in the corners.<br>
The stripes are then connected in the same way as described above.

<img src="images/Aufbau_WC12h_WS2812.jpg" alt="Assembly WC12h WS2812" width="400">
Assembled WC12h with WS2812 stripes.

**Alternative connection of the LED stripes using PCB strips:**

Connecting the WS2812 LED stripes with the PCB strips from this [GitHub project](https://github.com/sauttefk/WordClockStripeConnector/) is considerably faster, easier and tidier.
The alignment on the aluminium sheet and the spacing between the LED stripes are given automatically.

<img src="images/WordClockStripeConnector12h-assembly.jpg" alt="Connecting the LEDs of the WordClock12h with PCB strips" width="400"><br><em>Connecting the LEDs of the WordClock12h with PCB strips</em>

### Spacer boards

There are 4 variants of the spacer boards in total.<br>
Two variants (with and without Ambilight recesses) each for the WordClock 12h and for the WordClock 24h.

##### Word Clock 12h

The Word Clock 12h uses 4 corner points for the minute display and at the same time also for the status display.

Variant 1: WordClock 12h WITHOUT Ambilight recesses

<img src="images/WC12h_Boden_ohne_Hinten.jpeg" alt="Back side" width="400"><br><em>Back side</em>

<img src="images/WC12h_Boden_ohne_Vorne.jpeg" alt="Front side" width="400"><br><em>Front side</em>

Variant 2: WordClock 12h WITH Ambilight recesses

<img src="images/WC12h_Boden_mit_Hinten.jpeg" alt="Back side" width="400"><br><em>Back side</em>

<img src="images/WC12h_Boden_mit_Vorne.jpeg" alt="Front side" width="400"><br><em>Front side</em>

##### Word Clock 24h

The WC24h front panel has three dots at the bottom. These are originally intended for the following parts (looking at the spacer board from the front):

- Left: LDR/photoresistor for brightness measurement (optional)
- Middle: (only one) status LED
- Right: IR TSOP receiver for control by infrared remote control (optional).

Variant 1: WordClock 24h v2 WITHOUT Ambilight

<img src="images/WC24h_Boden_Rueckseite.jpeg" alt="Back side" width="400"><br><em>Back side</em>

<img src="images/WC24h_Boden_Vorderseite.jpeg" alt="Front side" width="400"><br><em>Front side</em>

<img src="images/WC24h_Boden_Rueckseite_schraeg.jpeg" alt="Back side, angled" width="400"><br><em>Back side, angled</em>

Variant 2: WordClock 24h v2 with Ambilight

<img src="images/WC24h_MIT_Ambilight-innen.jpg" alt="Back side" width="400"><br><em>Back side</em>

<img src="images/WC24h_MIT_Ambilight-aussen.jpg" alt="Front side" width="400"><br><em>Front side</em>

### Front panels

#### WC12h stainless steel front panels

<img src="images/Edelstahl092.jpg" alt="Hole" width="400"><br><em>Hole</em><img src="images/Edelstahl116.jpg" alt="Letter" width="400"><br><em>Letter</em>

For building it yourself, here is the DXF file [EdelstahlFrontV2.dxf](https://www.mikrocontroller.net/wikifiles/e/e9/EdelstahlFrontV2.dxf)
ATTENTION: the data of this file has to be enlarged by a factor of 10!
Otherwise a 45x45 mm plate will arrive. 8-(

Key data of the stainless steel panel:

- Dimensions: approx. 450x450x1 mm
- laser cut according to the dxf specification
- Material 1.4301-2G
- ground/brushed on one side with K320
- without further finishing
- Layout differs from the original clock

The font used is Lucida Console, but extended. The font has bridges so that free island parts (e.g. the inner part of O) are not loose. Each bridge is at least 2 mm wide.

The letters are laser cut accordingly and still have to be fitted with a diffuser from behind. The diffuser is not part of the offer.

Notes on the diffuser can be found here (German): <br />
http://christians-bastel-leben.blogspot.de/2012/04/diffusorfolien.html

The author tested the foils with the black plate and says the best results were obtained with the following foil:<br />
http://www.plexiglas-shop.com/DE/de/plexiglas-folie-5m9m5apyxic/plexiglas-folie-weiss-99532-gt-1-0-mm-iqq6a1wurpd~p.html

### 3D-printed desktop version of the WC12h

<img src="images/WC12h_desk_printed.JPG" alt="WC12h_desk_printed.JPG" width="400">

If you have access to a 3D printer with a print area >= 180x190 mm, you will find 3D models for all supported language versions of the software on Thingiverse. The models of the WC12h are quite easy to print and should be feasible with pretty much any device. If a version with a built-in diffuser is to be printed, the project stands or falls with the alignment of the print bed. An offset of just 0.1 mm over the entire surface can affect the print result quite negatively. But owners of such devices usually know the pitfalls. If your print bed is not really straight or not cleanly aligned, you can simply print a version without diffuser and make the diffuser yourself (greaseproof paper, frosted film, etc.).<br>
<img src="images/WC12h_desk_beleuchtet.jpg" alt="WC12h_desk_beleuchtet.jpg" width="400">
<br>
Because of the small size of the clock, the display matrix of the 3D models is designed for the spacing of a 90 LED/m strip (11.11 mm), which can be bought e.g. on eBay, AliExpress and the like. At the beginning of the year I paid about 12 USD including shipping for one metre of WS2812B with 90 LEDs per metre on AliExpress; with 2 metres you therefore have costs of a little over 22 euros for the stripes.<br>
**Update 10/2017**: because of the now poor availability of 90 LED/m, I have added models for 96 LED/m stripes.<br>
<br>
As for Ambilight, there are 2 different covers to choose from, with which you can use e.g. the second hand of the clock or the Ambilight as case lighting. Each cover has a circle for mounting the stripes. The circumference of the circles is calculated for 30 LEDs of a 60 LED per metre strip, or 60 LEDs of a 144 LED per metre strip. Take care not to mix different LED types here (e.g. SK6812 for the matrix and WS2812 for the Ambilight)! I personally have had good experiences with the LEDs from "BTF Lighting" on AliExpress.

Here you get to the [WordClock 12h (desk clock edition) on Thingiverse](http://www.thingiverse.com/thing:2130830)<br>

---

## Group orders

### Group order LED stripes, spacer boards, shields

Since requests for group orders regarding LED stripes, spacer boards and shields have ceased completely, no new group orders are offered any more.

### WC12h group order front panels

The patent attorneys and lawyers representing Biegert & Funk Product GmbH & Co KG have sent a cease-and-desist declaration, to be signed at short notice, because of possible infringement of registered designs.

Therefore no more orders are accepted, i.e. no more front panels are offered.

### WC24h group order LED stripes

A group order of the LED stripes for the WC24h is currently not planned, since WS2812 stripes with the standard pitch of 60 LEDs/m are needed here. These are very easy to get on eBay or Amazon.

### WC24h group order spacer boards

No more group orders are offered for the WC24 spacer boards either.

### WC24h group order front panels

The patent attorneys and lawyers representing Biegert & Funk Product GmbH & Co KG have sent a cease-and-desist declaration, to be signed at short notice, because of possible infringement of registered designs.

Therefore no more orders are accepted, i.e. no more front panels are offered.
