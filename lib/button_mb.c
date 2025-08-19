/*
* button_rb.c
* Contains menu button stuff
*/


#define DEFINE_EDT_LB_BTN(btnnum, y)                                                    \
                                                                                        \
    static BUTTON EDT_LB##btnnum##_BTN;                                                 \
                                                                                        \
    void EDT_LB##btnnum##_BTN_ini() {                                                   \
        drawButtonLabel(&EDT_LB##btnnum##_BTN, "+", COLOR_WHITE);                       \
        if (btnnum == EDITOR.LB) {                                                      \
            lineFromControlToButton(&EDT_LB##btnnum##_BTN);                             \
            drawButtonFrame(&EDT_LB##btnnum##_BTN, COLOR_WHITE);                        \
        }                                                                               \
        else drawButtonFrame(&EDT_LB##btnnum##_BTN, COLOR_BLACK);                       \
    }                                                                                   \
                                                                                        \
    void EDT_LB##btnnum##_BTN_chk() {                                                   \
        handleTouchingEvents(&EDT_LB##btnnum##_BTN);                                    \
    }                                                                                   \
                                                                                        \
    void EDT_LB##btnnum##_BTN_PRS() {                                                   \
        if (btnnum == EDITOR.LB) {                                                      \
            EDITOR.LB = -1;                                                             \
            EDITOR.RB = -1;                                                             \
            EDITOR.HB = -1;                                                             \
            EDT_MB_GRP.ini();                                                           \
            EDT_SB_GRP.ini();                                                           \
        }                                                                               \
        else {                                                                          \
            EDITOR.LB = btnnum;                                                         \
            if (EDITOR.RB == -1) EDITOR.RB = 0;                                         \
            EDITOR.HB = -1;                                                             \
            EDT_MB_GRP.ini();                                                           \
            if      (EDITOR.RB == 0) EDT_KB_GRP.ini();                                  \
            else if (EDITOR.RB == 1) EDT_TB_GRP.ini();                                  \
            else if (EDITOR.RB >= 2) {                                                  \
                EDT_EB_GRP.ini();                                                       \
                EDT_CB_GRP.ini();                                                       \
            }                                                                           \
        }                                                                               \
    }                                                                                   \
                                                                                        \
    static BUTTON EDT_LB##btnnum##_BTN = (BUTTON) {                                     \
        .top = y,                                                                       \
        .left = EDIT_WIDTH + 15,                                                        \
        .width = 20,                                                                    \
        .height = 20,                                                                   \
        .radius = 6,                                                                    \
        .font = &Font20x12,                                                             \
        .expres = 0,                                                                    \
        .needle = 0,                                                                    \
        .touched = false,                                                               \
        .toggled = false,                                                               \
        .PRS = EDT_LB##btnnum##_BTN_PRS,                                                \
        .RLS = NULL,                                                                    \
        .EXP = NULL,                                                                    \
        .ini = EDT_LB##btnnum##_BTN_ini,                                                \
        .chk = EDT_LB##btnnum##_BTN_chk                                                 \
    };


DEFINE_EDT_LB_BTN(0, 7)
DEFINE_EDT_LB_BTN(1, 11+1*32)
DEFINE_EDT_LB_BTN(2, 11+2*32)
DEFINE_EDT_LB_BTN(3, 11+3*32)
DEFINE_EDT_LB_BTN(4, 11+4*32)




#define DEFINE_EDT_RB_BTN(btnnum, y)                                                                    \
                                                                                                        \
    static BUTTON EDT_RB##btnnum##_BTN;                                                                 \
                                                                                                        \
    void EDT_RB##btnnum##_BTN_ini() {                                                                   \
        if      (btnnum == 0) drawButtonLabel(&EDT_RB##btnnum##_BTN, "|", COLOR_WHITE);                 \
        else if (btnnum == 1) drawButtonLabel(&EDT_RB##btnnum##_BTN, "%", COLOR_WHITE);                 \
        else if (btnnum == 2) drawButtonLabel(&EDT_RB##btnnum##_BTN, "^", COLOR_WHITE);                 \
        else if (btnnum == 3) drawButtonLabel(&EDT_RB##btnnum##_BTN, "`", COLOR_WHITE);                 \
        else if (btnnum == 4) drawButtonLabel(&EDT_RB##btnnum##_BTN, "~", COLOR_WHITE);                 \
        drawButtonFrame(&EDT_RB##btnnum##_BTN, COLOR_BLACK);                                            \
        if (btnnum == EDITOR.RB) {                                                                      \
            if      (EDITOR.LB == 0) lineFromButtonToButton(&EDT_LB0_BTN, &EDT_RB##btnnum##_BTN);       \
            else if (EDITOR.LB == 1) lineFromButtonToButton(&EDT_LB1_BTN, &EDT_RB##btnnum##_BTN);       \
            else if (EDITOR.LB == 2) lineFromButtonToButton(&EDT_LB2_BTN, &EDT_RB##btnnum##_BTN);       \
            else if (EDITOR.LB == 3) lineFromButtonToButton(&EDT_LB3_BTN, &EDT_RB##btnnum##_BTN);       \
            else if (EDITOR.LB == 4) lineFromButtonToButton(&EDT_LB4_BTN, &EDT_RB##btnnum##_BTN);       \
            drawButtonFrame(&EDT_RB##btnnum##_BTN, COLOR_WHITE);                                        \
        }                                                                                               \
    }                                                                                                   \
                                                                                                        \
    void EDT_RB##btnnum##_BTN_chk() {                                                                   \
        handleTouchingEvents(&EDT_RB##btnnum##_BTN);                                                    \
    }                                                                                                   \
                                                                                                        \
    void EDT_RB##btnnum##_BTN_PRS() {                                                                   \
        EDITOR.RB = btnnum;                                                                             \
        EDITOR.HB = -1;                                                                                 \
        if      (EDITOR.RB == 0) EDT_KB_GRP.ini();                                                      \
        else if (EDITOR.RB == 1) EDT_TB_GRP.ini();                                                      \
        else if (EDITOR.RB >= 2) {                                                                      \
            EDT_EB_GRP.ini();                                                                           \
            EDT_CB_GRP.ini();                                                                           \
        }                                                                                               \
        EDT_MB_GRP.ini();                                                                               \
    }                                                                                                   \
                                                                                                        \
    static BUTTON EDT_RB##btnnum##_BTN = (BUTTON) {                                                     \
        .top = y,                                                                                       \
        .left = LCD_WIDTH - 36,                                                                         \
        .width = 20,                                                                                    \
        .height = 20,                                                                                   \
        .radius = 6,                                                                                    \
        .font = &Font20x12,                                                                             \
        .expres = 0,                                                                                    \
        .needle = 0,                                                                                    \
        .touched = false,                                                                               \
        .toggled = false,                                                                               \
        .PRS = EDT_RB##btnnum##_BTN_PRS,                                                                \
        .RLS = NULL,                                                                                    \
        .EXP = NULL,                                                                                    \
        .ini = EDT_RB##btnnum##_BTN_ini,                                                                \
        .chk = EDT_RB##btnnum##_BTN_chk                                                                 \
    };


DEFINE_EDT_RB_BTN(0, 7)
DEFINE_EDT_RB_BTN(1, 11+1*32)
DEFINE_EDT_RB_BTN(2, 11+2*32)
DEFINE_EDT_RB_BTN(3, 11+3*32)
DEFINE_EDT_RB_BTN(4, 11+4*32)


void EDT_MB_GRP_ini() {
    drawFilledRectangle(EDIT_WIDTH,0,LCD_WIDTH-EDIT_WIDTH,EDIT_HEIGHT,COLOR_GREY);  //clear button area
    EDT_LB0_BTN.ini();
    EDT_LB1_BTN.ini();
    EDT_LB2_BTN.ini();
    EDT_LB3_BTN.ini();
    EDT_LB4_BTN.ini();
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4) {
        EDT_RB0_BTN.ini();
        EDT_RB1_BTN.ini();
        EDT_RB2_BTN.ini();
        EDT_RB3_BTN.ini();
        EDT_RB4_BTN.ini();
    }
}


void EDT_MB_GRP_chk() {
    EDT_LB0_BTN.chk();
    EDT_LB1_BTN.chk();
    EDT_LB2_BTN.chk();
    EDT_LB3_BTN.chk();
    EDT_LB4_BTN.chk();
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4) {
        EDT_RB0_BTN.chk();
        EDT_RB1_BTN.chk();
        EDT_RB2_BTN.chk();
        EDT_RB3_BTN.chk();
        EDT_RB4_BTN.chk();
    }
}


static BUTTON_GROUP EDT_MB_GRP = (BUTTON_GROUP) {
    .ini = EDT_MB_GRP_ini,
    .chk = EDT_MB_GRP_chk
};
