/*
* button_ct.c
* Contains control button stuff
*/


bool anyLatchesToggled(bool p_t_tog);
void clearAllToggles(bool p_t_tog);


#define DEFINE_CT_BTN(prefix, number, x, y, w, h, r, fontSize)                                                                                          \
                                                                                                                                                        \
static BUTTON prefix##_CT##number##_BTN;                                                                                                                \
                                                                                                                                                        \
void prefix##_CT##number##_BTN_ini() {                                                                                                                  \
    if (USR_PST.CT[number].B_E_TOG == true) {                                                                                                           \
        if (USR_PST.CT[number].P_T_TOG == true) NEOPIXELS.color = USR_PST.CT[number].EV[RLS].COL;                                                       \
        drawButtonFrame(&prefix##_CT##number##_BTN, USR_PST.CT[number].EV[RLS].COL);                                                                    \
        drawButtonLabel(&prefix##_CT##number##_BTN, USR_PST.CT[number].LBL_TXT, USR_PST.CT[number].EV[RLS].COL);                                        \
    }                                                                                                                                                   \
    else {                                                                                                                                              \
        drawButtonFrame(&prefix##_CT##number##_BTN, USR_PST.CT[number].EV[EXP].COL);                                                                    \
        drawButtonNeedle(&prefix##_CT##number##_BTN, USR_PST.CT[number].LBL_TXT, USR_PST.CT[number].EV[RLS].COL, USR_PST.CT[number].EV[EXP].COL);       \
    }                                                                                                                                                   \
}                                                                                                                                                       \
                                                                                                                                                        \
void prefix##_CT##number##_BTN_chk() {                                                                                                                  \
    if (USR_PST.CT[number].P_T_TOG == true) handlePhysicalEvents(&prefix##_CT##number##_BTN);                                                           \
    else handleTouchingEvents(&prefix##_CT##number##_BTN);                                                                                              \
}                                                                                                                                                       \
                                                                                                                                                        \
void prefix##_CT##number##_BTN_prs() {                                                                                                                  \
    if (USR_PST.CT[number].EV[PRS].USB == true) MIDI_USB.send(USR_PST.CT[number].EV[PRS].MSG, USR_PST.CT[number].EV[PRS].LEN);                          \
    if (USR_PST.CT[number].EV[PRS].BLE == true) MIDI_BLE.send(USR_PST.CT[number].EV[PRS].MSG, USR_PST.CT[number].EV[PRS].LEN);                          \
    if (USR_PST.CT[number].P_T_TOG == true) NEOPIXELS.color = USR_PST.CT[number].EV[PRS].COL;                                                           \
    if (USR_PST.CT[number].L_M_TOG == true) prefix##_CT##number##_BTN.toggled = true;                                                                   \
    drawButtonFrame(&prefix##_CT##number##_BTN, USR_PST.CT[number].EV[PRS].COL);                                                                        \
    drawButtonLabel(&prefix##_CT##number##_BTN, USR_PST.CT[number].LBL_TXT, USR_PST.CT[number].EV[PRS].COL);                                            \
}                                                                                                                                                       \
                                                                                                                                                        \
void prefix##_CT##number##_BTN_rls() {                                                                                                                  \
    if (USR_PST.CT[number].EV[RLS].USB == true) MIDI_USB.send(USR_PST.CT[number].EV[RLS].MSG, USR_PST.CT[number].EV[RLS].LEN);                          \
    if (USR_PST.CT[number].EV[RLS].BLE == true) MIDI_BLE.send(USR_PST.CT[number].EV[RLS].MSG, USR_PST.CT[number].EV[RLS].LEN);                          \
    if (USR_PST.CT[number].P_T_TOG == true) NEOPIXELS.color = USR_PST.CT[number].EV[RLS].COL;                                                           \
    if (USR_PST.CT[number].L_M_TOG == true) prefix##_CT##number##_BTN.toggled = false;                                                                  \
    drawButtonFrame(&prefix##_CT##number##_BTN, USR_PST.CT[number].EV[RLS].COL);                                                                        \
    drawButtonLabel(&prefix##_CT##number##_BTN, USR_PST.CT[number].LBL_TXT, USR_PST.CT[number].EV[RLS].COL);                                            \
}                                                                                                                                                       \
                                                                                                                                                        \
void prefix##_CT##number##_BTN_PRS() {                                                                                                                  \
    if (USR_PST.CT[number].B_E_TOG == true) {                                                                                                           \
        if (USR_PST.CT[number].L_M_TOG == true && USR_PST.CT[number].P_T_TOG == false && anyLatchesToggled(USR_PST.CT[number].P_T_TOG) == true &&       \
            prefix##_CT##number##_BTN.toggled == false) {                                                                                               \
            clearAllToggles(USR_PST.CT[number].P_T_TOG);                                                                                                \
        }                                                                                                                                               \
        if (USR_PST.CT[number].L_M_TOG == true && USR_PST.CT[number].P_T_TOG == true  && anyLatchesToggled(USR_PST.CT[number].P_T_TOG) == true &&       \
            prefix##_CT##number##_BTN.toggled == false) {                                                                                               \
        }                                                                                                                                               \
        else if (USR_PST.CT[number].L_M_TOG == true && prefix##_CT##number##_BTN.toggled == true) {                                                     \
            prefix##_CT##number##_BTN_rls();                                                                                                            \
        }                                                                                                                                               \
        else {                                                                                                                                          \
            prefix##_CT##number##_BTN_prs();                                                                                                            \
        }                                                                                                                                               \
    }                                                                                                                                                   \
}                                                                                                                                                       \
                                                                                                                                                        \
void prefix##_CT##number##_BTN_RLS() {                                                                                                                  \
    if (USR_PST.CT[number].B_E_TOG == true) {                                                                                                           \
        if (USR_PST.CT[number].L_M_TOG == false) {                                                                                                      \
            prefix##_CT##number##_BTN_rls();                                                                                                            \
        }                                                                                                                                               \
    }                                                                                                                                                   \
}                                                                                                                                                       \
                                                                                                                                                        \
void prefix##_CT##number##_BTN_EXP() {                                                                                                                  \
    if (USR_PST.CT[number].B_E_TOG == false) {                                                                                                          \
        USR_PST.CT[number].EV[EXP].MSG[2] = prefix##_CT##number##_BTN.expres;                                                                           \
        if (USR_PST.CT[number].EV[EXP].USB == true) MIDI_USB.send(USR_PST.CT[number].EV[EXP].MSG, USR_PST.CT[number].EV[EXP].LEN);                      \
        if (USR_PST.CT[number].EV[EXP].BLE == true) MIDI_BLE.send(USR_PST.CT[number].EV[EXP].MSG, USR_PST.CT[number].EV[EXP].LEN);                      \
        drawButtonNeedle(&prefix##_CT##number##_BTN, USR_PST.CT[number].LBL_TXT, USR_PST.CT[number].EV[RLS].COL, USR_PST.CT[number].EV[EXP].COL);       \
    }                                                                                                                                                   \
}                                                                                                                                                       \
                                                                                                                                                        \
static BUTTON prefix##_CT##number##_BTN = (BUTTON) {                                                                                                    \
    .top = y,                                                                                                                                           \
    .left = x,                                                                                                                                          \
    .width = w,                                                                                                                                         \
    .height = h,                                                                                                                                        \
    .radius = r,                                                                                                                                        \
    .font = &Font##fontSize,                                                                                                                            \
    .expres = 0,                                                                                                                                        \
    .needle = 255,                                                                                                                                      \
    .touched = false,                                                                                                                                   \
    .toggled = false,                                                                                                                                   \
    .PRS = prefix##_CT##number##_BTN_PRS,                                                                                                               \
    .RLS = prefix##_CT##number##_BTN_RLS,                                                                                                               \
    .EXP = prefix##_CT##number##_BTN_EXP,                                                                                                               \
    .ini = prefix##_CT##number##_BTN_ini,                                                                                                               \
    .chk = prefix##_CT##number##_BTN_chk                                                                                                                \
};                                                                                                                                                      \


DEFINE_CT_BTN(ACT, 0, 0,         0, 318, 54, 14, 68x39)
DEFINE_CT_BTN(ACT, 1, 0, 63 + 0*46, 318, 38, 10, 30x17)
DEFINE_CT_BTN(ACT, 2, 0, 63 + 1*46, 318, 38, 10, 30x17)
DEFINE_CT_BTN(ACT, 3, 0, 63 + 2*46, 318, 38, 10, 30x17)
DEFINE_CT_BTN(ACT, 4, 0, 63 + 3*46, 318, 38, 10, 30x17)


DEFINE_CT_BTN(EDT, 0, 2,         0, EDIT_WIDTH-4, 36, 8, 46x27)
DEFINE_CT_BTN(EDT, 1, 2, 40 + 0*32, EDIT_WIDTH-4, 26, 6, 20x12)
DEFINE_CT_BTN(EDT, 2, 2, 40 + 1*32, EDIT_WIDTH-4, 26, 6, 20x12)
DEFINE_CT_BTN(EDT, 3, 2, 40 + 2*32, EDIT_WIDTH-4, 26, 6, 20x12)
DEFINE_CT_BTN(EDT, 4, 2, 40 + 3*32, EDIT_WIDTH-4, 26, 6, 20x12)


void EDT_CT_GRP_ini() {
    drawFilledRectangle(0, 0, EDIT_WIDTH+1, EDIT_HEIGHT+1, COLOR_BLACK);  //clear preset area
    EDT_CT0_BTN.ini();
    EDT_CT1_BTN.ini();
    EDT_CT2_BTN.ini();
    EDT_CT3_BTN.ini();
    EDT_CT4_BTN.ini();
}


void EDT_CT_GRP_chk() {
    EDT_CT0_BTN.chk();
    EDT_CT1_BTN.chk();
    EDT_CT2_BTN.chk();
    EDT_CT3_BTN.chk();
    EDT_CT4_BTN.chk();
}


static BUTTON_GROUP EDT_CT_GRP = (BUTTON_GROUP) {
    .ini = EDT_CT_GRP_ini,
    .chk = EDT_CT_GRP_chk
};


void ACT_CT_GRP_ini() {
    ACT_CT0_BTN.ini();
    ACT_CT1_BTN.ini();
    ACT_CT2_BTN.ini();
    ACT_CT3_BTN.ini();
    ACT_CT4_BTN.ini();
}


void ACT_CT_GRP_chk() {
    ACT_CT0_BTN.chk();
    ACT_CT1_BTN.chk();
    ACT_CT2_BTN.chk();
    ACT_CT3_BTN.chk();
    ACT_CT4_BTN.chk();
}


static BUTTON_GROUP ACT_CT_GRP = (BUTTON_GROUP) {
    .ini = ACT_CT_GRP_ini,
    .chk = ACT_CT_GRP_chk
};


/*
* Helper function to check toggled status on all buttons for alternate mode
* Handle physical and touch buttons separately (p_t_tog)
*/
bool anyLatchesToggled(bool p_t_tog) {
    return multipleLatchesEnabled(p_t_tog) && (
        (USR_PST.CT[0].B_E_TOG && USR_PST.CT[0].L_M_TOG && USR_PST.CT[0].P_T_TOG == p_t_tog && (EDT_CT0_BTN.toggled || ACT_CT0_BTN.toggled)) || 
        (USR_PST.CT[1].B_E_TOG && USR_PST.CT[1].L_M_TOG && USR_PST.CT[1].P_T_TOG == p_t_tog && (EDT_CT1_BTN.toggled || ACT_CT1_BTN.toggled)) || 
        (USR_PST.CT[2].B_E_TOG && USR_PST.CT[2].L_M_TOG && USR_PST.CT[2].P_T_TOG == p_t_tog && (EDT_CT2_BTN.toggled || ACT_CT2_BTN.toggled)) || 
        (USR_PST.CT[3].B_E_TOG && USR_PST.CT[3].L_M_TOG && USR_PST.CT[3].P_T_TOG == p_t_tog && (EDT_CT3_BTN.toggled || ACT_CT3_BTN.toggled)) || 
        (USR_PST.CT[4].B_E_TOG && USR_PST.CT[4].L_M_TOG && USR_PST.CT[4].P_T_TOG == p_t_tog && (EDT_CT4_BTN.toggled || ACT_CT4_BTN.toggled))
    );
}


/*
* Helper function to clear toggled status on all latched buttons for alternate mode
* Handle physical and touch buttons separately (p_t_tog)
* Special handling of both ACT and EDT screens in case you switch while some of these are toggled
*/
void clearAllToggles(bool p_t_tog) {
    if (multipleLatchesEnabled(p_t_tog)) {
        if      (USR_PST.CT[0].B_E_TOG && USR_PST.CT[0].L_M_TOG && USR_PST.CT[0].P_T_TOG == p_t_tog && (EDT_CT0_BTN.toggled || ACT_CT0_BTN.toggled)) {
            if (SCREEN == ACT_PST_SCR) ACT_CT0_BTN_rls();
            if (SCREEN == EDT_PST_SCR) EDT_CT0_BTN_rls();
        }
        else if (USR_PST.CT[1].B_E_TOG && USR_PST.CT[1].L_M_TOG && USR_PST.CT[1].P_T_TOG == p_t_tog && (EDT_CT1_BTN.toggled || ACT_CT1_BTN.toggled)) {
            if (SCREEN == ACT_PST_SCR) ACT_CT1_BTN_rls();
            if (SCREEN == EDT_PST_SCR) EDT_CT1_BTN_rls();
        }
        else if (USR_PST.CT[2].B_E_TOG && USR_PST.CT[2].L_M_TOG && USR_PST.CT[2].P_T_TOG == p_t_tog && (EDT_CT2_BTN.toggled || ACT_CT2_BTN.toggled)) {
            if (SCREEN == ACT_PST_SCR) ACT_CT2_BTN_rls();
            if (SCREEN == EDT_PST_SCR) EDT_CT2_BTN_rls();
        }
        else if (USR_PST.CT[3].B_E_TOG && USR_PST.CT[3].L_M_TOG && USR_PST.CT[3].P_T_TOG == p_t_tog && (EDT_CT3_BTN.toggled || ACT_CT3_BTN.toggled)) {
            if (SCREEN == ACT_PST_SCR) ACT_CT3_BTN_rls();
            if (SCREEN == EDT_PST_SCR) EDT_CT3_BTN_rls();
        }
        else if (USR_PST.CT[4].B_E_TOG && USR_PST.CT[4].L_M_TOG && USR_PST.CT[4].P_T_TOG == p_t_tog && (EDT_CT4_BTN.toggled || ACT_CT4_BTN.toggled)) {
            if (SCREEN == ACT_PST_SCR) ACT_CT4_BTN_rls();
            if (SCREEN == EDT_PST_SCR) EDT_CT4_BTN_rls();
        }
    }
}