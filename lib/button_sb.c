/*
* button_sb.c
* Contains system button stuff
*/

static BUTTON_GROUP EDT_SB_GRP;
static BUTTON_GROUP ACT_SB_GRP;

#define DEFINE_SB_BTN(prefix, letter, x, y, w, h, r)                                                            \
                                                                                                                \
    static BUTTON prefix##_SB##letter##_BTN;                                                                    \
                                                                                                                \
    void prefix##_SB##letter##_BTN_ini() {                                                                      \
        drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_BLACK);                                               \
        if      (strcmp(#letter, "S") == 0) {                                                                   \
            drawButtonLabel(&prefix##_SB##letter##_BTN, "SAVE", COLOR_WHITE);                                   \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_BLACK);                                           \
        }                                                                                                       \
        else if (strcmp(#letter, "X") == 0) {                                                                   \
            drawButtonLabel(&prefix##_SB##letter##_BTN, "EXIT", COLOR_WHITE);                                   \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_BLACK);                                           \
        }                                                                                                       \
        else if (strcmp(#letter, "R") == 0) {                                                                   \
            drawButtonLabel(&prefix##_SB##letter##_BTN, "RESET", COLOR_WHITE);                                  \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_BLACK);                                           \
        }                                                                                                       \
        else if (strcmp(#letter, "F") == 0) {                                                                   \
            drawButtonLabel(&prefix##_SB##letter##_BTN, "FLASH", COLOR_WHITE);                                  \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_BLACK);                                           \
        }                                                                                                       \
        else if (strcmp(#letter, "E") == 0) {                                                                   \
            drawButtonLabel(&prefix##_SB##letter##_BTN, "", COLOR_WHITE);                                       \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_BLACK);                                           \
        }                                                                                                       \
    }                                                                                                           \
                                                                                                                \
    void prefix##_SB##letter##_BTN_chk() {                                                                      \
        handleTouchingEvents(&prefix##_SB##letter##_BTN);                                                       \
    }                                                                                                           \
                                                                                                                \
    void prefix##_SB##letter##_BTN_PRS() {                                                                      \
        if      (strcmp(#letter, "S") == 0) {                                                                   \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_WHITE);                                           \
            int rc = flash_safe_execute(write_USR_PST, NULL, 1000);                                             \
            if (rc != PICO_OK) drawInfo("Error",1000);                                                          \
            busy_wait_ms(500);                                                                                  \
            watchdog_reboot(0, 0, 1);                                                                           \
            busy_wait_ms(500);                                                                                  \
        }                                                                                                       \
        else if (strcmp(#letter, "X") == 0) {                                                                   \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_WHITE);                                           \
            busy_wait_ms(500);                                                                                  \
            SCREEN = ACT_PST_SCR;                                                                               \
        }                                                                                                       \
        else if (strcmp(#letter, "R") == 0) {                                                                   \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_WHITE);                                           \
            int rc = flash_safe_execute(erase_USR_PST, NULL, 1000);                                             \
            if (rc != PICO_OK) drawInfo("Error",1000);                                                          \
            busy_wait_ms(500);                                                                                  \
            watchdog_reboot(0, 0, 1);                                                                           \
            busy_wait_ms(500);                                                                                  \
        }                                                                                                       \
        else if (strcmp(#letter, "F") == 0) {                                                                   \
            drawButtonFrame(&prefix##_SB##letter##_BTN, COLOR_WHITE);                                           \
            busy_wait_ms(500);                                                                                  \
            reset_usb_boot(0, 0);                                                                               \
        }                                                                                                       \
        else if (strcmp(#letter, "E") == 0) {                                                                   \
            SCREEN = EDT_PST_SCR;                                                                               \
        }                                                                                                       \
    }                                                                                                           \
                                                                                                                \
    static BUTTON prefix##_SB##letter##_BTN = (BUTTON) {                                                        \
        .top = y,                                                                                               \
        .left = x,                                                                                              \
        .width = w,                                                                                             \
        .height = h,                                                                                            \
        .radius = r,                                                                                            \
        .font = &Font20x12,                                                                                     \
        .expres = 0,                                                                                            \
        .needle = 0,                                                                                            \
        .touched = false,                                                                                       \
        .toggled = false,                                                                                       \
        .PRS = prefix##_SB##letter##_BTN_PRS,                                                                   \
        .RLS = NULL,                                                                                            \
        .EXP = NULL,                                                                                            \
        .ini = prefix##_SB##letter##_BTN_ini,                                                                   \
        .chk = prefix##_SB##letter##_BTN_chk                                                                    \
    };

    
DEFINE_SB_BTN(EDT, S,  12, EDIT_HEIGHT + 12, 90, 20, 6)
DEFINE_SB_BTN(EDT, X, 122, EDIT_HEIGHT + 12, 90, 20, 6)
DEFINE_SB_BTN(EDT, R,  12, LCD_HEIGHT  - 32, 90, 20, 6)
DEFINE_SB_BTN(EDT, F, 122, LCD_HEIGHT  - 32, 90, 20, 6)

DEFINE_SB_BTN(ACT, E,   0, 0, 20, 20, 0)


void EDT_SB_GRP_ini() {
    if (EDITOR.LB == -1) {
        drawFilledRectangle(0,EDIT_HEIGHT,LCD_WIDTH,LCD_HEIGHT-EDIT_HEIGHT,COLOR_GREY);  //clear bottom area
        EDT_SBS_BTN.ini();
        EDT_SBX_BTN.ini();
        EDT_SBR_BTN.ini();
        EDT_SBF_BTN.ini();

        //connection warnings
        if (MIDI_BLE.currStatus == MIDI_CONN) drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 24, "BLE", &Font20x12, COLOR_GREEN);  //all good
        else if (midiEnabledBLE() == true)    drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 24, "BLE", &Font20x12, COLOR_RED);  //BLE enabled somewhere, alert user
        else                                  drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 24, "BLE", &Font20x12, COLOR_BLACK);  //no BLE required, no alert

        if (MIDI_USB.currStatus == MIDI_CONN) drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 55, "USB", &Font20x12, COLOR_GREEN);  //all good
        else if (midiEnabledUSB() == true)    drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 55, "USB", &Font20x12, COLOR_RED);  //USB enabled somewhere, alert user
        else                                  drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 55, "USB", &Font20x12, COLOR_BLACK);  //no USB required, no alert

        if ((midiEnabledUSB() == true && MIDI_USB.currStatus != MIDI_CONN) ||
            (midiEnabledBLE() == true && MIDI_BLE.currStatus != MIDI_CONN)) NEOPIXELS.style = NEO_SCROLL;
        else NEOPIXELS.style = NEO_SOLID;
    }
}


void EDT_SB_GRP_chk() {
    if (EDITOR.LB == -1) {
        EDT_SBS_BTN.chk();
        EDT_SBX_BTN.chk();
        EDT_SBR_BTN.chk();
        EDT_SBF_BTN.chk();

        //connection warnings
        if (MIDI_USB.currStatus != MIDI_USB.prevStatus || MIDI_BLE.currStatus != MIDI_BLE.prevStatus) {
            drawFilledRectangle(EDIT_WIDTH,EDIT_HEIGHT,LCD_WIDTH-EDIT_WIDTH,LCD_HEIGHT-EDIT_HEIGHT,COLOR_GREY);  //clear bottom right area

            if (MIDI_BLE.currStatus == MIDI_CONN) drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 24, "BLE", &Font20x12, COLOR_GREEN);  //all good
            else if (midiEnabledBLE() == true)    drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 24, "BLE", &Font20x12, COLOR_RED);  //BLE enabled somewhere, alert user
            else                                  drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 24, "BLE", &Font20x12, COLOR_BLACK);  //no BLE required, no alert
    
            if (MIDI_USB.currStatus == MIDI_CONN) drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 55, "USB", &Font20x12, COLOR_GREEN);  //all good
            else if (midiEnabledUSB() == true)    drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 55, "USB", &Font20x12, COLOR_RED);  //USB enabled somewhere, alert user
            else                                  drawString(EDIT_WIDTH + (LCD_WIDTH-EDIT_WIDTH)/2, EDIT_HEIGHT + 55, "USB", &Font20x12, COLOR_BLACK);  //no USB required, no alert
    
            if ((midiEnabledUSB() == true && MIDI_USB.currStatus != MIDI_CONN) ||
                (midiEnabledBLE() == true && MIDI_BLE.currStatus != MIDI_CONN)) NEOPIXELS.style = NEO_SCROLL;
            else NEOPIXELS.style = NEO_SOLID;

            MIDI_USB.prevStatus = MIDI_USB.currStatus;
            MIDI_BLE.prevStatus = MIDI_BLE.currStatus;
        }
    }
}


static BUTTON_GROUP EDT_SB_GRP = (BUTTON_GROUP) {
    .ini = EDT_SB_GRP_ini,
    .chk = EDT_SB_GRP_chk
};


/*
* These connection monitoring functions for the ACT preset are kept here for consistency reasons more than anything else.
*/
void ACT_SB_GRP_ini() {
    ACT_SBE_BTN.ini();

    //connection warnings
    if ((midiEnabledUSB() == true && MIDI_USB.currStatus != MIDI_CONN) ||
        (midiEnabledBLE() == true && MIDI_BLE.currStatus != MIDI_CONN)) NEOPIXELS.style = NEO_SCROLL;
        else NEOPIXELS.style = NEO_SOLID;
}


void ACT_SB_GRP_chk() {
    ACT_SBE_BTN.chk();

    //connection warnings
    if (MIDI_USB.currStatus != MIDI_USB.prevStatus || MIDI_BLE.currStatus != MIDI_BLE.prevStatus) {
        if ((midiEnabledUSB() == true && MIDI_USB.currStatus != MIDI_CONN) ||
            (midiEnabledBLE() == true && MIDI_BLE.currStatus != MIDI_CONN)) NEOPIXELS.style = NEO_SCROLL;
        else NEOPIXELS.style = NEO_SOLID;

        MIDI_USB.prevStatus = MIDI_USB.currStatus;
        MIDI_BLE.prevStatus = MIDI_BLE.currStatus;
    }  
}


static BUTTON_GROUP ACT_SB_GRP = (BUTTON_GROUP) {
    .ini = ACT_SB_GRP_ini,
    .chk = ACT_SB_GRP_chk
};
