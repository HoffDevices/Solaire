/*
* button_tb.c
* Contains toggle button stuff
*/


static BUTTON_GROUP EDT_TB_GRP;


#define DEFINE_EDT_TB_BTN(letter, label, togpst, state, x, y)                                                               \
                                                                                                                            \
    static BUTTON EDT_TB##letter##_BTN;                                                                                     \
                                                                                                                            \
    void EDT_TB##letter##_BTN_ini() {                                                                                       \
        drawButtonLabel(&EDT_TB##letter##_BTN, #label, COLOR_WHITE);                                                        \
        if (USR_PST.CT[EDITOR.LB].togpst##_TOG == state) drawButtonFrame(&EDT_TB##letter##_BTN, COLOR_WHITE);               \
        else drawButtonFrame(&EDT_TB##letter##_BTN, COLOR_BLACK);                                                           \
    }                                                                                                                       \
                                                                                                                            \
    void EDT_TB##letter##_BTN_chk() {                                                                                       \
        handleTouchingEvents(&EDT_TB##letter##_BTN);                                                                        \
    }                                                                                                                       \
                                                                                                                            \
    void EDT_TB##letter##_BTN_PRS() {                                                                                       \
        USR_PST.CT[EDITOR.LB].togpst##_TOG = state;                                                                         \
        EDT_TB_GRP.ini();                                                                                                   \
        EDT_CT_GRP.ini();                                                                                                   \
    }                                                                                                                       \
                                                                                                                            \
    static BUTTON EDT_TB##letter##_BTN = (BUTTON) {                                                                         \
        .top = y,                                                                                                           \
        .left = x,                                                                                                          \
        .width = 140,                                                                                                       \
        .height = 20,                                                                                                       \
        .radius = 6,                                                                                                        \
        .font = &Font20x12,                                                                                                 \
        .expres = 0,                                                                                                        \
        .needle = 0,                                                                                                        \
        .touched = false,                                                                                                   \
        .toggled = false,                                                                                                   \
        .PRS = EDT_TB##letter##_BTN_PRS,                                                                                    \
        .RLS = NULL,                                                                                                        \
        .EXP = NULL,                                                                                                        \
        .ini = EDT_TB##letter##_BTN_ini,                                                                                    \
        .chk = EDT_TB##letter##_BTN_chk                                                                                     \
    };


DEFINE_EDT_TB_BTN(P, PHYSICAL,   P_T, true,  20,               LCD_HEIGHT - 22-2*24)
DEFINE_EDT_TB_BTN(T, TOUCH,      P_T, false, LCD_WIDTH-19-140, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_TB_BTN(B, BUTTON,     B_E, true,  20,               LCD_HEIGHT - 22-1*24)
DEFINE_EDT_TB_BTN(E, EXPRESSION, B_E, false, LCD_WIDTH-19-140, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_TB_BTN(L, LATCHING,   L_M, true,  20,               LCD_HEIGHT - 22-0*24)
DEFINE_EDT_TB_BTN(A, ALTERNATE,  L_M, true,  20,               LCD_HEIGHT - 22-0*24)
DEFINE_EDT_TB_BTN(M, MOMENTARY,  L_M, false, LCD_WIDTH-19-140, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_TB_BTN(F, FAST,       F_S, true,  20,               LCD_HEIGHT - 22-0*24)
DEFINE_EDT_TB_BTN(S, SLOW,       F_S, false, LCD_WIDTH-19-140, LCD_HEIGHT - 22-0*24)


void EDT_TB_GRP_ini() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB == 1) {
        drawFilledRectangle(0,EDIT_HEIGHT,LCD_WIDTH,LCD_HEIGHT-EDIT_HEIGHT,COLOR_GREY);  //clear bottom area
        EDT_TBP_BTN.ini();
        EDT_TBT_BTN.ini();
        EDT_TBB_BTN.ini();
        EDT_TBE_BTN.ini();
        if (USR_PST.CT[EDITOR.LB].B_E_TOG == true) {  //button
            if (multipleLatchesEnabled(USR_PST.CT[EDITOR.LB].P_T_TOG) == true) EDT_TBA_BTN.ini();
            else EDT_TBL_BTN.ini();
            EDT_TBM_BTN.ini();
        }
        else if (USR_PST.CT[EDITOR.LB].P_T_TOG == true) { //expression, physical
            EDT_TBF_BTN.ini();
            EDT_TBS_BTN.ini();
        }
    }
}


void EDT_TB_GRP_chk() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB == 1) {
        EDT_TBP_BTN.chk();
        EDT_TBT_BTN.chk();
        EDT_TBB_BTN.chk();
        EDT_TBE_BTN.chk();
        if (USR_PST.CT[EDITOR.LB].B_E_TOG == true) {  //button
            if (multipleLatchesEnabled(USR_PST.CT[EDITOR.LB].P_T_TOG) == true) EDT_TBA_BTN.chk();
            else EDT_TBL_BTN.chk();
            EDT_TBM_BTN.chk();
        }
        else if (USR_PST.CT[EDITOR.LB].P_T_TOG == true) { //expression, physical
            EDT_TBF_BTN.chk();
            EDT_TBS_BTN.chk();
        }
    }
}


static BUTTON_GROUP EDT_TB_GRP = (BUTTON_GROUP) {
    .ini = EDT_TB_GRP_ini,
    .chk = EDT_TB_GRP_chk
};
