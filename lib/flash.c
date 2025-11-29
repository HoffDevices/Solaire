/*
* flash.c
* Contains flash and other utility functions
*/



/*
* flash setup
*/
#define PRESETS_SIZE (FLASH_SECTOR_SIZE)  //4096 should be enough for the preset
#define USER_FLASH_OFFSET (PICO_FLASH_SIZE_BYTES - FLASH_BLOCK_SIZE - PRESETS_SIZE)  //place at end of flash, but not in last block (On Pico 2 / RP2350 there is a boot ROM erratum (E10) where the UF2 bootloader writes a dummy block into the last 64kB of flash every time you load a UF2.)

const char *USER_FLASH = (const char *) (XIP_BASE + USER_FLASH_OFFSET);  //handy structure to read flash directly


/*
* Factory reset, to be called using flash_safe_execute, since we're not disabling interrupts or halting core 1 here
*/
void erase_USR_PST(void *arg) {
    flash_range_erase(USER_FLASH_OFFSET, PRESETS_SIZE);  // Erase flash range
}


/*
* Write USR_PST to flash, to be called using flash_safe_execute, since we're not disabling interrupts or halting core 1 here
*/
void write_USR_PST(void *arg) {
    uint8_t buffer[PRESETS_SIZE] = {0};  // Zero out the buffer - the write size is a full sector (4096 bytes)
    memcpy(buffer, &USR_PST, sizeof(PRESET));  // Copy preset data
    flash_range_erase(USER_FLASH_OFFSET, PRESETS_SIZE);  // Erase flash range
    flash_range_program(USER_FLASH_OFFSET, buffer, PRESETS_SIZE);  // Write the flash
}


/*
* Read USR_PST from flash
* Check version before trying to shoehorn into a different PRESET struct
*/
void read_USR_PST() {
    drawString(LCD_WIDTH/2, LCD_HEIGHT/2+100, "hoffdevices.com", &Font20x12, COLOR_GREY);  //website
    drawString(LCD_WIDTH/2, LCD_HEIGHT/2+60, SYSTEM_VERSION, &Font20x12, COLOR_GREY);  //system version (not same as preset_version)
    if (USER_FLASH[0] == 0xFF) {  //uninitialized flash
        drawString(LCD_WIDTH/2, LCD_HEIGHT/2-60, "Using factory preset", &Font20x12, COLOR_RED);  //use factory preset
    }
    else {
        char version[12];
        memcpy(version, (void *)USER_FLASH, 12);  //get saved preset_version
        if (memcmp(version, PRESET_VERSION, 11) == 0) {  //check version before reading
            memcpy(&USR_PST, (void *)USER_FLASH, sizeof(PRESET));  //read the flash into the USR_PST structure
            drawString(LCD_WIDTH/2, LCD_HEIGHT/2-60, "Using saved preset", &Font20x12, COLOR_RED);  //use saved preset
        }
        else {
            drawString(LCD_WIDTH/2, LCD_HEIGHT/2-60, "Incompatible saved preset", &Font20x12, COLOR_RED);  //show saved version in red - not good
        }
    }
}


