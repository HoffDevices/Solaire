/*
* button_hm.c
* Contains hex button stuff
*/


static BUTTON_GROUP EDT_EB_GRP;
static BUTTON_GROUP EDT_HB_GRP;


#define DEFINE_EDT_EB_BTN(letter, w, x, y)                                                                                      \
                                                                                                                                \
    static BUTTON EDT_EB##letter##_BTN;                                                                                         \
                                                                                                                                \
    void EDT_EB##letter##_BTN_ini() {                                                                                           \
        char nibble[2];                                                                                                         \
        if      (strcmp(#letter, "U") == 0) {                                                                                   \
            drawButtonLabel(&EDT_EB##letter##_BTN, "USB", COLOR_WHITE);                                                         \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].USB == true) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);         \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "B") == 0) {                                                                                   \
            drawButtonLabel(&EDT_EB##letter##_BTN, "BLE", COLOR_WHITE);                                                         \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].BLE == true) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);         \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "F") == 0) {                                                                                   \
            drawButtonLabel(&EDT_EB##letter##_BTN, "FBK", COLOR_WHITE);                                                         \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].FBK == true) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);         \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "X") == 0) {                                                                                   \
            drawButtonLabel(&EDT_EB##letter##_BTN, ":  ", COLOR_WHITE);                                                         \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN == 1) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "Y") == 0) {                                                                                   \
            drawButtonLabel(&EDT_EB##letter##_BTN, ":: ", COLOR_WHITE);                                                         \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN == 2) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "Z") == 0) {                                                                                   \
            drawButtonLabel(&EDT_EB##letter##_BTN, ":::", COLOR_WHITE);                                                         \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN == 3) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "0") == 0) {                                                                                   \
            sprintf(nibble, "%X", ((USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[0] >> 4) & 0x0F));                                \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 1) drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_WHITE);    \
            else drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_BLACK);                                                   \
            if (EDITOR.HB == 0) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);                                            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "1") == 0) {                                                                                   \
            sprintf(nibble, "%X", ((USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[0] >> 0) & 0x0F));                                \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 1) drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_WHITE);    \
            else drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_BLACK);                                                   \
            if (EDITOR.HB == 1) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);                                            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "2") == 0) {                                                                                   \
            sprintf(nibble, "%X", ((USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[1] >> 4) & 0x0F));                                \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 2) drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_WHITE);    \
            else drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_BLACK);                                                   \
            if (EDITOR.HB == 2) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);                                            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "3") == 0) {                                                                                   \
            sprintf(nibble, "%X", ((USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[1] >> 0) & 0x0F));                                \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 2) drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_WHITE);    \
            else drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_BLACK);                                                   \
            if (EDITOR.HB == 3) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);                                            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "4") == 0) {                                                                                   \
            sprintf(nibble, "%X", ((USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[2] >> 4) & 0x0F));                                \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 3) drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_WHITE);    \
            else drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_BLACK);                                                   \
            if (EDITOR.HB == 4) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);                                            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
        else if (strcmp(#letter, "5") == 0) {                                                                                   \
            sprintf(nibble, "%X", ((USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].MSG[2] >> 0) & 0x0F));                                \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 3) drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_WHITE);    \
            else drawButtonLabel(&EDT_EB##letter##_BTN, nibble, COLOR_BLACK);                                                   \
            if (EDITOR.HB == 5) drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_WHITE);                                            \
            else drawButtonFrame(&EDT_EB##letter##_BTN, COLOR_BLACK);                                                           \
        }                                                                                                                       \
    }                                                                                                                           \
                                                                                                                                \
    void EDT_EB##letter##_BTN_chk() {                                                                                           \
        handleTouchingEvents(&EDT_EB##letter##_BTN, -1);                                                                        \
    }                                                                                                                           \
                                                                                                                                \
    void EDT_EB##letter##_BTN_PRS() {                                                                                           \
        if      (strcmp(#letter, "U") == 0) {                                                                                   \
            USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].USB = !USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].USB;                             \
            EDITOR.HB = -1;                                                                                                     \
        }                                                                                                                       \
        else if (strcmp(#letter, "B") == 0) {                                                                                   \
            USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].BLE = !USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].BLE;                             \
            EDITOR.HB = -1;                                                                                                     \
        }                                                                                                                       \
        else if (strcmp(#letter, "F") == 0) {                                                                                   \
            USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].FBK = !USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].FBK;                             \
            EDITOR.HB = -1;                                                                                                     \
        }                                                                                                                       \
        else if (strcmp(#letter, "X") == 0) {                                                                                   \
            USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN = 1;                                                                      \
            EDITOR.HB = -1;                                                                                                     \
        }                                                                                                                       \
        else if (strcmp(#letter, "Y") == 0) {                                                                                   \
            USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN = 2;                                                                      \
            EDITOR.HB = -1;                                                                                                     \
        }                                                                                                                       \
        else if (strcmp(#letter, "Z") == 0) {                                                                                   \
            USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN = 3;                                                                      \
            EDITOR.HB = -1;                                                                                                     \
        }                                                                                                                       \
        else if (strcmp(#letter, "0") == 0) {                                                                                   \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 1) {                                                               \
                if (EDITOR.HB == 0) EDITOR.HB = -1;                                                                             \
                else EDITOR.HB = 0;                                                                                             \
            }                                                                                                                   \
        }                                                                                                                       \
        else if (strcmp(#letter, "1") == 0) {                                                                                   \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 1) {                                                               \
                if (EDITOR.HB == 1) EDITOR.HB = -1;                                                                             \
                else EDITOR.HB = 1;                                                                                             \
            }                                                                                                                   \
        }                                                                                                                       \
        else if (strcmp(#letter, "2") == 0) {                                                                                   \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 2) {                                                               \
                if (EDITOR.HB == 2) EDITOR.HB = -1;                                                                             \
                else EDITOR.HB = 2;                                                                                             \
            }                                                                                                                   \
        }                                                                                                                       \
        else if (strcmp(#letter, "3") == 0) {                                                                                   \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 2) {                                                               \
                if (EDITOR.HB == 3) EDITOR.HB = -1;                                                                             \
                else EDITOR.HB = 3;                                                                                             \
            }                                                                                                                   \
        }                                                                                                                       \
        else if (strcmp(#letter, "4") == 0) {                                                                                   \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 3) {                                                               \
                if (EDITOR.HB == 4) EDITOR.HB = -1;                                                                             \
                else EDITOR.HB = 4;                                                                                             \
            }                                                                                                                   \
        }                                                                                                                       \
        else if (strcmp(#letter, "5") == 0) {                                                                                   \
            if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].LEN >= 3) {                                                               \
                if (EDITOR.HB == 5) EDITOR.HB = -1;                                                                             \
                else EDITOR.HB = 5;                                                                                             \
            }                                                                                                                   \
        }                                                                                                                       \
        EDT_EB_GRP.ini();                                                                                                       \
        EDT_HB_GRP.ini();                                                                                                       \
        EDT_CB_GRP.ini();                                                                                                       \
    }                                                                                                                           \
                                                                                                                                \
                                                                                                                                \
    static BUTTON EDT_EB##letter##_BTN = (BUTTON) {                                                                             \
        .top = y,                                                                                                               \
        .left = x,                                                                                                              \
        .width = w,                                                                                                             \
        .height = 20,                                                                                                           \
        .radius = 6,                                                                                                            \
        .font = &Font20x12,                                                                                                     \
        .expres = 0,                                                                                                            \
        .needle = 0,                                                                                                            \
        .touched = false,                                                                                                       \
        .toggled = false,                                                                                                       \
        .PRS = EDT_EB##letter##_BTN_PRS,                                                                                        \
        .RLS = NULL,                                                                                                            \
        .EXP = NULL,                                                                                                            \
        .ini = EDT_EB##letter##_BTN_ini,                                                                                        \
        .chk = EDT_EB##letter##_BTN_chk                                                                                         \
    };


