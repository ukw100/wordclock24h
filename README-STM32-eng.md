# WordClock – STM32/ESP8266 variant

**Deutsche Version:** Diese Dokumentation gibt es auch auf Deutsch: [README-STM32.md](README-STM32.md)

[Back to overview](README-eng.md)

## Contents

- [Software for STM32 boards](#software-for-stm32-boards)
  - [WordClock variants](#wordclock-variants)
  - [Software for Windows](#software-for-windows)
  - [Compiling the WordClock source code yourself](#compiling-the-wordclock-source-code-yourself)
- [Hardware](#hardware)
  - [STM32F103C8T6 BluePill](#stm32f103c8t6-bluepill)
  - [STM32F401CC BlackPill and STM32F411CE BlackPill](#stm32f401cc-blackpill-and-stm32f411ce-blackpill)
  - [STM32F401RE Nucleo and STM32F411RE Nucleo](#stm32f401re-nucleo-and-stm32f411re-nucleo)
  - [STM32F4x1 BlackPill Board](#stm32f4x1-blackpill-board)
  - [ESP8266](#esp8266)
  - [User button](#user-button)
  - [WPS button](#wps-button)
  - [RTC and EEPROM](#rtc-and-eeprom)
  - [AMS1117 3.3 V voltage regulator module](#ams1117-33-v-voltage-regulator-module)
  - [Connecting a USB-UART adapter](#connecting-a-usb-uart-adapter)
  - [Wiring table](#wiring-table)
  - [Parts list for WC12h or WC24h and sources of supply](#parts-list-for-wc12h-or-wc24h-and-sources-of-supply)
- [Getting started](#getting-started)
  - [Procedure](#procedure)
  - [Flashing the STM32 MiniDevBoard](#flashing-the-stm32-minidevboard)
  - [Logging](#logging)
  - [Flashing the WLAN module](#flashing-the-wlan-module)
- [FAQ](#faq)
  - [OTA](#ota)
- [Shields for STM32 MiniDev and Nucleo board](#shields-for-stm32-minidev-and-nucleo-board)
  - [Shield for STM32 MiniDevBoard](#shield-for-stm32-minidevboard)
  - [Shield for STM32F411 Nucleo board](#shield-for-stm32f411-nucleo-board)
- [History of hardware versions](#history-of-hardware-versions)
  - [Shield for STM32 MiniDevBoard (older versions)](#shield-for-stm32-minidevboard-older-versions)
  - [Shield for STM32 Nucleo board (older versions)](#shield-for-stm32-nucleo-board-older-versions)
- [Connecting the ESP8266 ESP-01](#connecting-the-esp8266-esp-01)
- [Converting from ESP-01 to ESP-12F](#converting-from-esp-01-to-esp-12f)

---

## Software for STM32 boards

### WordClock variants

The following hardware variants are supported:

- Clock display WC24h and WC12h
- Microcontrollers: STM32F103 (Mini Development Board aka BluePill), STM32F401 (Nucleo and BlackPill) and STM32F411 (Nucleo and BlackPill)
- LED stripes: WS2812-GRB, WS2812-RGB, SK6812-RGB, SK6812-RGBW and APA102

For each of these combinations there is a special hex file for flashing the STM32. The file name is composed of the three parts mentioned above.

#### Part 1 - WordClock

- wc12h - WordClock 12H
- wc24h - WordClock 24H

#### Part 2 - Microcontroller board

- stm32f103 for STM32F103 BluePill
- stm32f401 for STM32F401 Nucleo
- stm32f411 for STM32F411 Nucleo
- stm32f401cc-8 for STM32F401CC BlackPill with 8 MHz crystal
- stm32f401cc-25 for STM32F401CC BlackPill with 25 MHz crystal
- stm32f411ce-8 for STM32F411CE BlackPill with 8 MHz crystal
- stm32f411ce-25 for STM32F411CE BlackPill with 25 MHz crystal

#### Part 3 - LEDs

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

### Software for Windows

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

### Compiling the WordClock source code yourself

This is only necessary if you want to change something in the sources. Normally you only need to select one of the hex files listed in the [Download](README-eng.md#download) chapter and flash it to the processor.

If you want to change or extend the program, start the previously installed EmBitz IDE. Download the tarball from SVN (link see chapter [Download](README-eng.md#download)) and unpack it to C:\EmBitzProjects.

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

The advantage of this board over the Nucleo is its small size: together with the shield, the board fits into the recesses of the spacer board for the WC12h (see [group orders](README-eng.md#group-order-led-stripes-spacer-boards-shields)).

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

The advantage of this board over the Nucleo is its small size: together with the shield, the board fits into the recesses of the spacer board for the WC12h (see [group orders](README-eng.md#group-order-led-stripes-spacer-boards-shields)).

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

The advantage of this board over the Nucleo is its small size: together with the shield, the board fits into the recesses of the spacer board for the WC12h (see [group orders](README-eng.md#group-order-led-stripes-spacer-boards-shields)). That is why this board is preferred.

On the shields for the STM32 BlackPill board a wire bridge has to be soldered in, see picture.

To be continued.

<img src="images/Blackpill-weAct.png" alt="STM32F4x1 BlackPill Board" width="400"><br><em>STM32F4x1 BlackPill Board</em><br>
<img src="images/Blackpill-schematic.png" alt="BlackPill schematic"><br><em>BlackPill schematic</em><br>
<img src="images/BlackPill-Boot0.png" alt="Wire bridge to BOOT0" width="400"><br><em>Wire bridge to BOOT0</em>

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

These two functions are explained in more detail in the chapters **[Flashing the WLAN module](#flashing-the-wlan-module)** and **[Starting as access point](README-Bedienung-eng.md#starting-as-access-point)**.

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

How the connection to the WLAN gateway is then established is described here: [Start with the WPS button](README-Bedienung-eng.md#start-with-the-wps-button).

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

### Connecting a USB-UART adapter

A USB-UART adapter is needed in the following cases:

- Logging the messages on the PC
- Flashing the ESP8266 via the STM32 board used

The Nucleo already has an integrated USB-UART adapter - in the upper ST-Link V2 part of the board. So no further connection is necessary here. Only when the ST-Link V2 part is separated from the rest of the board do RX and TX have to be reconnected if you want to use the UART adapter. So simply connect the board to the PC via USB - done. You may still have to install the STM32 Virtual COM Port Driver. The corresponding download link is given under [Download](README-eng.md#download).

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
| [TSOP31238](README-eng.md#tsop31238) ([IRMP](https://www.mikrocontroller.net/articles/IRMP)) | GPIO:   PC10 | GPIO:   PB3 |
| [DS18xxx](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812) | GPIO:   PD2 | GPIO:   PB5 |
| [LDR](README-eng.md#ldr) | GPIO:   PC4 | GPIO:   PA5 |
| WordClock logger (USB) | USART2: TX=PA2  RX=PA3 (already integrated) | USART1: TX=PA9  RX=PA10 (external USB-UART adapter) |
| User button | GPIO: USER=PC13 (on-board) | GPIO: USER=PA6 (on the shield from v3) |
| WPS button | GPIO: WPS=PC5  (on the shield from v3) | GPIO: WPS=PA7 (on the shield from v3) |
| [ESP8266](#esp8266) Rx/Tx | USART6: TX=PA11 RX=PA12 | USART2: TX=PA2  RX=PA3 |
| [ESP8266](#esp8266) RST/CH_PD | GPIO:   RST=PA7 CH_PD=PA6 | GPIO:   RST=PA0 CH_PD=PA1 |
| [ESP8266](#esp8266) GPIO0 | GPIO:   GPIO0=PA4 | GPIO: GPIO0=PA4 |
| [ESP8266](#esp8266) GPIO13/15 | USART1: GPIO13=PA9 GPIO15=PA10 | USART1: GPIO13=PA9 GPIO15=PA10 |
| [DCF77](README-eng.md#dcf77) | GPIO:   DATA=PC11 PON=PC12 | GPIO:   DATA=PB8  PON=PB9 |
| [RTC / EEPROM](#rtc-and-eeprom) | I2C3:   SCL=PA8 SDA=PC9 | I2C1:   SCL=PB6 SDA=PB7 |
| [WS2812](README-eng.md#ws2812) | DMA1:   PC6 | DMA1:   PA8 |
| WS2812 Power On/Off | PC8 | PB0 |

On the Nucleo board, USART2 is already permanently connected to the UART-USB adapter integrated on the ST-Link V2 part of the board. So no extra connections are necessary here - only when the ST-Link V2 part is sawn off. And even then the USB-UART adapter of the ST-Link V2 can still be used.

The BluePill board, however, needs an external USB-UART adapter - preferably one working with 3.3 V levels. Plenty of them can be found on Amazon or eBay for about 5 EUR.

### Parts list for WC12h or WC24h and sources of supply

| **Item** | **Source** |
|---|---|
| Board | STM32 MiniBoard (recommended for WC12h)<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=STM32F103C8T6)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=STM32F103C8T6)<br>[Watterott](http://www.watterott.com/de/STM32F103C8T6-Minimum-System-Board)<br>**or** <br>STM32 Nucleo<br>[Reichelt](https://www.reichelt.de/?ACTION=3;ARTICLE=154272;SEARCH=NUCLEO%20F411RE%20Nucleo-64,%20ARM%20Cortex%20M4F,%20STM32%20F4-Serie%20)<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=nucleo)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=STM32F411%20Nucleo)<br>[Watterott](http://www.watterott.com/de/Nucleo-STM32F411) |
| USB-UART adapter - ONLY needed for logging and (initial) flashing of the ESP8266 module on the MiniDevBoard | <br>[AliExpress](https://de.aliexpress.com/wholesale?SearchText=uart+CH340G)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=USB%20UART%20Adapter) |
| STM32 ST-Link - ONLY needed for MiniBoard | <br>In principle a USB-UART adapter is sufficient, but an ST-Link is additionally recommended:<br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=st-link+v2)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=ST-Link%20v2) |
| STM32 MiniBoard Shield v3 OTA<br>**ONLY needed for MiniBoard** | <br>The shield available via [group order](README-eng.md#group-order-led-stripes-spacer-boards-shields) contains all connections for wiring all required modules together. The STM32F103 is plugged directly into the shield and soldered - it is not socketed!<br>The components additionally needed to assemble the shield are collected in a Reichelt shopping cart - but it is advisable to compare it again with the parts list in the tutorial (https://www.mikrocontroller.net/articles/Tutorial_-_Aufbau_WordClock_mit_WS2812#Best.C3.BCckung_des_Mini-Dev-Board-Shields_v3.2Fv4_f.C3.BCr_STM32F103):<br><br>[Reichelt shopping cart](https://www.reichelt.de/my/1321201)<br>About 1 m of 16-wire ribbon cable is additionally needed. It is also advisable to add a socket strip to the cart.<br><br>without IRMP (TSOP31238) the following resistor is recommended as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without DCF the following resistor is needed as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without LDR the following resistor is needed as pull-up:<br>[Reichelt resistor 10 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1338;SEARCH=1/4w%2010k)<br><br>**Please also note the optional shopping carts / parts list at the end of this table!**<br> |
| STM32 Nucleo Shield v3 OTA<br>**ONLY needed for Nucleo board** | <br>This adapter board, available via [group order](README-eng.md#group-order-led-stripes-spacer-boards-shields), is plugged onto the Nucleo board. It contains all connections for all intended modules.<br>The components additionally needed to assemble the shield are collected in a Reichelt shopping cart:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321193)<br><br>without IRMP (TSOP31238) the following resistor is recommended as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without DCF the following resistor is needed as pull-up:<br>[Reichelt resistor 100 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1337;SEARCH=1/4w%20100k)<br><br>without LDR the following resistor is needed as pull-up:<br>[Reichelt resistor 10 kOhm](https://www.reichelt.de/?ACTION=3;ARTICLE=1338;SEARCH=1/4w%2010k)<br><br>**Please also note the optional shopping carts / parts list at the end of this table!**<br> |
| WS2812 LED stripes | <br>For the WC12h, stripes in a special format are available via the [group order](https://www.mikrocontroller.net/articles/WordClock_mit_WS2812).<br>For the WC24h, standard stripes with 60 LEDs / metre can be used.<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ws2812+60+ip30)<br><br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=WS2812%2060%20ip30) |
| Spacer board | <br>For the WC12h and WC24h, spacer boards are available via a [group order](README-eng.md#group-order-led-stripes-spacer-boards-shields).<br><br> |
| Aluminium plate | <br>Aluminium sheet, 1 mm thick. For WC24h with the new spacer board ("V2") and all WC12h 310 mm x 310 mm, for WC24h with the "old" spacer board 300 mm x 300 mm <br>[ebay](http://www.ebay.de/sch/(aluminium%2C+alu)+(blech%2C+platte))<br><br> |
| DS3231 [RTC and EEPROM](#rtc-and-eeprom) | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ds3231)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=DS3231)<br><br>If no battery is supplied with the module, the following coin cell is additionally needed:<br>[Reichelt CR2032](http://www.reichelt.de/directlink/CR2032/index.html?&ACTION=3&ARTICLE=26550&GROUPID=4241&ARTNR=CR+2032&&SHOW=1&SID=12UXp5iH8AAAIAAAE-gdod799e4cf62d5cd255e52464fe671b8ea) |
| Power supply | <br>[Pollin power supply 5V 4A](http://www.pollin.de/shop/dt/MDY0ODQ2OTk-/Stromversorgung/Netzgeraete/Steckernetzgeraete/Steckernetzteil_QUATPOWER_PSN5_4000H5_5_5_V_4_A_5_5_2_1_mm.html)<br>[Pollin power supply 5V 1A](https://www.pollin.de/p/stecker-schaltnetzteil-quatpower-ksas0050500100ved-5-v-1-a-350830)<br><br> |
| ESP8266 ESP-01 (WLAN module) up to shield V2 | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=esp8266%20esp-01)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=esp8266%20ESP-01)<br>[Watterott](http://www.watterott.com/de/ESP8266-WiFi-Serial-Transceiver-Modul)<br><br>To connect the ESP8266 ESP-01, an AMS1117 3.3 V drop-down voltage regulator is additionally needed:<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ams1117%203.3V)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=AMS1117%203.3V) |
| ESP8266 ESP-12F (WLAN module) from shield V3 (OTA) | <br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=esp8266%20esp-12F)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=esp8266%20ESP-12F)<br>[Watterott](http://www.watterott.com/de/ESP8266-ESP-12F-WiFi/WLAN-Modul)<br><br>To connect the ESP8266 ESP-12, an AMS1117 3.3 V drop-down voltage regulator is additionally needed:<br><br>[AliExpress](http://www.aliexpress.com/wholesale?&SearchText=ams1117%203.3V)<br>[eBay](http://www.ebay.de/sch/i.html?&_nkw=AMS1117%203.3V) |
| Optional: DF Player mini (from shield V5 the pins are on the shield, otherwise wire separately) | There are various versions/replicas of the original. Some experience about the chips used has been collected here (German): [Welche verschiedenen Versionen gibt es vom „DFPlayer Mini“?](https://discourse.voss.earth/t/haeufige-fragen-faq/13282)<br><br>Original DFRobot DFPlayer at Reichelt:<br><br>[Reichelt](https://www.reichelt.de/arduino-dfplayer-mini-mp3-wav-microsd-karte-ard-dfpayer-mini-p289897.html?utm_source=psuma&utm_medium=idealo.de&PROVID=2378)<br><br>Replica:<br><br>[AliExpress](https://www.aliexpress.com/wholesale?catId=0&initiative_id=SB_20180108040311&SearchText=df+player+mini)<br>[eBay](https://www.ebay.de/sch/i.html?_from=R40&_sacat=0&_blrs=spell_check&_nkw=dfplayer+mini&LH_PrefLoc=2&_sop=15)<br><br>Additionally needed:<br>1 small loudspeaker 8 ohms, e.g. [Reichelt](https://www.reichelt.de/Miniaturlautsprecher/LSF-28M-NT-B/3/index.html?ACTION=3&LA=446&ARTICLE=145884&GROUPID=6559&artnr=LSF-28M%2FNT-B&SEARCH=kleinlautsprecher) or Visaton K40 SQ<br>[Reichelt resistor 1.0k](https://www.reichelt.de/1-4W-5-1-0-k-Ohm-9-1-k-Ohm/1-4W-1-0K/3/index.html?ACTION=3&LA=2&ARTICLE=1315&GROUPID=3065&artnr=1%2F4W+1%2C0K&SEARCH=%252A) |
| Optional: infrared decoder (IRMP) | <br>with the IRMP remote control sensor the following parts are needed:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321194)<br>Additionally an [IR remote control](http://www.dx.com/p/24-key-wireless-infrared-ir-remote-controller-for-rgb-led-light-bulb-1-cr2025-47019#.V0CsuCFgfs0) is needed, which can optionally be fitted with a [foil](README-Bedienung-eng.md#ir-remote-control).<br> |
| Optional: frame | <br>Inner dimensions 450x450 mm<br>Does not work together with Ambilight<br>E.g. [aluminium frame](https://www.alutech.de/alu---zuschnitt-profil-18.html) |
| Optional: Ambilight | <br>With additional WS2812 LED stripes via <br>[group order](README-eng.md#group-order-led-stripes-spacer-boards-shields)<br>Does not work together with a frame. Requires a spacer board with a corresponding milled recess (so far only available for WC12 via group order) |
| Optional: photoresistor (LDR) for light measurement | <br>[Reichelt LDR07](https://www.reichelt.de/Fotodioden-etc-/LDR-07/3/index.html?ACTION=3&LA=446&ARTICLE=10208&GROUPID=3045&artnr=LDR+07&SEARCH=ldr07), still available [here](https://www.musikding.de/LDR07-Foto-Widerstand-16k-50k-2M) or [here](https://csd-electronics.de/ICs/Sensoren/Licht/LDR07::1844.html).<br> Replacement 1: [Reichelt A906011](https://www.reichelt.de/Fotodioden-etc-/A-906011/3/index.html?ACTION=3&LA=446&ARTICLE=47506&GROUPID=3045&artnr=A+906011&SEARCH=fotowiderstand)<br> Replacement 2: [Reichelt M996011A](https://www.reichelt.at/index.html?ACTION=3;ARTICLE=47514;SEARCH=M996011)<br>Replacement 3: as a further alternative, a GL5506, GL5516 or GL5528 is now also mentioned in the forum (because of the numerous offers, please search for them yourself on eBay/AliExpress/Amazon).<br>[Reichelt resistor 1.0k](https://www.reichelt.de/1-4W-5-1-0-k-Ohm-9-1-k-Ohm/1-4W-1-0K/3/index.html?ACTION=3&LA=2&ARTICLE=1315&GROUPID=3065&artnr=1%2F4W+1%2C0K&SEARCH=%252A) (when using LDR07, A906011, M996011A, GL5506, GL5516 or GL5528)<br>[Reichelt resistor 10k](https://www.reichelt.de/1-4W-5-10-k-Ohm-91-k-Ohm/1-4W-10K/3/index.html?ACTION=3&LA=2&ARTICLE=1338&GROUPID=3066&artnr=1%2F4W+10K&SEARCH=%252A) (when using the A906032 recommended at one time and also if the LDR is not connected) |
| Optional: temperature sensor | <br>with the DS1820 temperature sensor the following parts are needed:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321196) |
| Optional: DCF77 receiver | <br>with DCF the following parts are needed:<br>[Pollin DCF77 receiver](http://www.pollin.de/shop/dt/NTQ5OTgxOTk-/Bausaetze_Module/Module/DCF_Empfangsmodul_DCF1.html)<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321191)<br><br> if necessary an IC socket for the op-amp (Reichelt GS 8P) |
| Optional: WS2812 voltage switch-off | <br>with WS2812 voltage switch-off the following parts are needed:<br>[Reichelt shopping cart](https://www.reichelt.de/my/1321190)<br><br>Alternative suppliers for this part are: [Darisus GmbH](https://www.darisusgmbh.de/shop/advanced_search_result.php?keywords=irf9310) or AliExpress. |

---

## Getting started

This chapter describes downloading the software to the board used and the initial check and configuration.

Flashing is done with the ST-Link program, see above.

The [web interface](README-Bedienung-eng.md#web-interface) is used to check all functions and for configuration. To do this, you establish a WLAN connection with the ESP8266 module. For the initial configuration, the ESP8266 is first started as its own access point. You can then use the [web interface](README-Bedienung-eng.md#web-interface) to set the access data for your own WLAN router. From then on the ESP8266 module runs as a WLAN client.

For developers and for diagnosis, a terminal emulation program (such as PuTTY) can be used to record debug and log messages via a mini USB cable. According to http://www.mikrocontroller.net/topic/356203#3979181 the "blue" USB 3.0 sockets should be avoided if possible.

### Procedure

- Connect the [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo) to the PC with a mini USB cable (for flashing, debugging and as COM port)
- If you use the EmBitz IDE: proceed according to [Compiling the WordClock source code yourself](#compiling-the-wordclock-source-code-yourself)
- Flash the corresponding hex file (from the folder wclock24h\bin\Release or downloaded directly here)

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

### Flashing the WLAN module

The ESP8266 WLAN module uses a special firmware tailored to the WordClock application (see [Download](README-eng.md#download)), which can be flashed via the STM32 board. So the ESP8266 can remain in the WordClock circuit while being flashed.

Flashing the ESP8266 via UART for the first time is mandatory. Later updates can be installed via [OTA flash](#ota-flash), i.e. via WLAN from the web interface. See: **[OTA flash](#ota-flash)**.

With the Nucleo, the integrated USB-UART adapter is used for flashing via UART. When the Nucleo board is connected to the PC via USB, a COM device is created automatically, e.g. COM12. However, you need the corresponding Virtual COM Port Driver for this, see [Software for Windows](#software-for-windows).

With the [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill) an external USB-UART adapter is used. How it is connected can be seen in the [wiring sketch](#stm32f103c8t6-bluepill) and also in the [wiring table](#wiring-table) above. The shield also has to be supplied externally with +5V. Otherwise at least the ESP module has no power supply.

**Important: with an ESP8266 ESP-12F on the [STM32F103 Mini Development Board](#stm32f103c8t6-bluepill), TX of the USB-UART converter must only be connected once the ESP8266 is already in flash mode - not before. See the description below.**

#### esp8266_flasher.exe

For the actual flashing it is best to download the very simple program **[esp8266_flasher.exe](https://github.com/Stadslab/ESP8266_example/raw/master/ESP8266_flasher_V00170901_00_Cloud%20Update%20Ready/esp8266_flasher.exe)**.

<img src="images/WordClock-ESP-Flasher.png" alt="esp8266_flasher.exe for the ESP8266 module" width="400"><br><em>esp8266_flasher.exe for the ESP8266 module</em>

#### Online flasher in the browser

#### Flash Download Tool of the chip manufacturer

**Attention: using the Flash Download Tool of the chip manufacturer is not advisable! As users have reported several times, the OTA update capability is lost after flashing the ESP8266 with this program. The SPIFFS memory area for overlays and display tables cannot be used then either!**

<img src="images/WC-ESP8266-FLASH.png" alt="**DO NOT USE**: ESP FLASH DOWNLOAD TOOL" width="400"><br><em>**DO NOT USE**: ESP FLASH DOWNLOAD TOOL</em>

#### NODEMCU Firmware Flasher

Download the alternative program NODEMCU Firmware Flasher from (https://github.com/nodemcu/nodemcu-flasher). A WIN32 or Win64 bit program is available in the subfolders.
1. First, after starting, the baud rate should be set under Advanced.

2. Then select the firmware to be flashed under Config
3. Then select the COM port and
4. press Flash.
If the display does not look like in the last part of the picture, the only thing that helped me (MockUp) was resetting the settings to default and setting the parameters again. In any case the program is not as stable as the others as far as establishing the connection is concerned.

<img src="images/WordClock-NODEMCU-Flasher.png" alt="NODEMCU Firmware Programmer" width="400"><br><em>NODEMCU Firmware Programmer</em>

#### esptool.py

For Linux or Mac OS (but also Windows), the platform-independent utility esptool.py from the GitHub page of the ESP8266 manufacturer Espressif is a good choice.
Download / installation https://github.com/espressif/esptool/

esptool.py --port /dev/[your UART adapter] write_flash -fs 4MB -fm dio 0x0 ESP-WordClock-4M.bin

#### Flashing process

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

Now start the flash program **esp8266_flasher.exe** (or NODEMCU Firmware Flasher) and select the file **ESP-WordClock.bin** by clicking the **Bin** button - see [Download](README-eng.md#download). The COM port also has to be adjusted to the actual connection. For the ESP-01 set the flash size to 4MBit (=512KB), for the ESP-12F to 32MBit (=4MB).

After pressing **Download** (or **Start** in the alternative program), flashing of the [ESP8266](#esp8266) module should now begin. **An error message "Failed to leave Flash mode" which may appear at the end can be ignored.** Then restart the STM32 (and thus also the WLAN module) by briefly pressing the reset button (with Mini shield >= v3, first set the PROG/RUN jumper back to RUN).

#### OTA flash

Once the ESP8266 has been flashed via UART, it can be flashed over the network for later updates ("OTA flash"). A firmware update is then possible without connecting the clock to any programming modules again.

The complete process is explained here: [Update](README-Bedienung-eng.md#update)

---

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

## Shields for STM32 MiniDev and Nucleo board

Only the current versions of the shields are described here.<br>
[Older hardware versions are listed in the appendix](#history-of-hardware-versions)<br>

### Shield for STM32 MiniDevBoard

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

### Shield for STM32F411 Nucleo board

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

## History of hardware versions

### Shield for STM32 MiniDevBoard (older versions)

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

### Shield for STM32 Nucleo board (older versions)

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

## Connecting the ESP8266 ESP-01

The ESP-01 module was only used with the older shields. By now (from shield v3) it is no longer used, because it was replaced by the ESP-12F.

|   |   |
|---|---|
| [ESP8266](#esp8266) ESP-01: WLAN module<br>**Connections [Nucleo board](#stm32f401re-nucleo-and-stm32f411re-nucleo):**<br>&bull; ESP8266 GND to GND<br>&bull; ESP8266 VCC   to **external** 3.3V (caution: module draws up to 200mA!)<br>&bull; ESP8266 CH_PD to PA6<br>&bull; ESP8266 RST   to PA7<br>&bull; ESP8266 GPIO0 to PA4 (**NEW!**)<br>&bull; ESP8266 TXD   to USART6 RX (PA12)<br>&bull; ESP8266 RXD   to USART6 TX (PA11)<br>**Connections [BluePill](#stm32f103c8t6-bluepill):**<br>&bull; ESP8266 GND to GND<br>&bull; ESP8266 VCC   to **external** 3.3V (caution: module draws up to 200mA!)<br>&bull; ESP8266 CH_PD to PA1<br>&bull; ESP8266 RST   to PA0<br>&bull; ESP8266 GPIO0 to PA4<br>&bull; ESP8266 GPIO2 via 10k to **external** 3.3V<br>&bull; ESP8266 TXD   to USART2 RX (PA3)<br>&bull; ESP8266 RXD   to USART2 TX (PA2) | <img src="images/WC24h-ESP8266-ESP-01.png" alt="Pin assignment ESP8266 ESP-01 - component side!" width="400"><br><em>Pin assignment ESP8266 ESP-01 - component side!</em> |

**From software version 2.1.0 on, the HTML code generator and the interface to Android devices (command interpreter) are moved to the ESP8266. Therefore an ESP module is absolutely necessary for operating the WordClock.**

---

## Converting from ESP-01 to ESP-12F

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
