/*
* button_kb.c
* Contains keyboard button stuff
*/


#define DEFINE_EDT_KB_BTN(letter, w, x, y)                                                                      \
                                                                                                                \
    static BUTTON EDT_KB##letter##_BTN;                                                                         \
                                                                                                                \
    void EDT_KB##letter##_BTN_ini() {                                                                           \
        if      (strcmp(#letter, "s") == 0) drawButtonLabel(&EDT_KB##letter##_BTN, "___", COLOR_WHITE);         \
        else if (strcmp(#letter, "b") == 0) drawButtonLabel(&EDT_KB##letter##_BTN, "<",   COLOR_WHITE);         \
        else drawButtonLabel(&EDT_KB##letter##_BTN, #letter, COLOR_WHITE);                                      \
        drawButtonFrame(&EDT_KB##letter##_BTN, COLOR_BLACK);                                                    \
    }                                                                                                           \
                                                                                                                \
    void EDT_KB##letter##_BTN_chk() {                                                                           \
        handleTouchingEvents(&EDT_KB##letter##_BTN, -1);                                                        \
    }                                                                                                           \
                                                                                                                \
    void EDT_KB##letter##_BTN_PRS() {                                                                           \
        if      (EDITOR.LB == 0) editButtonLabel(&EDT_CT0_BTN, USR_PST.CT[0].LBL_TXT, #letter,  8);             \
        else if (EDITOR.LB == 1) editButtonLabel(&EDT_CT1_BTN, USR_PST.CT[1].LBL_TXT, #letter, 18);             \
        else if (EDITOR.LB == 2) editButtonLabel(&EDT_CT2_BTN, USR_PST.CT[2].LBL_TXT, #letter, 18);             \
        else if (EDITOR.LB == 3) editButtonLabel(&EDT_CT3_BTN, USR_PST.CT[3].LBL_TXT, #letter, 18);             \
        else if (EDITOR.LB == 4) editButtonLabel(&EDT_CT4_BTN, USR_PST.CT[4].LBL_TXT, #letter, 18);             \
        drawButtonFrame(&EDT_KB##letter##_BTN, COLOR_WHITE);                                                    \
    }                                                                                                           \
                                                                                                                \
    void EDT_KB##letter##_BTN_RLS() {                                                                           \
        drawButtonFrame(&EDT_KB##letter##_BTN, COLOR_BLACK);                                                    \
    }                                                                                                           \
                                                                                                                \
    static BUTTON EDT_KB##letter##_BTN = (BUTTON) {                                                             \
        .top = y,                                                                                               \
        .left = x,                                                                                              \
        .width = w,                                                                                             \
        .height = 20,                                                                                           \
        .radius = 6,                                                                                            \
        .font = &Font20x12,                                                                                     \
        .expres = 0,                                                                                            \
        .needle = 0,                                                                                            \
        .touched = false,                                                                                       \
        .toggled = false,                                                                                       \
        .PRS = EDT_KB##letter##_BTN_PRS,                                                                        \
        .RLS = EDT_KB##letter##_BTN_RLS,                                                                        \
        .EXP = NULL,                                                                                            \
        .ini = EDT_KB##letter##_BTN_ini,                                                                        \
        .chk = EDT_KB##letter##_BTN_chk                                                                         \
    };


DEFINE_EDT_KB_BTN(0, 20,  0*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(1, 20,  1*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(2, 20,  2*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(3, 20,  3*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(4, 20,  4*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(5, 20,  5*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(6, 20,  6*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(7, 20,  7*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(8, 20,  8*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(9, 20,  9*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(s, 44, 10*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(b, 20, 12*24+5, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_KB_BTN(A, 20,  0*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(B, 20,  1*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(C, 20,  2*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(D, 20,  3*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(E, 20,  4*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(F, 20,  5*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(G, 20,  6*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(H, 20,  7*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(I, 20,  8*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(J, 20,  9*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(K, 20, 10*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(L, 20, 11*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(M, 20, 12*24+5, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_KB_BTN(N, 20,  0*20+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(O, 20,  1*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(P, 20,  2*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(Q, 20,  3*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(R, 20,  4*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(S, 20,  5*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(T, 20,  6*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(U, 20,  7*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(V, 20,  8*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(W, 20,  9*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(X, 20, 10*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(Y, 20, 11*24+5, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_KB_BTN(Z, 20, 12*24+5, LCD_HEIGHT - 22-0*24)


void EDT_KB_GRP_ini() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB == 0) {
        drawFilledRectangle(0,EDIT_HEIGHT,LCD_WIDTH,LCD_HEIGHT-EDIT_HEIGHT,COLOR_GREY);  //clear bottom area
        EDT_KB0_BTN.ini();
        EDT_KB1_BTN.ini();
        EDT_KB2_BTN.ini();
        EDT_KB3_BTN.ini();
        EDT_KB4_BTN.ini();
        EDT_KB5_BTN.ini();
        EDT_KB6_BTN.ini();
        EDT_KB7_BTN.ini();
        EDT_KB8_BTN.ini();
        EDT_KB9_BTN.ini();
        EDT_KBs_BTN.ini();
        EDT_KBb_BTN.ini();
        EDT_KBA_BTN.ini();
        EDT_KBB_BTN.ini();
        EDT_KBC_BTN.ini();
        EDT_KBD_BTN.ini();
        EDT_KBE_BTN.ini();
        EDT_KBF_BTN.ini();
        EDT_KBG_BTN.ini();
        EDT_KBH_BTN.ini();
        EDT_KBI_BTN.ini();
        EDT_KBJ_BTN.ini();
        EDT_KBK_BTN.ini();
        EDT_KBL_BTN.ini();
        EDT_KBM_BTN.ini();
        EDT_KBN_BTN.ini();
        EDT_KBO_BTN.ini();
        EDT_KBP_BTN.ini();
        EDT_KBQ_BTN.ini();
        EDT_KBR_BTN.ini();
        EDT_KBS_BTN.ini();
        EDT_KBT_BTN.ini();
        EDT_KBU_BTN.ini();
        EDT_KBV_BTN.ini();
        EDT_KBW_BTN.ini();
        EDT_KBX_BTN.ini();
        EDT_KBY_BTN.ini();
        EDT_KBZ_BTN.ini();
    }
}


void EDT_KB_GRP_chk() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB == 0) {
        EDT_KB0_BTN.chk();
        EDT_KB1_BTN.chk();
        EDT_KB2_BTN.chk();
        EDT_KB3_BTN.chk();
        EDT_KB4_BTN.chk();
        EDT_KB5_BTN.chk();
        EDT_KB6_BTN.chk();
        EDT_KB7_BTN.chk();
        EDT_KB8_BTN.chk();
        EDT_KB9_BTN.chk();
        EDT_KBs_BTN.chk();
        EDT_KBb_BTN.chk();
        EDT_KBA_BTN.chk();
        EDT_KBB_BTN.chk();
        EDT_KBC_BTN.chk();
        EDT_KBD_BTN.chk();
        EDT_KBE_BTN.chk();
        EDT_KBF_BTN.chk();
        EDT_KBG_BTN.chk();
        EDT_KBH_BTN.chk();
        EDT_KBI_BTN.chk();
        EDT_KBJ_BTN.chk();
        EDT_KBK_BTN.chk();
        EDT_KBL_BTN.chk();
        EDT_KBM_BTN.chk();
        EDT_KBN_BTN.chk();
        EDT_KBO_BTN.chk();
        EDT_KBP_BTN.chk();
        EDT_KBQ_BTN.chk();
        EDT_KBR_BTN.chk();
        EDT_KBS_BTN.chk();
        EDT_KBT_BTN.chk();
        EDT_KBU_BTN.chk();
        EDT_KBV_BTN.chk();
        EDT_KBW_BTN.chk();
        EDT_KBX_BTN.chk();
        EDT_KBY_BTN.chk();
        EDT_KBZ_BTN.chk();
    }
}


static BUTTON_GROUP EDT_KB_GRP = (BUTTON_GROUP) {
    .ini = EDT_KB_GRP_ini,
    .chk = EDT_KB_GRP_chk
};
