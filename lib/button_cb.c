/*
* button_cb.c
* Contains color button stuff
*/


static BUTTON_GROUP EDT_CB_GRP;


#define DEFINE_EDT_CB_BTN(colnum, x, y)                                                                                     \
                                                                                                                            \
    static BUTTON EDT_CB##colnum##_BTN;                                                                                     \
                                                                                                                            \
    void EDT_CB##colnum##_BTN_ini() {                                                                                       \
        drawButtonLabel(&EDT_CB##colnum##_BTN, "#", colnum);                                                                \
        if (USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].COL == colnum) drawButtonFrame(&EDT_CB##colnum##_BTN, COLOR_WHITE);       \
        else drawButtonFrame(&EDT_CB##colnum##_BTN, COLOR_BLACK);                                                           \
    }                                                                                                                       \
                                                                                                                            \
    void EDT_CB##colnum##_BTN_chk() {                                                                                       \
        handleTouchingEvents(&EDT_CB##colnum##_BTN);                                                                        \
    }                                                                                                                       \
                                                                                                                            \
    void EDT_CB##colnum##_BTN_PRS() {                                                                                       \
        USR_PST.CT[EDITOR.LB].EV[EDITOR.RB-2].COL = colnum;                                                                 \
        EDT_CT_GRP.ini();                                                                                                   \
        EDT_CB_GRP.ini();                                                                                                   \
    }                                                                                                                       \
                                                                                                                            \
    static BUTTON EDT_CB##colnum##_BTN = (BUTTON) {                                                                         \
        .top = y,                                                                                                           \
        .left = x,                                                                                                          \
        .width = 20,                                                                                                        \
        .height = 20,                                                                                                       \
        .radius = 6,                                                                                                        \
        .font = &Font20x12,                                                                                                 \
        .expres = 0,                                                                                                        \
        .needle = 0,                                                                                                        \
        .touched = false,                                                                                                   \
        .toggled = false,                                                                                                   \
        .PRS = EDT_CB##colnum##_BTN_PRS,                                                                                    \
        .RLS = NULL,                                                                                                        \
        .EXP = NULL,                                                                                                        \
        .ini = EDT_CB##colnum##_BTN_ini,                                                                                    \
        .chk = EDT_CB##colnum##_BTN_chk                                                                                     \
    };


DEFINE_EDT_CB_BTN(1, 0*24+54, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_CB_BTN(2, 1*24+54, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_CB_BTN(3, 2*24+54, LCD_HEIGHT - 22-2*24)
DEFINE_EDT_CB_BTN(4, 0*24+54, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_CB_BTN(5, 1*24+54, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_CB_BTN(6, 2*24+54, LCD_HEIGHT - 22-1*24)
DEFINE_EDT_CB_BTN(7, 0*24+54, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_CB_BTN(8, 1*24+54, LCD_HEIGHT - 22-0*24)
DEFINE_EDT_CB_BTN(9, 2*24+54, LCD_HEIGHT - 22-0*24)



void EDT_CB_GRP_ini() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB >= 2 && EDITOR.RB <= 4 && EDITOR.HB == -1) {
        drawFilledRectangle(0,EDIT_HEIGHT,LCD_WIDTH-3*48,LCD_HEIGHT-EDIT_HEIGHT,COLOR_GREY);  //clear bottom left area
        EDT_CB1_BTN.ini();
        EDT_CB2_BTN.ini();
        EDT_CB3_BTN.ini();
        EDT_CB4_BTN.ini();
        EDT_CB5_BTN.ini();
        EDT_CB6_BTN.ini();
        EDT_CB7_BTN.ini();
        EDT_CB8_BTN.ini();
        EDT_CB9_BTN.ini();
    }
}


void EDT_CB_GRP_chk() {
    if (EDITOR.LB >= 0 && EDITOR.LB <= 4 && EDITOR.RB >= 2 && EDITOR.RB <= 4 && EDITOR.HB == -1) {
        EDT_CB1_BTN.chk();
        EDT_CB2_BTN.chk();
        EDT_CB3_BTN.chk();
        EDT_CB4_BTN.chk();
        EDT_CB5_BTN.chk();
        EDT_CB6_BTN.chk();
        EDT_CB7_BTN.chk();
        EDT_CB8_BTN.chk();
        EDT_CB9_BTN.chk();
    }
}


static BUTTON_GROUP EDT_CB_GRP = (BUTTON_GROUP) {
    .ini = EDT_CB_GRP_ini,
    .chk = EDT_CB_GRP_chk
};
