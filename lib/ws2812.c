/**
 * ws2812.c
 * Contains NeoPixel stuff
 */



/*
* Update one neopixel with mapped color
* Use low intensities
*/
static inline void putNeoPixel(PIO pio, uint sm, COLOR_MAP color) {
    uint32_t color_rgb = colorMap888(color, 10);
    pio_sm_put_blocking(pio, sm, color_rgb << 8u);
}


/*
* Neopixels init
* Find a free pio and state machine for our program and load it for us
*/
static void NEOPIXELS_init() {
    uint offset;
    bool success = pio_claim_free_sm_and_add_program_for_gpio_range(&ws2812_program, &NEOPIXELS.pio, &NEOPIXELS.sm, &offset, NEOPIXELS.gpio, 1, true);
    if (success) ws2812_program_init(NEOPIXELS.pio, NEOPIXELS.sm, offset, NEOPIXELS.gpio, 800000, false);
    NEOPIXELS.updated = get_absolute_time();  //track updated timestamp
}


/*
* Check state and update Neopixels every specfied interval
* Set all pixels in sequence
*/
static void NEOPIXELS_check() {
    if (absolute_time_diff_us(NEOPIXELS.updated, get_absolute_time()) > NEOPIXELS.interval) {  //check if interval has elapsed
        for (uint8_t i = 0; i < NEOPIXELS.length; i++) {
            COLOR_MAP color = NEOPIXELS.color;
            if (NEOPIXELS.style == NEO_SCROLL && (
                (i  == (NEOPIXELS.index + 0) % NEOPIXELS.length) ||
                (i  == (NEOPIXELS.index + 1) % NEOPIXELS.length) ||
                (i  == (NEOPIXELS.index + 2) % NEOPIXELS.length) ||
                (i  == (NEOPIXELS.index + 3) % NEOPIXELS.length) 
            )) color = COLOR_BLACK;
            putNeoPixel(NEOPIXELS.pio, NEOPIXELS.sm, color);
        }
        NEOPIXELS.index++;
        if (NEOPIXELS.index >= NEOPIXELS.length) NEOPIXELS.index = 0;
        NEOPIXELS.updated = get_absolute_time();  //track updated timestamp
    }
}


/*
* Declared in main.h
*/
WS2812 NEOPIXELS = (WS2812) {
    .gpio = 26,  //GPIO 26, pin 31
    .updated = 0,  //last updated time
    .interval = 100000,  //100ms between updates
    .length = 8,  //8 pixels
    .index = 0,  //current index
    .style = NEO_SCROLL,  //scroll on startup
    .color = COLOR_RED,  //red on startup
    .init = NEOPIXELS_init,
    .check = NEOPIXELS_check
};