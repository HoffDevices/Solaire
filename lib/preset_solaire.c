/*
* Initial (factory) preset
*/
PRESET USR_PST = (PRESET) {
    .PST_VER_TXT = VERSION,  //this gets check for versioning in read_USR_PST

    .CT[0] = (CONTROL) {
        .LBL_TXT = "SOLAIRE",  //max 8 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = true,  //physical
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x10, 0x00},
            .COL = COLOR_BLUE
        },
        .EV[PRS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x10, 0x7F},
            .COL = COLOR_YELLOW
        },
        .EV[EXP] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x10, 0x00},
            .COL = COLOR_GREEN
        },
    },

    .CT[1] = (CONTROL) {
        .LBL_TXT = "PHYSICAL EXPRES",  //max 18 characters on screen
        .B_E_TOG = false,  //expression
        .P_T_TOG = true,  //physical
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x11, 0x00},
            .COL = COLOR_BLUE
        },
        .EV[PRS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x11, 0x7F},
            .COL = COLOR_YELLOW
        },
        .EV[EXP] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x11, 0x00},
            .COL = COLOR_GREEN
        },
    },

    .CT[2] = (CONTROL) {
        .LBL_TXT = "TOUCH EXPRESSION",  //max 18 characters on screen
        .B_E_TOG = false,  //expression
        .P_T_TOG = false,  //touch
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x12, 0x00},
            .COL = COLOR_BLUE
        },
        .EV[PRS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x12, 0x7F},
            .COL = COLOR_YELLOW
        },
        .EV[EXP] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x12, 0x00},
            .COL = COLOR_GREEN
        },
    },

    .CT[3] = (CONTROL) {
        .LBL_TXT = "TOUCH BUTTON LATCH",  //max 18 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = false,  //touch
        .L_M_TOG = true,  //latching
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x13, 0x00},
            .COL = COLOR_BLUE
        },
        .EV[PRS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x13, 0x7F},
            .COL = COLOR_YELLOW
        },
        .EV[EXP] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x13, 0x00},
            .COL = COLOR_GREEN
        },
    },

    .CT[4] = (CONTROL) {
        .LBL_TXT = "TOUCH BUTTON MOMEN",  //max 18 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = false,  //touch
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x14, 0x00},
            .COL = COLOR_BLUE
        },
        .EV[PRS] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x14, 0x7F},
            .COL = COLOR_YELLOW
        },
        .EV[EXP] = (EVENT) {
            .USB = true,
            .BLE = true,
            .LEN = 3,
            .MSG = {0xB0, 0x14, 0x00},
            .COL = COLOR_GREEN
        },
    }
};
