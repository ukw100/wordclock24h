/*----------------------------------------------------------------------------------------------------------------------------------------
 * wifi.cpp - WIFI stuff
 *
 * Copyright (c) 2016-2025 Frank Meyer - frank(at)uclock.de
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *----------------------------------------------------------------------------------------------------------------------------------------
 */
#include <WiFi.h>
#include "esp_wps.h"
#include "esp_wifi.h"
#include "wifi.h"
#include "base.h"
#include "http.h"
#include "eepromdata.h"
#include "rgb-led.h"

static int  wifi_started = 0;

int         wifi_ap_mode = false;
char        wifi_ssid[WIFI_MAX_SSID_LEN + 1];
char        wifi_ip_address[WIFI_MAX_IP_ADDRESS_LEN + 1];

void
set_local_ip_address (void)
{
    IPAddress    localAddr  = { 0, 0, 0, 0 };
    int          oct1       = 0;
    int          oct2       = 0;
    int          oct3       = 0;
    int          oct4       = 0;

    if (wifi_ap_mode)
    {
        localAddr = WiFi.softAPIP();
    }
    else
    {
        localAddr = WiFi.localIP();
    }

    if (localAddr)
    {
        oct1      = localAddr[0];
        oct2      = localAddr[1];
        oct3      = localAddr[2];
        oct4      = localAddr[3];
    }

    sprintf(wifi_ip_address, "%d.%d.%d.%d", oct1, oct2, oct3, oct4);
}

void
set_ssid (void)
{
    strncpy (wifi_ssid, WiFi.SSID().c_str(), WIFI_MAX_SSID_LEN);
}

/*----------------------------------------------------------------------------------------------------------------------------------------
 * connect to AP
 *----------------------------------------------------------------------------------------------------------------------------------------
 */
int
wifi_connect(const char * ssid, const char * key, bool do_disconnect)
{
    int cnt;
    int connected = false;

    statusmsg ("OK", "cap");

    WiFi.mode(WIFI_STA);

    if (do_disconnect)
    {
        WiFi.disconnect();
        delay(100);
    }

    WiFi.begin(ssid, key);
    WiFi.setSleep(false);                                                   // no modem sleep: otherwise the web interface sometimes pauses for seconds

    for (cnt = 0; cnt < 30; cnt++)                                          // check 15 seconds if connected
    {
        if (WiFi.status() == WL_CONNECTED)
        {
            connected = true;
            break;
        }

        delay(500);
    }

    if (connected)
    {
        http_server_begin();

        set_ssid ();
        wifi_ap_mode = false;
        set_local_ip_address ();

        statusmsg ("AP", wifi_ssid);
        statusmsg ("MODE", "client");
        statusmsg ("IPADDRESS", wifi_ip_address);

        wifi_started = true;
    }
    else
    {
        debugmsg ("cannot connect to", ssid);
    }
    return connected;
}

/*----------------------------------------------------------------------------------------------------------------------------------------
 * connect to AP
 *----------------------------------------------------------------------------------------------------------------------------------------
 */
static volatile int     wps_state;                                                  // 0: running, 1: success, 2: failed/timeout

static void
wps_event (arduino_event_id_t event, arduino_event_info_t info)
{
    (void) info;

    switch (event)
    {
        case ARDUINO_EVENT_WPS_ER_SUCCESS:
            wps_state = 1;
            break;
        case ARDUINO_EVENT_WPS_ER_FAILED:
        case ARDUINO_EVENT_WPS_ER_TIMEOUT:
            wps_state = 2;
            break;
        default:
            break;
    }
}

