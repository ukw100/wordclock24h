/*-------------------------------------------------------------------------------------------------------------------------------------------
 * display-anim.inc - additional transitions, color animations and ambilight effects (identical for STM32 and ESP32)
 *
 * This file is included by display.c.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */

#define ANIM_FULL               256                                     // scale factor for "unchanged"

static LED_RGB          anim_canvas[DSP_DISPLAY_LEDS];
static uint16_t         anim_list_a[DSP_DISPLAY_LEDS];
static uint16_t         anim_list_b[DSP_DISPLAY_LEDS];
static uint_fast16_t    anim_len_a;
static uint_fast16_t    anim_len_b;
static uint_fast16_t    anim_step;
static uint_fast8_t     anim_color_phase;                               // phase of the color animations

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * color helpers
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
anim_scale (LED_RGB * rgb, uint_fast16_t factor)                        // factor: 0 ... ANIM_FULL
{
    rgb->red    = (rgb->red   * factor) / ANIM_FULL;
    rgb->green  = (rgb->green * factor) / ANIM_FULL;
    rgb->blue   = (rgb->blue  * factor) / ANIM_FULL;
#if DSP_USE_SK6812_RGBW == 1
    rgb->white  = (rgb->white * factor) / ANIM_FULL;
#endif
}

static uint_fast16_t
anim_level (const LED_RGB * rgb)                                        // brightest channel
{
    uint_fast16_t   level = rgb->red;

    if (rgb->green > level)
    {
        level = rgb->green;
    }
    if (rgb->blue > level)
    {
        level = rgb->blue;
    }
#if DSP_USE_SK6812_RGBW == 1
    if (rgb->white > level)
    {
        level = rgb->white;
    }
#endif
    return level;
}

static void
anim_wheel (LED_RGB * rgb, uint_fast16_t hue, uint_fast16_t level)      // color of the color wheel with given level
{
    uint_fast16_t   sector;
    uint_fast16_t   up;
    uint_fast16_t   down;
    uint_fast16_t   r = 0;
    uint_fast16_t   g = 0;
    uint_fast16_t   b = 0;

    hue &= 0xFF;
    sector  = hue / 43;                                                 // 0 ... 5
    up      = ((hue - sector * 43) * level) / 43;
    down    = level - up;

    switch (sector)
    {
        case 0:     r = level;  g = up;             break;
        case 1:     r = down;   g = level;          break;
        case 2:     g = level;  b = up;             break;
        case 3:     g = down;   b = level;          break;
        case 4:     r = up;     b = level;          break;
        default:    r = level;  b = down;           break;
    }

    rgb->red    = r;
    rgb->green  = g;
    rgb->blue   = b;
#if DSP_USE_SK6812_RGBW == 1
    rgb->white  = 0;
#endif
}

