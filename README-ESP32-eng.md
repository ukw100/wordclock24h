# WordClock – ESP32 variant

**Deutsche Version:** Diese Dokumentation gibt es auch auf Deutsch: [README-ESP32.md](README-ESP32.md)

[Back to overview](README-eng.md)

## Contents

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

The intended IR receiver is the **TSOP4838** (see [TSOP31238](README-eng.md#tsop31238), where the replacement is also described). It is connected with GND, 3.3 V and the data output to **GPIO 4**. The 3.3 V of the board are sufficient as supply; the output is active low. The circuit with the replacement TSOP can be adopted unchanged.

The **TSOP31238** also works but has a **different pin arrangement** (take care when wiring, otherwise GND, 3.3 V and data get swapped):

| Pin | TSOP4838 | TSOP31238 |
|-----|-----------------------|-----------|
| 1   | OUT (data, GPIO 4)    | GND       |
| 2   | GND                   | VS (3.3 V) |
| 3   | VS (3.3 V)            | OUT (data, GPIO 4) |

The remote control is taught in as before (see [IR remote control](README-Bedienung-eng.md#ir-remote-control)): during the first 3 seconds after switching on, or in the web interface on the *Main* page with "Learn IR remote control". The active protocols are SIRCS, NEC (incl. Apple), Samsung and Kaseikyo. The codes are stored in the same EEPROM area as in the STM32 variant.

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

The log runs via USB CDC (`Serial`); an external UART adapter is not needed (compare [Connecting a USB-UART adapter](README-STM32-eng.md#connecting-a-usb-uart-adapter) for the STM32 variant). Opening **and closing** a terminal (DTR/RTS) resets the chip. When debugging, leave the terminal open or work with `--dtr 0 --rts 0`. Without a terminal the output is discarded; the clock never blocks. At startup the firmware waits up to 3 seconds for a terminal so that the startup messages are not lost.

### First start

1. Without stored access data the clock opens an **access point `wordclock`** (default password according to the log `1234567890`). The web interface is reached at `http://192.168.4.1`. The [on-board LED](#esp32-variant--hardware) blinks slowly blue meanwhile.
2. Enter your home WLAN on the *Network* page. The clock connects, fetches the time via NTP (time zone and daylight saving time also under *Network*) and reports the new IP address in the log. The on-board LED blinks fast orange while connecting and lights up steady green after a successful connection.
3. Install the layout file (`wc12h-tables-*.txt` or `wc24h-tables-*.txt`) and the icons from `uclock.de` via *Update* or *Files* (see [SPIFFS](README-Bedienung-eng.md#spiffs)).
4. With the **WPS button** (GPIO 6) the clock can be registered with the router as in the ESP8266 variant. After a successful WPS, SSID and key are stored permanently. This function has not yet been tested on hardware.

### Web interface of the ESP32 variant

The web interface originates from the ESP8266 code (see [Web interface](README-Bedienung-eng.md#web-interface)) and has been adapted:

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
