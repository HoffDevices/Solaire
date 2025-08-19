/*
* button_hb.c
* Contains hex button stuff
*/


#define DEFINE_EDT_HB_BTN(letter, w, x, y)                                                                                  \
                                                                                                                            \
    static BUTTON EDT_HB##letter##_BTN;                                                                                     \
                                                                                                                            \
    void EDT_HB##letter##_BTN_ini() {                                                                                       \
        drawButtonLabel(&EDT_HB##letter##_BTN, #letter, COLOR_WHITE);                                                       \
        drawButtonFrame(&EDT_HB##letter##_BTN, COLOR_BLACK);                                                                \
    }                                                                                                                       \
                                                                                                                            \
    void EDT_HB##letter##_BTN_chk() {                                                                                       \
        handleTouchingEvents(&EDT_HB##letter##_BTN);                                                                        \
    }                                                                                                                       \
                                                                                                                            \
    void EDT_HB##letter##_BTN_PRS() {                                                                                       \
        drawButtonFrame(&EDT_HB##letter##_BTN, COLOR_WHITE);                                                                \
        if      (EDITOR.HB == 0) replaceNibble(&USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[0], #letter, true);               \
        else if (EDITOR.HB == 1) replaceNibble(&USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[0], #letter, false);              \
        else if (EDITOR.HB == 2) replaceNibble(&USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[1], #letter, true);               \
        else if (EDITOR.HB == 3) replaceNibble(&USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[1], #letter, false);              \
        else if (EDITOR.HB == 4) replaceNibble(&USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[2], #letter, true);               \
        else if (EDITOR.HB == 5) replaceNibble(&USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[2], #letter, false);              \
        EDT_EB_GRP.ini();                                                                                                   \
    }                                                                                                                       \
                                                                                                                            \
    void EDT_HB##letter##_BTN_RLS() {                                                                                       \
        drawButtonFrame(&EDT_HB##letter##_BTN, COLOR_BLACK);                                                                \
    }                                                                                                                       \
                                                                                                                            \
    static BUTTON EDT_HB##letter##_BTN = (BUTTON) {                                                                         \
        .top = y,                                                                                                           \
        .left = x,                                                                                                          \
        .width = w,                                                                                                         \
        .height = 20,                                                                                                       \
        .radius = 6,                                                                                                        \
        .font = &Font20x12,                                                                                                 \
        .expres = 0,                                                                                                        \
        .needle = 0,                                                                                                        \
        .touched = false,                                                                                                   \
        .toggled = false,                                                                                                   \
        .PRS = EDT_HB##letter##_BTN_PRS,                                                                                    \
        .RLS = EDT_HB##letter##_BTN_RLS,                                                                                    \
        .EXP = NULL,                                                                                                        \
        .ini = EDT_HB##letter##_BTN_ini,                                                                                    \
        .chk = EDT_HB##letter##_BTN_chk                                                                                     \
    };


DEFINE_EDT_HB_BTN(0, 20,  0*30+17, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_HB_BTN(1, 20,  1*30+17, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_HB_BTN(2, 20,  2*30+17, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_HB_BTN(3, 20,  3*30+17, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_HB_BTN(4, 20,  4*30+17, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_HB_BTN(5, 20,  0*30+17, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_HB_BTN(6, 20,  1*30+17, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_HB_BTN(7, 20,  2*30+17, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_HB_BTN(8, 20,  3*30+17, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_HB_BTN(9, 20,  4*30+17, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_HB_BTN(A, 20,  0*24+17, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_HB_BTN(B, 20,  1*24+17, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_HB_BTN(C, 20,  2*24+17, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_HB_BTN(D, 20,  3*24+17, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_HB_BTN(E, 20,  4*24+17, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_HB_BTN(F, 20,  5*24+17, LCD_HEIGHT - 22-0*24)


void EDT_HB_GRP_ini() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB >= 2 && EDITOR.RB <= 4 && EDITOR.HB >= 0 && EDITOR.HB <= 5) {
        drawFilledRectangle(0,EDIT_HEIGHT,LCD_WIDTH-3*48,LCD_HEIGHT-EDIT_HEIGHT,COLOR_GREY);  //clear bottom left area
        EDT_HB0_BTN.ini();
        EDT_HB1_BTN.ini();
        EDT_HB2_BTN.ini();
        EDT_HB3_BTN.ini();
        EDT_HB4_BTN.ini();
        EDT_HB5_BTN.ini();
        EDT_HB6_BTN.ini();
        EDT_HB7_BTN.ini();
        EDT_HB8_BTN.ini();
        EDT_HB9_BTN.ini();
        EDT_HBA_BTN.ini();
        EDT_HBB_BTN.ini();
        EDT_HBC_BTN.ini();
        EDT_HBD_BTN.ini();
        EDT_HBE_BTN.ini();
        EDT_HBF_BTN.ini();
    }
}


void EDT_HB_GRP_chk() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB >= 2 && EDITOR.RB <= 4 && EDITOR.HB >= 0 && EDITOR.HB <= 5) {
        EDT_HB0_BTN.chk();
        EDT_HB1_BTN.chk();
        EDT_HB2_BTN.chk();
        EDT_HB3_BTN.chk();
        EDT_HB4_BTN.chk();
        EDT_HB5_BTN.chk();
        EDT_HB6_BTN.chk();
        EDT_HB7_BTN.chk();
        EDT_HB8_BTN.chk();
        EDT_HB9_BTN.chk();
        EDT_HBA_BTN.chk();
        EDT_HBB_BTN.chk();
        EDT_HBC_BTN.chk();
        EDT_HBD_BTN.chk();
        EDT_HBE_BTN.chk();
        EDT_HBF_BTN.chk();
    }
}


static BUTTON_GROUP EDT_HB_GRP = (BUTTON_GROUP) {
    .ini = EDT_HB_GRP_ini,
    .chk = EDT_HB_GRP_chk
};
