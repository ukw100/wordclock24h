#ifndef STM32FLASH_H
#define STM32FLASH_H

/* The STM32 does not exist anymore. These functions keep the web interface code unchanged:
 * stm32_reset () restarts the ESP32 (which contains the clock logic now), flashing functions do nothing. */
extern void stm32_flash_from_server (const char *, const char *, const char *);
extern void stm32_flash_from_local (void);
extern void stm32_reset (void);
extern void stm32_flash_init (void);

#endif
