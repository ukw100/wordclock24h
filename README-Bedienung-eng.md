# WordClock – Operation

**Deutsche Version:** Diese Dokumentation gibt es auch auf Deutsch: [README-Bedienung.md](README-Bedienung.md)

[Back to overview](README-eng.md)

## Contents

- [Configuring the WLAN module](#configuring-the-wlan-module)
  - [Starting as access point](#starting-as-access-point)
  - [Start with the WPS button](#start-with-the-wps-button)
  - [Start as WLAN client](#start-as-wlan-client)
- [Web interface](#web-interface)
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
- [Time server](#time-server)
  - [Time zone](#time-zone)
- [IR remote control](#ir-remote-control)
- [Android app](#android-app)

---

## Configuring the WLAN module

### Starting as access point

The following procedure is only necessary if the software version is older than 2.5.0 or no [WPS button](README-STM32-eng.md#wps-button) (from shield v3) is connected. Otherwise you can go directly to [Start with the WPS button](#start-with-the-wps-button).

To contact the ESP8266 for configuring the WLAN data (access to the WLAN router or gateway), you first have to make sure that the [ESP8266](README-STM32-eng.md#esp8266) module works as an access point. To do this, press the [user button](README-STM32-eng.md#user-button) on the Nucleo board (blue) or the [user button](README-STM32-eng.md#user-button) on the [Mini shield](README-STM32-eng.md#shield-for-stm32-minidevboard) (v3). On older [Mini shields](README-STM32-eng.md#shield-for-stm32-minidevboard), briefly connect the jumper pin "Flash" (PA6) to the adjacent GND pin.

Immediately after pressing the button, the IP address of the [ESP8266](README-STM32-eng.md#esp8266) module appears as scrolling text - and also in the log. Now search on the PC or tablet for the WLAN network named "wordclock" (the very first time it may also be called "ESPxxxx" or "AI-Thinker_xxxxxx") and connect the device to this network. Enter "1234567890" as the network key (if the module identifies itself as "AI-Thinker_xxxxxx", no password is required). As soon as the connection is established, start a browser and enter the displayed IP address as URL, e.g. http://192.168.4.1/ .

As soon as the [web interface](#web-interface) appears, select the menu item "Network", choose "Wlan-Client", enter the SSID ("AP") and the key of the WLAN router and confirm with "Save". The [ESP8266](README-STM32-eng.md#esp8266) WLAN module is now reconfigured as a WLAN client. If this was successful, the new IP address now appears on the display. The browser page then becomes invalid. You can now reconnect your PC to the previous WLAN gateway and use the new IP address from then on.

If there is no WLAN at the place where the clock is to be operated, the [ESP8266](README-STM32-eng.md#esp8266) WLAN module can also continue to be operated as an access point ("AP") so that it can be remote-controlled via WLAN. In this case "AP" should be selected instead of "WLAN client", and a corresponding SSID and a key at least 10 characters long should be set. You can then join the new WLAN with PC/phone/tablet to remote-control the clock via browser or Android app. Access to an external time server is then of course no longer possible.

### Start with the WPS button

From software version 2.6.0 on, WPS is supported. To use it, briefly press the [WPS button](README-STM32-eng.md#wps-button) on the shield (from shield version v3) and then the one on the WLAN gateway (or router). With the Fritzbox you have to hold the button until the WLAN LED flashes. Normally the connection is then established within a few seconds - recognisable by the assigned IP address being shown as scrolling text on the LED display.

If the ESP8266 is already in AP mode, WPS can also be started in the browser by clicking the "WPS" button in the [Network](#network) tab.

### Start as WLAN client

On every subsequent start only the setting "WLAN client" is used. As soon as the [ESP8266](README-STM32-eng.md#esp8266) WLAN module has connected to the desired access point ("AP"), the new IP address of the module is shown as scrolling text on the LED display.

**Tip**: many WLAN routers automatically make sure that a WLAN client still has the same IP address after days. If this is not the case, you can usually configure the router so that the client with the MAC address xx-xx-xx-xx-xx-xx is always assigned the same IP address by the WLAN router.

**Note:** from ESP software 2.9.5 on, ASCII special characters which are treated differently by the browser, such as "/", "+" and "&", are possible in the SSID or key. Umlauts still do not work in the SSID or key, because most routers work with UTF8 but the WordClock only with the ISO8859 character set. Umlauts are encoded differently there.

---

## Web interface

### Main

Besides showing the installed firmware version, you can also see here, among other things, whether the EEPROM was detected. Either "online" or "offline" is shown.

If you have no connection to the internet, you can also enter date and time manually on the main page. You can also enter a ticker text here, which is then shown on the display as scrolling text.

The LED display can be switched on and off with the "Power on" and "Power off" buttons. The power buttons generally also switch the Ambilight on or off. However, it can be switched on and off separately with the corresponding buttons. These only take effect when the clock itself is switched on ("Power on"). Otherwise they are ignored.

Clicking "Learn IR remote control" allows an IR remote control to be taught in.

<img src="images/Wordclock24h-Web-Main.png" alt="Web interface: main menu" width="400"><br><em>Web interface: main menu</em>

### Network

The current IP address and the firmware version of the ESP8266 module are shown here. You can also specify the connection to a WLAN gateway or router here. In this case select the desired access point in the "WLAN client" line and then enter the correct key. Important: if the key contains international special characters such as umlauts, the WLAN login may fail because the web interface uses a different character set from the access point. In this case you should change the key in the access point or choose to connect via WPS. After the setting has been made, the desired connection is established and the possibly new IP address is shown as scrolling text on the LED display.

**New** is the alternative of integrating the ESP8266 module into the network via WPS. To do this, first press the WPS button on the router (with the FritzBox until the WLAN LED flashes) and then the [WPS button](README-STM32-eng.md#wps-button) on the shield - or the WPS button in the web interface.

You can also configure the [time server](#time-server) and the [time zone](#time-server) here, see the corresponding [chapter](#time-server).

With the "Get net time" button the current time can be fetched ad hoc from the configured time server. Normally this is not necessary, however, since this happens automatically every 3800 seconds anyway.

<img src="images/Wordclock24h-Web-Network.png" alt="Web interface: network configuration" width="400"><br><em>Web interface: network configuration</em>

### Temperature

The current temperature of the RTC and DS18xx (if present) is shown here.

Because of the self-heating of the sensors, the measured values are usually too high. With the DS18xx a heat sink, for example, helps against this. If this is not possible or not wanted, a correction in steps of 0.5°C can be specified here for both RTC and DS18xx. Entering "5", for example, subtracts 2.5°C from the measurement. The correction values should be chosen after a few minutes of operation at the earliest, so that RTC/DS18xx have also reached their final operating temperature.

Pressing the "Display temperature" button shows the current temperature on the LED display either as scrolling text (WordClock12h) or as word display (WordClock24h). This display can also occur automatically at certain time intervals, see **[Display](#display)**.

<img src="images/Wordclock24h-Web-Temperature.png" alt="Web interface: temperature configuration" width="400"><br><em>Web interface: temperature configuration</em>

### Weather

To be able to output weather data on the clock, you need a so-called APPID (also called API Id), which you can obtain free of charge by registering at http://openweathermap.org. The easiest way to find it is via the menu item "Price". There you can have an API Id generated in the free version.

This APPID is then entered here. Furthermore you need:

- either the name of a place
- or geo coordinates (longitude/latitude)

Especially in large cities it makes sense to specify the exact coordinates of your own place of residence, since the weather can already differ locally. If both the place and the geo coordinates are specified, the coordinates have priority. It may also be that smaller places are unknown to openweathermap.org. If in doubt, you should rather choose the coordinates. When specifying a place it is important to give the city in your own national language, e.g. "Koeln" or "Muenchen" in Germany. Entering e.g. "Cologne" is not helpful, because that is a small place in Italy ;-)

If you do not know the geo coordinates of the desired location, you can determine them with Google Maps in the browser. A right click on your own location and then "What's here?" makes the desired coordinates appear. The first number (something around 50) is the latitude and the second number (of the order of 7) is the longitude. The numbers must be entered with a decimal point and not with a decimal comma.

A final click on the "Get weather" button then fetches the current weather for the desired location from openweathermap.org. The weather data (temperature and conditions) are then shown as scrolling text on the display. This display can also occur automatically at an adjustable time interval (see [Overlays](#overlays)).

<img src="images/Wordclock24h-Web-Weather.png" alt="Web interface: weather data configuration" width="400"><br><em>Web interface: weather data configuration</em>

### LDR

Activating "Automatic Brightness" arms the automatic brightness control and makes the extended menu visible.

The page shows the current value measured by the ADC at the LDR, but only after a calibration of the min and max value has been carried out. To do this, press the minimum button once with the room darkened and the maximum button once at maximum room brightness, and save each by pressing the save button. The automatic brightness control then uses these min/max values for comparison when measuring the brightness. In this way the brightness range of the automatic brightness control can be used completely.

Note: it does not make sense to simply hold a torch directly in front of the LDR for the max measurement. Since the LDR normally sits behind the front panel, such a brightness is never reached in practice. The result would be that the LEDs of the clock then light up too dimly.

Note 2: the displayed LDR value is limited to the min and max values. If these are 0, the LDR value is also shown as 0. Then you should calibrate as described.

<img src="images/Wordclock24h-Web-LDR.png" alt="Web interface: LDR calibration" width="400"><br><em>Web interface: LDR calibration</em>

### Brightness

Here the 16 available brightness levels can be adapted to the circumstances. Depending on the transparency of the front panel or diffuser used, you can readjust here.

By default the brightness levels here are chosen such that a certain basic brightness is always set. If the lower brightness levels appear too bright, you can adjust this by moving the corresponding sliders to the left.

<img src="images/Wordclock24h-Web-Brightness.png" alt="Web interface: brightness curve" width="400"><br><em>Web interface: brightness curve</em>

### Ambilight Brightness

The 16 available brightness levels for the Ambilight can likewise be adapted to the circumstances.

**Since normally no diffuser is used here, it is recommended to choose the brightness levels shown in the picture.**

<img src="images/Wordclock24h-Web-Ambilight-Brightness.png" alt="Web interface: Ambilight brightness curve" width="400"><br><em>Web interface: Ambilight brightness curve</em>

### Display

Under "Display Mode" you can select, among other things, various language variants which take regional differences in telling the time into account. The display of "It is" can generally be switched on or off here.

The basic brightness can be set with the "Brightness" slider. It is disabled when the automatic brightness control has been activated. The actual colours of the display are then set with the sliders "R", "G" and "B". These only appear, however, if the animation "Rainbow" is not set. The rainbow animation controls the colours itself.

By choosing a ticker delay you can control the speed of the "ticker messages" (scrolling text display). 3 is the default value here. Lower values give a higher speed (up to illegibility), higher values slow down the scrolling texts.

If you set "Use Display Colors" for the Ambilight, the settings for brightness and colours are also used for the Ambilight, i.e. the colours run synchronously.

Here, too, there are again the buttons for switching the LED display on and off. With the "Test Display" button all LEDs are switched on at half (subjective) brightness (needs about 1/4 of the theoretically possible maximum current) and some colours are tried to check that all LEDs work.

<img src="images/Wordclock24h-Web-Display.png" alt="Web interface: LED display settings" width="400"><br><em>Web interface: LED display settings</em>

### Overlays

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

### Animations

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

In addition there are:

- Sparkle - letters go out and appear one by one in random order, new ones flash white
- Wipe - a bright bar runs horizontally, vertically or diagonally over the display, leaving the new time behind
- Implode - the old words rush to the centre, the new ones come in from outside
- Ripple - a ring spreads from the centre and changes the words
- Morph - the lit points move from the old to the new letters
- Firework - a rocket rises, explodes, and the sparks turn into the new words

A special feature is the animation "Random". Here a different animation is chosen each time with the help of a random generator. If you declare an animation as favourite, it is used by the random animation "Random". Otherwise it is ignored by "Random".

The speed can be set in 15 steps. Clicking the "Default" button sets the speed to a sensible default value.

"Rainbow" can additionally be selected and configured as a colour animation. The display then smoothly changes the colours of the LEDs.

There are also these colour animations. In all of them the selected colour and brightness determine how bright the LEDs are:

- WordColors - each word has its own colour
- Gradient - a rainbow gradient moves across the display
- Harlequin - each letter has its own colour
- Breathing - the selected colour slowly gets brighter and darker

With "WordColors" and "Harlequin" the colours stand still at "Deceleration" 0 and change at higher values.

<img src="images/Wordclock24h-Web-Animations.png" alt="Web interface: animation settings" width="400"><br><em>Web interface: animation settings</em>

### Ambilight

A separate animation for the Ambilight can be set here.

In the Ambilight mode "Clock", 20, 30 or 60 Ambilight LEDs are used as a circling seconds indicator. With "#LEDs" you can set how many Ambilight LEDs are in the "circle". 20, 30 or 60 make sense here. In addition, "Offset of second = 0" lets you set the LED which is mounted at the top centre as second 0.

Example: if the Ambilight with 60 LEDs starts at the bottom left and is mounted clockwise, the LED with second 0 would be no. 22. This number is then to be entered here.

The Ambilight mode "Clock2" corresponds to the mode "Clock". However, a waxing/waning full circle is shown here.

In the Ambilight mode "Rainbow" the Ambilight LEDs slowly (over several minutes) run through all colours of the rainbow. This runs independently of the colour animation "Rainbow" of the display.

In addition there are these Ambilight modes. "#LEDs" defines how many LEDs they use:

- Comet - a point of light with a tail runs around the clock
- Fireplace - flickering fire in orange and red
- MinuteBar - the ring fills up in the course of the hour

If it is set on the Display web page that the Ambilight colours are not to be synchronised, you can also choose a separate brightness and a different RGB value here, independently of the display.

<img src="images/Wordclock24h-Web-Ambilight.png" alt="Web interface: Ambilight" width="400"><br><em>Web interface: Ambilight</em>

### Timers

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

### Ambilight Timers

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

### DFPlayer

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

### SPIFFS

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

The layouts are listed individually in the chapter **[Layouts](README-Anhang-eng.md#layouts)**.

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

### Update

Updates for both the ESP8266 and the STM32 can be installed via WLAN. An internet connection is needed for this. An ESP8266 ESP-12F is mandatory for OTA updates ("Over The Air"). **No OTA update can be installed with the previously used ESP-01.** However, old shields with ESP-01 can be converted to ESP-12F: [Converting from ESP-01 to ESP-12F](README-STM32-eng.md#converting-from-esp-01-to-esp-12f)

The firmware version in use and the available one are shown in each case. If they are the same, no update is necessary.

**New**: by clicking the "Format ESP8266 SPIFFS" button, the flash memory area where the ESP8266 stores the update images for both ESP8266 and STM32 can be reformatted. This may become necessary if the images are only downloaded incompletely.

If both the ESP and the STM32 firmware differ, the ESP8266 should always be updated first and then the STM32. Clicking the "Update ESP Firmware" button starts the update. This takes about 30 seconds.

The STM32 can then be updated. To do this, the correct firmware variant (HEX file) first has to be selected. Which WordClock STM32 firmware to use for which hardware is explained here: [WordClock variants](README-STM32-eng.md#wordclock-variants). From installed version 2.6.0 on, the software determines the name of the matching HEX file itself from the hardware configuration and then suggests it automatically.

Clicking the "Flash STM32" button first puts the STM32 into bootloader mode, then it is reprogrammed. The STM32 stays in bootloader mode until the "Reset STM32" button is pressed.

**Errors during OTA update:** in individual cases an error occurred during the OTA update which indicates a problem with the file system contained in the ESP. This file system is normally created automatically when the software is flashed into the ESP module and can then be used, for example, as intermediate storage for OTA updates of ESP and STM32. If an error such as **error: cannot open file** appears in the OTA log, it may help to write the software into the ESP module with another program or to test the existing program in a newer version. **Alternatively, you can reformat the flash memory area of the ESP8266 with the "Format ESP8266 SPIFFS" button on the "SPIFFS" page and then perform the OTA update again.**

If the current version of the ESP8266 Flash Download Tools (http://espressif.com/en/support/download/other-tools) causes problems, you could for example test the NodeMCU Flasher (https://github.com/nodemcu/nodemcu-flasher). There simply load the .BIN file under "Config", then select the corresponding COM port in the "Operation" tab and click "Flash".

**IMPORTANT: with the BluePill, NO USB-UART adapter, which is otherwise used for logging, may be connected during the OTA update of the STM32 firmware!**

<img src="images/Wordclock24h-Web-Update.png" alt="Web interface: update" width="400"><br><em>Web interface: update</em><br>
 <img src="images/Wordclock24h-Web-Update-Flash-STM32.png" alt="Web interface: update STM32" width="400"><br><em>Web interface: update STM32</em>

### Local Update

While the normal update is carried out via a host on the internet, the local update lets you flash the STM32 from the local PC. Local flashing of the ESP8266 is not yet possible but is planned for a later release. Otherwise the same remarks apply as in the previous chapter "Update".

**Here, too: with the BluePill, NO USB-UART adapter, which is otherwise used for logging, may be connected during the OTA update of the STM32 firmware!**

<img src="images/Wordclock24h-Web-Local-Update.png" alt="Web interface: Local Update" width="400"><br><em>Web interface: Local Update</em>

---

## Time server

The time server has to be an NTP server conforming to RFC 958. The default is ntp3.ptb.de (192.53.103.103). Alternative time servers are for example ntp1.ptb.de (192.53.103.108), ntp2.ptb.de (192.53.103.104) or time.nist.gov (216.229.0.179).

A list of European time servers can be found here, among other places: http://www.pool.ntp.org/zone/europe

The time server is configured as follows:

In the browser enter the displayed IP address as URL, e.g. http://192.168.10.1/ . Then select the menu item "Network", enter the IP address of the desired time server in the corresponding line and confirm with "Save". It is now first checked whether the time server supports the NTP protocol.

The current time is fetched from the time server every 3800 seconds. In the [web interface](#web-interface) you can also start the transfer at any time by mouse click. This also works with a taught-in IR remote control.

### Time zone

In the [web interface](#web-interface) select the menu item "Network" and enter the offset from GMT in the "Timezone" line. For the Central European time zone this would simply be a 1. This then corresponds to GMT+1. For a negative offset such as GMT-1, -1 has to be entered accordingly.

---

## IR remote control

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

## Android app

If an [ESP8266](README-STM32-eng.md#esp8266) module is connected and configured correctly, the clock can be remote-controlled with the [Android app](#android-app).

Currently the following settings can be made:

- Switching the clock on/off
- Manually setting date/time via Menu -> Synchronise
- Showing the WordClock temperature
- Setting the colours (**new**: now also RGBW)
- Manually setting a basic brightness
- Automatic brightness control by [LDR](README-eng.md#ldr) on/off
- Setting the display mode
- Setting the colour animation, e.g. "Rainbow" (**new**)
- Setting the animation (cross-fading, rolling, explosion etc.)

Up to 4 profiles can be configured, so up to 4 different WordClocks can be controlled. Profiles are switched with the "Load" button and saved with the "Save" button.

Before data can be sent with the app, the IP address which the [ESP8266](README-STM32-eng.md#esp8266) module has received must be set in the app. This is done via the menu item "Settings". With older Android versions the special menu key has to be pressed first; with newer Android versions this also works via the menu button with the three dots on top of each other - see picture at the top right. The IP address is then assigned to the currently selected profile.

Among the menu items you will now also find the entries "Tetris" and "Snake". They show a kind of "gamepad" with which you can play WCtris - a Tetris clone - or the classic game Snake on the clock. Have fun!

<img src="images/Wc24h-Android.png" alt="WC24h Android app" width="400"><br><em>WC24h Android app</em>
