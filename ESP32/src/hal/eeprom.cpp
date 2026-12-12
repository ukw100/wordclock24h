/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * eeprom.cpp - EEPROM emulation: RAM image of EEPROM_EMU_SIZE bytes, persisted as blobs in NVS (Preferences namespace "wclock")
 *
 * eeprom_write() only modifies the RAM image. The image is written to flash by eeprom_flush(), which is called from the main loop: 2 seconds
 * after the last modification (or immediately with force=1). This avoids wearing out the flash when the user drags a slider in the web UI.
 *
 * Unwritten (never programmed) bytes read as 0xFF, like a real EEPROM, so the version check in main.c works unchanged.
 *
 * Protection against lost settings: the image is stored in two alternating slots ("eepA" / "eepB"). Each slot is a blob with a header
 *
 *      uint32 sequence number (little endian), uint32 CRC32 of the image, followed by the image
 *
 * A flush always overwrites the OLDER slot, so the newest valid copy stays untouched while the new one is written (a reset or power loss in
 * the middle of a write cannot destroy both copies). At start the slot with the highest sequence number and a valid CRC wins. If no slot is
 * valid, the old format (single blob "eep" without header, used by earlier firmware versions) is used. The old blob is removed as soon as
 * both slots are valid.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include <Preferences.h>
#include "eeprom.h"

#define EEPROM_EMU_SIZE         4096
#define EEPROM_FLUSH_DELAY_MS   2000
#define SLOT_HEADER_SIZE        8
#define SLOT_BLOB_SIZE          (SLOT_HEADER_SIZE + EEPROM_EMU_SIZE)

uint_fast8_t                    eeprom_is_up;
volatile uint_fast8_t           eeprom_ms_tick;

static uint8_t                  image[EEPROM_EMU_SIZE];
static bool                     dirty;
static uint32_t                 last_write_ms;
static Preferences              prefs;
static portMUX_TYPE             lock = portMUX_INITIALIZER_UNLOCKED;
static SemaphoreHandle_t        flush_mutex;                                    // eeprom_flush() is called by the clock task and by the net task (before a restart)

static const char *             slot_key[2]     = { "eepA", "eepB" };
static uint8_t                  slot_blob[SLOT_BLOB_SIZE];
static bool                     slot_valid[2];
static uint32_t                 slot_seq[2];
static int                      newest_slot     = -1;                           // slot with the newest valid copy, -1: none

static uint32_t
crc32 (const uint8_t * p, size_t n)
{
    uint32_t crc = 0xFFFFFFFF;

    while (n--)
    {
        crc ^= *p++;

        for (int i = 0; i < 8; i++)
        {
            crc = (crc & 1) ? (crc >> 1) ^ 0xEDB88320 : (crc >> 1);
        }
    }

    return ~crc;
}

static uint32_t
get_u32 (const uint8_t * p)
{
    return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t) p[3] << 24);
}

