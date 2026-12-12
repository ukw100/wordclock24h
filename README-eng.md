# WordClock with WS2812

**Deutsche Version:** Diese Dokumentation gibt es auch auf Deutsch: [README.md](README.md)

## Contents

- [Software](#software)
- [Hardware](#hardware)
  - [STM32F103C8T6 BluePill](#stm32f103c8t6-bluepill)
  - [STM32F401CC BlackPill and STM32F411CE BlackPill](#stm32f401cc-blackpill-and-stm32f411ce-blackpill)
  - [STM32F401RE Nucleo and STM32F411RE Nucleo](#stm32f401re-nucleo-and-stm32f411re-nucleo)
  - [STM32F4x1 BlackPill Board](#stm32f4x1-blackpill-board)
  - [TSOP31238](#tsop31238)
  - [WS2812](#ws2812)
  - [DS18xx](#ds18xx)
  - [Mini-DFPlayer](#mini-dfplayer)
  - [LDR](#ldr)
  - [DCF77](#dcf77)
  - [ESP8266](#esp8266)
  - [User button](#user-button)
  - [WPS button](#wps-button)
  - [RTC and EEPROM](#rtc-and-eeprom)
  - [AMS1117 3.3 V voltage regulator module](#ams1117-33-v-voltage-regulator-module)
  - [Switching the 5 V supply of the LED stripes](#switching-the-5-v-supply-of-the-led-stripes)
  - [Power supply](#power-supply)
  - [Connecting a USB-UART adapter](#connecting-a-usb-uart-adapter)
  - [Wiring table](#wiring-table)
  - [Parts list for WC12h or WC24h and sources of supply](#parts-list-for-wc12h-or-wc24h-and-sources-of-supply)
- [Getting started](#getting-started)
  - [Procedure](#procedure)
  - [Flashing the STM32 MiniDevBoard](#flashing-the-stm32-minidevboard)
  - [Logging](#logging)
  - [Configuring the WLAN module](#configuring-the-wlan-module)
  - [Web interface](#web-interface)
  - [Time server](#time-server)
  - [IR remote control](#ir-remote-control)
  - [Android app](#android-app)
- [ESP32 variant – Overview](#esp32-variant--overview)
  - [What is different?](#what-is-different)
  - [Not included](#not-included)
  - [State of testing](#state-of-testing)
- [ESP32 variant – Hardware](#esp32-variant--hardware)
  - [Board](#board)
  - [Pin assignment](#pin-assignment)
  - [Schematic](#schematic)
  - [Bill of materials](#bill-of-materials)
  - [Requirements for the PCB](#requirements-for-the-pcb)
  - [IR receiver (IRMP)](#ir-receiver-irmp)
  - [Note on the level shifter](#note-on-the-level-shifter)
- [ESP32 variant – Software and commissioning](#esp32-variant--software-and-commissioning)
  - [Installing PlatformIO](#installing-platformio)
  - [Building the firmware](#building-the-firmware)
  - [Flashing via USB](#flashing-via-usb)
  - [Log via USB](#log-via-usb)
  - [First start](#first-start)
  - [Web interface of the ESP32 variant](#web-interface-of-the-esp32-variant)
  - [Firmware update (OTA)](#firmware-update-ota)
  - [Partitions and file system](#partitions-and-file-system)
  - [Architecture](#architecture)
  - [Known issues](#known-issues)
- [FAQ](#faq)
  - [OTA](#ota)
- [Assembly tutorial](#assembly-tutorial)
- [Mechanics](#mechanics)
  - [Mounting the WS2812 stripes](#mounting-the-ws2812-stripes)
  - [Spacer boards](#spacer-boards)
  - [Front panels](#front-panels)
  - [Shields for STM32 MiniDev and Nucleo board](#shields-for-stm32-minidev-and-nucleo-board)
  - [3D-printed desktop version of the WC12h](#3d-printed-desktop-version-of-the-wc12h)
- [Group orders](#group-orders)
  - [Group order LED stripes, spacer boards, shields](#group-order-led-stripes-spacer-boards-shields)
  - [WC12h group order front panels](#wc12h-group-order-front-panels)
  - [WC24h group order LED stripes](#wc24h-group-order-led-stripes)
  - [WC24h group order spacer boards](#wc24h-group-order-spacer-boards)
  - [WC24h group order front panels](#wc24h-group-order-front-panels)
- [Appendix](#appendix)
  - [Layouts](#layouts)
  - [API](#api)
  - [History of hardware versions](#history-of-hardware-versions)
  - [Connecting the ESP8266 ESP-01](#connecting-the-esp8266-esp-01)
  - [Converting from ESP-01 to ESP-12F](#converting-from-esp-01-to-esp-12f)
  - [Resources (.DXF, CAD/.STEP)](#resources-dxf-cadstep)
  - [History of software versions](#history-of-software-versions)

---

This project lets you build a 12-hour WordClock and a 24-hour WordClock that is accurate to the minute.

To distinguish the two variants, the 12-hour variant is called **WordClock12h** and the 24-hour variant **WordClock24h** below.

Forum thread (German): https://www.mikrocontroller.net/topic/385955

Tutorial for building the WordClock (German): **[Tutorial - Aufbau WordClock mit WS2812](https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812)** - still work in progress

**WordClock24h:**

<img src="images/WordClock24h-Frontplatte-800x800.png" alt="WordClock24h" width="400"><br><em>WordClock24h</em>

The layout of the WordClock12h cannot be shown here for trademark reasons.

## Software

> **New:** The WordClock is also available as a variant with a single ESP32-S3 instead of STM32 and ESP8266, see [ESP32 variant – Overview](#esp32-variant--overview).

The software runs on the following STM32 boards:

- Nucleo STM32F401RE or STM32F411RE [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo)
- BluePill STM32F103 [STM32F103 BluePill](#stm32f103c8t6-bluepill)
- BlackPill STM32F401 or STM32F411 [BlackPill board](#stm32f401cc-blackpill-and-stm32f411ce-blackpill)

The BlackPill board is recommended for future projects. The Nucleo boards need a lot of space, and among the BluePill boards there are often STM32 fakes or clones which are not compatible with the WordClock software.

#### Features

The software is under continuous development. The following items have been implemented:

- Runs on [STM32F4x1 Nucleo](#stm32f401re-nucleo-and-stm32f411re-nucleo), [STM32F4x1 BlackPill](#stm32f4x1-blackpill-board) and [STM32F103 BluePill](#stm32f103c8t6-bluepill)
- Connection of an [ESP8266](#esp8266) WLAN module with specially adapted firmware
- WPS button to quickly connect the [ESP8266](#esp8266) WLAN module to the existing network
- Configuration via [web server interface](#web-interface)
- Fetching the time from the internet via NTP
- Remote control with an IR remote control using [IRMP](https://www.mikrocontroller.net/articles/IRMP)
- Remote control via [Android app](#android-app)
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
- Connection of an external DS3231 [RTC](#rtc-and-eeprom)
- Connection of an external I2C [EEPROM](#rtc-and-eeprom)
- Optional connection of a [DCF77](#dcf77) module
- Manual setting of the time via [web server interface](#web-interface) or [Android app](#android-app) if no internet/DCF77 is available
- Optional temperature measurement and display with a [DS18xxx sensor](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)
- Optional weather display via openweathermap.org, also as a pictogram (overlay)
- Separate colour selection for display and Ambilight
- Separately switchable Ambilight with selectable animations: none, "Clock" (circling seconds indicator) and "Rainbow"
- Configuration of a "time switch" for the Ambilight, for example to switch it off at night
- Scrolling text - your own messages and weather reports
- Optional control of the power supply of the LED stripes
- Installing [updates](#update) for ESP8266 ESP-12F and STM32 via OTA ("over the air").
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
- A common program for the ESP8266, for both [WordClock](#esp8266) and [uClock](https://www.mikrocontroller.net/articles/uClock).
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

> **Attention: from version 2.9.0 on, the display tables must be stored in the [SPIFFS](#spiffs), see [SPIFFS](#spiffs). When updating from 2.8.x or older, make sure that the SPIFFS in the ESP8266 is formatted correctly! If in doubt, flash the ESP8266 first, then format the SPIFFS via the web interface and only then flash the STM32.**
>
> If version 2.9.0 or newer is already running, the SPIFFS does not have to be reformatted. From version 3.0 on, LittleFS is used instead of SPIFFS. When changing from 2.x to 3.x, the SPIFFS (or LittleFS) has to be reformatted under the menu item "Files".

Hex and bin files if you want to flash directly - without compiling:

| **Firmware** | **Version** | **Date** | **Download** | **All versions** |
|---|---|---|---|---|
| **ESP32-S3 zero Firmware WC12h** | **[3.1.7](#firmware-update-ota)** | 12.12.2026 | [ESP32-wc12h.bin](http://uclock.de/update/ESP32-wc12h.bin) |   |
| **ESP32-S3 zero Firmware WC24h** | **[3.1.7](#firmware-update-ota)** | 12.12.2026 | [ESP32-wc24h.bin](http://uclock.de/update/ESP32-wc24h.bin) |   |
| **ESP32-S3 zero Bootloader** (only for new boards) | **[3.1.7](#firmware-update-ota)** | 12.12.2026 | [ESP32-bootloader.bin](http://uclock.de/update/ESP32-bootloader.bin) |   |
| **ESP32-S3 zero partition table** (only for new boards) | **[3.1.7](#firmware-update-ota)** | 12.12.2026 | [ESP32-partitions.bin](http://uclock.de/update/ESP32-partitions.bin) |   |
| **ESP32-S3 zero boot_app0** (only for new boards) | **[3.1.7](#firmware-update-ota)** | 12.12.2026 | [ESP32-boot_app0.bin](http://uclock.de/update/ESP32-boot_app0.bin) |   |
| **WordClock STM32 firmware** all variants | **[3.1.5](#stm32-wordclock-software)** | 29.03.2026 | [wordclock-hex.zip](http://uclock.de/update/wordclock-hex.zip) |   |
| **ESP8266 ESP-12F Firmware** | **[3.1.5](#esp8266-firmware)** | 02.11.2025 | [ESP-uclock-4M.bin](http://uclock.de/update/ESP-uclock-4M.bin) |   |
| **WordClock Icons** | **2.8.4** | 28.12.2017 | [wordclock-icons.zip](http://uclock.de/update/wordclock-icons.zip) |   |
| **WordClock Tables** | **3.1.12** | 02.11.2025 | [wordclock-tables.zip](http://uclock.de/update/wordclock-tables.zip) |   |
| **Source code WordClock table generator** | **3.1.12** | 02.11.2025 | [make-tables](https://github.com/ukw100/wordclock24h/tree/main/make-tables) |   |
| **[Android app](#android-app)** | **[2.9.4](#android-app-1)** | 26.05.2018 | [WC24h.apk](https://www.mikrocontroller.net/wikifiles/6/6c/WC24h.apk) | [Version history](https://www.mikrocontroller.net/articles/Datei:WC24h.apk) |
| **WCTris Windows/Linux console program** | **2.9.4a** | 02.06.2018 | [Wctris.zip](https://www.mikrocontroller.net/wikifiles/0/01/Wctris.zip) | [Version history](https://www.mikrocontroller.net/articles/Datei:Wctris.zip) |
| **Icon Editor** | **2.9.4** | 26.05.2018 | [icon-editor.zip](https://www.mikrocontroller.net/wikifiles/b/b5/Icon-editor-2.9.zip) | [Version history](https://www.mikrocontroller.net/articles/Datei:Icon-editor-2.9.zip) |

**ESP32-S3:** For an update, `ESP32-wc12h.bin` or `ESP32-wc24h.bin` is sufficient (page *Update* or *Local Update*). A new board additionally needs bootloader, partition table and `boot_app0`. All four files are written to these addresses with [esptool](https://github.com/espressif/esptool) (example WC12h, adjust the COM port):

```text
esptool --chip esp32s3 --port COM8 write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB 0x0000 ESP32-bootloader.bin 0x8000 ESP32-partitions.bin 0x19000 ESP32-boot_app0.bin 0x20000 ESP32-wc12h.bin
```

Which WordClock STM32 firmware to use for which hardware is explained here: [WordClock variants](#wordclock-variants)

To install the app on Android (outside the Google Play Store), you first have to allow the installation of apps "from unknown sources" on the phone.
In the web browser on the Android device, click the [Download](#download) link; after the download you can carry out the installation.
Alternatively you can use an APK installation program. **APKInstaller for Android** is simple and good and can easily be installed via the Google Play Store. It supports the installation process (information about the *.apk version, installation from SD card..), but is not strictly necessary.

#### WordClock variants

The following hardware variants are supported:

- Clock display WC24h and WC12h
- Microcontrollers: STM32F103 (Mini Development Board aka BluePill), STM32F401 (Nucleo and BlackPill) and STM32F411 (Nucleo and BlackPill)
- LED stripes: WS2812-GRB, WS2812-RGB, SK6812-RGB, SK6812-RGBW and APA102

For each of these combinations there is a special hex file for flashing the STM32. The file name is composed of the three parts mentioned above.

##### Part 1 - WordClock

- wc12h - WordClock 12H
- wc24h - WordClock 24H

##### Part 2 - Microcontroller board

- stm32f103 for STM32F103 BluePill
- stm32f401 for STM32F401 Nucleo
- stm32f411 for STM32F411 Nucleo
- stm32f401cc-8 for STM32F401CC BlackPill with 8 MHz crystal
- stm32f401cc-25 for STM32F401CC BlackPill with 25 MHz crystal
- stm32f411ce-8 for STM32F411CE BlackPill with 8 MHz crystal
- stm32f411ce-25 for STM32F411CE BlackPill with 25 MHz crystal

##### Part 3 - LEDs

- ws2812-grb for WS2812 with colour order GRB (default)
- ws2812-rgb for WS2812 with colour order RGB
- sk6812-rgb for SK6812 with colour order RGB
- sk6812-rgbw for SK6812 with colour order RGBW
- apa102 for APA102 LEDs

This results in the following file names:

**Firmware variants**

| **Controller** | **File name** | **Properties** |
|---|---|---|
| **WordClock12h STM32F103 BluePill** |   |   |
|   | wc12h-stm32f103-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc12h-stm32f103-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc12h-stm32f103-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc12h-stm32f103-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc12h-stm32f103-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F401 Nucleo** |   |   |
|   | wc12h-stm32f401-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc12h-stm32f401-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc12h-stm32f401-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc12h-stm32f401-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc12h-stm32f401-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F401 BlackPill 8MHz** |   |   |
|   | wc12h-stm32f401cc-8-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc12h-stm32f401cc-8-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc12h-stm32f401cc-8-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc12h-stm32f401cc-8-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc12h-stm32f401cc-8-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F401 BlackPill 25MHz** |   |   |
|   | wc12h-stm32f401cc-8-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc12h-stm32f401cc-25-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc12h-stm32f401cc-25-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc12h-stm32f401cc-25-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc12h-stm32f401cc-25-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F411 Nucleo** |   |   |
|   | wc12h-stm32f411-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc12h-stm32f411-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc12h-stm32f411-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc12h-stm32f411-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc12h-stm32f411-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F411 BlackPill 8MHz** |   |   |
|   | wc12h-stm32f411ce-8-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc12h-stm32f411ce-8-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc12h-stm32f411ce-8-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc12h-stm32f411ce-8-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc12h-stm32f411ce-8-apa102.hex | APA RGB LEDs |
| **WordClock12h STM32F411 BlackPill 25MHz** |   |   |
|   | wc12h-stm32f411ce-8-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc12h-stm32f411ce-25-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc12h-stm32f411ce-25-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc12h-stm32f411ce-25-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc12h-stm32f411ce-25-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F103 BluePill** |   |   |
|   | wc24h-stm32f103-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f103-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f103-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f103-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f103-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F401 Nucleo** |   |   |
|   | wc24h-stm32f401-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f401-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f401-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f401-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f401-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411 Nucleo** |   |   |
|   | wc24h-stm32f411-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f411-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f411-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f411-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f411-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F401 BlackPill 8MHz** |   |   |
|   | wc24h-stm32f401cc-8-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f401cc-8-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f401cc-8-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f401cc-8-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f401cc-8-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F401 BlackPill 25MHz** |   |   |
|   | wc24h-stm32f401cc-25-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f401cc-25-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f401cc-25-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f401cc-25-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f401cc-25-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411** |   |   |
|   | wc24h-stm32f411-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f411-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f411-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f411-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f411-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411 BlackPill 8MHz** |   |   |
|   | wc24h-stm32f411ce-8-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f411ce-8-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f411ce-8-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f411ce-8-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f411ce-8-apa102.hex | APA RGB LEDs |
| **WordClock24h STM32F411 BlackPill 25MHz** |   |   |
|   | wc24h-stm32f411ce-8-ws2812-grb.hex | WS2812 with colour order GRB (**Standard**) |
|   | wc24h-stm32f411ce-25-ws2812-rgb.hex | WS2812 with different colour order RGB |
|   | wc24h-stm32f411ce-25-sk6812-rgb.hex | SK6812 RGB without white LED |
|   | wc24h-stm32f411ce-25-sk6812-rgbw.hex | SK6812 RGBW with additional white LED |
|   | wc24h-stm32f411ce-25-apa102.hex | APA RGB LEDs |

**Please note: the normal WS2812 LED stripes use the colour order GRB (green-red-blue)!**

#### Software for Windows

The software for flashing the program:

- ST-Link/V2, see: http://www.st.com/web/catalog/tools/FM146/CL1984/SC724/SS1677/PF251168

Alternatively the **STM32 MiniBoard** (not Nucleo!) can also be flashed via UART. Then no ST-Link is needed and the following software is used: http://www.st.com/web/en/catalog/tools/PF257525

Alternative link:

http://www2.st.com/content/st_com/en/products/development-tools/software-development-tools/stm32-software-development-tools/stm32-programmers/flasher-stm32.html

For flashing the **STM32 MiniBoard** via **UART**, Boot0 has to be set to "1" with a jumper when the STM is switched on. If an ESP8266 ESP-12F WLAN module is used, however, the middle pin of Boot0 is already occupied by a wire for OTA flashing – therefore an **ST-Link adapter** connected to the SWD interface of the STM32 MiniBoard is **recommended** for flashing.

The software for flashing via UART is also needed to install the ESP8266 firmware of the WLAN module.

If you want to compile the sources yourself:

- EmBitz IDE, see https://www.embitz.org/

If you want to follow the debug and log messages as a developer or for diagnosis, you additionally need

- STM32 Virtual COM Port Driver: http://www.st.com/web/en/catalog/tools/PF257938 for the Nucleo board
- or an additional USB-UART adapter including driver for the STM32F103 Mini Development Board
- PuTTY (http://www.chiark.greenend.org.uk/~sgtatham/putty/download.html) or another terminal emulation

#### Compiling the WordClock source code yourself

This is only necessary if you want to change something in the sources. Normally you only need to select one of the hex files listed in the [Download](#download) chapter and flash it to the processor.

If you want to change or extend the program, start the previously installed EmBitz IDE. Download the tarball from SVN (link see chapter [Download](#download)) and unpack it to C:\EmBitzProjects.

After unpacking you will find the project file **wclock24h.ebp** in the subdirectory wclock24h, which compiles the source code for a [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo). In the EmBitz IDE you can now load the project file with **File -> Open**.

If, however, you want to compile the source code for the [BluePill](#stm32f103c8t6-bluepill), load the project file **wclock24h-F103.ebp** from the subdirectory **wclock24h-F103**.

Then select the target you want to compile the source code for in the middle of the top bar.

The [Nucleo](#stm32f401re-nucleo-and-stm32f411re-nucleo) project offers the following alternatives:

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

The F103 project file offers the following variants:

WC24h:

- WC24h-STM32F103-Debug
- WC24h-STM32F103-Release

WC12h:

- WC12h-STM32F103-Debug
- WC12h-STM32F103-Release

The debug variants are only needed for troubleshooting the program. It is therefore recommended to select the corresponding release variant in the normal case.

After the selection you can start the build with **Build -> Rebuild all target files**. Afterwards you will find the corresponding hex file in the subdirectory bin\\Release, which can then be flashed to the target with the ST-Link program. That's it!

---

## Hardware

### STM32F103C8T6 BluePill

**This board is no longer recommended.**

Unfortunately fakes are often in circulation, so this board is no longer recommended. A [STM32F4x1 BlackPill](#stm32f401cc-blackpill-and-stm32f411ce-blackpill) should be used instead.

**Attention: the BlackPill board is not pin compatible with the BluePill. Shields specially adapted to the BlackPill board are therefore required.**

While the [Nucleo boards](#stm32f401re-nucleo-and-stm32f411re-nucleo) already have the "programmer" ST-Link V2 on board for programming the flash, this is not the case here. A separate ST-Link V2 has to be used for the one-time programming. If you already have a [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo) at home, you can use the ST-Link on it. Or you get your own programmer. On eBay they are available for a few euros if you search for "ST-Link V2".

The advantage of this board over the Nucleo is its small size: together with the shield, the board fits into the recesses of the spacer board for the WC12h (see [group orders](#group-order-led-stripes-spacer-boards-shields)).

The pictures show how to connect an ST-Link V2 clone for flashing and the wiring sketch of the WordClock on the [BluePill](#stm32f103c8t6-bluepill).

On the shields from V3 on for the STM32 BluePill board a wire bridge has to be soldered in: remove the upper jumper on the STM32 and connect the middle pin via a wire bridge to the BOOT0 pin on the shield.

<img src="images/STM32F103C8T6.png" alt="STM32F103C8T6 BluePill Board" width="400"><br><em>STM32F103C8T6 BluePill Board</em><br>
<img src="images/STM32F103C8T6_MiniDevBoard_Schematic.png" alt="MiniDevBoard schematic"><br><em>MiniDevBoard schematic</em><br>
<img src="images/STM32F103_MiniBoard_STLink.jpg" alt="Flashing with an ST-Link V2 clone" width="400"><br><em>Flashing with an ST-Link V2 clone</em><br>
<img src="images/WC_MiniDev_Shield_v4_Drahtbruecke.jpg" alt="Wire bridge to BOOT0" width="400"><br><em>Wire bridge to BOOT0</em>

### STM32F401CC BlackPill and STM32F411CE BlackPill

**This board is recommended for future WordClock projects.**

This is a small, space-saving board with a fast 32-bit microcontroller. The STM32F401 has 64 KB flash and 20 KB RAM. It is available from AliExpress for about 4 EUR: just search for "STM32 BlackPill" there. On eBay it is slightly more expensive.

**Attention: the BlackPill board is not pin compatible with the BluePill. Shields specially adapted to the BlackPill board are therefore required.**

While the [Nucleo boards](#stm32f401re-nucleo-and-stm32f411re-nucleo) already have the "programmer" ST-Link V2 on board for programming the flash, this is not the case here. A separate ST-Link V2 has to be used for the one-time programming. If you already have a [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo) at home, you can use the ST-Link on it. Or you get your own programmer. On eBay or AliExpress they are available for a few euros if you search for "ST-Link V2".

The advantage of this board over the Nucleo is its small size: together with the shield, the board fits into the recesses of the spacer board for the WC12h (see [group orders](#group-order-led-stripes-spacer-boards-shields)).

The connection of an ST-Link V2 clone for flashing and the wiring sketch of the WordClock on the [BlackPill](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) will be shown here soon.

On the shields a wire bridge has to be soldered in, namely from the BOOT0 button to the BOOT0 pin on the shield, see picture. A thin insulated wire is recommended for this.

Note: the "User" button which used to be on the shield &lt;V.5 is now on the BlackPill itself (button "Key")

<img src="images/BlackPill-Boot0.png" alt="Wire bridge to BOOT0" width="400"><br><em>Wire bridge to BOOT0</em>

### STM32F401RE Nucleo and STM32F411RE Nucleo

Both the 401 and the 411 [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo) can be used. Both are used in the same way.

So that the board (including the shield) is only 2 cm high for installation later, the protruding ends of the pin headers on the **bottom side** should be shortened with cutting pliers. The two jumpers on the bottom side (at the ST-Link device part) can be moved to the top side.

There are now four different revisions of the Nucleo boards:

- "MB1136 C01": the STM32F4x1 only runs with the inaccurate internal oscillator
- "MB1136 C02 to C04": the STM32F4x1 gets its 8 MHz clock from the ST-Link device

So that the board of revision "MB1136 C01" also runs reliably in HSE mode at 84 MHz, the following hardware modifications are necessary:

- Remove solder bridges SB54 and SB55 (heat with the soldering iron and flick off)
- Remove solder bridges SB16 and SB50 (ditto)
- Fit R35 and R37 each with a piece of wire or a 0R resistor
- Solder in crystal X3 (8 MHz)
- Fit C33 and C34 with 22 pF each.

C33 and C34 can also be normal THT parts if you shorten the leads first. I mounted them on the bottom side directly on the crystal pins and made the necessary ground connection with a wire to CN6, pin 7 (GND), see photo.

It also works on the top side directly on the intended solder pads - then preferably with 0603 SMD capacitors. In this case the ground connection already exists in the PCB layout and the wire to CN6, pin 7 (GND) is not needed.

**In any case you should solder in the two wire bridges R35 & R37 first, before fitting the crystal. Then you have much more room for the soldering iron ;-)**

It is recommended, however, to carry out these modifications also with boards of revision "MB1136 C02" and higher, because later we will saw off the ST-Link part of the board for the final clock. There is a breaking point intended for this. Only then is the board narrow enough to fit behind the 7.5 cm narrow margin of the front panel.

Don't be surprised: depending on the revision of the board, some of the solder bridges mentioned above are not fitted at all. Then there is nothing to remove. What is described here is the desired final state.

This work is done in about 10 minutes. No special SMD soldering skills are needed.

So that the board (after separating the ST-Link) can be powered via the pin header (e.g. by the Nucleo shield), "JP5" also has to be moved from "U5V" to "E5V".
(Additionally remove "JP1" on the ST-Link if not yet separated.)

**Before separating the ST-Link part**, you should **flash the STM32F4xx and the ESP8266 module** and also test them. After separating, updates are flashed via OTA.

<img src="images/WC24h-Nucleo-Oberseite.jpg" alt="Nucleo: additional wire bridges R35 + R37 + 8 MHz crystal" width="400"><br><em>Nucleo: additional wire bridges R35 + R37 + 8 MHz crystal</em><br>
<img src="images/WC24h-Nucleo-Unterseite.jpg" alt="Nucleo: solder bridges to remove + 22 pF capacitors to solder on" width="400"><br><em>Nucleo: solder bridges to remove + 22 pF capacitors to solder on</em><br>
<img src="images/WC24h-Nucleo-Shield.jpg" alt="Prototype shield for the Nucleo board with TSOP, ESP8266 and 3.3 V voltage regulator, connector for EEPROM/RTC to follow" width="400"><br><em>Prototype shield for the Nucleo board with TSOP, ESP8266 and 3.3 V voltage regulator, connector for EEPROM/RTC to follow</em>

When the STM32F411 Nucleo-64 has been flashed, the ST-Link part of the
Nucleo board has to be separated so that the shield / Nucleo board combination
fits into the intermediate frame of the WC24h.
To do this:

<img src="images/STM32_nucleo_F411RE_Best%C3%BCckungsseite_ST-Link.jpg" alt="ST-Link" width="400"><br><em>ST-Link</em>

**A.**
Saw off the ST-Link

**B.**
Solder in the bridges SB62/SB63 on the Nucleo board. This connects RX/D0 and TX/D1 on the
single-row Arduino socket C9 and pins 35 and 37 on CN10
(Morpho connector).

**C.**
Remove the two CN2 jumpers on the ST-Link. This switches the ST-Link from internal
to external programming.

<img src="images/STM32_Nucleo_F411RE_R%C3%BCckseite_ST-Link.jpg" alt="ST-Link back side" width="400"><br><em>ST-Link back side</em>

**D.**
The bridges SB12-SB15 on the ST-Link have to be removed. This protects the ST-Link
in case the connecting lines between ST-Link and Nucleo board were short-circuited while sawing.

How the ST-Link is reconnected to the shield/Nucleo board combination is described later.

### STM32F4x1 BlackPill Board

**This board is recommended.**

Since BluePills are more and more often fitted with fakes or clones, the WordClock software has been ported to the more modern BlackPills with STM32F401CC or STM32F411CE.

The BlackPills are cheaply available on eBay or AliExpress. The BlackPills were developed by WeAct, so https:// weactstudio.de.aliexpress.com/store/910567080 is the best source. WeAct now offers the BlackPills with STM32F411 both with an 8 MHz and a 25 MHz crystal. The crystal frequency matters for choosing the STM32 hex file, which is available for both 8 MHz and 25 MHz. More information about the BlackPill board can also be found on github at https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1. Of course you can also get the BlackPill board from other sources. But you should make sure that the layout of the board matches the pictures.

**Attention: the BlackPill board is not pin compatible with the BluePill. Shields specially adapted to the BlackPill board are therefore required.**

A separate ST-Link V2 is needed to flash the hex file. If you already have a [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo), you can use the ST-Link on it. Or you get your own programmer. On eBay or AliExpress they are available for a few euros if you search for "ST-Link V2".

The advantage of this board over the Nucleo is its small size: together with the shield, the board fits into the recesses of the spacer board for the WC12h (see [group orders](#group-order-led-stripes-spacer-boards-shields)). That is why this board is preferred.

On the shields for the STM32 BlackPill board a wire bridge has to be soldered in, see picture.

To be continued.

<img src="images/Blackpill-weAct.png" alt="STM32F4x1 BlackPill Board" width="400"><br><em>STM32F4x1 BlackPill Board</em><br>
<img src="images/Blackpill-schematic.png" alt="BlackPill schematic"><br><em>BlackPill schematic</em><br>
<img src="images/BlackPill-Boot0.png" alt="Wire bridge to BOOT0" width="400"><br><em>Wire bridge to BOOT0</em>

### TSOP31238

For optional control with an IR remote control.

Connections on the [Mini shield](#shield-for-stm32-minidevboard) or [Nucleo shield](#shield-for-stm32f411-nucleo-board):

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
| Connections on the shield:<br>**Nucleo:**<br>&bull; DFPlayer RX to PB6 (STM324xx TX ALT1)<br>&bull; DFPlayer TX to PB7 (STM324xx RX ALT1)<br>&bull; DFPlayer Vcc to 5V<br>&bull; DFPlayer GND to GND<br>**Mini shield:**<br>&bull; DFPlayer RX via 1K resistor to PB10 (STM32F103 TX)<br>&bull; DFPlayer TX to PB11 (STM32F103 RX)<br>&bull; DFPlayer Vcc to 5V<br>&bull; DFPlayer GND to GND<br>In individual cases there may be humming when supplied with 5V. Therefore a 1K resistor should be inserted between TX of the STM32 and RX of the DFPlayer. It is already provided on the newer shields.<br>Source: https://www.dfrobot.com/wiki/index.php/DFPlayer_Mini_SKU:DFR0299<br>If the DFPlayer still hisses continuously in "standby", the following hint from the forum helps: [Post: WordClock mit WS2812](https://www.mikrocontroller.net/topic/385955?page=21#5314913)<br>More information: **[DFPlayer configuration](#dfplayer)** | <img src="images/Anschluss-DFPlayer.png" alt="DFPlayer connection" width="400"><br><img src="images/DFPlayer-Pinout.png" alt="DFPlayer pinout" width="400"> |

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

### ESP8266

From software version 2.5.0 on, the ESP and STM32 firmware can also be updated via OTA ("over the air", i.e. WLAN). This means the clock no longer has to be connected to programming devices again for an update. However, the previously used ESP8266 ESP-01 has to be replaced by an ESP-12F for this. Therefore, from version v3 of the Nucleo and Mini shields, the ESP8266 ESP-12F module is generally used instead of the ESP-01.

2 USARTs of the STM32 are now used: the first for data exchange between the two µCs, the second for flashing the STM32 via OTA. The 2 USARTs of the STM32 are served by switching the ESP UART pins in software.

<img src="images/WC-Schaltplan-Nucleo-Shield-ESP-12F.png" alt="ESP-12F on the Nucleo shield"><br><em>ESP-12F on the Nucleo shield</em>

<img src="images/WC-Schaltplan-Mini-Shield-ESP-12F.png" alt="ESP-12F on the Mini shield"><br><em>ESP-12F on the Mini shield</em>

### User button

The user button is used for several functions.

On the **Nucleo board** it is already present. It is blue and labelled "User".

If the **BluePill** is used, the button is on the corresponding shield (from v3). On older [Mini shields](#shield-for-stm32-minidevboard) there is no button, only a jumper pin labelled "Flash" (PA6). Here you can either connect a button or short the Flash pin to the adjacent pin "GND" with a jumper, which has the same function.

If the **BlackPill** is used, the USER button is on the BlackPill itself. It is labelled "KEY" there.

The user button is used in two cases:

- In the reset state of the STM32, for flashing the ESP8266 via UART
- During operation, for putting the ESP8266 into AP mode with SSID "wordclock"

These two functions are explained in more detail in the chapters **[Flashing the WLAN module](#flashing-the-wlan-module)** and **[Starting as access point](#starting-as-access-point)**.

<img src="images/WC-Mini-Shield-User-WPS.png" alt="User and WPS button" width="400"><br><em>User and WPS button</em>

### WPS button

From software version 2.6.0 on, WPS is also supported. The connection of the ESP8266 can then be set up with this button. From shield version v3 on, a separate button is provided on the shields. Older shields can be retrofitted.

To do this, connect:

[STM32F4xx Nucleo](#stm32f401re-nucleo-and-stm32f411re-nucleo):

- Button pin 1 to GND
- Button pin 2 to PC5

[STM32F103C8T6 BluePill Board](#stm32f103c8t6-bluepill):

- Button pin 1 to GND
- Button pin 2 to PA7

How the connection to the WLAN gateway is then established is described here: [Start with the WPS button](#start-with-the-wps-button).

<img src="images/WC-Mini-Shield-User-WPS.png" alt="User and WPS button" width="400"><br><em>User and WPS button</em>

### RTC and EEPROM

I2C module with DS3231 as RTC and EEPROM

This module (see also photo) can be found on eBay or Amazon from about 2 EUR if you search for "DS3231 EEPROM". It is used as real-time clock and for storing the configuration parameters. If no DS18xx is connected as temperature sensor, the RTC is also used for temperature measurement.

Connections on the shield:

- 32K connection to pin header, currently not connected
- SQW connection to pin header, currently not connected
- SCL an SCL
- SDA an SDA
- VCC to 3V3
- GND to GND

The software also detects older [RTC/EEPROM](#rtc-and-eeprom) modules with DS1307, but for compatibility reasons these older modules should not be used.

Since the modules from China are sometimes shipped without fitted batteries, you should
consider carefully whether to install the CR2032 battery or the LiR2032 rechargeable cell.

If both the 1N4148 diode and the resistor next to the [RTC](#rtc-and-eeprom) IC are fitted, you can also use the (relatively expensive) LiR2032 rechargeable cell. In this case, however, the module has to be operated with +5V instead of 3.3V so that the cell is charged at all. Otherwise it will eventually be empty due to self-discharge.

It is more sensible to operate the module with a CR2032 battery. **To be on the safe side, you should then remove the diode or the resistor (next to the diode) on the module (if present, see picture), so that the battery is not charged (and overheated)**. This is actually only possible from an operating voltage of about 3.7V, but better safe than sorry. Normally a CR2032 battery lasts 5-10 years.

<img src="images/WC24h-DS3231-EEPROM.png" alt="DS3231 RTC + EEPROM" width="400"><br><em>DS3231 RTC + EEPROM</em><br>
 <img src="images/WC-Mini-Shield-I2C.png" alt="Connection on the Mini shield" width="400"><br><em>Connection on the Mini shield</em>

### AMS1117 3.3 V voltage regulator module

An AMS1117 3.3 V voltage regulator module is used to supply the ESP8266 WLAN module and other peripherals with 3.3 V. The shields from the group order are designed for the voltage regulator modules as shown in the figure. Examples of sources are listed in the [parts list](#parts-list-for-wc12h-or-wc24h-and-sources-of-supply).

The lit red LED (D1) indicates that the output voltage of 3.3 V is present.

<img src="images/AMS1117-Spannungsregler-Modul.jpg" alt="AMS1117 voltage regulator module" width="400"><br><em>AMS1117 voltage regulator module</em>

<img src="images/WC-Mini-Shield-AMS1117.png" alt="Connection on the Mini shield" width="400"><br><em>Connection on the Mini shield</em>

### Switching the 5 V supply of the LED stripes

When the LED stripes are switched off, the 5 V supply voltage can be switched off in addition to the data, if desired. Depending on the number of LEDs, the consumption drops by 1 W to 2 W (--> about 3 - 5 EUR per year). Otherwise the controller on the WS2812 is only told that all channels should currently be off.

The supply voltage is then switched off with the components shown in the schematic excerpt. The diode limits the voltage at D IN to 0.3 V in case data pulses are present while the supply voltage is switched off – which the software also prevents.

From V3 of the shields on, a wire bridge has to be soldered in if the voltage switch-off is not used.

<img src="images/WS2818_Schalten_1.png" alt="Schematic excerpt: switching the supply voltage"><br><em>Schematic excerpt: switching the supply voltage</em>

### Power supply

The WordClock24h needs a (plug-in) power supply with an output voltage of 5 V and a current rating of 4 A.

An example is listed in the [parts list](#parts-list-for-wc12h-or-wc24h-and-sources-of-supply) – comparable power supplies from other suppliers such as eBay or AliExpress etc. can also be used.

It is important to measure the output voltage of the power supply before putting the WordClock into operation, because in rare cases the output voltage of the power supply is higher than the maximum of 5.3 V permitted for the WS2812B LEDs.

For a WordClock12h without Ambilight, a power supply with a rating of 1 A - 2 A is sufficient.

The cross-section of the wiring from the power supply to the WordClock has to be chosen such that at least 4.75 V are present at the terminals of the shield even with the LEDs switched on.

For a WordClock12h without Ambilight and a cable length of 2 m, a cross-section of 2x0.5 mm² is sufficient.

The cross-section needed for a WordClock24h, possibly with Ambilight, can be estimated with a tool such as

https://www.opendcc.de/info/verdrahtung/wiring.html

**If you do not have the appropriate knowledge and experience in handling 230 V mains voltage, you should definitely use a plug-in or desktop power supply.**

### Connecting a USB-UART adapter

A USB-UART adapter is needed in the following cases:

- Logging the messages on the PC
- Flashing the ESP8266 via the STM32 board used

The Nucleo already has an integrated USB-UART adapter - in the upper ST-Link V2 part of the board. So no further connection is necessary here. Only when the ST-Link V2 part is separated from the rest of the board do RX and TX have to be reconnected if you want to use the UART adapter. So simply connect the board to the PC via USB - done. You may still have to install the STM32 Virtual COM Port Driver. The corresponding download link is given under [Download](#download).

The BluePill board needs an external USB-UART adapter. It is connected as follows:

- USB-UART TX to PA10 (RX pin on the shield)
- USB-UART RX to PA9 (TX pin on the shield)
- USB-UART GND to GND (pin on the shield)

Such adapters (preferably one working with 3.3 V levels) are available on eBay or Amazon for less than 5 EUR. <br />
There are fakes of USB-UART adapters with FTDI chip or Prolific PL2303 chip on the market which are not correctly supported by the original driver software. **Adapters with CH340G or CP2102 chip are better.**

### Wiring table

**Connections**

| **Device** | **[Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo)** | **[BluePill](#stm32f103c8t6-bluepill)** |
|---|---|---|
| [TSOP31238](#tsop31238) ([IRMP](https://www.mikrocontroller.net/articles/IRMP)) | GPIO:   PC10 | GPIO:   PB3 |
| [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) | GPIO:   PD2 | GPIO:   PB5 |
| [LDR](#ldr) | GPIO:   PC4 | GPIO:   PA5 |
| WordClock logger (USB) | USART2: TX=PA2  RX=PA3 (already integrated) | USART1: TX=PA9  RX=PA10 (external USB-UART adapter) |
| User button | GPIO: USER=PC13 (on-board) | GPIO: USER=PA6 (on the shield from v3) |
| WPS button | GPIO: WPS=PC5  (on the shield from v3) | GPIO: WPS=PA7 (on the shield from v3) |
| [ESP8266](#esp8266) Rx/Tx | USART6: TX=PA11 RX=PA12 | USART2: TX=PA2  RX=PA3 |
| [ESP8266](#esp8266) RST/CH_PD | GPIO:   RST=PA7 CH_PD=PA6 | GPIO:   RST=PA0 CH_PD=PA1 |
| [ESP8266](#esp8266) GPIO0 | GPIO:   GPIO0=PA4 | GPIO: GPIO0=PA4 |
| [ESP8266](#esp8266) GPIO13/15 | USART1: GPIO13=PA9 GPIO15=PA10 | USART1: GPIO13=PA9 GPIO15=PA10 |
| [DCF77](#dcf77) | GPIO:   DATA=PC11 PON=PC12 | GPIO:   DATA=PB8  PON=PB9 |
| [RTC / EEPROM](#rtc-and-eeprom) | I2C3:   SCL=PA8 SDA=PC9 | I2C1:   SCL=PB6 SDA=PB7 |
| [WS2812](#ws2812) | DMA1:   PC6 | DMA1:   PA8 |
| WS2812 Power On/Off | PC8 | PB0 |

On the Nucleo board, USART2 is already permanently connected to the UART-USB adapter integrated on the ST-Link V2 part of the board. So no extra connections are necessary here - only when the ST-Link V2 part is sawn off. And even then the USB-UART adapter of the ST-Link V2 can still be used.

The BluePill board, however, needs an external USB-UART adapter - preferably one working with 3.3 V levels. Plenty of them can be found on Amazon or eBay for about 5 EUR.

---

### Parts list for WC12h or WC24h and sources of supply

| **Item** | **Source** |
|---|---|
| Board | STM32 MiniBoard (recommended for WC12h)<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=STM32F103C8T6)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=STM32F103C8T6)<br>[Watterott](http://www.watterott.com/de/STM32F103C8T6-Minimum-System-Board)<br>**or** <br>STM32 Nucleo<br>[Reichelt](https://www.reichelt.de/?ACTION=3;ARTICLE=154272;SEARCH=NUCLEO%20F411RE%20Nucleo-64,%20ARM%20Cortex%20M4F,%20STM32%20F4-Serie%20)<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=nucleo)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=STM32F411%20Nucleo)<br>[Watterott](http://www.watterott.com/de/Nucleo-STM32F411) |
| USB-UART adapter - ONLY needed for logging and (initial) flashing of the ESP8266 module on the MiniDevBoard | <br>[AliExpress](https://de.aliexpress.com/wholesale?SearchText=uart+CH340G)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=USB%20UART%20Adapter) |
| STM32 ST-Link - ONLY needed for MiniBoard | <br>In principle a USB-UART adapter is sufficient, but an ST-Link is additionally recommended:<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=st-link+v2)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=ST-Link%20v2) |
| STM32 MiniBoard Shield v3 OTA<br>**ONLY needed for MiniBoard** | <br>The shield available via [group order](#group-order-led-stripes-spacer-boards-shields) contains all connections for wiring all required modules together. The STM32F103 is plugged directly into the shield and soldered - it is not socketed!<br>The components additionally needed to assemble the shield are collected in a Reichelt shopping cart - but it is advisable to compare it again with the parts list in the tutorial (https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812#Best.C3.BCckung_des_Mini-Dev-Board-Shields_v3.2Fv4_f.C3.BCr_STM32F103):<br><br>[Reichelt shopping cart](https://www.reichelt.de/my/1321201)<br>About 1 m of 16-wire ribbon cable is additionally needed. It is also advisable to add a socket strip to the cart.<br><br>without IRMP (TSOP31238) the following resistor is recommended as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without DCF the following resistor is needed as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without LDR the following resistor is needed as pull-up:<br>[Reichelt resistor 10 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1338;SEARCH=1/4w%2010k)<br><br>**Please also note the optional shopping carts / parts list at the end of this table!**<br> |
| STM32 Nucleo Shield v3 OTA<br>**ONLY needed for Nucleo board** | <br>This adapter board, available via [group order](#group-order-led-stripes-spacer-boards-shields), is plugged onto the Nucleo board. It contains all connections for all intended modules.<br>The components additionally needed to assemble the shield are collected in a Reichelt shopping cart:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321193)<br><br>without IRMP (TSOP31238) the following resistor is recommended as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without DCF the following resistor is needed as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without LDR the following resistor is needed as pull-up:<br>[Reichelt resistor 10 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1338;SEARCH=1/4w%2010k)<br><br>**Please also note the optional shopping carts / parts list at the end of this table!**<br> |
| WS2812 LED stripes | <br>For the WC12h, stripes in a special format are available via the [group order](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812).<br>For the WC24h, standard stripes with 60 LEDs / metre can be used.<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ws2812+60+ip30)<br><br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=WS2812%2060%20ip30) |
| Spacer board | <br>For the WC12h and WC24h, spacer boards are available via a [group order](#group-order-led-stripes-spacer-boards-shields).<br><br> |
| Aluminium plate | <br>Aluminium sheet, 1 mm thick. For WC24h with the new spacer board ("V2") and all WC12h 310 mm x 310 mm, for WC24h with the "old" spacer board 300 mm x 300 mm <br>[ebay](http://www.ebay.de/sch/(aluminium%2C+alu)+(blech%2C+platte))<br><br> |
| DS3231 [RTC and EEPROM](#rtc-and-eeprom) | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ds3231)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=DS3231)<br><br>If no battery is supplied with the module, the following coin cell is additionally needed:<br>[Reichelt CR2032](http://www.reichelt.de/directlink/CR2032/index.html?&ACTION=3&ARTICLE=26550&GROUPID=4241&ARTNR=CR+2032&&SHOW=1&SID=12UXp5iH8AAAIAAAE-gdod799e4cf62d5cd255e52464fe671b8ea) |
| Power supply | <br>[Pollin power supply 5V 4A](http://www.pollin.de/shop/dt/MDY0ODQ2OTk-/Stromversorgung/Netzgeraete/Steckernetzgeraete/Steckernetzteil_QUATPOWER_PSN5_4000H5_5_5_V_4_A_5_5_2_1_mm.html)<br>[Pollin power supply 5V 1A](https://www.pollin.de/p/stecker-schaltnetzteil-quatpower-ksas0050500100ved-5-v-1-a-350830)<br><br> |
| ESP8266 ESP-01 (WLAN module) up to shield V2 | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=esp8266%20esp-01)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=esp8266%20ESP-01)<br>[Watterott](http://www.watterott.com/de/ESP8266-WiFi-Serial-Transceiver-Modul)<br><br>To connect the ESP8266 ESP-01, an AMS1117 3.3 V drop-down voltage regulator is additionally needed:<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ams1117%203.3V)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=AMS1117%203.3V) |
| ESP8266 ESP-12F (WLAN module) from shield V3 (OTA) | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=esp8266%20esp-12F)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=esp8266%20ESP-12F)<br>[Watterott](http://www.watterott.com/de/ESP8266-ESP-12F-WiFi/WLAN-Modul)<br><br>To connect the ESP8266 ESP-12, an AMS1117 3.3 V drop-down voltage regulator is additionally needed:<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ams1117%203.3V)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=AMS1117%203.3V) |
| Optional: DF Player mini (from shield V5 the pins are on the shield, otherwise wire separately) | There are various versions/replicas of the original. Some experience about the chips used has been collected here (German): [Welche verschiedenen Versionen gibt es vom „DFPlayer Mini“?](https://discourse.voss.earth/t/haeufige-fragen-faq/13282)<br><br>Original DFRobot DFPlayer at Reichelt:<br><br>[Reichelt](https://www.reichelt.de/arduino-dfplayer-mini-mp3-wav-microsd-karte-ard-dfpayer-mini-p289897.html?utm_source=psuma&utm_medium=idealo.de&PROVID=2378)<br><br>Replica:<br><br>[AliExpress](https://www.aliexpress.com/wholesale?catId=0&initiative_id=SB_20180108040311&SearchText=df+player+mini)<br>[eBay](https://www.ebay.de/sch/i.html?_from=R40&_sacat=0&_blrs=spell_check&_nkw=dfplayer+mini&LH_PrefLoc=2&_sop=15)<br><br>Additionally needed:<br>1 small loudspeaker 8 ohms, e.g. [Reichelt](https://www.reichelt.de/Miniaturlautsprecher/LSF-28M-NT-B/3/index.html?ACTION=3&LA=446&ARTICLE=145884&GROUPID=6559&artnr=LSF-28M%2FNT-B&SEARCH=kleinlautsprecher) or Visaton K40 SQ<br>[Reichelt resistor 1.0k](https://www.reichelt.de/1-4W-5-1-0-k-Ohm-9-1-k-Ohm/1-4W-1-0K/3/index.html?ACTION=3&LA=2&ARTICLE=1315&GROUPID=3065&artnr=1%2F4W+1%2C0K&SEARCH=%252A) |
| Optional: infrared decoder (IRMP) | <br>with the IRMP remote control sensor the following parts are needed:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321194)<br>Additionally an [IR remote control](http://www.dx.com/p/24-key-wireless-infrared-ir-remote-controller-for-rgb-led-light-bulb-1-cr2025-47019#.V0CsuCFgfs0) is needed, which can optionally be fitted with a [foil](#ir-remote-control).<br> |
| Optional: frame | <br>Inner dimensions 450x450 mm<br>Does not work together with Ambilight<br>E.g. [aluminium frame](https://www.alutech.de/alu---zuschnitt-profil-18.html) |
| Optional: Ambilight | <br>With additional WS2812 LED stripes via <br>[group order](#group-order-led-stripes-spacer-boards-shields)<br>Does not work together with a frame. Requires a spacer board with a corresponding milled recess (so far only available for WC12 via group order) |
| Optional: photoresistor (LDR) for light measurement | <br>[Reichelt LDR07](https://www.reichelt.de/Fotodioden-etc-/LDR-07/3/index.html?ACTION=3&LA=446&ARTICLE=10208&GROUPID=3045&artnr=LDR+07&SEARCH=ldr07), still available [here](https://www.musikding.de/LDR07-Foto-Widerstand-16k-50k-2M) or [here](https://csd-electronics.de/ICs/Sensoren/Licht/LDR07::1844.html).<br> Replacement 1: [Reichelt A906011](https://www.reichelt.de/Fotodioden-etc-/A-906011/3/index.html?ACTION=3&LA=446&ARTICLE=47506&GROUPID=3045&artnr=A+906011&SEARCH=fotowiderstand)<br> Replacement 2: [Reichelt M996011A](https://www.reichelt.at/index.html?ACTION=3;ARTICLE=47514;SEARCH=M996011)<br>Replacement 3: as a further alternative, a GL5506, GL5516 or GL5528 is now also mentioned in the forum (because of the numerous offers, please search for them yourself on eBay/AliExpress/Amazon).<br>[Reichelt resistor 1.0k](https://www.reichelt.de/1-4W-5-1-0-k-Ohm-9-1-k-Ohm/1-4W-1-0K/3/index.html?ACTION=3&LA=2&ARTICLE=1315&GROUPID=3065&artnr=1%2F4W+1%2C0K&SEARCH=%252A) (when using LDR07, A906011, M996011A, GL5506, GL5516 or GL5528)<br>[Reichelt resistor 10k](https://www.reichelt.de/1-4W-5-10-k-Ohm-91-k-Ohm/1-4W-10K/3/index.html?ACTION=3&LA=2&ARTICLE=1338&GROUPID=3066&artnr=1%2F4W+10K&SEARCH=%252A) (when using the A906032 recommended at one time and also if the LDR is not connected) |
| Optional: temperature sensor | <br>with the DS1820 temperature sensor the following parts are needed:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321196) |
| Optional: DCF77 receiver | <br>with DCF the following parts are needed:<br>[Pollin DCF77 receiver](http://www.pollin.de/shop/dt/NTQ5OTgxOTk-/Bausaetze_Module/Module/DCF_Empfangsmodul_DCF1.html)<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321191)<br><br> if necessary an IC socket for the op-amp (Reichelt GS 8P) |
| Optional: WS2812 voltage switch-off | <br>with WS2812 voltage switch-off the following parts are needed:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321190)<br><br>Alternative suppliers for this part are: [Darisus GmbH](https://www.darisusgmbh.de/shop/advanced_search_result.php?keywords=irf9310) or AliExpress. |

---

## Getting started

This chapter describes downloading the software to the board used and the initial check and configuration.

Flashing is done with the ST-Link program, see above.

The [web interface](#web-interface) is used to check all functions and for configuration. To do this, you establish a WLAN connection with the ESP8266 module. For the initial configuration, the ESP8266 is first started as its own access point. You can then use the [web interface](#web-interface) to set the access data for your own WLAN router. From then on the ESP8266 module runs as a WLAN client.

For developers and for diagnosis, a terminal emulation program (such as PuTTY) can be used to record debug and log messages via a mini USB cable. According to http://www.mikrocontroller.net/topic/356203#3979181 the "blue" USB 3.0 sockets should be avoided if possible.

### Procedure

- Connect the [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo) to the PC with a mini USB cable (for flashing, debugging and as COM port)
- If you use the EmBitz IDE: proceed according to [Compiling the WordClock source code yourself](#compiling-the-wordclock-source-code-yourself)
- Flash the corresponding hex file (from the folder wclock24h\bin\Release or downloaded directly here)

---

### Flashing the STM32 MiniDevBoard

Here are detailed step-by-step instructions for getting the software from the .HEX file in the article into the STM32 MiniDevBoard:

Besides the STM32 MiniDevBoard you need:

- Hardware: ST-Link V2 (e.g. from [AliExpress](https://www.aliexpress.com/wholesale?ltype=wholesale&d=y&origin=y&isViewCP=y&SearchText=st-link+v2&blanktest=0&tc=af) or [eBay](http://www.ebay.de/sch/i.html?&_nkw=ST-Link%20v2))
- Software: STM32 ST-Link Utility, see: http://www.st.com/en/development-tools/st-link-v2.html
- Installation of the software "STM32 ST-Link Utility": https://www.youtube.com/watch?v=ONzRL06Umfo

Afterwards check in the Windows Device Manager under "USB devices" whether the installation was successful.

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_1.PNG" alt="Device Manager" width="400"><br><em>Device Manager</em>

Connect the ST-Link v2 to the STM32 MiniDevBoard (attention: the pin assignment on the ST-Link v2 and the labelling on the MiniDevBoard are not always uniform, so please always check the labelling!). The following pins are connected:

- ST-Link v2 "VCC" to "3.3" or "3.3V" of the MiniDevBoard
- ST-Link v2 "SWDIO" to "DIO" or "SWDIO" of the MiniDevBoard
- ST-Link v2 "SWCLK" to "CLK" or "SWCLK" of the MiniDevBoard
- ST-Link v2 "GND" to "GND" of the MiniDevBoard

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_2.PNG" alt="Connecting the ST-Link v2 adapter" width="400"><br><em>Connecting the ST-Link v2 adapter</em>

Open the STM32 ST-Link Utility and click "Connect" in the "Target" tab so that the software can establish a connection to the ST-Link v2 USB module.

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_3.PNG" alt="Connecting to the STM board in the STM32 ST-Link Utility" width="400"><br><em>Connecting to the STM board in the STM32 ST-Link Utility</em>

In the STM32 ST-Link Utility click "Program & Verify" in the "Target" tab. This automatically checks whether the data in the STM32 MiniDevBoard is consistent with the information in the .HEX file

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_4.PNG" alt="'Target' tab" width="400"><br><em>"Target" tab</em>

Select the desired hex file matching the hardware (in the example: WordClock 12h with "standard" WS2812) and click "Open"

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_5.PNG" alt="Selecting the firmware / .HEX file" width="400"><br><em>Selecting the firmware / .HEX file</em>

Start the flashing process with "Start". Nothing has to be changed in the default options

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_6.PNG" alt="Starting the flashing process" width="400"><br><em>Starting the flashing process</em>

Successful flashing is then shown in the log area of the STM32 ST-Link Utility (at the bottom of the window). If error messages appear in the log, something went wrong during flashing. Check the wiring (e.g. DIO and CLK swapped?) and if the problem persists, ask for help in the forum (https://www.mikrocontroller.net/topic/385955).

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_7.PNG" alt="Log example: flashing successful!" width="400"><br><em>Log example: flashing successful!</em>

Finally, disconnect the software from the ST-Link v2 with "Disconnect" under "Target". Now you can also remove the ST-Link V2 USB module from the port and disconnect the wiring from the STM32 MiniDevBoard. The previously selected software is now in the memory of the board and you have successfully flashed your module!

<img src="images/STM32_MiniDevBoard_Flashen_Anleitung_8.PNG" alt="Disconnecting the ST-Link v2" width="400"><br><em>Disconnecting the ST-Link v2</em>

##### Upgrading the firmware of the ST-Link v2 - DFU mode

If an attempt to update the firmware of the ST-Link v2 fails with the message "Not in DFU Mode", the following procedure may help:

1. Close the ST-Link Utility and remove the ST-Link v2 from the USB port.
1. Disconnect the MiniBoard from the ST-Link.
1. Start the ST-Link Utility but do not connect anything yet.
1. Open the firmware upgrade dialog.
1. Now connect the ST-Link to the USB port. Do not connect the MiniBoard.
1. Start the update.

---

### Logging

**This procedure is only necessary if you want to record the log messages for diagnostic purposes.**

- Start PuTTY
- Set up PuTTY: select "Serial", Serial Line: COM11 (may differ, see below), Speed: 115200
- Enter a session name, e.g. "Nucleo"
- Click SAVE, then you can select the session again later
- Click Open
- Press the RESET button on the [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo)

**Important for the [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo):** The COM port is always active, no matter whether the program is currently running or not. If PuTTY is only started after the program has started, you will not see the log messages already output in the terminal. To follow the program flow from the beginning, simply press the reset button on the board. Then the output starts again from the very beginning.

**Important for the [BluePill](#stm32f103c8t6-bluepill):** For logging only RX and GND of the external USB-UART adapter should be connected. TX of the adapter, i.e. RX on the [BluePill](#stm32f103c8t6-bluepill), should remain open. Otherwise, when using the ESP8266 ESP-12F, it may happen that it no longer boots.

If you have problems finding the right COM port, the Device Manager in the Control Panel will help.

The background in PuTTY is normally black. If you prefer black on white output, you can change this as follows:

```text
  Change Settings -> Window -> Colours:

     Default Foreground: 2 2 2
     Default Bold Foreground: 0 0 0
     Default Background: 245 245 245
     Default Bold Background: 255 255 255
     Cursor Text: 0 0 0
     Cursor Color: 255 0 0
     (the rest can stay as it is)
```

Then go back via "Session" at the top left and click "Save".

---

### Configuring the WLAN module

#### Flashing the WLAN module

The ESP8266 WLAN module uses a special firmware tailored to the WordClock application (see [Download](#download)), which can be flashed via the STM32 board. So the ESP8266 can remain in the WordClock circuit while being flashed.

Flashing the ESP8266 via UART for the first time is mandatory. Later updates can be installed via [OTA flash](#ota-flash), i.e. via WLAN from the web interface. See: **[OTA flash](#ota-flash)**.

With the Nucleo, the integrated USB-UART adapter is used for flashing via UART. When the Nucleo board is connected to the PC via USB, a COM device is created automatically, e.g. COM12. However, you need the corresponding Virtual COM Port Driver for this, see [Software for Windows](#software-for-windows).

With the [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill) an external USB-UART adapter is used. How it is connected can be seen in the [wiring sketch](#stm32f103c8t6-bluepill) and also in the [wiring table](#wiring-table) above. The shield also has to be supplied externally with +5V. Otherwise at least the ESP module has no power supply.

**Important: with an ESP8266 ESP-12F on the [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill), TX of the USB-UART converter must only be connected once the ESP8266 is already in flash mode - not before. See the description below.**

##### esp8266_flasher.exe

For the actual flashing it is best to download the very simple program **[esp8266_flasher.exe](https://github.com/Stadslab/ESP8266_example/raw/master/ESP8266_flasher_V00170901_00_Cloud%20Update%20Ready/esp8266_flasher.exe)**.

<img src="images/WordClock-ESP-Flasher.png" alt="esp8266_flasher.exe for the ESP8266 module" width="400"><br><em>esp8266_flasher.exe for the ESP8266 module</em>

##### Online flasher in the browser

##### Flash Download Tool of the chip manufacturer

**Attention: using the Flash Download Tool of the chip manufacturer is not advisable! As users have reported several times, the OTA update capability is lost after flashing the ESP8266 with this program. The SPIFFS memory area for overlays and display tables cannot be used then either!**

<img src="images/WC-ESP8266-FLASH.png" alt="**DO NOT USE**: ESP FLASH DOWNLOAD TOOL" width="400"><br><em>**DO NOT USE**: ESP FLASH DOWNLOAD TOOL</em>

##### NODEMCU Firmware Flasher

Download the alternative program NODEMCU Firmware Flasher from (https://github.com/nodemcu/nodemcu-flasher). A WIN32 or Win64 bit program is available in the subfolders.
1. First, after starting, the baud rate should be set under Advanced.

2. Then select the firmware to be flashed under Config
3. Then select the COM port and
4. press Flash.
If the display does not look like in the last part of the picture, the only thing that helped me (MockUp) was resetting the settings to default and setting the parameters again. In any case the program is not as stable as the others as far as establishing the connection is concerned.

<img src="images/WordClock-NODEMCU-Flasher.png" alt="NODEMCU Firmware Programmer" width="400"><br><em>NODEMCU Firmware Programmer</em>

##### esptool.py

For Linux or Mac OS (but also Windows), the platform-independent utility esptool.py from the GitHub page of the ESP8266 manufacturer Espressif is a good choice.
Download / installation https://github.com/espressif/esptool/

esptool.py --port /dev/[your UART adapter] write_flash -fs 4MB -fm dio 0x0 ESP-WordClock-4M.bin

##### Flashing process

- Close PuTTY if running, to release the COM port
- Specifically for the ESP-12F on the [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill):
  - Shield < v3: disconnect TX of the USB-USART adapter (goes to PA10)!
  - Shield >= v3: set jumper PROG/RUN to PROG
- Press the reset button and **hold it**
- Press the [user button](#user-button) on the Nucleo board or [Mini shield](#shield-for-stm32-minidevboard) (v3), BlackPill v6, button "Key" on the board, and **hold it**. Older [Mini shields](#shield-for-stm32-minidevboard) do not have this button, only a jumper pin labelled "Flash" (PA6). Here you have to connect it to the adjacent GND with a jumper.
- Release the reset button
- Release the [user button](#user-button) after 2 seconds or remove the jumper
- Specifically for the ESP-12F on the [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill) < v3: reconnect TX of the USB-USART adapter (goes to PA10).

The WordClock program on the STM32 then puts the [ESP8266](#esp8266) module into flash mode and connects the two UARTs 1:1 in software, i.e. the data is passed transparently from the USB port to the [ESP8266](#esp8266) module.

Now start the flash program **esp8266_flasher.exe** (or NODEMCU Firmware Flasher) and select the file **ESP-WordClock.bin** by clicking the **Bin** button - see [Download](#download). The COM port also has to be adjusted to the actual connection. For the ESP-01 set the flash size to 4MBit (=512KB), for the ESP-12F to 32MBit (=4MB).

After pressing **Download** (or **Start** in the alternative program), flashing of the [ESP8266](#esp8266) module should now begin. **An error message "Failed to leave Flash mode" which may appear at the end can be ignored.** Then restart the STM32 (and thus also the WLAN module) by briefly pressing the reset button (with Mini shield >= v3, first set the PROG/RUN jumper back to RUN).

---

##### OTA flash

Once the ESP8266 has been flashed via UART, it can be flashed over the network for later updates ("OTA flash"). A firmware update is then possible without connecting the clock to any programming modules again.

The complete process is explained here: [Update](#update)

#### Starting as access point

The following procedure is only necessary if the software version is older than 2.5.0 or no [WPS button](#wps-button) (from shield v3) is connected. Otherwise you can go directly to [Start with the WPS button](#start-with-the-wps-button).

To contact the ESP8266 for configuring the WLAN data (access to the WLAN router or gateway), you first have to make sure that the [ESP8266](#esp8266) module works as an access point. To do this, press the [user button](#user-button) on the Nucleo board (blue) or the [user button](#user-button) on the [Mini shield](#shield-for-stm32-minidevboard) (v3). On older [Mini shields](#shield-for-stm32-minidevboard), briefly connect the jumper pin "Flash" (PA6) to the adjacent GND pin.

Immediately after pressing the button, the IP address of the [ESP8266](#esp8266) module appears as scrolling text - and also in the log. Now search on the PC or tablet for the WLAN network named "wordclock" (the very first time it may also be called "ESPxxxx" or "AI-Thinker_xxxxxx") and connect the device to this network. Enter "1234567890" as the network key (if the module identifies itself as "AI-Thinker_xxxxxx", no password is required). As soon as the connection is established, start a browser and enter the displayed IP address as URL, e.g. http://192.168.4.1/ .

As soon as the [web interface](#web-interface) appears, select the menu item "Network", choose "Wlan-Client", enter the SSID ("AP") and the key of the WLAN router and confirm with "Save". The [ESP8266](#esp8266) WLAN module is now reconfigured as a WLAN client. If this was successful, the new IP address now appears on the display. The browser page then becomes invalid. You can now reconnect your PC to the previous WLAN gateway and use the new IP address from then on.

If there is no WLAN at the place where the clock is to be operated, the [ESP8266](#esp8266) WLAN module can also continue to be operated as an access point ("AP") so that it can be remote-controlled via WLAN. In this case "AP" should be selected instead of "WLAN client", and a corresponding SSID and a key at least 10 characters long should be set. You can then join the new WLAN with PC/phone/tablet to remote-control the clock via browser or Android app. Access to an external time server is then of course no longer possible.

#### Start with the WPS button

From software version 2.6.0 on, WPS is supported. To use it, briefly press the [WPS button](#wps-button) on the shield (from shield version v3) and then the one on the WLAN gateway (or router). With the Fritzbox you have to hold the button until the WLAN LED flashes. Normally the connection is then established within a few seconds - recognisable by the assigned IP address being shown as scrolling text on the LED display.

If the ESP8266 is already in AP mode, WPS can also be started in the browser by clicking the "WPS" button in the [Network](#network) tab.

#### Start as WLAN client

On every subsequent start only the setting "WLAN client" is used. As soon as the [ESP8266](#esp8266) WLAN module has connected to the desired access point ("AP"), the new IP address of the module is shown as scrolling text on the LED display.

**Tip**: many WLAN routers automatically make sure that a WLAN client still has the same IP address after days. If this is not the case, you can usually configure the router so that the client with the MAC address xx-xx-xx-xx-xx-xx is always assigned the same IP address by the WLAN router.

**Note:** from ESP software 2.9.5 on, ASCII special characters which are treated differently by the browser, such as "/", "+" and "&", are possible in the SSID or key. Umlauts still do not work in the SSID or key, because most routers work with UTF8 but the WordClock only with the ISO8859 character set. Umlauts are encoded differently there.

---

### Web interface

#### Main

Besides showing the installed firmware version, you can also see here, among other things, whether the EEPROM was detected. Either "online" or "offline" is shown.

If you have no connection to the internet, you can also enter date and time manually on the main page. You can also enter a ticker text here, which is then shown on the display as scrolling text.

The LED display can be switched on and off with the "Power on" and "Power off" buttons. The power buttons generally also switch the Ambilight on or off. However, it can be switched on and off separately with the corresponding buttons. These only take effect when the clock itself is switched on ("Power on"). Otherwise they are ignored.

Clicking "Learn IR remote control" allows an IR remote control to be taught in.

<img src="images/Wordclock24h-Web-Main.png" alt="Web interface: main menu" width="400"><br><em>Web interface: main menu</em>

#### Network

The current IP address and the firmware version of the ESP8266 module are shown here. You can also specify the connection to a WLAN gateway or router here. In this case select the desired access point in the "WLAN client" line and then enter the correct key. Important: if the key contains international special characters such as umlauts, the WLAN login may fail because the web interface uses a different character set from the access point. In this case you should change the key in the access point or choose to connect via WPS. After the setting has been made, the desired connection is established and the possibly new IP address is shown as scrolling text on the LED display.

**New** is the alternative of integrating the ESP8266 module into the network via WPS. To do this, first press the WPS button on the router (with the FritzBox until the WLAN LED flashes) and then the [WPS button](#wps-button) on the shield - or the WPS button in the web interface.

You can also configure the [time server](#time-server) and the [time zone](#time-server) here, see the corresponding [chapter](#time-server).

With the "Get net time" button the current time can be fetched ad hoc from the configured time server. Normally this is not necessary, however, since this happens automatically every 3800 seconds anyway.

<img src="images/Wordclock24h-Web-Network.png" alt="Web interface: network configuration" width="400"><br><em>Web interface: network configuration</em>

#### Temperature

The current temperature of the RTC and DS18xx (if present) is shown here.

Because of the self-heating of the sensors, the measured values are usually too high. With the DS18xx a heat sink, for example, helps against this. If this is not possible or not wanted, a correction in steps of 0.5°C can be specified here for both RTC and DS18xx. Entering "5", for example, subtracts 2.5°C from the measurement. The correction values should be chosen after a few minutes of operation at the earliest, so that RTC/DS18xx have also reached their final operating temperature.

Pressing the "Display temperature" button shows the current temperature on the LED display either as scrolling text (WordClock12h) or as word display (WordClock24h). This display can also occur automatically at certain time intervals, see **[Display](#display)**.

<img src="images/Wordclock24h-Web-Temperature.png" alt="Web interface: temperature configuration" width="400"><br><em>Web interface: temperature configuration</em>

#### Weather

To be able to output weather data on the clock, you need a so-called APPID (also called API Id), which you can obtain free of charge by registering at http://openweathermap.org. The easiest way to find it is via the menu item "Price". There you can have an API Id generated in the free version.

This APPID is then entered here. Furthermore you need:

- either the name of a place
- or geo coordinates (longitude/latitude)

Especially in large cities it makes sense to specify the exact coordinates of your own place of residence, since the weather can already differ locally. If both the place and the geo coordinates are specified, the coordinates have priority. It may also be that smaller places are unknown to openweathermap.org. If in doubt, you should rather choose the coordinates. When specifying a place it is important to give the city in your own national language, e.g. "Koeln" or "Muenchen" in Germany. Entering e.g. "Cologne" is not helpful, because that is a small place in Italy ;-)

If you do not know the geo coordinates of the desired location, you can determine them with Google Maps in the browser. A right click on your own location and then "What's here?" makes the desired coordinates appear. The first number (something around 50) is the latitude and the second number (of the order of 7) is the longitude. The numbers must be entered with a decimal point and not with a decimal comma.

A final click on the "Get weather" button then fetches the current weather for the desired location from openweathermap.org. The weather data (temperature and conditions) are then shown as scrolling text on the display. This display can also occur automatically at an adjustable time interval (see [Overlays](#overlays)).

<img src="images/Wordclock24h-Web-Weather.png" alt="Web interface: weather data configuration" width="400"><br><em>Web interface: weather data configuration</em>

#### LDR

Activating "Automatic Brightness" arms the automatic brightness control and makes the extended menu visible.

The page shows the current value measured by the ADC at the LDR, but only after a calibration of the min and max value has been carried out. To do this, press the minimum button once with the room darkened and the maximum button once at maximum room brightness, and save each by pressing the save button. The automatic brightness control then uses these min/max values for comparison when measuring the brightness. In this way the brightness range of the automatic brightness control can be used completely.

Note: it does not make sense to simply hold a torch directly in front of the LDR for the max measurement. Since the LDR normally sits behind the front panel, such a brightness is never reached in practice. The result would be that the LEDs of the clock then light up too dimly.

Note 2: the displayed LDR value is limited to the min and max values. If these are 0, the LDR value is also shown as 0. Then you should calibrate as described.

<img src="images/Wordclock24h-Web-LDR.png" alt="Web interface: LDR calibration" width="400"><br><em>Web interface: LDR calibration</em>

#### Brightness

Here the 16 available brightness levels can be adapted to the circumstances. Depending on the transparency of the front panel or diffuser used, you can readjust here.

By default the brightness levels here are chosen such that a certain basic brightness is always set. If the lower brightness levels appear too bright, you can adjust this by moving the corresponding sliders to the left.

<img src="images/Wordclock24h-Web-Brightness.png" alt="Web interface: brightness curve" width="400"><br><em>Web interface: brightness curve</em>

#### Ambilight Brightness

The 16 available brightness levels for the Ambilight can likewise be adapted to the circumstances.

**Since normally no diffuser is used here, it is recommended to choose the brightness levels shown in the picture.**

<img src="images/Wordclock24h-Web-Ambilight-Brightness.png" alt="Web interface: Ambilight brightness curve" width="400"><br><em>Web interface: Ambilight brightness curve</em>

#### Display

Under "Display Mode" you can select, among other things, various language variants which take regional differences in telling the time into account. The display of "It is" can generally be switched on or off here.

The basic brightness can be set with the "Brightness" slider. It is disabled when the automatic brightness control has been activated. The actual colours of the display are then set with the sliders "R", "G" and "B". These only appear, however, if the animation "Rainbow" is not set. The rainbow animation controls the colours itself.

By choosing a ticker delay you can control the speed of the "ticker messages" (scrolling text display). 3 is the default value here. Lower values give a higher speed (up to illegibility), higher values slow down the scrolling texts.

If you set "Use Display Colors" for the Ambilight, the settings for brightness and colours are also used for the Ambilight, i.e. the colours run synchronously.

Here, too, there are again the buttons for switching the LED display on and off. With the "Test Display" button all LEDs are switched on at half (subjective) brightness (needs about 1/4 of the theoretically possible maximum current) and some colours are tried to check that all LEDs work.

<img src="images/Wordclock24h-Web-Display.png" alt="Web interface: LED display settings" width="400"><br><em>Web interface: LED display settings</em>

#### Overlays

Overlays can be shown at regular intervals. The time intervals are important for this. With the value 1 the overlay is shown every minute, always at hh:mm:30. If, for example, "5" is specified, the overlay is only shown every 5 minutes.

The following overlays are currently available:

- Icon - showing a pictogram
- Date - showing the current date
- Temperature - showing the current temperature
- Weather Icon - showing a pictogram matching the current weather
- Weather FC Icon - showing a pictogram matching tomorrow's weather (FC = forecast)
- Weather Ticker - short weather report as scrolling text (ticker)
- Weather FC Ticker - short weather report as scrolling text (ticker) for tomorrow's weather (FC = forecast)
- Ticker - showing a fixed scrolling text (ticker)
- DFPlayer - playing an MP3 track, specifying folder and track

The following icons are available:

- Heart - showing a heart
- Xmas Tree - Christmas tree
- Fireworks - showing fireworks, especially suitable for New Year's Eve
- 1st Advent - showing one Advent candle
- 2nd Advent - showing two Advent candles
- 3rd Advent - showing three Advent candles
- 4th Advent - showing four Advent candles
- Blue Star - showing a blue star (WC24h only)

These icons are in the SPIFFS of the ESP8266 and can be changed or extended by editing the file wc12h-icon.txt or wc24h-icon.txt.

In the column "Duration (sec)" you can specify for how many seconds an icon (pictogram) is to be shown. This range can be changed between 5 and 9 seconds.

If different display intervals are filled in, the following rule applies when they coincide: the pictogram which is to appear less often has the higher priority. For overlays which are to be shown on any day, leave Date Code and the calendar days MM and DD empty. But as soon as a date code or calendar date is entered, these overlays take precedence over those without a calendar date on matching calendar dates - if they use the same display interval.

In addition, when calendar dates are used, you can also enter a duration in days, i.e. for how many days the overlay is valid. Note that a calendar period carrying over into the next calendar year (for example "22.12. for 30 days") is currently classified as an invalid period. In this case the overlay is not shown. From version 2.8.1 on, carry-overs into the next calendar year are also taken into account. Until then you can make do with two entries: the first valid until 31.12., the second from 1.1. for X days.

The following movable holidays can be selected:

- Rose Monday
- Easter Sunday
- 1st to 4th Advent

A simple example to explain the display intervals:

- Temperature display interval = 10
- Icon "Heart" display interval = 1
- Icon "XMas tree" display interval 5

This results in:

- 09:01 to 09:04: heart
- 09:05: Christmas tree
- 09:06 to 09:09: heart
- 09:10: temperature
- 09:11 to 09:14: heart
- 09:15: Christmas tree

and so on. The overlays are always shown 30 seconds after the full minute. Equal intervals should be avoided if they are specified without a calendar date. Otherwise only the first of the two defined overlays is ever shown.

The following applies to the example in the picture:

- The icon "Advent1" is shown every minute from the 1st Advent for 7 days.
- ....
- The icon "Advent4" is shown every minute from the 4th Advent for 7 days.
- The icon "Xmas Tree" is shown every minute from Christmas Eve until Boxing Day.
- The icon "Fireworks" is shown every minute on New Year's Eve.
- The ticker "Happy Birthday" is shown every minute on 02.02. of every year - for one day.
- If none of the above calendar dates applies, the current date is shown every minute.
- The weather icon is shown every 2nd minute and thus has a higher priority than all preceding overlays every second minute.
- The weather report as scrolling text is shown every 5th minute and then has a higher priority than all overlays listed before.

Especially for the year 2017 it should be noted that Christmas Eve and the 4th Advent fall on the same day. Here the overlay listed first takes precedence. In the example above this is the Advent display. So the Christmas tree, specifically in 2017, only appears on Christmas Day - at least if you also choose the order above.

<img src="images/Wordclock24h-Web-Overlays.png" alt="Web interface: overlays" width="400"><br><em>Web interface: overlays</em>

#### Animations

Animations are always executed when the display changes, for example when the time changes. Here you can choose the desired animation and also set the corresponding speed.

The following animations are available:

- None - no animation
- Fade - slow cross-fading of the letters
- Roll - rolling of the words from left/right/top/bottom
- Explode - the words quickly move star-shaped from the centre to their place
- Snake - a snake "eats" away the words shown last
- Teletype - the words are output at "typewriter speed"
- Cube - a frame "falls" from outside to inside to clear the display
- Matrix - Matrix animation from the film of the same name - in the current display colour
- GreenMatrix - Matrix animation from the film of the same name - in green, i.e. independent of the current display colour
- Drop - letters of old words fall out of the display, letters of new words fall into the display from above
- Squeeze - the words are briefly "squeezed" once
- Flicker - the words "flicker", then the new display appears

A special feature is the animation "Random". Here a different animation is chosen each time with the help of a random generator. If you declare an animation as favourite, it is used by the random animation "Random". Otherwise it is ignored by "Random".

The speed can be set in 15 steps. Clicking the "Default" button sets the speed to a sensible default value.

"Rainbow" can additionally be selected and configured as a colour animation. The display then smoothly changes the colours of the LEDs.

<img src="images/Wordclock24h-Web-Animations.png" alt="Web interface: animation settings" width="400"><br><em>Web interface: animation settings</em>

#### Ambilight

A separate animation for the Ambilight can be set here.

In the Ambilight mode "Clock", 20, 30 or 60 Ambilight LEDs are used as a circling seconds indicator. With "#LEDs" you can set how many Ambilight LEDs are in the "circle". 20, 30 or 60 make sense here. In addition, "Offset of second = 0" lets you set the LED which is mounted at the top centre as second 0.

Example: if the Ambilight with 60 LEDs starts at the bottom left and is mounted clockwise, the LED with second 0 would be no. 22. This number is then to be entered here.

The Ambilight mode "Clock2" corresponds to the mode "Clock". However, a waxing/waning full circle is shown here.

In the Ambilight mode "Rainbow" the Ambilight LEDs slowly (over several minutes) run through all colours of the rainbow. This runs independently of the colour animation "Rainbow" of the display.

If it is set on the Display web page that the Ambilight colours are not to be synchronised, you can also choose a separate brightness and a different RGB value here, independently of the display.

<img src="images/Wordclock24h-Web-Ambilight.png" alt="Web interface: Ambilight" width="400"><br><em>Web interface: Ambilight</em>

#### Timers

With up to eight timers you can set when the clock is to be switched off or on. The setting can depend on the days of the week.

In the example in the picture, on weekdays the clock is switched off at 22:30 in the evening. It is switched on again at 07:00 in the morning. After breakfast the clock is switched off again at 08:00, to be switched on again at 17:00 in the evening.

At the weekend it looks different: here the clock stays on longer in the evening, until 23:30. In the morning it only continues at 09:00.

Dependencies between display timer and Ambilight timer:

| **Event** | **Display** | **Ambilight** |
|---|---|---|
| Display Timer off | off | off |
| Display Timer on | on | --- |
| Ambi    Timer off | --- | off |
| Ambi    Timer on | --- | on |

So the special rule applies: if the timer is to switch off the display, both are switched off.

All other events are independent of each other. If you want to switch off the Ambilight separately, you should use the Ambi timer. This at least ensures that the Ambilight does not accidentally stay lit all night.

See also: [Ambilight Timers](#ambilight-timers)

<img src="images/Wordclock24h-Web-Timers.png" alt="Web interface: timers" width="400"><br><em>Web interface: timers</em>

#### Ambilight Timers

Timers specifically for the Ambilight can be set here, for example to switch off the Ambilight separately at night. Switching times while the clock itself is switched off are ignored. Otherwise the same remarks apply as in the previous chapter.

Dependencies between display timer and Ambilight timer:

| **Event** | **Display** | **Ambilight** |
|---|---|---|
| Display Timer off | off | off |
| Display Timer on | on | --- |
| Ambi    Timer off | --- | off |
| Ambi    Timer on | --- | on |

So the special rule applies: if the timer is to switch off the display, the Ambilight is switched off as well.

See also: [Timers](#timers)

<img src="images/Wordclock24h-Web-Ambilight-Timers.png" alt="Web interface: Ambilight timers" width="400"><br><em>Web interface: Ambilight timers</em>

#### DFPlayer

MP3 tracks which are played by a Mini-DFPlayer at certain times or events can be configured here.

3 subdirectories have to be created on the SD card (FAT16 or FAT32 file system, max. 32 GB microSD(HC) card):

- Folder "01" - Bell mode: put the MP3 files here which are to be played on every full hour or also quarter hour.
- Folder "02" - Speak mode: put the MP3 files here which "read aloud" the words shown on the clock.
- Folder "03" - Alarm: the MP3 files stored here are played at the alarm times entered.

**Folder "01"**

"Bell Mode"

- 000.mp3 - played at 00:00 (midnight)
- 001.mp3 - played at 01:00 and 13:00
- 002.mp3 - played at 02:00 and 14:00
- ...
- 012.mp3 - played at 12:00 noon
- 013.mp3 - played every hour at xx:15 if xx:15 has been activated
- 014.mp3 - played every hour at xx:30 if xx:30 has been activated
- 015.mp3 - played every hour at xx:45 if xx:45 has been activated

These can be, for example, recordings of Big Ben or time announcements.

During the specified quiet times (from Silence Start to Silence Stop, in the example from 22:01 to 7:00) playing the MP3 files is suppressed.

**Folder "02"**

"Speak Mode"

If speak mode is activated, the words on the display are read aloud one by one. How often is set with the "Speak Cycle", e.g. 1 = every minute, 5 = every 5 minutes. Depending on which "language" has been set for the display, the time is read accordingly - for example "Es ist dreiviertel neun" (East German mode) vs. "Es ist viertel vor neun" (West German mode), both meaning 8:45.

For this, every possible word on the display has to be available as an MP3 file.

Here is the table for the WC24h and WC12h (the words are those of the German layout):

| **File** | **Word WC24h** | **Word WC12h** |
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

**Example files** for directory 02 - for both WC12h and WC24h (German): **[WordClock24-mp3.zip](https://www.mikrocontroller.net/wikifiles/e/ed/WordClock24-mp3.zip)**.

Copy the desired folder to the SD card and then rename the directory 02-WC12h or 02-WC24h to 02. The MP3 files were generated with the program **[Balabolka](http://www.cross-plus-a.com/de/balabolka.htm)**.

(Small error in the folder for the WC24: file 60.mp3 has to be renamed to 060.mp3).

Here, too, playing the MP3 files is suppressed during the specified quiet times (from Silence Start to Silence Stop).

**Folder "03"**

"Alarm clock"

Independently of the modes and quiet times mentioned above, up to eight alarm times can be set.

The MP3 file specified in the table on the web page is played. In the example in the picture, the file 001.mp3 in directory 03 is played Monday to Friday at 06:30 in the morning. Exceptionally, the quiet times specified above are **irrelevant** here.

Finally, a track can also be played by a click here. Select the subdirectory, e.g. "03", and the track number, e.g. "4" to play "004.mp3".

<img src="images/Wordclock24h-Web-DFPlayer.png" alt="Web interface: DFPlayer" width="400"><br><em>Web interface: DFPlayer</em>

#### SPIFFS

Characteristic data of the SPIFFS file system of the ESP8266 is shown here. This is a virtual file system in the flash of the ESP8266.

From version 2.9.0 on, the display tables have to be loaded into the SPIFFS of the ESP8266. As long as they are not loaded, the minute LEDs or the status LED light up blue and nothing is shown on the display.

**If the file system parameter overview shown in the picture does not appear, the SPIFFS has to be formatted first with the button "Format ESP8266 SPIFFS".**

**Important**: **exactly one** of the following files has to be loaded into the SPIFFS of the ESP8266.

Available are

for WC12h:

```text
 wc12h-tables-de.txt   - German layout
 wc12h-tables-de2.txt  - German layout variant 2 (new!)
 wc12h-tables-ch1.txt  - Swiss layout variant 1
 wc12h-tables-ch2.txt  - Swiss layout variant 2
 wc12h-tables-en1.txt  - English layout variant 1
 wc12h-tables-en2.txt  - English layout variant 2
 wc12h-tables-es.txt   - Spanish layout (new!)
 wc12h-tables-fr.txt   - French layout
 wc12h-tables-se.txt   - Swedish layout
```

for WC24h:

```text
 wc24h-tables-de.txt   - German layout 16x18
 wc24h-tables-de2.txt  - German layout 15x15 (new!)
```

The layouts are listed individually in the chapter **[Layouts](#layouts)**.

The desired file can be either downloaded from the update server or uploaded from the local PC.

To show icons and weather icons, two files have to be installed in the SPIFFS of the ESP8266:

**WordClock24h**:

- wc24h-icon.txt
- wc24h-weather.txt

**WordClock12h**:

- wc12h-icon.txt
- wc12h-weather.txt

These can be installed either by simply downloading them from the update server or by uploading them from the local PC. The icons can be changed and extended yourself with a text editor. In this case you have to choose the upload from the local PC.

The documentation of the format of the ICON files will follow soon.

<img src="images/Wordclock24h-Web-SPIFFS.png" alt="Web interface: SPIFFS" width="400"><br><em>Web interface: SPIFFS</em>

#### Update

Updates for both the ESP8266 and the STM32 can be installed via WLAN. An internet connection is needed for this. An ESP8266 ESP-12F is mandatory for OTA updates ("Over The Air"). **No OTA update can be installed with the previously used ESP-01.** However, old shields with ESP-01 can be converted to ESP-12F: [Converting from ESP-01 to ESP-12F](#converting-from-esp-01-to-esp-12f)

The firmware version in use and the available one are shown in each case. If they are the same, no update is necessary.

**New**: by clicking the "Format ESP8266 SPIFFS" button, the flash memory area where the ESP8266 stores the update images for both ESP8266 and STM32 can be reformatted. This may become necessary if the images are only downloaded incompletely.

If both the ESP and the STM32 firmware differ, the ESP8266 should always be updated first and then the STM32. Clicking the "Update ESP Firmware" button starts the update. This takes about 30 seconds.

The STM32 can then be updated. To do this, the correct firmware variant (HEX file) first has to be selected. Which WordClock STM32 firmware to use for which hardware is explained here: [WordClock variants](#wordclock-variants). From installed version 2.6.0 on, the software determines the name of the matching HEX file itself from the hardware configuration and then suggests it automatically.

Clicking the "Flash STM32" button first puts the STM32 into bootloader mode, then it is reprogrammed. The STM32 stays in bootloader mode until the "Reset STM32" button is pressed.

**Errors during OTA update:** in individual cases an error occurred during the OTA update which indicates a problem with the file system contained in the ESP. This file system is normally created automatically when the software is flashed into the ESP module and can then be used, for example, as intermediate storage for OTA updates of ESP and STM32. If an error such as **error: cannot open file** appears in the OTA log, it may help to write the software into the ESP module with another program or to test the existing program in a newer version. **Alternatively, you can reformat the flash memory area of the ESP8266 with the "Format ESP8266 SPIFFS" button on the "SPIFFS" page and then perform the OTA update again.**

If the current version of the ESP8266 Flash Download Tools (http://espressif.com/en/support/download/other-tools) causes problems, you could for example test the NodeMCU Flasher (https://github.com/nodemcu/nodemcu-flasher). There simply load the .BIN file under "Config", then select the corresponding COM port in the "Operation" tab and click "Flash".

**IMPORTANT: with the BluePill, NO USB-UART adapter, which is otherwise used for logging, may be connected during the OTA update of the STM32 firmware!**

<img src="images/Wordclock24h-Web-Update.png" alt="Web interface: update" width="400"><br><em>Web interface: update</em><br>
 <img src="images/Wordclock24h-Web-Update-Flash-STM32.png" alt="Web interface: update STM32" width="400"><br><em>Web interface: update STM32</em>

#### Local Update

While the normal update is carried out via a host on the internet, the local update lets you flash the STM32 from the local PC. Local flashing of the ESP8266 is not yet possible but is planned for a later release. Otherwise the same remarks apply as in the previous chapter "Update".

**Here, too: with the BluePill, NO USB-UART adapter, which is otherwise used for logging, may be connected during the OTA update of the STM32 firmware!**

<img src="images/Wordclock24h-Web-Local-Update.png" alt="Web interface: Local Update" width="400"><br><em>Web interface: Local Update</em>

---

### Time server

The time server has to be an NTP server conforming to RFC 958. The default is ntp3.ptb.de (192.53.103.103). Alternative time servers are for example ntp1.ptb.de (192.53.103.108), ntp2.ptb.de (192.53.103.104) or time.nist.gov (216.229.0.179).

A list of European time servers can be found here, among other places: http://www.pool.ntp.org/zone/europe

The time server is configured as follows:

In the browser enter the displayed IP address as URL, e.g. http://192.168.10.1/ . Then select the menu item "Network", enter the IP address of the desired time server in the corresponding line and confirm with "Save". It is now first checked whether the time server supports the NTP protocol.

The current time is fetched from the time server every 3800 seconds. In the [web interface](#web-interface) you can also start the transfer at any time by mouse click. This also works with a taught-in IR remote control.

#### Time zone

In the [web interface](#web-interface) select the menu item "Network" and enter the offset from GMT in the "Timezone" line. For the Central European time zone this would simply be a 1. This then corresponds to GMT+1. For a negative offset such as GMT-1, -1 has to be entered accordingly.

---

### IR remote control

During the first 3 seconds the status LED lights up white to signal that an IR remote control can now be taught in. If any valid IR code is received during this time, the status LED changes to red for one second (release the remote control button!) and the teach-in routine is entered. If no IR signal is received, the program starts as usual. The teach-in routine can also be started via the [web interface](#web-interface) (menu "Main").

A scrolling text on the LED display now asks you to press the following remote control buttons:

**Buttons for the IR remote control**

| **Button** | **Function** | **Scrolling text** |
|---|---|---|
| Power | Display on/off | power off/on |
| OK | Save the settings | ok |
| MODE- | Decrease display mode | decrement display mode |
| MODE+ | Increase display mode | increment display mode |
| ANIM- | Decrease animation | decrement animation mode |
| ANIM+ | Increase animation | increment animation mode |
| HOUR- | Decrease hour | decrement hour |
| HOUR+ | Increase hour | increment hour |
| MIN- | Decrease minute | decrement minute |
| MIN+ | Increase minute | increment minute |
| RED- | Decrease brightness of the colour red | decrement red brightness |
| RED+ | Increase brightness of the colour red | increment red brightness |
| GREEN- | Decrease brightness of the colour green | decrement green brightness |
| GREEN+ | Increase brightness of the colour green | increment green brightness |
| BLUE- | Decrease brightness of the colour blue | decrement blue brightness |
| BLUE+ | Increase brightness of the colour blue | increment blue brightness |
| BRIGHT- | Decrease basic brightness | decrement global brightness |
| BRIGHT+ | Increase basic brightness | increment global brightness |
| AUTO+ | Automatic brightness control on/off | toggle auto brightness |
| TEMP | Show the temperature for 5 seconds | get temperature |

Once the remote control buttons have been taught in, you can set the time, the display mode and also the colours with the IR remote control.

Only the most common IR protocols are enabled, namely:

- SIRCS (Sony)
- NEC (many manufacturers, very widespread)
- SAMSUNG
- MATSUSHITA
- KASEIKYO

However, [IRMP](https://www.mikrocontroller.net/articles/IRMP) "understands" up to 40 protocols. If you need more - such as RC5 or RC6 - you can enable them in irmp/irmp-config.h. In case of problems it is recommended to read the [IRMP](https://www.mikrocontroller.net/articles/IRMP) article.

A suitable remote control is available from * [DX](http://www.dealextreme.com/p/24-key-wireless-infrared-ir-remote-controller-for-rgb-led-light-bulb-1-cr2025-47019) *.

The remote control can be labelled to match with one of the following labels (German) <br>
[Fernbedienung Folie ZW.pdf](https://www.mikrocontroller.net/wikifiles/f/fa/Fernbedienung_Folie_ZW.pdf) <br>
[Fernbedienung Folie ZW2.pdf](https://www.mikrocontroller.net/wikifiles/c/ca/Fernbedienung_Folie_ZW2.pdf) <br>
(they differ in the arrangement of the Power and Save buttons). Simply print on a self-adhesive foil, cut out and stick on. The bottom row is still open for further additional options (e.g. Ambilight etc.).

If only the display is to be switched on and off, single-channel IR remote controls can be used.

Examples of suitable remote controls are:

FB1 uses the NEC code and can be taught in with the current software.

<img src="images/FB1.jpg" alt="FB1" width="100"><br><em>FB1</em>

FB2 uses the Nikon code, whose activation is planned.

<img src="images/FB2.jpg" alt="FB2" width="100"><br><em>FB2</em>

For teaching in, the button is pressed repeatedly until "Thank you" appears as scrolling text at the end of the teach-in routine.

The two-channel remote control (FB3, Sony code) can be taught in with the current software.<br> The second button can be assigned, for example, to "get temperature".

<img src="images/FB3.jpg" alt="FB3" width="100"><br><em>FB3</em>

Sources of supply:
<br>[FB1](https://www.aliexpress.com/item/1-key-IR-38K-Remote-Control-Wireless-Controller-Transmission-Distance-8-meters-UDP6122-For-Device/32762489624.html)
<br>[FB2](https://www.ebay.de/sch/i.html?_from=R40&_sacat=0&_nkw=ir+remote+control+sony+alpha&LH_PrefLoc=2&_sop=15)
<br>[FB3](https://www.ebay.de/sch/Kamera-Fotozubehor/15200/i.html?_from=R40&_nkw=nikon+ml-l3&LH_PrefLoc=2&_sop=15)

---

### Android app

If an [ESP8266](#esp8266) module is connected and configured correctly, the clock can be remote-controlled with the [Android app](#android-app).

Currently the following settings can be made:

- Switching the clock on/off
- Manually setting date/time via Menu -> Synchronise
- Showing the WordClock temperature
- Setting the colours (**new**: now also RGBW)
- Manually setting a basic brightness
- Automatic brightness control by [LDR](#ldr) on/off
- Setting the display mode
- Setting the colour animation, e.g. "Rainbow" (**new**)
- Setting the animation (cross-fading, rolling, explosion etc.)

Up to 4 profiles can be configured, so up to 4 different WordClocks can be controlled. Profiles are switched with the "Load" button and saved with the "Save" button.

Before data can be sent with the app, the IP address which the [ESP8266](#esp8266) module has received must be set in the app. This is done via the menu item "Settings". With older Android versions the special menu key has to be pressed first; with newer Android versions this also works via the menu button with the three dots on top of each other - see picture at the top right. The IP address is then assigned to the currently selected profile.

Among the menu items you will now also find the entries "Tetris" and "Snake". They show a kind of "gamepad" with which you can play WCtris - a Tetris clone - or the classic game Snake on the clock. Have fun!

<img src="images/Wc24h-Android.png" alt="WC24h Android app" width="400"><br><em>WC24h Android app</em>

---

## ESP32 variant – Overview

Besides the classic variant (STM32 + ESP8266) there is a port of the WordClock to **a single ESP32-S3**. The entire clock logic (so far in the STM32) and the network part (so far in the ESP8266) run on one chip. Both variants, **WC12h** and **WC24h**, are available. The source code is in the folder [ESP32](ESP32/).

### What is different?

| Feature | STM32 + ESP8266 | ESP32-S3 |
|---|---|---|
| Controller | STM32F103 / F401 / F411 and ESP8266 | one ESP32-S3 (4 MB flash) |
| Connection of the two parts | UART, text protocol | two FreeRTOS tasks, text protocol unchanged via stream buffers |
| LED control | timer + DMA | SPI DMA (WLAN-proof) |
| IR remote control | IRMP, 15 kHz timer | IRMP unchanged, own 15 kHz hardware timer |
| Settings (EEPROM) | external I2C EEPROM 24Cxx | image in the NVS flash of the ESP32 |
| Installing the firmware | ST-Link or bootloader, ESP8266 via esptool | USB-C (PlatformIO or esptool), afterwards OTA via the web interface |
| Firmware update during operation | STM32 via ESP8266 (hex file), ESP8266 via OTA | one firmware, update via *Update* or *Local Update* |
| Version | separate for STM32 and ESP8266 | **one** version for the whole firmware |

### Not included

* **TFT display** (SSD1963, touch XPT2046, TFT LED simulation) and the corresponding web menu
* **DCF77** receiver. The time comes via NTP, optionally from the DS3231 RTC.
* **APA102** LEDs (results in a compile error with a note). WS2812 (GRB/RGB) and SK6812 (RGB/RGBW) are supported.
* The STM32 board variants (BluePill, Nucleo, BlackPill) and flashing an STM32 via the web interface.

All other functions are available unchanged, including the **IR remote control with IRMP** (see [IR receiver](#ir-receiver-irmp)): display modes, animations, overlays, Ambilight, timers, alarm clock, weather, temperature (DS18B20), LDR, DFPlayer, games, Android app and the web interface.

### State of testing

The following have been successfully tested so far on a **Waveshare ESP32-S3-Zero**: flashing via USB, start, USB log, web interface (with layout files and icons), WLAN as client and as access point, NTP time, the WC12h with connected LED strip, firmware update via the server and via *Local Update*, restart via the web interface, ticker text.

**Not yet tested on hardware** are: IR remote control (IRMP), DS3231 (RTC), DS18B20, DFPlayer, WPS button, LDR, buttons, power MOSFET and the WC24h variant. The schematic has not yet been built as a PCB.

---

## ESP32 variant – Hardware

### Board

The circuit is designed for a small board of the type **Waveshare ESP32-S3-Zero** (23.5 × 18 mm, USB-C, 4 MB flash) or compatible "Zero/SuperMini" boards. The Waveshare wiki shows the pinout of the board: <https://www.waveshare.com/wiki/ESP32-S3-Zero>.

When choosing the pins, the strapping pins (0, 3, 45, 46), the USB pins (19, 20) and the flash/PSRAM pins (26–37) were avoided. Analogue inputs are on ADC1.

### Pin assignment

The assignment is in `ESP32/src/hal/pins.h` and can be changed at compile time with `-DPIN_xxx=n`.

| Function | GPIO | Remark |
|---|---|---|
| LED data (WS2812/SK6812) | 5 | via level shifter SN74LVC1G17 to 5 V, 330 Ω in series |
| I2C SDA / SCL (DS3231) | 8 / 9 | 4k7 pull-ups |
| LDR (ADC1_CH0) | 1 | voltage divider LDR / 10 k, 100 nF |
| Button "AP" | 2 | to GND, internal pull-up; hold 5 s: access point mode |
| Button "WPS" | 6 | to GND, internal pull-up |
| Power (LED supply) | 7 | active high, controls the MOSFET |
| 1-Wire (DS18B20) | 10 | 4k7 pull-up to 3.3 V |
| DFPlayer TX / RX | 11 / 12 | ESP TX via 1 kΩ to DFPlayer RX (interference suppression) |
| On-board RGB LED | 21 | WS2812 on the board, see below |
| IR receiver (TSOP4838 or TSOP31238) | 4 | IRMP, output of the TSOP (active low) |

**On-board RGB LED (GPIO 21)** of the Waveshare ESP32-S3-Zero (WS2812, driver `hal/rgb-led.cpp`): shows the WLAN state in colour and flashes white on IR reception:

| On-board LED | Meaning |
|---|---|
| green, steady | connected to the router |
| blue, blinking slowly | access point mode |
| orange, blinking fast | connection is being established or is lost |
| short white flash (150 ms) | IR telegram received (useful when testing with the TSOP) |

The colours are intentionally dimmed. The pin can be changed with `-DPIN_RGB_LED=n` (other boards have the RGB LED elsewhere).

Without a connected DFPlayer the clock continues to run normally; the module is then not initialised.

### Schematic

Schematic and PCB are available in revision 4.

![Schematic ESP32 variant](images/ESP32-Schaltplan.png)

![PCB rev. 4, layout](images/wclock-esp32-rev4-platine.png)

![PCB rev. 4, assembled](images/wclock-esp32-rev4-bestueckt.png)

The PCB carries the ESP32-S3-Zero (U1), the DFPlayer (U2) with loudspeaker connector K3, the level shifter SN74LVC1G17 (U3) for the LED data, the buttons AP and WPS, the screw terminal K1 (5 V) and the box header K2 for the LED supply. RTC module, IR receiver, DS18B20 and LDR are connected externally to the pin header K7. Switching off the LED supply (GPIO 7) is not provided on this PCB.

### Bill of materials

Parts on the PCB rev. 4:

| Reference | Qty | Value / type | Remark |
|---|---|---|---|
| U1 | 1 | Waveshare ESP32-S3-Zero | microcontroller board, 4 MB flash |
| U2 | 1 | DFPlayer Mini (DFR0299) | MP3 module, optional |
| U3 | 1 | SN74LVC1G17DBVR (SOT-23-5) | level shifter for the LED data |
| D1 | 1 | SS14 | Schottky diode between 5 V supply and board |
| R1 | 1 | 330 Ω (SMD 0805) | series resistor of the LED data line |
| R2 | 1 | 10 kΩ (SMD 0805) | voltage divider for the LDR |
| R3 | 1 | 10 kΩ (SMD 0805) | pull-up on the transmit line of the DFPlayer |
| R4 | 1 | 1 kΩ (SMD 0805) | series resistor at DFPlayer RX |
| C1 | 1 | 100 nF (SMD 0805) | filter at the LDR input |
| S1 | 1 | push button (SMD) | AP (access point) |
| S2 | 1 | push button (SMD) | WPS |
| K1 | 1 | screw terminal, 2-pin | 5 V supply |
| K2 | 1 | box header, 2 × 8-pin | supply of the LEDs |
| K3 | 1 | pin header, 2-pin | loudspeaker |
| K7 | 1 | pin header, 13-pin, right-angled | connection of the external components |

To be connected externally or needed in addition:

| Part | Connection | Remark |
|---|---|---|
| RTC module DS3231 with CR2032 | K7: SCL, SDA, 3V3, GND | 1:1 connection |
| IR receiver TSOP4838 | K7: GP4, 3V3, GND | plus 100 Ω and 4.7 µF as supply filter |
| Temperature sensor DS18B20 | K7: GP10, 3V3, GND | plus 4.7 kΩ pull-up from GP10 to 3V3 |
| LDR | K7: LDR, 3V3 | R2 and C1 are on the PCB |
| LED data | K7: DIN | output of the level shifter |
| Loudspeaker | K3 | only with DFPlayer |
| microSD card | DFPlayer | only with DFPlayer, with the sound files |

### Requirements for the PCB

* **Supply** 5 V (USB-C or screw terminal) for LEDs and the ESP32 board (5 V pin, LDO on the board). If USB at the board and the PCB supply at the 5 V pin are connected at the same time, the Schottky diode D1 (SS14) between PCB 5 V and board 5 V pin prevents current from flowing back into the USB port (D1 must be fitted). For testing on the PC, disconnect the LED strip; USB only supplies 500 mA.
* **LED supply** switchable via a P-MOSFET (e.g. AO3401, gate via N-MOSFET/transistor from GPIO 7), electrolytic capacitor ≥ 1000 µF directly at the LED connector.
* **LED data line:** SN74LVC1G17 as level shifter 3.3 V → 5 V, 330 Ω series resistor, short line.
* **RTC:** DS3231 module or DS3231M (SOIC-8) with CR2032, I2C pull-ups 4k7. The DS3231M is compatible with the DS3231.
* **Miscellaneous:** LDR + 10 k + 100 nF, DS18B20 connector (3-pin, 4k7), DFPlayer Mini pin header (5 V, TX/RX, 1 k in series at DFPlayer RX), two buttons, IR receiver TSOP4838 (3-pin: OUT to GPIO 4, GND, VS = 3.3 V via 100 Ω with 4.7 µF to GND; the TSOP31238 also works but has a different pin arrangement).
* **Current:** a WC24h with 288 + 120 LEDs can draw several amperes. Design track widths and power feed accordingly.

### IR receiver (IRMP)

The intended IR receiver is the **TSOP4838** (see [TSOP31238](#tsop31238), where the replacement is also described). It is connected with GND, 3.3 V and the data output to **GPIO 4**. The 3.3 V of the board are sufficient as supply; the output is active low. The circuit with the replacement TSOP can be adopted unchanged.

The **TSOP31238** also works but has a **different pin arrangement** (take care when wiring, otherwise GND, 3.3 V and data get swapped):

| Pin | TSOP4838 | TSOP31238 |
|-----|-----------------------|-----------|
| 1   | OUT (data, GPIO 4)    | GND       |
| 2   | GND                   | VS (3.3 V) |
| 3   | VS (3.3 V)            | OUT (data, GPIO 4) |

The remote control is taught in as before (see [IR remote control](#ir-remote-control)): during the first 3 seconds after switching on, or in the web interface on the *Main* page with "Learn IR remote control". The active protocols are SIRCS, NEC (incl. Apple), Samsung and Kaseikyo. The codes are stored in the same EEPROM area as in the STM32 variant.

IRMP needs 15000 interrupts per second and therefore runs with its own hardware timer. During a flash write access (saving the settings, update), a telegram sent at exactly that moment may be lost. Repeating the button press is detected again.

### Note on the level shifter

If the LED data line is driven directly with 3.3 V for testing, the first LED appears slightly "more yellow" than the following ones. The cause is the too low high level (at 5 V, WS2812 expect at least about 3.5 V). With the SN74LVC1G17 from the schematic this should disappear.

---

## ESP32 variant – Software and commissioning

### Installing PlatformIO

The easiest way is via [Visual Studio Code](https://code.visualstudio.com/): install **PlatformIO IDE** in the extensions view and restart VS Code. If you do not want an IDE, install only the command line (PlatformIO Core), see <https://docs.platformio.org/en/latest/core/installation/>. PlatformIO downloads the compiler, the Arduino framework and `esptool` itself on the first build; an internet connection is needed for this.

### Building the firmware

The source code is compiled with **PlatformIO** (platform `espressif32@6.4.0`, Arduino-ESP32 2.0.11). In the project folder `ESP32` (contains `platformio.ini`):

```text
pio run -e wc24h                            # build (WC24h)
pio run -e wc12h                            # build (WC12h)
pio run -e wc24h -t upload                  # flash via USB
pio run -e wc12h -t upload --upload-port COM8
pio device monitor --port COM8 --dtr 0 --rts 0
```

On Windows `pio` is usually located at `%USERPROFILE%\.platformio\penv\Scripts\pio.exe` and is not in the PATH.

| Environment | Display |
|---|---|
| `wc24h` | WC24h: 16 × 18 LEDs + Ambilight |
| `wc12h` | WC12h: 10 × 11 LEDs + 4 minute LEDs + Ambilight |

The firmware occupies about 65 % of the flash and about 22 % of the RAM.

### Flashing via USB

1. Connect the board to the PC via USB-C. A new COM port appears. A BOOT button is normally not needed. Only if no COM port appears after a crash: hold BOOT while plugging in the cable.
2. Run `pio run -e wc12h -t upload` or `-e wc24h`.
3. Close a terminal program (e.g. PuTTY) on the COM port before flashing, since it occupies the port.

Notes on the settings in `platformio.ini`:

* **Upload address:** PlatformIO always flashes the app to `0x10000`, but the app partition in `partitions-4M.csv` is at `0x20000`. That is why it contains `board_upload.offset_address = 0x20000` and `board_upload.flash_size = 4MB`. Without both, the board ends up in a boot loop.
* **`boot_app0.bin` belongs at `0x19000`:** by default Arduino/PlatformIO write this file to `0xe000`. Here this address is in the middle of the NVS (`0x9000`–`0x19000`), so a flash could destroy the settings. `post_upload_reset.py` replaces the address automatically during upload. If you call `esptool` yourself, you have to specify `0x19000`.
* **Flashing without PlatformIO upload:** on Windows, `flash-wc12h.bat` or `flash-wc24h.bat` write the previously built firmware directly with `esptool`. Adjust the COM port (`--port COM8`) in the file first.
* **After the upload** (`post_upload_reset.py`): the script erases the partition `otadata`. Otherwise the bootloader would, after an OTA update, keep starting the OTA slot (`app1`) and ignore the app flashed via USB. It then starts the app with `esptool run`.

### Log via USB

The log runs via USB CDC (`Serial`); an external UART adapter is not needed (compare [Connecting a USB-UART adapter](#connecting-a-usb-uart-adapter) for the STM32 variant). Opening **and closing** a terminal (DTR/RTS) resets the chip. When debugging, leave the terminal open or work with `--dtr 0 --rts 0`. Without a terminal the output is discarded; the clock never blocks. At startup the firmware waits up to 3 seconds for a terminal so that the startup messages are not lost.

### First start

1. Without stored access data the clock opens an **access point `wordclock`** (default password according to the log `1234567890`). The web interface is reached at `http://192.168.4.1`. The [on-board LED](#esp32-variant--hardware) blinks slowly blue meanwhile.
2. Enter your home WLAN on the *Network* page. The clock connects, fetches the time via NTP (time zone and daylight saving time also under *Network*) and reports the new IP address in the log. The on-board LED blinks fast orange while connecting and lights up steady green after a successful connection.
3. Install the layout file (`wc12h-tables-*.txt` or `wc24h-tables-*.txt`) and the icons from `uclock.de` via *Update* or *Files* (see [SPIFFS](#spiffs)).
4. With the **WPS button** (GPIO 6) the clock can be registered with the router as in the ESP8266 variant. After a successful WPS, SSID and key are stored permanently. This function has not yet been tested on hardware.

### Web interface of the ESP32 variant

The web interface originates from the ESP8266 code (see [Web interface](#web-interface)) and has been adapted:

* **Responsive layout:** dark menu on the left, at the top on narrow displays (under 760 px), modern buttons, input fields and tables.
* **Page *Network*:** an hourglass appears during the WLAN scan. Each WLAN is listed only once (repeaters otherwise give several entries). Only the networks the ESP32 finds in the scan are shown.
* **Page *Main*:** date/time and ticker are in a common table, the "Save" buttons are below each other. There is a single "Version" line.
* **Restart WordClock** (instead of "Reset STM32"): before restarting, settings are written to flash, the WLAN is cleanly logged off and the connection closed. The page then asks via JavaScript whether the clock answers again and jumps to the main page. A restart takes about 4–7 seconds.
* **EEPROM dump** (page *Main*): hex dump of the settings of the clock logic.
* Removed: the TFT menu. "Learn IR remote control" is available.

### Firmware update (OTA)

Here the menus *Update* and *Local Update* update the **entire** firmware (there are no separate parts for STM32 and ESP8266).

* **Update via the server** (menu *Update*): default host `uclock.de`, path `update` (adjustable). The server has to provide two files per variant:

  | File | Content |
  |---|---|
  | `ESP32-wc12h.bin` / `ESP32-wc24h.bin` | firmware (`.pio/build/<env>/firmware.bin`) |
  | `ESP32-wc12h.txt` / `ESP32-wc24h.txt` | version number on one line |

  Optionally a `releasenote.html` can be present. "Update Firmware" loads the `.bin`, writes it into the free OTA slot and restarts the clock (about 1 minute).
* **Local update** (menu *Local Update*): select the file `firmware.bin` from `.pio/build/<env>/` in the browser and upload it. Only `.bin` files are accepted. An hourglass spins during the upload, then the clock restarts.
* **Providing a new version:** increase `VERSION` in `src/wc-version.h`, build with `pio run -e wc12h` or `-e wc24h` and put `firmware.bin` on the server as `ESP32-wc12h.bin` or `ESP32-wc24h.bin` together with the matching `.txt`. The finished files are in the folder [ESP32/ota](ESP32/ota/).
* There is only **one** version (`VERSION` in `src/wc-version.h`). It is shown on the pages *Main*, *Network*, *Update* and *Local Update*, in the log and in the version file of the server.

### Partitions and file system

The partition table `partitions-4M.csv` (4 MB flash):

| Name | Address | Size | Content |
|---|---|---|---|
| nvs | 0x9000 | 64 KB | WLAN data, EEPROM image |
| otadata | 0x19000 | 8 KB | selection of the active OTA slot |
| app0 | 0x20000 | 1.44 MB | firmware (USB flash) |
| app1 | 0x190000 | 1.44 MB | firmware (OTA slot) |
| spiffs (LittleFS) | 0x300000 | 1 MB | layout tables, icons |

For boards with 8 MB flash the table has to be adapted. The app address must match `board_upload.offset_address` in `platformio.ini`. Layout and table files (`wc*-tables`, `wc*-display-*.txt`, icons) are in the file system as before and are uploaded via the web interface.

### Architecture

The old two-chip split is retained as a **two-task split**. The text protocol between the STM32 part and the ESP8266 part (`CMD …`, `TIME …`, `HTTP GET …`, `FILE …`) is unchanged, but it runs over two FreeRTOS stream buffers instead of a UART (`src/net/link.cpp`). This made it possible to take over the clock logic and the web interface almost unchanged.

```text
 Task "wc"  (Core 1)  src/app/   clock logic, display, animations, alarm, night times
      |  esp8266_uart_putc/getc            ^
      v                                    |  HostSerial.print/read
 Task "net" (Core 0)  src/net/   WLAN, web server, NTP, weather, UDP, LittleFS

 src/hal/   ESP32-specific replacement drivers for the previous STM32 hardware
```

| Original (STM32) | ESP32-S3 |
|---|---|
| `ws2812.c`, `sk6812.c` (TIM3 + DMA) | `hal/leds.cpp`: SPI DMA (2.4 MHz, 3 SPI bits per LED bit), WLAN-proof |
| `eeprom.c` (I2C 24Cxx) | `hal/eeprom.cpp`: RAM image, stored as NVS blob (delayed by 2 s) |
| `TIM2` 15 kHz ISR | `esp_timer` at 1 kHz for the clock logic (animation clock 64 Hz), own 15 kHz hardware timer for IRMP (`hal/ir-timer.cpp`) |
| `i2c.c`, `rtc.c` | `hal/i2c.cpp` (Wire), DS3231 unchanged (DS3231M is compatible) |
| `adc.c`, `ldr.c` | `hal/gpio-modules.cpp` (ADC1, 12 bit, averaged 8 times) |
| `onewire.c` (DS18B20) | `hal/onewire.cpp` (bit-banging) |
| `uart`, `log`, `dfplayer-uart` | USB CDC (`Serial`) as log, `Serial1` for the DFPlayer |
| `esp8266.c` and UART | `esp8266.c` unchanged except for GPIO/flash mode, UART replaced by `net/link.cpp` |
| `stm32flash.cpp` | dropped, instead OTA via *Update* and *Local Update* |

The **EEPROM layout is unchanged**; the IR codes are in the same area as in the STM32 variant.

### Known issues

* Check IR remote control (TSOP31238 on GPIO 4, teach-in and detection), DS3231, DS18B20, DFPlayer, WPS, LDR and buttons on real hardware, likewise the WC24h variant.
* Check the behaviour after a power failure: switch on the clock before the router; it should connect by itself later.
* Fit the level shifter SN74LVC1G17 and assess the first LED again.
* Occasionally nothing appears in the log after a restart if no terminal was connected (the transmit buffer of the USB CDC is small).
* The PCB rev. 4 still has to be checked.
* The ESP8266 firmware also received improvements from this work (responsive layout, WPS storage, update of the ESP8266 via *Local Update*).

## FAQ

### OTA

#### Bootloader

STM32F103 Mini-Dev board, flashing the STM32 via OTA: the message "Trying to enter Bootloader Mode... Failed!" appears.

Note the [Shield for STM32 MiniDevBoard](#shield-for-stm32-minidevboard):

"Remove the upper jumper on the STM32 and connect the middle pin to the BOOT0 pin on the shield."
In addition, the pull-down resistor R14 (10K) should be soldered in.

#### HEX file

Flashing the STM32 via OTA: the message "Checking HEX file... Error: no EOF record found. HEX file may be incomplete." appears.

Either the up-/download of the hex file did not work or the SPIFFS of the ESP8266 is not formatted correctly. The latter can be formatted with the button "Format ESP866 SPIFFS" on the web page "SPIFFS".

---

## Assembly tutorial

A tutorial (German) for building the WordClock can be found here: **[Tutorial - Aufbau WordClock mit WS2812](https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812)** - still work in progress.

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

---

### Shields for STM32 MiniDev and Nucleo board

Only the current versions of the shields are described here.<br>
[Older hardware versions are listed in the appendix](#history-of-hardware-versions)<br>

#### Shield for STM32 MiniDevBoard

The shield for the MiniDevBoard (BluePill) in the current version 5 - OTA - DPF is presented here.<br>

v5 contains the following changes:

- DFP, R17, JP14 and JP15 have been newly added
- A loudspeaker can then be connected directly to the output of the DFPlayer via JP14
- A stereo amplifier can be connected to the low output of the DFPlayer via JP15

<br>

<img src="images/WC_MiniDev_Shield_v5_Bestueckung.png" alt="WC_MiniDev_Shield_v5_Bestueckung.png" width="100%">

The assembled MiniDev shield:<br>
The MiniDev shield V5 without the STM fitted.

<img src="images/20180428_085916%282%29.jpg" alt="20180428_085916(2).jpg" width="800">

Remove the upper jumper on the STM32 and connect the middle pin to the BOOT0 pin on the shield. The picture shows V5 with AMS1117, ESP12, voltage switch-off and DF-Player mini.

<img src="images/MiniDev_V5_bestueckt.jpg" alt="MiniDev_V5_bestueckt.jpg" width="800">

As delivered, the switch-off circuit is **no longer** bridged. Therefore note the following:<br>

- If the switch-off circuit is installed, only the additionally required parts have to be fitted. The flattened edge of the IRF9310 points towards the power connector (pin 1 is marked by the dot in the silkscreen).
- If the switch-off circuit is not installed, a wire bridge has to be fitted (e.g. the clipped-off end of a resistor lead can be used as wire; for the WC24h use two wires if necessary).
- The new shield v6 no longer has the holes for the wire bridge. Here the two opposite pins simply have to be connected.

<img src="images/MiniDev_v3_03.jpg" alt="MiniDev_v3_03.jpg" width="400">

The schematic of the MiniDev shield v5:

<img src="images/WC_MiniDev_Shield_v5_Schaltplan.png" alt="WC_MiniDev_Shield_v5_Schaltplan.png">

The Gerber files of the MiniDev shield v5 are here:

[WC MiniDev Shield v5 20180226.zip](https://www.mikrocontroller.net/wikifiles/e/eb/WC_MiniDev_Shield_v5_20180226.zip)

The schematic of the MiniDev shield v6 (BlackPill variant):

<img src="images/WC_MiniDev_Shield_v6_Schaltplan.png" alt="WC MiniDev Shield v6 Schaltplan.png">

The Gerber files of the MiniDev shield v6 are here:

[WC MiniDev Shield v6 v5 2023-10-18.zip](https://www.mikrocontroller.net/wikifiles/4/48/WC_MiniDev_Shield_v6_v5_2023-10-18.zip)

#### Shield for STM32F411 Nucleo board

The shield for the Nucleo board in the current version 5 - OTA - DPF is presented here.<br>

v5 contains the following changes:

- DFP, R16, JP8 and JP12 have been newly added
- JP13 for SWD has been newly added
- A loudspeaker can then be connected directly to the output of the DFPlayer via JP8
- A stereo amplifier can be connected to the low output of the DFPlayer via JP12

<br>

<img src="images/WC_Nucleo_Shield_v5_Bestueckung.png" alt="WC_Nucleo_Shield_v5_Bestueckung.png" width="800">

The assembled board:<br>
The Nucleo shield without the STM fitted. Picture to follow<br>

PICTURE TO FOLLOW

The Nucleo shield with fitted Nucleo board. The picture still shows v3

<img src="images/Nucleo_v3_02.jpg" alt="Nucleo_v3_02.jpg" width="800">

As delivered, the switch-off circuit is **no longer** bridged. Therefore note the following:<br>

- If the switch-off circuit is installed, only the additionally required parts have to be fitted. The flattened edge of the IRF9310 points towards the edge of the board (pin 1 is marked by the dot in the silkscreen).
- If the switch-off circuit is not installed, a wire bridge has to be fitted.

<img src="images/Nucleo_v3_03.jpg" alt="Nucleo_v3_03.jpg" width="800">

The schematic of the Nucleo shield V5:

<img src="images/WC_Nucleo_Shield_v5_Schaltplan.png" alt="WC_Nucleo_Shield_v5_Schaltplan.png">

The Gerber files of the Nucleo shield V5 are here:

[WC_Nucleo_Shield_v5_20180206.zip](https://www.mikrocontroller.net/wikifiles/9/90/WC_Nucleo_Shield_v5_20180206.zip)

---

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

---

### WC12h group order front panels

The patent attorneys and lawyers representing Biegert & Funk Product GmbH & Co KG have sent a cease-and-desist declaration, to be signed at short notice, because of possible infringement of registered designs.

Therefore no more orders are accepted, i.e. no more front panels are offered.

---

### WC24h group order LED stripes

A group order of the LED stripes for the WC24h is currently not planned, since WS2812 stripes with the standard pitch of 60 LEDs/m are needed here. These are very easy to get on eBay or Amazon.

---

### WC24h group order spacer boards

No more group orders are offered for the WC24 spacer boards either.

---

### WC24h group order front panels

The patent attorneys and lawyers representing Biegert & Funk Product GmbH & Co KG have sent a cease-and-desist declaration, to be signed at short notice, because of possible infringement of registered designs.

Therefore no more orders are accepted, i.e. no more front panels are offered.

---

## Appendix

### Layouts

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

### API

The ESP8266 firmware offers an API through which the clock can be configured. This API is used, for example, by the Android app to make the most important settings. However, communication via the API is currently only "one-way", i.e. commands can only be sent, but no current settings can be read. This will still be changed in the future so that all configuration parameters can also be read and set - analogous to the web interface.

The ESP8266 listens on UDP port 2424; the UDP messages are between 1 and 7 bytes long. The first character is always a letter, e.g. 'C'. The further parameters are each bytes which are binary coded, i.e. 1 parameter = 1 byte. NO terminating character, such as '\n' or the like, is sent.

#### API command table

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

---

#### WEB remote control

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

### History of hardware versions

#### Shield for STM32 MiniDevBoard (older versions)

Older versions of the MiniDev shield are presented here.
<br><hr>**Version 1:**

The board is 38x110 mm and connects all components with each other.<br>This board is the optimal variant for the classic 10x11 WordClock. It contains all interfaces for the WordClock and is suitable for the WC12 as well as the WC24 variant.
**With this version (March 2016) the UART connections on the shield are labelled such that (exceptionally) TX -> TX and RX -> RX have to be connected.**

<img src="images/MiniShield_Vorderseite.jpg" alt="MiniShield front side" width="400">

The board from the back

<img src="images/MiniShield_Rueckseite.jpg" alt="MiniShield back side" width="400">

The board partly assembled - the STM32 is still missing here. The STM32 MiniDevBoard should be soldered directly onto the shield without an additional socket.

<img src="images/MiniShield_Bestueckt.jpg" alt="MiniShield assembled" width="400">

Here is the fully assembled shield, incl. STM32, ESP8266, RTC, DS1820, AMS1117

<img src="images/MiniShield_Bestueckt_incl_STM32.jpg" alt="MiniShield assembled incl. STM32" width="400">

The schematic of the MiniDevBoard:<br>The only deviation: +5V is also brought out to the UART interface.

<img src="images/MiniShield_Schaltplan.jpg" alt="MiniShield schematic">

<br><hr>**Version 2:**

v2 contains the following changes:

- +5V is now also brought out on the UART
- The pin pitch of DS3231, TSOP, LDR, Data is now uniform, so they can be fitted with one continuous pin header
- The pins for the DS3231 are mirrored. The battery is now at the top and no longer protrudes downwards
- The switch-off circuit for the 5 V supply of the WS2812 stripes has been added. The supply voltage can thus optionally be switched.<br>

<img src="images/MiniDev_v2_TOP.jpg" alt="MiniDev v2 top" width="400">

The board from the back.<br>
**As delivered, the switch-off circuit is bridged. If the switch-off circuit is installed, a trace on the bottom side has to be cut! It is outlined in red here!**

<img src="images/MiniDev_v2_BOTTOM.jpg" alt="MiniDev v2 bottom" width="400">

Pictures of the assembled board will follow.

The schematic of the MiniDevBoard V2:

<img src="images/MiniDev_v2_Schematic.jpg" alt="MiniDev v2 schematic">

<br><hr>**Version 3:**

v3 contains the following changes:

- CI / DI for APA102 stripes have been brought out
- Two buttons (WPS / User) have been added
- The component designators are now also shown in the silkscreen
- Change to ESP12-F

<br>

<img src="images/WC_MiniDev_Shield_v3_Bestueckung.png" alt="WC_MiniDev_Shield_v3_Bestueckung.png" width="400">

The assembled MiniDev shield:<br>
The MiniDev shield without the STM fitted. In the picture the parts for the following configuration are fitted:<br>

- without TSOP
- without LDR
- without DCF

<img src="images/MiniDev_v3_01.jpg" alt="MiniDev_v3_01.jpg" width="400">

With the STM32 fitted you can clearly see that unfortunately the 4-pin header for the UART connection and the 3-pin header for PROG/RUN each have one pin under the shield.

- For the UART connection simply use only a 3-pin header and leave +5V unconnected, which does not impair the function.
- The 3-pin header for PROG/RUN **cannot be fitted directly**. Instead you have to work with a 3-wire extension here.

Remove the upper jumper on the STM32 and connect the middle pin to the BOOT0 pin on the shield.

<img src="images/MiniDev_v3_02.jpg" alt="MiniDev_v3_02.jpg" width="400">

As delivered, the switch-off circuit is **no longer** bridged. Therefore note the following:<br>

- If the switch-off circuit is installed, only the additionally required parts have to be fitted
- If the switch-off circuit is not installed, a wire bridge has to be fitted (e.g. the clipped-off end of a resistor lead can be used as wire; for the WC24h use two wires if necessary).

<img src="images/MiniDev_v3_03.jpg" alt="MiniDev_v3_03.jpg" width="400">

The schematic of the MiniDev shield V3:

<img src="images/WC_MiniDev_Shield_v3_Schaltplan.png" alt="WC_MiniDev_Shield_v3_Schaltplan.png">

<br><hr>**Version 4:**

v4 contains the following changes:

- R16 has been newly added - pull-up resistor if no TSOP is fitted
- JP13 has been newly added - this brings the pins 32K and SQW of the DS3231 out to a pin header, so they can be used for possible later extensions. Currently without function and need not be fitted.
- JP6 (UART) and JP12 (Prog/Run) have been rotated by 90°
- ENIG finish

<br>

<img src="images/WC_MiniDev_Shield_v4_Bestueckung.png" alt="WC_MiniDev_Shield_v4_Bestueckung.png" width="400">

The assembled MiniDev shield:<br>

Picture still missing

Remove the upper jumper on the STM32 and connect the middle pin to the BOOT0 pin on the shield. The picture shows v4 with RTC, TSOP, AMS1117, ESP12, voltage switch-off, LDR

<img src="images/MiniDev_v4_02.jpg" alt="MiniDev_v4_02.jpg" width="400">

As delivered, the switch-off circuit is **no longer** bridged. Therefore note the following:<br>

- If the switch-off circuit is installed, only the additionally required parts have to be fitted. The flattened edge of the IRF9310 points towards the power connector (pin 1 is marked by the dot in the silkscreen).
- If the switch-off circuit is not installed, a wire bridge has to be fitted (e.g. the clipped-off end of a resistor lead can be used as wire; for the WC24h use two wires if necessary).

<img src="images/MiniDev_v3_03.jpg" alt="MiniDev_v3_03.jpg" width="400">

The schematic of the MiniDev shield V4:

<img src="images/WC_MiniDev_Shield_v4_Schaltplan.png" alt="WC_MiniDev_Shield_v4_Schaltplan.png">

#### Shield for STM32 Nucleo board (older versions)

Older versions of the Nucleo shield are presented here.
<br><hr>**Version 1:**

The shield is a small 90 mm x 55 mm and is plugged onto the Nucleo board. It contains all known interfaces for the WordClock (no matter whether 12h or 24h) and is about 19 mm high when assembled.
It therefore fits without problems into a recess of the spacer board.

<img src="images/Ns-Bild1.JPG" alt="Ns-Bild1.JPG" width="400">

Connections are also integrated for connecting the sawn-off ST-Link to the PC for programming or communication via UART. The sawn-off ST-Link has to be switched from internal to external programming for this. To do this, pull off both jumpers at CN2 on the ST-Link (to the right of the SWD header). It is also important to make a connection from SWD header pin 1 (VDD at the very top) to 3V3 of the Nucleo part. The ST-Link measures the operating voltage of the STM32 via VDD -> 3V3.

<img src="images/STLink-to-Nucleo.png" alt="STLink-to-Nucleo.png" width="400">

Description of the interfaces:
The assignment of most interfaces can be seen in the pictures.
To supply the RTC module, which can be either a DS3231 or a DS1307, there is the pin header St-07, which sets the voltage at the RTC module to 3.3V or 5V with a jumper.
The pin header St-04 can feed the voltage into the WS2812 stripes a total of 8 times via an IDC socket and ribbon cable (see the example further above).

<img src="images/Ns-sh2.JPG" alt="Ns-sh2.JPG" width="400">

The picture shows the assembled Nucleo board. The individual modules are attached here on the protruding pins on the right and left.

<img src="images/Nucleo_bestueckt.JPG" alt="Nucleo_bestueckt.JPG" width="400">

<br><hr>**Version 2:**

Since July 2016 the Nucleo shield has been delivered in version V2.1a.

It now also offers the possibility of switching off the WS2812 LEDs by hardware. For this the corresponding parts were put on the board.
Except for the power MOSFET IRF9310, everything was done in through-hole technology.
If you do NOT fit the parts for the switch-off (T1, T2, D1, R7, R8 and R9), you have to make four solder bridges as shown in the picture.

Correspondingly, whoever fits the switch-off has to leave the solder bridges open (see lower picture, red circle).

<img src="images/IMG_0366mod.jpg" alt="IMG 0366mod.jpg" width="400">

The external components are connected to the Nucleo board according to the schematic.

<img src="images/Nucleo-Shield.jpg" alt="Nucleo-Shield.jpg" width="400">

Unfortunately two bugs crept into the PCB design.
Firstly, there are short circuits at the positive poles of capacitors C1 and C3. The workaround is to widen the drill hole slightly to cut the unwanted connection to ground (see picture)

<img src="images/NS_Bug-1.jpg" alt="NS Bug-1.jpg" width="400">

The second bug only affects those who fit the hardware switch-off of the WS2812 LEDs.
Here a small connection has to be made with a piece of wire, as shown in the picture.

<img src="images/NS_Bug-2.jpg" alt="NS Bug-2.jpg" width="400">

The shield has to be supplied with 5V via St-08. The 3.3V needed for the interfaces is generated on the shield itself with an LM3940-3.3.

Here you find the parts list for the Nucleo board and the link to the public Reichelt shopping cart (still without T1, T2, D1, R7, R8 and R9).
 [Wc24wk.pdf](https://www.mikrocontroller.net/wikifiles/b/b7/Wc24wk.pdf)
<br><hr>**Version 3:**

v3 contains the following changes:

- CI / DI for APA102 stripes have been brought out
- A button (WPS) has been added
- The component designators are now also shown in the silkscreen
- Change to ESP12-F
- Complete redesign

<br>

<img src="images/WC_Nucleo_Shield_v3_Bestueckung.png" alt="WC_Nucleo_Shield_v3_Bestueckung.png" width="400">

The assembled board:<br>
The Nucleo shield without the STM fitted. In the picture the parts for the following configuration are fitted:<br>

- without TSOP
- without LDR
- without DCF

<img src="images/Nucleo_v3_01.jpg" alt="Nucleo_v3_01.jpg" width="400">

The Nucleo shield with fitted Nucleo board.

<img src="images/Nucleo_v3_02.jpg" alt="Nucleo_v3_02.jpg" width="400">

As delivered, the switch-off circuit is **no longer** bridged. Therefore note the following:<br>

- If the switch-off circuit is installed, only the additionally required parts have to be fitted. The flattened edge of the IRF9310 points towards the edge of the board (pin 1 is thus at "IRF" of the silkscreen).
- If the switch-off circuit is not installed, a wire bridge has to be fitted.

<img src="images/Nucleo_v3_03.jpg" alt="Nucleo_v3_03.jpg" width="400">

The schematic of the Nucleo shield V3:

<img src="images/WC_Nucleo_Shield_v3_Schaltplan.png" alt="WC_Nucleo_Shield_v3_Schaltplan.png">

<br><hr>**Version 4:**

v4 contains the following changes:

- R15 has been newly added - pull-up resistor if no TSOP is fitted
- JP11 has been newly added - this brings the pins 32K and SQW of the DS3231 out to a pin header, so they can be used for possible later extensions. Currently without function and need not be fitted.
- JP6 (UART) has been repositioned and no longer lies under the Nucleo board
- JP8 (SWD) has been newly added
- ENIG finish

<br>

<img src="images/WC_Nucleo_Shield_v4_Bestueckung.png" alt="WC_Nucleo_Shield_v4_Bestueckung.png" width="400">

The assembled board:<br>
The Nucleo shield without the STM fitted. Picture to follow<br>

PICTURE TO FOLLOW

The Nucleo shield with fitted Nucleo board. The picture still shows v3

<img src="images/Nucleo_v3_02.jpg" alt="Nucleo_v3_02.jpg" width="400">

As delivered, the switch-off circuit is **no longer** bridged. Therefore note the following:<br>

- If the switch-off circuit is installed, only the additionally required parts have to be fitted. The flattened edge of the IRF9310 points towards the edge of the board (pin 1 is marked by the dot in the silkscreen).
- If the switch-off circuit is not installed, a wire bridge has to be fitted.

<img src="images/Nucleo_v3_03.jpg" alt="Nucleo_v3_03.jpg" width="400">

The schematic of the Nucleo shield V4:

<img src="images/WC_Nucleo_Shield_v4_Schaltplan.png" alt="WC_Nucleo_Shield_v4_Schaltplan.png">

---

### Connecting the ESP8266 ESP-01

The ESP-01 module was only used with the older shields. By now (from shield v3) it is no longer used, because it was replaced by the ESP-12F.

|   |   |
|---|---|
| [ESP8266](#esp8266) ESP-01: WLAN module<br>**Connections [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo):**<br>&bull; ESP8266 GND to GND<br>&bull; ESP8266 VCC   to **external** 3.3V (caution: module draws up to 200mA!)<br>&bull; ESP8266 CH_PD to PA6<br>&bull; ESP8266 RST   to PA7<br>&bull; ESP8266 GPIO0 to PA4 (**NEW!**)<br>&bull; ESP8266 TXD   to USART6 RX (PA12)<br>&bull; ESP8266 RXD   to USART6 TX (PA11)<br>**Connections [BluePill](#stm32f103c8t6-bluepill):**<br>&bull; ESP8266 GND to GND<br>&bull; ESP8266 VCC   to **external** 3.3V (caution: module draws up to 200mA!)<br>&bull; ESP8266 CH_PD to PA1<br>&bull; ESP8266 RST   to PA0<br>&bull; ESP8266 GPIO0 to PA4<br>&bull; ESP8266 GPIO2 via 10k to **external** 3.3V<br>&bull; ESP8266 TXD   to USART2 RX (PA3)<br>&bull; ESP8266 RXD   to USART2 TX (PA2) | <img src="images/WC24h-ESP8266-ESP-01.png" alt="Pin assignment ESP8266 ESP-01 - component side!" width="400"><br><em>Pin assignment ESP8266 ESP-01 - component side!</em> |

**From software version 2.1.0 on, the HTML code generator and the interface to Android devices (command interpreter) are moved to the ESP8266. Therefore an ESP module is absolutely necessary for operating the WordClock.**

### Converting from ESP-01 to ESP-12F

The older shields which still have the connection for the ESP-01 can be converted to the ESP-12F. In addition to the ESP-12F you get an adapter like this one:

https://www.amazon.de/AZDelivery-ESP8266-ESP-12F-Parent/dp/B01NASA1MV

It already has the resistors R2 and R3 directly on the adapter. Only the resistors R1 and R4 (see circuit diagrams) have to be added with the BluePill, see below. On the Nucleo board the pull-down at BOOT0 is already integrated on the Nucleo PCB.

**Basic circuit diagram for BluePill**

Connector K1 - this corresponds to the previous ESP-01 connector:

- ESP8266 GND to GND
- ESP8266 VCC   to **external** 3.3V (caution: module draws up to 200mA!)
- ESP8266 CH_PD via 10k pull-up to 3.3V
- ESP8266 RST   to PA0
- ESP8266 GPIO0 to PA4
- ESP8266 TXD   to USART2 RX (PA3)
- ESP8266 RXD   to USART2 TX (PA2)

Connector K2 - additional connections:

- ESP8266 GPIO13 to USART1 TX (Pa9)
- ESP8266 GPIO15 to USART1 RX (Pa10) and to pull-down 10k
- ESP8266 GPIO14 to R (BluePill RESET)
- ESP8266 GPIO4 to BOOT0 jumper (middle pin) and to pull-down 10k

The connections leading to K1 in the basic circuit diagram can be run by cable to the 8-pin socket intended for the ESP-01. The connections leading to K2 in the diagram have to be soldered directly to the corresponding pins of the BluePill shield with an additional cable.

<img src="images/ESP-12F-an-WC-STM32F103-2.6.0.png" alt="Basic circuit diagram ESP8266 ESP-12F on MiniBoard STM32F103"><br><em>Basic circuit diagram ESP8266 ESP-12F on MiniBoard STM32F103</em>

**Basic circuit diagram for Nucleo**

Connector K1 - this corresponds to the previous ESP-01 connector:

- ESP8266 GND to GND
- ESP8266 VCC   to **external** 3.3V (caution: module draws up to 200mA!)
- ESP8266 CH_PD via 10k pull-up to 3.3V
- ESP8266 RST   to PA7
- ESP8266 GPIO0 to PA4
- ESP8266 TXD   to USART6 RX (PA12)
- ESP8266 RXD   to USART6 TX (PA11)

Connector K2 - additional connections:

- ESP8266 GPIO13 to USART1 TX (Pa9)
- ESP8266 GPIO15 to USART1 RX (Pa10) and to pull-down 10k
- ESP8266 GPIO14 to Nucleo RESET
- ESP8266 GPIO4 to Nucleo BOOT0

The connections leading to K1 in the basic circuit diagram can be run by cable to the 8-pin socket intended for the ESP-01. The connections leading to K2 in the diagram have to be soldered directly to the corresponding pins of the Nucleo shield with an additional cable.

<img src="images/ESP-12F-an-WC-Nucleo-2.6.0.png" alt="Basic circuit diagram ESP8266 ESP-12F on Nucleo STM32F4xx"><br><em>Basic circuit diagram ESP8266 ESP-12F on Nucleo STM32F4xx</em>

On the BluePill the BOOT0 pin is hidden under the upper jumper - see picture. This has to be removed. Then connect the ESP-12F pin D16 (GPIO16, from version 2.6.0: D4, i.e. GPIO4) to the middle pin of the jumper header. While you are at it, the pull-down resistor R1 can also be fitted between B00T0 and the neighbouring pin ("0").

On the Nucleo board the BOOT0 pin is already pulled low by a 10k pull-down. Here the ESP pin GPIO16 (from version 2.6.0: GPIO4) can be connected directly to BOOT0 without an additional pull-down. The only thing to note is that no jumper is fitted on pin 5-7 of CN7. But by default this is not the case anyway.

<img src="images/STM32F103-Bootloader-2.6.0.png" alt="Connecting ESP8266 ESP-12F to BOOT0 of the STM32F103 MiniBoard" width="400"><br><em>Connecting ESP8266 ESP-12F to BOOT0 of the STM32F103 MiniBoard</em>

### Resources (.DXF, CAD/.STEP)

#### WordClock 12h

#### .DXF templates - spacer boards

- [450x450mm for LED strips on sheet metal without Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/4/4a/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_ohne_Ambilight.dxf)
- [450x450mm for LED strips on sheet metal and Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/b/bf/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_und_Ambilight.dxf)
- [450x450mm for strip PCBs without Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/2/24/450x450mm_f%C3%BCr_Streifenplatinen_ohne_Ambilight.dxf)
- [450x450mm for strip PCBs and Ambilight.dxf](https://www.mikrocontroller.net/wikifiles/2/28/450x450mm_f%C3%BCr_Streifenplatinen_und_Ambilight.dxf)

#### .STEP files - spacer boards

- [450x450mm for LED strips on sheet metal without Ambilight.zip](https://www.mikrocontroller.net/wikifiles/c/cd/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_ohne_Ambilight.zip)
- [450x450mm for LED strips on sheet metal and Ambilight.zip](https://www.mikrocontroller.net/wikifiles/e/e4/450x450mm_f%C3%BCr_LED_Strips_auf_Blech_und_Ambilight.zip)
- [450x450mm for strip PCBs without Ambilight.zip](https://www.mikrocontroller.net/wikifiles/2/27/450x450mm_f%C3%BCr_Streifenplatinen_ohne_Ambilight.zip)
- [450x450mm for strip PCBs and Ambilight.zip](https://www.mikrocontroller.net/wikifiles/0/0b/450x450mm_f%C3%BCr_Streifenplatinen_und_Ambilight.zip)

**Note:**
The spacer boards from the group orders are based on a different drawing and are not completely identical. But for someone with a CNC mill, laser cutter or 3D printer, here is a DIY basis with which adaptations can also be implemented quickly.

### History of software versions

#### STM32 WordClock Software

##### STM32 Version 3.1.3

- Bugfix: faulty ADC conversion of the LDR in the BlackPill variant.

##### STM32 Version 3.1.2

- Bugfix: switching to daylight saving / standard time

##### STM32 Version 3.1.0

- Port to STM32F4x1 BlackPill

##### STM32 Version 3.0.1

- Bugfix in Advent calculation.
- New web interface.
- New data structure for WC tables.
- New WC tables
- Various minor bugfixes

##### STM32 Version 2.9.5

- Bugfix speak mode: the temperature was read wrongly in speak mode.
- Bugfix overlays: month and day were swapped in the display of the web interface.

##### STM32 Version 2.9.4b

- New layout files, among others wc12h-tables-de2 as an alternative German layout for WC12h displays

##### STM32 Version 2.9.4

- New game: Snake
- Bugfix: marker colours were no longer taken into account when "Sync Display Colors" was set for Ambilight.
- Bugfix: midnight calculation (only relevant for the French WC12 layout)

##### STM32 Version 2.9.3

- Various bugfixes in the Ambilight brightness calculation

##### STM32 Version 2.9.2

- Fading of the Ambilight LEDs in Clock & Clock2 mode can be switched on and off
- Marker colours in the Clock animation: additional setting "Use Display Colors"
- Optimisation of the SK6812 timings for longer supply lines
- WC12h: fading of the minute dots
- Weather forecast changed from daily forecast to 24h forecast ("hour forecast")
- Bugfix timer: the display only switched on at the next overlay

##### STM32 Version 2.9.1

- Bugfix: makefile: STM32F4xx variants (2.9.0) did not run.
- Bugfix: the white channel of the SK6812 is taken into account for Clock & Clock2
- More detailed logging of the boot process
- Default values for Ambilight brightness set to linear values 0-15.

##### STM32 Version 2.9.0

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

##### STM32 Version 2.8.4

- Bugfix: with brightness adjustment activated, icons were sometimes hidden again after a very short time.

##### STM32 Version 2.8.3

- Bugfix: data for openweather.org was accidentally deleted at boot if LON & LAT were empty.

##### STM32 Version 2.8.2

- New overlay "DFPlayer": playing MP3 files.
- Overlays: display button reinstated.
- WordClock24h: countdown mode completed for New Year's Eve.
- DCF77 reception is now switched off as long as the display is switched on.
- Data for openweather.org is reset to 0 for uninitialised EEPROM areas.

##### STM32 Version 2.8.1

- Timer tables are now reset to 0 for uninitialised EEPROM areas.
- Communication problems between ESP8266 and STM32 with automatic brightness control eliminated.
- Changes to the brightness tables now take effect immediately on the display.
- Automatic brightness control: jumps in room brightness are now adjusted smoothly.

##### STM32 Version 2.8.0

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

##### STM32 Version 2.7.3

- New: web interface: play a track with the "Play" button.
- New: new API function via UDP: play a track.
- New: show an overlay with the "Display" button.
- New: new API function via UDP: show an overlay.
- Bugfix: in bell mode the tracks were played every quarter hour regardless of the setting.

##### STM32 Version 2.7.2

- WC12h: correction of English layout: the word PAST was missing at xx:30.
- NEW: reset of the I2C bus if EEPROM and RTC are not detected.
- Bugfix: weather data was no longer shown.

##### STM32 Version 2.7.0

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

##### STM32 Version 2.6.6

- Number of possible Ambilight LEDs uniformly increased to 120.
- Bugfix: determination of the hardware configuration for the HEX file suggestion at OTA update corrected.
- Maximum possible value for ticker delay ("Deceleration") limited to 16.
- Bugfix I2C driver (affects RTC & EEPROM): the busy condition after stop bit generation was not observed so far.
- Plausibility checks on EEPROM values improved.

##### STM32 Version 2.6.5

- Optimisation: double buffering for SK6812 DMA transfer - analogous to WS2812 in version 2.6.4.
- Bugfix: update of undefined EEPROM contents which could lead to hang-ups in 2.6.x.
- Bugfix: after playing Tetris the current time was not always shown again

##### STM32 Version 2.6.4

- Pauses for WS2812 extended to 300us.
- Stricter plausibility checks for EEPROM contents, RESET to default values if necessary.

##### STM32 Version 2.6.3

- Bugfix: flickering or offset output of the display LEDs fixed by double buffering.

##### STM32 Version 2.6.2

- Change: the 5-second marker for Ambilight mode "Clock" can now be switched on/off.

##### STM32 Version 2.6.1

- Bugfix: switching the Ambilight on/off including timers now works.
- Bugfix: display of date and time in the web interface.
- Change: Swiss German 2: display of "UHR" suppressed.
- EmBitz: compiler optimisation changed from -O2 to -Os

##### STM32 Version 2.6.0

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

##### STM32 Version 2.5.0

- New: installing updates for ES8266 and STM32 via OTA ("over the air").
- Bugfix: entering a negative temperature correction was changed into a positive value.
- Optimisations of the LED drivers to minimise RAM consumption.

##### STM32 Version 2.4.2

- New: high-resolution animated pictogram "Fireworks" for WC24h.
- Bugfix: glimmering occurring after showing a pictogram eliminated.
- Bugfix WC24h: display Ossi mode: ES IST EINE MINUTE(N) NACH NEUN.
- Bugfix WC24h: after showing the date, the time was not completely updated.

##### STM32 Version 2.4.1

- Bugfix: the date interval was wrongly saved as fireworks interval.

##### STM32 Version 2.4.0

- Variable sizes of the pictograms.
- Smooth fading in and out of the pictograms.
- Pictograms can now be animated.
- New animated pictogram "Fireworks" for New Year's Eve.
- New animation "Flicker".
- Display of the current date as scrolling text.
- Optimised reading of the DS18xx to avoid delays in the seconds display (Ambilight Clock).
- UART ring buffer enlarged to stabilise the ESP8266 flashing process.
- Support for new layouts for Swiss German and English (WC12h only).

##### STM32 Version 2.3.5

- Detection of the (non-existent) external pull-up improved by delay before measurement.
- Pictograms Heart and Xmas-Tree are now shown in a higher resolution (16x16) on the WC24h.

##### STM32 Version 2.3.4

- Bugfix: pictogram display with automatic brightness control corrected.
- Bugfix: pictograms are no longer shown at power-off.

##### STM32 Version 2.3.3

- Bugfix: compiler warnings for SK6812-RGBW removed.

##### STM32 Version 2.3.2

- Bugfix: display errors of pictograms on WC24h fixed.

##### STM32 Version 2.3.1

- Bugfix: display of pictograms too short with simultaneous rainbow animation.

##### STM32 Version 2.3.0

- Bugfix: letters sliding into each other in the ticker display fixed.
- Bugfix: changes of white values with SK6812-RGBW were no longer applied.
- Pictograms "Heart" and "Xmas Tree" built in.
- Support for WS2812 with order RGB instead of GRB.
- Special compiler warnings at increased warning level removed.

##### STM32 Version 2.2.4

- Automatic switch to open-drain operation of the LED output when a 4k7 pull-up is fitted at the WS2812 input, to raise the LED input level from 3.3V to 5V.

##### STM32 Version 2.2.3

- Bugfix: unconditional activation of AP mode by the user button, even if the ESP is already in AP mode because of manufacturer settings.

##### STM32 Version 2.2.2

- Bugfix: controlling the white SK6812-RGBW LED in the browser no longer worked in version 2.2.1.

##### STM32 Version 2.2.1

- Bugfix: if only the RTC module was used for temperature measurement, 12°C was always wrongly shown on the display.
- Bugfix: correction value for DS18XX is lost after reboot.
- SK6812 is now also supported in the RGB variant - not only RGBW.
- Improvement of the automatic brightness control (jump behaviour when falling below the minimum brightness value).
- DCF77 receiver problem at second = 50 (simultaneous DS18xx temperature measurement) fixed.

##### STM32 Version 2.2.0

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

##### STM32 Version 2.1.0

- HTML code generator moved to the ESP8266, saving 14 KB of flash on the STM32.
- Interface to Android devices (command interpreter) moved to the ESP8266
- Optional: scrolling text with the current weather (via openweathermap.org)
- Support for SK6812 (optional, RGBW LEDs)
- Improvements in the LDR ambient brightness measurement
- The "Save all" button in the web interface has been dropped. All changed configuration data is now immediately saved in the EPROM as well.
- Bugfix: the DS18xx temperature correction value was saved as RTC temperature correction value in the EEPROM.
- Bugfix: with manual entry of the current date/time in the web interface, the year was saved as a "random number" if the ESP8266 was running in AP mode because no WLAN was available.

##### STM32 Version 2.0.7

- URL error in the web interface corrected for rainbow speed and temperature display interval
- Missing consideration of the animation speeds in "Random" added
- Default values for the adjustable animation delays on WC12h doubled

##### STM32 Version 2.0.6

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

##### STM32 Version 2.0.5

- New animation: "Matrix".
- Bugfix: error in the timer function at weekends fixed.
- Bugfix: faulty offset calculation in Ambilight animation "Clock2" corrected.

##### STM32 Version 2.0.4

- Bugfix: in synchronous mode the Ambilight kept lighting in Rainbow animation after being switched off by timer. The LEDs are now switched off completely.
- Bugfix: separate brightness control of the Ambilight was impaired by the brightness control of the display. Now both brightnesses are completely independent.
- Bugfix: when the clock was off according to the timer, some animations still ran every 5 minutes. This is now fixed.
- Bugfix: no web server communication possible if the ESP-01 is in AP mode and the time has not yet been initialised in the RTC. This is now fixed.
- New: display of scrolling texts
- Ambilight: second hand now also for 20 or 30 LEDs, the number of Ambilight LEDs is now configurable in the web interface.
- Ambilight: new seconds display with waxing/waning full circle.
- Ambilight: second hand animations: start LED now configurable via web interface
- Web configuration: sliders extended by a numeric display (for better reproducibility of RGB values)

##### STM32 Version 2.0.3

- Bugfix: one-minute switch-off of the display after Cube animation fixed.

##### STM32 Version 2.0.2

- To avoid unnecessary animations at the full minute on the WC12h, the DCF77 time is now delivered delayed at hh:mm:15. Time server accesses settle over time at hh:mm:30 (every 3780 seconds), RTC accesses are executed every minute at hh:mm:45.
- The power button on the IR remote control can now be used as skip button during teach-in.
- DCF77 measurement: the time of the previous minute is now used as an additional plausibility check
- Snake animation: the words of the old time are now "eaten" specifically.

##### STM32 Version 2.0.1

- Configuration of the "ES IST" display corrected: now also every half hour.
- Bugfix in the "ES IST" display on WC12h: the display is now kept for 5 minutes - and not only one minute.
- Bugfix: colour animations or Ambilight animations prevented switching off the Ambilight at power-off.
- Ambient brightness measurements are now only carried out when no transition animation is running.
- Number of possible Ambilight LEDs now 100 when using a Nucleo board, otherwise 60.
- Power-off signal for switching off the LED supply voltage now on pin PB0 with the BluePill (STM32F103).
- Fading effect enhanced by smaller colour change steps.

##### STM32 Version 2.0.0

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

##### STM32 Version 1.9.0

- New: automatic colour change mode: Rainbow

##### STM32 Version 1.8.9

- Setting the time via web interface
- Configuration via web interface whether the ESP8266 should work in AP or WLAN client mode
- Setting SSID and key for AP mode
- Control of the LED stripe supply voltage (untested)

##### STM32 Version 1.8.8

- Smaller font (5x8) for scrolling texts integrated for WC12h for better readability
- Evaluation of the temperature display command via Android app (from version 1.7.0)

##### STM32 Version 1.8.7

- Error in the weekday calculation corrected

##### STM32 Version 1.8.6

- Delayed reaction of the minute LEDs (WC12h) on colour change fixed

##### STM32 Version 1.8.5

- STM32F103 Mini Development Board: JTAG switched off in order to use PB3 among others as GPIO for e.g. [IRMP](https://www.mikrocontroller.net/articles/IRMP) (not relevant for the Nucleo variant)

##### STM32 Version 1.8.4

- Correction of the ESP8266 flash pin definition for the STM32F103 Mini Development Board (not relevant for the Nucleo variant)

##### STM32 Version 1.8.3

- Bugfix in the temperature display: the DS3231 temperature was always shown instead of the DS128xx temperature
- Wrong temperature display in "Temperature" mode
- Names of the display modes for WC24 shortened
- Manual activation of the LDR removed from the web interface. LDR measurement is now always active, whether connected or not
- Support for the DCF77 module built in again
- Number of night switching times increased to 8 - taking weekdays into account

##### STM32 Version 1.8.2

- Hang-up problem when activating the LDR eliminated
- New: night switching times in the web interface
- Optimisation of the HTML code generator

##### STM32 Version 1.8.1

- Error in HTTP GET parameter passing of spaces in SSID fixed

##### STM32 Version 1.8.0

- Special firmware for the ESP8266 module, since the Espressif firmware is too unstable and too many variants exist
- Communication protocol adapted to the new ESP firmware
- Direct flashing of the ESP8266 in the WordClock circuit via the STM32 board used
- Various minor bugfixes

**Change: so that the ESP8266 module can be flashed directly via the STM32 board, the connection from ESP8266 GPIO0 to STM32 PA4 has to be made, see also: [Connecting the ESP8266](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812)**

##### STM32 Version 1.7.0

- [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor replaced by [web server](#web-interface)
- Scrolling text output of the current IP address
- Minor changes/optimisations
- DCF77 decoder removed for lack of interest/need
- Scrolling text output on the LED display when teaching in an IR remote control

##### STM32 Version 1.6.3

- WordClock12h: temperature shown as scrolling text
- New connection pins for TSOP and DS18xxx on the STM32F103
- Optimisation of the WS2812 DMA transfer for STM32F103
- Temperature measurement with DS3231 if no DS18xx is connected
- Restructuring of the C sources

##### STM32 Version 1.6.2

- Problem when establishing the connection Android app -> WordClock fixed

##### STM32 Version 1.6.1

- Additional support for the "classic" WordClock12h with 10x11 LEDs
- [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor interface adapted to the WordClock12h variant
- Port to STM32F103 completed (IDE project follows with 1.6.2)
- Additional support for newer [ESP8266](#esp8266) firmware versions 1.0.1, 1.4.0 and 1.5.0.
- Optional [ESP8266](#esp8266) debugging on an additional USART - for developers only

##### STM32 Version 1.6.0

- Besides the TIME protocol (TCP), NTP (UDP) is now also supported - for ESP firmware versions from 0018000902.

##### STM32 Version 1.5.9

- Support for the newer ESP versions 0020000903 and AT 0.21.0.0
- Enlargement of the UART FIFOs
- Generalisation of the UART functions for better configuration
- Revision of the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor interface

##### STM32 Version 1.5.8

- Bugfix: error in 1.5.7 (wrong handling of the DMA buffer) has been fixed
- New: up to 100 further LEDs behind the letter chain are driven as Ambilight

##### STM32 Version 1.5.7

- Bug in the uart code for STM32F103 eliminated - irrelevant for Nucleo STM324xx
- Timing for WS2812B adapted, WS2812 and WS2812B are now supported
- The number of possible [WS2812](#ws2812) LEDs is now kept variable. This is the prerequisite for the Ambilight available soon.

##### STM32 Version 1.5.6

- Support for [ESP8266](#esp8266) with newer firmware which expects \r\n instead of \r
- Support for different baud rates of the [ESP8266](#esp8266) module
- Automatic switch from 9600Bd to 115200Bd for the [ESP8266](#esp8266)

##### STM32 Version 1.5.5

- Optimisations in the LED display code
- Various adaptations to STM32F103

##### STM32 Version 1.5.4

- Automatic IR teach-in routine in the first 3 seconds after program start
- Minor bugfix in the possible brightness levels (dimmer)

##### STM32 Version 1.5.2

- Display of the firmware version of the [ESP8266](#esp8266) module in the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Correction in the word tables for the words ACHT and VIER in the tenth row

##### STM32 Version 1.5.1

- Manual brightness control via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor / IR remote control / [Android app](#android-app) built in
- Automatic brightness control by [LDR](#ldr) can now be switched on/off via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor / IR remote control / [Android app](#android-app)

##### STM32 Version 1.4.2

- The RGB values loaded from the [EEPROM](#rtc-and-eeprom) were no longer applied immediately after boot. This is corrected.

##### STM32 Version 1.4.1

- Initialisation of the ADC corrected
- Automatic brightness control no longer dims so strongly.

##### STM32 Version 1.4.0

- Automatic brightness control by [LDR](#ldr)
- Brightness levels increased from 32 to 64
- LED test program built in (key 'T' in the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor)
- Display of the [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) type in the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor)
- Support for status LED **(note the changed LED wiring diagram!)**
- [Android app](#android-app) adapted to 64 brightness levels

##### STM32 Version 1.3.1

- Sporadic hang-up problem after reading the temperature fixed
- Error in detecting the family code for [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) eliminated
- Optimisation of the timing when accessing the OneWire bus
- Optimisation of the [WS2812](#ws2812) code

##### STM32 Version 1.3.0

- Support for [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) temperature sensors
- Temperature display within +10°C and 39.5°C
- Correction of the daylight saving time changeover
- STM32F4-Discovery no longer supported

##### STM32 Version 1.2.0

- IRMP configuration error fixed

##### STM32 Version 1.1.0

- Animations added
- New tables for time and temperature

##### STM32 Version 1.0.0

- Test for different addresses of the I2C [EEPROMs](#rtc-and-eeprom)
- [EEPROM](#rtc-and-eeprom) memory consumption minimised
- [RTC](#rtc-and-eeprom) DS3231 routines generalised to DS1307
- Network listener (UDP) for remote-controlling the clock via WLAN
- [Android app](#android-app) for remote-controlling the clock (on/off, colours, display mode)

##### STM32 Version 0.9.1

- [EEPROM](#rtc-and-eeprom) hex dump built into the [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Additional wait states when writing the [EEPROM](#rtc-and-eeprom)

##### STM32 Version 0.9

- Additional connection of RST and CH_PD of the [ESP8266](#esp8266) module
- Improvement of the [ESP8266](#esp8266) configuration thanks to hardware reset
- Use of the power-saving mode in the [ESP8266](#esp8266) when the display is switched off
- Configuration of the time zone via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Test and revision of the [EEPROM](#rtc-and-eeprom) and [RTC](#rtc-and-eeprom) functions
- Synchronisation of the [RTC](#rtc-and-eeprom) time with the µC timer
- Saving the following data in the [EEPROM](#rtc-and-eeprom):

```text
    EEPROM version
    IRMP data of a taught-in IR remote control
    Currently set colours and display mode
    IP address of the time server
    Time zone
```

##### STM32 Version 0.8

- New IR remote control buttons POWER and OK
- Configurable "night time" during which the clock switches itself off
- Configuration of the time server via [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor
- Saving/loading all configuration data in external EEPROM
- Initialisation of the [ESP8266](#esp8266) improved (wait until a WLAN connection exists after power-on)
- Display logic and [MCURSES](https://www.mikrocontroller.net/articles/MCURSES) monitor split into dsp.c and monitor.c
- [ESP8266](#esp8266) routines split into esp8266.c (low-level) and timeserver.c (high-level)
- Various optimisations - among others by using uint_fast8_t
- Various bugfixes

##### STM32 Version 0.7.1

- Port of the software to the STM32F411RE [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo)

##### STM32 Version 0.7

- Port of the software to the STM32F401RE [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo)
- uart2.c generalised to uart.c (different UARTs possible)
- Bugfix in the UART ring buffer code (interrupt lock)
- Display of the online devices ([ESP8266](#esp8266), DCF77, EEPROM, [RTC](#rtc-and-eeprom)) in the terminal
- Various optimisations

##### STM32 Version 0.6

- Configuration of the WLAN module (SSID & key) now via terminal instead of hard-wired in the code.
- Setting the time zone possible. Default is GMT+1, i.e. Central European Time.
- DCF77 and [ESP8266](#esp8266) module activation automatic - no setting in the code necessary any more.
- I2C lib added (still untested and therefore not yet used).
- I2C [EEPROM](#rtc-and-eeprom) module added (still untested and therefore not yet used).
- I2C [RTC](#rtc-and-eeprom) module (DS3231) added (still untested and therefore not yet used).

---

#### ESP8266 Firmware

##### ESP Version 3.0.0T5

- New web interface.
- Numerous changes compared with 2.9.x

##### ESP Version 2.9.5

- Handling of entered special characters such as "&+/" in the web interface. Relevant for SSID, KEY, ticker texts.

##### ESP Version 2.9.2

- Error handling for a corrupt display table in the ESP SPIFFS

##### ESP Version 2.9.0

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

##### ESP Version 2.8.3

- Overlays: display button reinstated.

##### ESP Version 2.8.2

- Changes to the brightness tables now take effect immediately on the display.

##### ESP Version 2.8.1

- Bugfix: error in Local Update fixed.

##### ESP Version 2.8.0

- New configuration pages in the web interface: Overlays and SPIFFS.
- New: changed menu arrangement of the web interface.
- Overlay icons moved to the SPIFFS of the ESP8266.
- Some minor bugfixes.

##### ESP Version 2.7.3

- New: web interface: play a track with the "Play" button.
- New: new API function via UDP: play a track.
- New: show an overlay with the "Display" button.
- New: new API function via UDP: show an overlay.
- New: page "SPIFFS" - preparation for version 2.8.0

##### ESP Version 2.7.2

- Bugfix: weather data was no longer output.

##### ESP Version 2.7.1

- Bugfix: formatting the flash resulted in an endless loop of the web interface

##### ESP Version 2.7.0

- New web page: "DFPlayer" for playing MP3 tracks on predefined events.
- Web interface: new: power status display
- Web interface: new: DFPlayer status display
- Web interface: new: formatting the ESP8266 SPIFFS file system
- Several bugfixes and more error handling in the source code.

##### ESP Version 2.6.6

- OTA flash of the STM32: the flash content is now only erased immediately before the actual flashing process, i.e. after all consistency checks.

##### ESP Version 2.6.4

- Bugfix in Local Update via OTA: in V2.6.3 the file last downloaded via Remote Update was always flashed.

##### ESP Version 2.6.3

- Various corrections in the STM32 OTA flash routines.

##### ESP Version 2.6.2

- Adaptation of the bootloader to Nucleo STM32F4xx.
- Ambilight mode Clock: 5-second marker can now be switched on and off.

##### ESP Version 2.6.1

- Bugfix: the current date/time was not shown in the web interface.

##### ESP Version 2.6.0

- New: WPS button in the web interface
- New: list of available access points in the web interface.
- New: Ambilight can be switched off via web interface - untested.
- New: switching the Ambilight on/off via timer - untested.
- New: configurable brightness curve with automatic or manual control.
- New: speed control of the ticker texts
- New: OTA update of the STM32 now also possible with upload from the local PC.
- New: configurable host and path for OTA updates - planned for the future release of pre-test versions in the new path "test".

##### ESP Version 2.5.0

- New: support for the ESP8266 ESP-12F
- New: installing updates for ES8266 and STM32 via OTA ("over the air").
- Bugfix: entering a negative temperature correction was changed into a positive value.

##### ESP Version 2.4.0

- New animation "Flicker"
- New pictogram "Fireworks"

##### ESP Version 2.3.0

- Selection of the pictograms "Heart" and "Xmas Tree".

##### ESP Version 2.2.0

- Various improvements in the communication between STM32 and ESP8266

##### ESP Version 2.1.0b

- Bugfix - umlauts in weather texts were not shown correctly. Conversion of the umlauts of openweathermap content from UTF8 to ISO8859 added.

##### ESP Version 2.1.0a

- Bugfix - when switching to AP mode, "0.0.0.0" was wrongly output as IP address instead of 192.168.4.1.

##### ESP Version 2.1.0

- HTML code generator moved to the ESP8266
- Interface to Android devices (command interpreter) moved to the ESP8266

##### ESP Version 1.2.0

- New: output of the WLAN mode: WLAN client or AP

##### ESP Version 1.1.0

- Error in the NTP client fixed: after previous timeouts an old time could be output

---

#### Android App

##### APP Version 2.9.4

Changes:

- Snake control added

##### APP Version 2.6.1

Fixed errors:

- Animation and display lists could not be scrolled
- Title of the animation and mode dialogs was wrong (select %d)
- Display On and Off always showed the message "Display On sent!"

Changes:

- Colour sliders are hidden automatically when rainbow colour animation is selected
- Automatic IP search
- Loading and saving of profiles combined in one dialog
- Show info if there is no network connection at startup

##### APP Version 2.6.0

- New: at startup (or at the push of a button) the current settings are loaded from the clock.
- New: up to four profiles can be created to control the settings for up to four clocks.
- New: gamepad for games such as Tetris

##### APP Version 2.1.0

- All currently intended animations can now be selected completely via the app
- RGBW LED support: under the "Settings" menu it can now be set that RGBW LEDs are used.
- The interface is now "scrollable", i.e. it can be scrolled on smaller mobile devices where not everything fits.

##### APP Version 1.9.0

- New animations Snake, Teletype and Cube can now also be set via the app

##### APP Version 1.8.0

- Manually setting date/time via Menu -> Synchronise
- Selecting the colour animation "Rainbow"

##### APP Version 1.7.0

- Button for temperature display built in

---