void
wifi_wps (void)
{
    static esp_wps_config_t config;
    static bool             event_registered;
    int                     cnt;

    if (! event_registered)
    {
        WiFi.onEvent (wps_event);
        event_registered = true;
    }

    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);

    memset (&config, 0, sizeof (config));
    config.wps_type = WPS_TYPE_PBC;
    strcpy (config.factory_info.manufacturer, "ESPRESSIF");
    strcpy (config.factory_info.model_number, CONFIG_IDF_TARGET);
    strcpy (config.factory_info.model_name,   "ESPRESSIF IOT");
    strcpy (config.factory_info.device_name,  "WordClock");

    wps_state = 0;
    esp_wifi_wps_enable (&config);
    esp_wifi_wps_start (0);

    for (cnt = 0; cnt < 1250 && wps_state == 0; cnt++)                              // wait max. 125 seconds for WPS
    {
        delay (100);
    }

    esp_wifi_wps_disable ();
    delay (10);

    if (wps_state == 1)
    {                                                                               // connection successful
        WiFi.begin ();                                                              // connect with the credentials received by WPS
        delay (4000);
        String wps_ssid = WiFi.SSID ();
        String wps_key  = WiFi.psk ();

        if (wifi_connect (wps_ssid.c_str(), wps_key.c_str(), false))                // reconnect now
        {                                                                           // boot uses eeprom_ssid/eeprom_ssidkey: store the WPS credentials there
            strncpy (eeprom_ssid,    wps_ssid.c_str(), EEPROM_SSID_LEN);
            eeprom_ssid[EEPROM_SSID_LEN] = '\0';
            strncpy (eeprom_ssidkey, wps_key.c_str(),  EEPROM_SSID_KEY_LEN);
            eeprom_ssidkey[EEPROM_SSID_KEY_LEN] = '\0';
            eeprom_save_ssid ();
            eeprom_save_ssidkey ();

            eeprom_flags &= ~EEPROM_FLAG_BOOT_AS_AP;
            eeprom_save_flags ();
            eeprom_commit ();
        }
    }
}

/*----------------------------------------------------------------------------------------------------------------------------------------
 * setup local AP
 *----------------------------------------------------------------------------------------------------------------------------------------
 */
void
wifi_ap (const char * ssid, const char * key)
{
    statusmsg ("OK", "ap");

    WiFi.mode(WIFI_AP);

    debugmsg ("disconnecting...");
    WiFi.disconnect();
    delay(100);
    debugmsg ("starting AP mode...");

    WiFi.softAP(ssid, key);

    debugmsg ("begin server...");
    http_server_begin ();

    statusmsg ("AP", ssid);
    statusmsg ("MODE", "ap");

    wifi_ap_mode = true;
    set_local_ip_address ();

    statusmsg ("IPADDRESS", wifi_ip_address);

    wifi_started = true;
}

/*----------------------------------------------------------------------------------------------------------------------------------------
 * WLAN status on the onboard RGB LED (GPIO21, see hal/rgb-led.cpp): green = connected, blue blinking = access point, orange blinking = connecting.
 *----------------------------------------------------------------------------------------------------------------------------------------
 */
static void
wifi_status_led (void)
{
    int             state;

    if (wifi_ap_mode)
    {
        state = RGB_LED_WLAN_AP;
    }
    else if (WiFi.status () == WL_CONNECTED)
    {
        state = RGB_LED_WLAN_CONNECTED;
    }
    else
    {
        state = RGB_LED_WLAN_CONNECTING;
    }

    rgb_led_update (state);
}

void
wifi_check_if_started (void)
{
    wifi_status_led ();

    if (! wifi_ap_mode)
    {
        if (! wifi_started)
        {
            int status = WiFi.status();

            if (status == WL_CONNECTED)
            {
                set_ssid ();
                set_local_ip_address ();

                debugmsg ("connected to AP");
                statusmsg ("AP", wifi_ssid);
                statusmsg ("MODE", "client");
                statusmsg ("IPADDRESS", wifi_ip_address);

                wifi_started = true;
                http_server_begin ();
            }
            else if (status == WL_DISCONNECTED)
            {
                IPAddress ipaddress = WiFi.softAPIP();

                if (ipaddress[0] != 0 || ipaddress[1] != 0 || ipaddress[2] != 0 || ipaddress[3] != 0)
                {
                    wifi_ap_mode = true;
                    set_local_ip_address ();

                    debugmsg ("working as AP");
                    statusmsg ("MODE", "ap");
                    statusmsg ("IPADDRESS", wifi_ip_address);

                    wifi_started = true;
                    http_server_begin ();
                }
            }
        }
    }
}
