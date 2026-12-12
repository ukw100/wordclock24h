/*----------------------------------------------------------------------------------------------------------------------------------------
 * wc-version.h - firmware version of the complete firmware (clock logic and network part are one image on the ESP32)
 *
 * This is the only place where the version is set. It is shown on the web pages, sent to the update server comparison and logged at startup.
 * For a server update, ESP32-wc24h.txt / ESP32-wc12h.txt on the server contain the same string.
 *----------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef WC_VERSION_H
#define WC_VERSION_H

#define VERSION                     "3.1.7"

#endif
