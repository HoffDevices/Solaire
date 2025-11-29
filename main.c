/*
* main.c
* Contains core0 and core1 main routines
* Contains all includes in specific order
*/


//Pico SDK
#include <stdlib.h>
#include <pico/stdlib.h>
#include <pico/bootrom.h>
#include <pico/multicore.h>
#include <pico/cyw43_arch.h>
#include <hardware/flash.h>
#include <hardware/spi.h>
#include <hardware/adc.h>
#include <hardware/pio.h>
#include <hardware/watchdog.h>
#include <bsp/board.h>
#include <tusb.h>
#include <btstack.h>

//Generated in CMakeLists
#include "ws2812.pio.h"
#include "midi_ble.h"

//Solaire - we're not using much in the way of header declarations, so the order of the includes are important
#include "main.h"
#include "lib/LCD_Driver.c"
#include "lib/LCD_Touch.c"
#include "lib/font20x12.c"
#include "lib/font30x17.c"
#include "lib/font46x27.c"
#include "lib/font68x39.c"
#include "lib/font120x69.c"
#include "lib/draw.c"
#include "lib/usb_descriptors.c"
#include "lib/midi_fifo.c"
#include "lib/midi_usb.c"
#include "lib/midi_ble.c"
#include "lib//ws2812.c"
#include "lib/flash.c"
#include "lib/input.c"
#include "lib/button.c"
#include "lib/button_ct.c"
#include "lib/button_sb.c"
#include "lib/button_tb.c"
#include "lib/button_cb.c"
#include "lib/button_kb.c"
#include "lib/button_eb.c"
#include "lib/button_hb.c"
#include "lib/button_mb.c"
#include "lib/screen.c"
#include "lib/preset_looper.c"


/*
* Main - core 1
* USB and BLE operations
*/
void main_core1() {
    flash_safe_execute_core_init();  //required for flash_safe_execute
    MIDI_USB.init();
    MIDI_BLE.init();
    
    while (true) {
        MIDI_USB.recv();
        MIDI_BLE.recv();
    }
}


/*
* Main - core 0
* All touch screen routines & physical hardware interactions
*/
int main(void) {
    flash_safe_execute_core_init();  //required for flash_safe_execute
    flash_get_unique_id(PICO_ID);  // Retrieves 8-byte unique ID
    stdio_init_all();  //generic pico init
    NEOPIXELS.init();  //setup PIO state machine
    initScreen();  //LCD touch screen init (turn backlight off)
    drawLogo();  //show the logo while we do housekeeping (turn backlight on)
    read_USR_PST(); //load USER_FLASH and set up the preset - needs to happen before USB & BLE that uses the saved preset name
    multicore_launch_core1(main_core1);  //core1 handles all USB & BLE operations
    busy_wait_ms(2000);  //keep showing logo and messages
    INPUT_PHY.init();  //init adc and gpio for physical switch
    INPUT_TCH.init();  //init touch "switch" - the touchscreen works on core 0
    SCREEN = ACT_PST_SCR;  //active preset screen

    while (true) {
        SCREEN();  //only one screen at a time to save stack space
    }
}