DEFINE_EDT_EB_BTN(0, 20,  LCD_WIDTH-3*48+ 0, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_EB_BTN(1, 20,  LCD_WIDTH-3*48+22, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_EB_BTN(2, 20,  LCD_WIDTH-2*48+ 0, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_EB_BTN(3, 20,  LCD_WIDTH-2*48+22, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_EB_BTN(4, 20,  LCD_WIDTH-1*48+ 0, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_EB_BTN(5, 20,  LCD_WIDTH-1*48+22, LCD_HEIGHT - 22-0*24)

DEFINE_EDT_EB_BTN(U, 44,  LCD_WIDTH-3*48+ 0, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_EB_BTN(B, 44,  LCD_WIDTH-2*48- 1, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_EB_BTN(F, 44,  LCD_WIDTH-1*48- 2, LCD_HEIGHT - 22-2*24)

DEFINE_EDT_EB_BTN(X, 44,  LCD_WIDTH-3*48+ 0, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_EB_BTN(Y, 44,  LCD_WIDTH-2*48- 1, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_EB_BTN(Z, 44,  LCD_WIDTH-1*48- 2, LCD_HEIGHT - 22-1*24)


void EDT_EB_GRP_ini() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB >= 2 && EDITOR.RB <= 4) {
        drawFilledRectangle(LCD_WIDTH-3*48,EDIT_HEIGHT,3*48,LCD_HEIGHT-EDIT_HEIGHT,COLOR_GREY);  //clear bottom right area
        EDT_EB0_BTN.ini();
        EDT_EB1_BTN.ini();
        EDT_EB2_BTN.ini();
        EDT_EB3_BTN.ini();
        EDT_EB4_BTN.ini();
        EDT_EB5_BTN.ini();

        EDT_EBU_BTN.ini();
        EDT_EBB_BTN.ini();
        EDT_EBF_BTN.ini();

        EDT_EBX_BTN.ini();
        EDT_EBY_BTN.ini();
        EDT_EBZ_BTN.ini();
    }
}


void EDT_EB_GRP_chk() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB >= 2 && EDITOR.RB <= 4) {
        EDT_EB0_BTN.chk();
        EDT_EB1_BTN.chk();
        EDT_EB2_BTN.chk();
        EDT_EB3_BTN.chk();
        EDT_EB4_BTN.chk();
        EDT_EB5_BTN.chk();

        EDT_EBU_BTN.chk();
        EDT_EBB_BTN.chk();
        EDT_EBF_BTN.chk();

        EDT_EBX_BTN.chk();
        EDT_EBY_BTN.chk();
        EDT_EBZ_BTN.chk();
    }
}


static BUTTON_GROUP EDT_EB_GRP = (BUTTON_GROUP) {
    .ini = EDT_EB_GRP_ini,
    .chk = EDT_EB_GRP_chk
};