static void
put_u32 (uint8_t * p, uint32_t v)
{
    p[0] = v & 0xFF;
    p[1] = (v >> 8) & 0xFF;
    p[2] = (v >> 16) & 0xFF;
    p[3] = (v >> 24) & 0xFF;
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * read a slot into slot_blob and check it, returns true if the header and the CRC are valid
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
static bool
load_slot (int slot)
{
    size_t len = prefs.getBytesLength (slot_key[slot]);

    if (len != SLOT_BLOB_SIZE)
    {
        return false;
    }

    if (prefs.getBytes (slot_key[slot], slot_blob, SLOT_BLOB_SIZE) != SLOT_BLOB_SIZE)
    {
        return false;
    }

    return get_u32 (slot_blob + 4) == crc32 (slot_blob + SLOT_HEADER_SIZE, EEPROM_EMU_SIZE);
}

extern "C" uint_fast8_t
eeprom_init (uint32_t clockspeed)
{
    (void) clockspeed;

    if (! eeprom_is_up)
    {
        flush_mutex = xSemaphoreCreateMutex ();
        memset (image, 0xFF, sizeof (image));

        if (prefs.begin ("wclock", false))
        {
            const char *    source = "none";

            for (int slot = 0; slot < 2; slot++)
            {
                slot_valid[slot] = load_slot (slot);

                if (slot_valid[slot])
                {
                    slot_seq[slot] = get_u32 (slot_blob);

                    if (newest_slot < 0 || (int32_t) (slot_seq[slot] - slot_seq[newest_slot]) > 0)
                    {
                        newest_slot = slot;
                        memcpy (image, slot_blob + SLOT_HEADER_SIZE, EEPROM_EMU_SIZE);
                    }
                }
            }

            if (newest_slot >= 0)
            {
                source = newest_slot == 0 ? "slot A" : "slot B";
            }
            else
            {
                size_t len = prefs.getBytesLength ("eep");                      // old format of earlier firmware versions

                if (len > 0 && len <= sizeof (image))
                {
                    prefs.getBytes ("eep", image, len);
                    source = "old blob";
                }
            }

            Serial.printf ("EEPROM: read from %s (slot A %s, slot B %s)%s\r\n", source,
                           slot_valid[0] ? "ok" : "invalid", slot_valid[1] ? "ok" : "invalid",
                           strcmp (source, "none") == 0 ? " - EMPTY: factory defaults will be written!" : "");

            if (newest_slot < 0 && strcmp (source, "old blob") == 0)            // migrate the old format: write slot A soon
            {
                dirty         = true;
                last_write_ms = millis ();
            }

            eeprom_is_up = 1;
        }
    }

    return eeprom_is_up;
}

extern "C" uint_fast8_t
eeprom_get_address (void)
{
    return 0;
}

extern "C" uint_fast8_t
eeprom_read (uint_fast16_t start_addr, uint8_t * buffer, uint_fast16_t cnt)
{
    if (! eeprom_is_up || (uint32_t) start_addr + cnt > sizeof (image))
    {
        return 0;
    }

    portENTER_CRITICAL (&lock);
    memcpy (buffer, image + start_addr, cnt);
    portEXIT_CRITICAL (&lock);
    return 1;
}

extern "C" uint_fast8_t
eeprom_write (uint_fast16_t start_addr, uint8_t * buffer, uint_fast16_t cnt)
{
    if (! eeprom_is_up || (uint32_t) start_addr + cnt > sizeof (image))
    {
        return 0;
    }

    portENTER_CRITICAL (&lock);

    if (memcmp (image + start_addr, buffer, cnt) != 0)
    {
        memcpy (image + start_addr, buffer, cnt);
        dirty         = true;
        last_write_ms = millis ();
    }

    portEXIT_CRITICAL (&lock);
    return 1;
}

extern "C" void
eeprom_flush (uint_fast8_t force)
{
    if (eeprom_is_up && dirty && (force || millis () - last_write_ms > EEPROM_FLUSH_DELAY_MS))
    {
        static uint8_t copy[EEPROM_EMU_SIZE];

        xSemaphoreTake (flush_mutex, portMAX_DELAY);

        if (dirty)                                                              // the other task may have flushed in the meantime
        {
            portENTER_CRITICAL (&lock);
            memcpy (copy, image, sizeof (copy));
            dirty = false;
            portEXIT_CRITICAL (&lock);

            int         slot = (newest_slot == 0) ? 1 : 0;                      // overwrite the older slot, keep the newest copy untouched
            uint32_t    seq  = (newest_slot < 0) ? 1 : slot_seq[newest_slot] + 1;

            put_u32 (slot_blob,     seq);
            put_u32 (slot_blob + 4, crc32 (copy, sizeof (copy)));
            memcpy (slot_blob + SLOT_HEADER_SIZE, copy, sizeof (copy));

            if (prefs.putBytes (slot_key[slot], slot_blob, SLOT_BLOB_SIZE) == SLOT_BLOB_SIZE)
            {
                slot_valid[slot] = true;
                slot_seq[slot]   = seq;
                newest_slot      = slot;

                if (slot_valid[0] && slot_valid[1] && prefs.isKey ("eep"))      // both copies exist: the old format is not needed anymore
                {
                    prefs.remove ("eep");
                }
            }
            else
            {
                dirty = true;                                                   // try again later
                Serial.printf ("EEPROM: writing slot %c failed\r\n", slot == 0 ? 'A' : 'B');
            }
        }

        xSemaphoreGive (flush_mutex);
    }
}