static void
anim_gray (LED_RGB * rgb, uint_fast16_t level)                          // white with given level
{
    rgb->red    = level;
    rgb->green  = level;
    rgb->blue   = level;
#if DSP_USE_SK6812_RGBW == 1
    rgb->white  = 0;
#endif
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * apply color animation to one display LED
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
display_tint (uint_fast16_t idx, LED_RGB * rgb)
{
    uint_fast16_t   level = anim_level (rgb);
    uint_fast16_t   x     = idx % WC_COLUMNS;
    uint_fast16_t   y     = idx / WC_COLUMNS;

    if (level == 0)
    {
        return;
    }

    switch (display.color_animation_mode)
    {
        case COLOR_ANIMATION_MODE_WORDS:
            anim_wheel (rgb, anim_word_id[idx] * 97 + anim_color_phase, level);
            break;
        case COLOR_ANIMATION_MODE_GRADIENT:
            anim_wheel (rgb, ((x + y) * 256) / (WC_COLUMNS + WC_ROWS) + anim_color_phase, level);
            break;
        case COLOR_ANIMATION_MODE_HARLEQUIN:
            anim_wheel (rgb, idx * 151 + anim_color_phase, level);
            break;
        case COLOR_ANIMATION_MODE_BREATHING:
        {
            uint_fast16_t tri = anim_color_phase < 128 ? anim_color_phase : 255 - anim_color_phase;    // 0 ... 127

            anim_scale (rgb, 48 + (tri * tri * (ANIM_FULL - 48)) / (127 * 127));
            break;
        }
    }
}

static uint_fast8_t
display_color_animation_is_local (void)                                 // color animation rendered per LED?
{
    return display.color_animation_mode >= COLOR_ANIMATION_MODE_WORDS && display.color_animation_mode < COLOR_ANIMATION_MODES;
}

static void
display_color_animation_tick (void)                                     // called every 1/64 sec if no transition is running
{
    static uint_fast8_t     cnt;
    static uint_fast8_t     changed;
    static uint_fast8_t     ticks;
    uint_fast8_t            deceleration = display.color_animations[display.color_animation_mode].deceleration;

    ticks++;

    if (deceleration > 0)                                               // 0 = colors don't move
    {
        cnt++;

        if (cnt >= deceleration)
        {
            cnt = 0;
            anim_color_phase = (anim_color_phase + 1) & 0xFF;
            changed = 1;
        }
    }

    if (changed && ! (ticks & 0x01) && display.display_power_is_on)      // refresh with max. 32 Hz
    {
        changed = 0;
        display_show_new_display (TARGET_STATE);
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * helpers for transitions
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
anim_letter (LED_RGB * rgb, uint_fast16_t idx, uint_fast16_t factor)    // color of a lit letter
{
    CALC_LED_RGB((*rgb), dimmed_display_colors);
    display_tint (idx, rgb);
    anim_scale (rgb, factor);
}

static uint_fast16_t
anim_main_level (void)
{
    LED_RGB rgb;

    CALC_LED_RGB(rgb, dimmed_display_colors);
    return anim_level (&rgb);
}

static void
anim_clear_canvas (void)
{
    uint_fast16_t   idx;

    for (idx = 0; idx < DSP_DISPLAY_LEDS; idx++)
    {
        RESET_LED_RGB(anim_canvas[idx]);
    }
}

static void
anim_plot (int y, int x, const LED_RGB * rgb)                           // brighter color wins
{
    if (y >= 0 && y < WC_ROWS && x >= 0 && x < WC_COLUMNS)
    {
        uint_fast16_t idx = y * WC_COLUMNS + x;

        if (anim_level (rgb) > anim_level (anim_canvas + idx))
        {
            anim_canvas[idx] = *rgb;
        }
    }
}

static void
anim_plot_letter (int y, int x, uint_fast16_t color_idx, uint_fast16_t factor)
{
    LED_RGB rgb;

    anim_letter (&rgb, color_idx, factor);
    anim_plot (y, x, &rgb);
}

static void
anim_show_canvas (void)
{
    uint_fast16_t   idx;

    for (idx = 0; idx < DSP_DISPLAY_LEDS; idx++)
    {
        display_set_display_led (idx, anim_canvas + idx, 0);
    }

    display_refresh_display_leds ();
}

static uint_fast8_t
anim_start (void)                                                       // returns TRUE if animation just started
{
    if (display.animation_start_flag)
    {
        display.animation_start_flag = 0;
        display.animation_stop_flag = 0;
        anim_step = 0;
        return TRUE;
    }
    return FALSE;
}

static void
anim_finish (void)
{
    display.animation_stop_flag = 1;
    display_show_new_display (TARGET_STATE);
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * animation: sparkle - letters go out and come up one by one in random order
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
display_animation_sparkle (void)
{
    uint_fast16_t   idx;
    uint_fast16_t   i;
    uint_fast16_t   per_step;

    if (anim_start ())
    {
        anim_len_a = 0;

        for (idx = 0; idx < DSP_DISPLAY_LEDS; idx++)
        {
            if (!(led.state[idx] & CURRENT_STATE) != !(led.state[idx] & TARGET_STATE))
            {
                anim_list_a[anim_len_a++] = idx;                        // LED changes
            }
        }

        for (i = anim_len_a; i > 1; i--)                                // shuffle
        {
            uint_fast16_t   j = my_rand () % i;
            uint16_t        tmp = anim_list_a[i - 1];

            anim_list_a[i - 1] = anim_list_a[j];
            anim_list_a[j] = tmp;
        }
    }

    if (display.animation_stop_flag)
    {
        return;
    }

    per_step = anim_len_a / 24 + 1;
    anim_step++;

    if (anim_len_a == 0 || (anim_step - 1) * per_step >= anim_len_a)
    {
        anim_finish ();
        return;
    }

    anim_clear_canvas ();

    for (idx = 0; idx < DSP_DISPLAY_LEDS; idx++)
    {
        if (led.state[idx] & CURRENT_STATE)
        {
            anim_letter (anim_canvas + idx, idx, ANIM_FULL);
        }
    }

    for (i = 0; i < anim_len_a && i < anim_step * per_step; i++)
    {
        idx = anim_list_a[i];

        if (! (led.state[idx] & TARGET_STATE))
        {
            RESET_LED_RGB(anim_canvas[idx]);
        }
        else if (i >= (anim_step - 1) * per_step)                       // just appeared: flash
        {
            anim_gray (anim_canvas + idx, anim_main_level ());
        }
        else
        {
            anim_letter (anim_canvas + idx, idx, ANIM_FULL);
        }
    }

    anim_show_canvas ();
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * animation: wipe - a bright bar runs over the matrix
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
display_animation_wipe (void)
{
    static uint_fast8_t     direction;                                  // 0 = horizontal, 1 = vertical, 2 = diagonal
    uint_fast16_t           limit;
    uint_fast16_t           x;
    uint_fast16_t           y;

    if (anim_start ())
    {
        direction = my_rand () % 3;
    }

    if (display.animation_stop_flag)
    {
        return;
    }

    limit = direction == 0 ? WC_COLUMNS : (direction == 1 ? WC_ROWS : WC_COLUMNS + WC_ROWS - 1);

    if (anim_step >= limit)
    {
        anim_finish ();
        return;
    }

    anim_clear_canvas ();

    for (y = 0; y < WC_ROWS; y++)
    {
        for (x = 0; x < WC_COLUMNS; x++)
        {
            uint_fast16_t   idx = y * WC_COLUMNS + x;
            uint_fast16_t   d   = direction == 0 ? x : (direction == 1 ? y : x + y);

            if (d == anim_step)
            {
                anim_gray (anim_canvas + idx, anim_main_level () / 2 + 1);
            }
            else if (led.state[idx] & (d < anim_step ? TARGET_STATE : CURRENT_STATE))
            {
                anim_letter (anim_canvas + idx, idx, ANIM_FULL);
            }
        }
    }

    anim_step++;
    anim_show_canvas ();
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * animation: implode - old words rush to the center, new words come from outside
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
display_animation_implode (void)
{
    int     steps = (WC_COLUMNS > WC_ROWS ? WC_COLUMNS : WC_ROWS) / 2;
    int     x;
    int     y;
    int     k;

    anim_start ();

    if (display.animation_stop_flag)
    {
        return;
    }

    k = ++anim_step;

    if (k >= steps)
    {
        anim_finish ();
        return;
    }

    anim_clear_canvas ();

    for (y = 0; y < WC_ROWS; y++)
    {
        for (x = 0; x < WC_COLUMNS; x++)
        {
            uint_fast16_t   idx = y * WC_COLUMNS + x;

            if (led.state[idx] & CURRENT_STATE)
            {
                int ny = y < WC_ROWS / 2    ? y + k : y - k;
                int nx = x < WC_COLUMNS / 2 ? x + k : x - k;

                if ((y < WC_ROWS / 2 && ny > WC_ROWS / 2 - 1) || (y >= WC_ROWS / 2 && ny < WC_ROWS / 2))
                {
                    ny = y < WC_ROWS / 2 ? WC_ROWS / 2 - 1 : WC_ROWS / 2;
                }
                if ((x < WC_COLUMNS / 2 && nx > WC_COLUMNS / 2 - 1) || (x >= WC_COLUMNS / 2 && nx < WC_COLUMNS / 2))
                {
                    nx = x < WC_COLUMNS / 2 ? WC_COLUMNS / 2 - 1 : WC_COLUMNS / 2;
                }

                anim_plot_letter (ny, nx, idx, ((steps - k) * ANIM_FULL) / steps);
            }

            if (led.state[idx] & TARGET_STATE)
            {
                int off = steps - k;

                anim_plot_letter (y < WC_ROWS / 2 ? y - off : y + off, x < WC_COLUMNS / 2 ? x - off : x + off, idx,
                                  (k * ANIM_FULL) / steps);
            }
        }
    }

    anim_show_canvas ();
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * animation: ripple - a ring spreads from the center and changes the words
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static uint_fast16_t
anim_distance (int y, int x)                                            // distance from center in LEDs
{
    int             dx = 2 * x - (WC_COLUMNS - 1);
    int             dy = 2 * y - (WC_ROWS - 1);
    uint_fast32_t   square = dx * dx + dy * dy;
    uint_fast32_t   root = 0;

    while ((root + 1) * (root + 1) <= square)
    {
        root++;
    }

    return root / 2;
}

static void
display_animation_ripple (void)
{
    int     x;
    int     y;

    anim_start ();

    if (display.animation_stop_flag)
    {
        return;
    }

    if (anim_step > anim_distance (0, 0))
    {
        anim_finish ();
        return;
    }

    anim_clear_canvas ();

    for (y = 0; y < WC_ROWS; y++)
    {
        for (x = 0; x < WC_COLUMNS; x++)
        {
            uint_fast16_t   idx = y * WC_COLUMNS + x;
            uint_fast16_t   d   = anim_distance (y, x);

            if (d == anim_step)
            {
                anim_letter (anim_canvas + idx, idx, (led.state[idx] & (CURRENT_STATE | TARGET_STATE)) ? ANIM_FULL : ANIM_FULL / 3);
            }
            else if (led.state[idx] & (d < anim_step ? TARGET_STATE : CURRENT_STATE))
            {
                anim_letter (anim_canvas + idx, idx, ANIM_FULL);
            }
        }
    }

    anim_step++;
    anim_show_canvas ();
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * animation: morph - lit points move from the old letters to the new letters
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
#define ANIM_MORPH_STEPS        16
#define ANIM_UNUSED             0xFFFF

static void
display_animation_morph (void)
{
    static uint16_t     partner[DSP_DISPLAY_LEDS];                      // source LED for anim_list_b[i]
    uint_fast16_t       idx;
    uint_fast16_t       i;
    uint_fast16_t       j;
    int                 k;

    if (anim_start ())
    {
        anim_len_a = 0;                                                 // LEDs which go out
        anim_len_b = 0;                                                 // LEDs which come up

        for (idx = 0; idx < DSP_DISPLAY_LEDS; idx++)
        {
            uint_fast8_t    state = led.state[idx] & (CURRENT_STATE | TARGET_STATE);

            if (state == CURRENT_STATE)
            {
                anim_list_a[anim_len_a++] = idx;
            }
            else if (state == TARGET_STATE)
            {
                anim_list_b[anim_len_b++] = idx;
            }
        }

        for (i = 0; i < anim_len_b; i++)                                // nearest free source for every destination
        {
            uint_fast32_t   best = 0xFFFFFFFF;
            uint_fast16_t   best_j = ANIM_UNUSED;

            for (j = 0; j < anim_len_a; j++)
            {
                if (anim_list_a[j] != ANIM_UNUSED)
                {
                    int             dx = (int) (anim_list_a[j] % WC_COLUMNS) - (int) (anim_list_b[i] % WC_COLUMNS);
                    int             dy = (int) (anim_list_a[j] / WC_COLUMNS) - (int) (anim_list_b[i] / WC_COLUMNS);
                    uint_fast32_t   dist = dx * dx + dy * dy;

                    if (dist < best)
                    {
                        best = dist;
                        best_j = j;
                    }
                }
            }

            if (best_j != ANIM_UNUSED)
            {
                partner[i] = anim_list_a[best_j];
                anim_list_a[best_j] = ANIM_UNUSED;
            }
            else
            {
                partner[i] = ANIM_UNUSED;
            }
        }
    }

    if (display.animation_stop_flag)
    {
        return;
    }

    k = ++anim_step;

    if (k >= ANIM_MORPH_STEPS || (anim_len_a == 0 && anim_len_b == 0))
    {
        anim_finish ();
        return;
    }

    anim_clear_canvas ();

    for (idx = 0; idx < DSP_DISPLAY_LEDS; idx++)                        // letters which stay
    {
        if ((led.state[idx] & (CURRENT_STATE | TARGET_STATE)) == (CURRENT_STATE | TARGET_STATE))
        {
            anim_letter (anim_canvas + idx, idx, ANIM_FULL);
        }
    }

    for (i = 0; i < anim_len_b; i++)
    {
        int y1 = anim_list_b[i] / WC_COLUMNS;
        int x1 = anim_list_b[i] % WC_COLUMNS;

        if (partner[i] != ANIM_UNUSED)
        {
            int y0 = partner[i] / WC_COLUMNS;
            int x0 = partner[i] % WC_COLUMNS;

            anim_plot_letter ((y0 * (ANIM_MORPH_STEPS - k) + y1 * k + ANIM_MORPH_STEPS / 2) / ANIM_MORPH_STEPS,
                              (x0 * (ANIM_MORPH_STEPS - k) + x1 * k + ANIM_MORPH_STEPS / 2) / ANIM_MORPH_STEPS,
                              anim_list_b[i], ANIM_FULL);
        }
        else
        {
            anim_plot_letter (y1, x1, anim_list_b[i], (k * ANIM_FULL) / ANIM_MORPH_STEPS);
        }
    }

    for (j = 0; j < anim_len_a; j++)                                    // sources without destination fade out
    {
        if (anim_list_a[j] != ANIM_UNUSED)
        {
            anim_plot_letter (anim_list_a[j] / WC_COLUMNS, anim_list_a[j] % WC_COLUMNS, anim_list_a[j],
                              ((ANIM_MORPH_STEPS - k) * ANIM_FULL) / ANIM_MORPH_STEPS);
        }
    }

    anim_show_canvas ();
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * animation: firework - a rocket rises, explodes and the sparks become the new words
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
#define ANIM_BURST_STEPS        12
#define ANIM_GLOW_STEPS         3

static void
display_animation_firework (void)
{
    static uint_fast8_t     hue;
    int                     rise = WC_ROWS - WC_ROWS / 2;
    int                     cy = WC_ROWS / 2;
    int                     cx = WC_COLUMNS / 2;
    int                     step;
    int                     y;
    int                     x;
    LED_RGB                 rgb;

    if (anim_start ())
    {
        hue = my_rand () & 0xFF;
    }

    if (display.animation_stop_flag)
    {
        return;
    }

    step = ++anim_step;

    if (step > rise + ANIM_BURST_STEPS + ANIM_GLOW_STEPS)
    {
        anim_finish ();
        return;
    }

    anim_clear_canvas ();

    if (step <= rise)                                                   // rocket rises, old words fade out
    {
        for (y = 0; y < WC_ROWS; y++)
        {
            for (x = 0; x < WC_COLUMNS; x++)
            {
                if (led.state[y * WC_COLUMNS + x] & CURRENT_STATE)
                {
                    anim_plot_letter (y, x, y * WC_COLUMNS + x, ((rise - step) * ANIM_FULL) / rise);
                }
            }
        }

        anim_gray (&rgb, anim_main_level ());
        anim_plot (WC_ROWS - step, cx, &rgb);
        anim_scale (&rgb, ANIM_FULL / 4);
        anim_plot (WC_ROWS - step + 1, cx, &rgb);
    }
    else
    {
        int k = step - rise;                                            // 1 ... ANIM_BURST_STEPS + ANIM_GLOW_STEPS

        for (y = 0; y < WC_ROWS; y++)
        {
            for (x = 0; x < WC_COLUMNS; x++)
            {
                uint_fast16_t   idx = y * WC_COLUMNS + x;

                if (! (led.state[idx] & TARGET_STATE))
                {
                    continue;
                }

                if (k <= ANIM_BURST_STEPS)                              // sparks fly to their positions
                {
                    anim_wheel (&rgb, hue + idx * 37, anim_main_level ());
                    anim_plot (cy + ((y - cy) * k) / ANIM_BURST_STEPS, cx + ((x - cx) * k) / ANIM_BURST_STEPS, &rgb);
                }
                else if (k == ANIM_BURST_STEPS + 1)                     // flash
                {
                    anim_gray (&rgb, anim_main_level ());
                    anim_plot (y, x, &rgb);
                }
                else
                {
                    anim_plot_letter (y, x, idx, ANIM_FULL);
                }
            }
        }
    }

    anim_show_canvas ();
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * ambilight effects
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static uint_fast8_t
display_ambilight_is_effect (void)
{
    return display.ambilight_mode >= AMBILIGHT_MODE_COMET && display.ambilight_mode < AMBILIGHT_MODES;
}

static void
display_ambilight_effect_tick (void)                                    // called every 1/64 sec
{
    static uint_fast8_t     cnt;
    static uint_fast16_t    pos;
    static uint8_t          heat[DSP_AMBILIGHT_LEDS];
    uint_fast16_t           leds = display.ambilight_leds;
    uint_fast16_t           i;
    LED_RGB                 rgb;
    LED_RGB                 color;

    cnt++;

    if (cnt <= display.ambilight_modes[display.ambilight_mode].deceleration)
    {
        return;
    }

    cnt = 0;

    if (leds == 0 || leds > DSP_AMBILIGHT_LEDS || ! display.ambilight_power_is_on)
    {
        return;
    }

    CALC_LED_RGB(color, dimmed_ambilight_colors);

    switch (display.ambilight_mode)
    {
        case AMBILIGHT_MODE_COMET:
        {
            uint_fast32_t   len = leds / 5 < 4 ? 4 : leds / 5;

            pos = (pos + 1) % leds;

            for (i = 0; i < leds; i++)
            {
                uint_fast32_t behind = (pos + leds - i) % leds;

                rgb = color;
                anim_scale (&rgb, behind < len ? ((len - behind) * (len - behind) * ANIM_FULL) / (len * len) : 0);
                display_set_ambilight_led (i, &rgb, 0);
            }
            break;
        }

        case AMBILIGHT_MODE_FIRE:
        {
            DSP_COLORS          white_color;
            DSP_COLORS          dimmed;
            uint_fast32_t       level;

            SET_DSP_RGB(white_color, MAX_COLOR_STEPS - 1, MAX_COLOR_STEPS - 1, MAX_COLOR_STEPS - 1, 0);
            display_dim_ambilight_dsp_colors (&dimmed, &white_color, display.ambilight_brightness, TRUE);
            CALC_LED_RGB(rgb, dimmed);
            level = anim_level (&rgb);

            for (i = 0; i < leds; i++)
            {
                uint_fast32_t   h;

                heat[i] = (heat[i] * 3 + 64 + my_rand () % 192) / 4;
                h = heat[i];

                rgb.red     = (h * level) / 255;
                rgb.green   = (((h * h) / 255) * level * 2) / (255 * 5);
                rgb.blue    = 0;
#if DSP_USE_SK6812_RGBW == 1
                rgb.white   = 0;
#endif
                display_set_ambilight_led (i, &rgb, 0);
            }
            break;
        }

        case AMBILIGHT_MODE_MINUTES:
        {
            uint_fast32_t   fill = ((uint_fast32_t) (gmain.minute * 60 + gmain.second) * leds * ANIM_FULL) / 3600;

            for (i = 0; i < leds; i++)
            {
                uint_fast32_t   start = (uint_fast32_t) i * ANIM_FULL;

                rgb = color;
                anim_scale (&rgb, fill >= start + ANIM_FULL ? ANIM_FULL : (fill > start ? fill - start : 0));
                display_set_ambilight_led (i, &rgb, 0);
            }
            break;
        }
    }

    display_refresh_ambilight_leds ();
}
