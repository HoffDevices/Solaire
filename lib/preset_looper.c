/*
* Initial (factory) preset
*/
PRESET USR_PST = (PRESET) {
    .PST_VER_TXT = "Solaire 1.0",  //this gets check for versioning in read_USR_PST

    .CT[0] = (CONTROL) {
        .LBL_TXT = "LOOPER",  //max 8 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = true,  //physical
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = false,
            .BLE = true,
            .FBK = true,
            .LEN = 3,
            .MSG = {0xB0, 0x10, 0x00},
            .COL = COLOR_BLUE
        },
        .EV[PRS] = (EVENT) {
            .USB = false,
            .BLE = true,
            .FBK = true,
            .LEN = 3,
            .MSG = {0xB0, 0x10, 0x7F},
            .COL = COLOR_RED
        },
        .EV[EXP] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x10, 0x00},
            .COL = COLOR_GREEN
        },
    },

    .CT[1] = (CONTROL) {
        .LBL_TXT = "",  //max 18 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = false,  //touch
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x11, 0x00},
            .COL = COLOR_SILVER
        },
        .EV[PRS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x11, 0x7F},
            .COL = COLOR_SILVER
        },
        .EV[EXP] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x11, 0x00},
            .COL = COLOR_GREEN
        },
    },

    .CT[2] = (CONTROL) {
        .LBL_TXT = "",  //max 18 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = false,  //touch
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x12, 0x00},
            .COL = COLOR_SILVER
        },
        .EV[PRS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x12, 0x7F},
            .COL = COLOR_SILVER
        },
        .EV[EXP] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x12, 0x00},
            .COL = COLOR_SILVER
        },
    },

    .CT[3] = (CONTROL) {
        .LBL_TXT = "",  //max 18 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = false,  //touch
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x13, 0x00},
            .COL = COLOR_SILVER
        },
        .EV[PRS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x13, 0x7F},
            .COL = COLOR_SILVER
        },
        .EV[EXP] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x13, 0x00},
            .COL = COLOR_SILVER
        },
    },

    .CT[4] = (CONTROL) {
        .LBL_TXT = "",  //max 18 characters on screen
        .B_E_TOG = true,  //button
        .P_T_TOG = false,  //touch
        .L_M_TOG = false,  //momentary
        .F_S_TOG = false,  //slow
        .EV[RLS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x14, 0x00},
            .COL = COLOR_SILVER
        },
        .EV[PRS] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x14, 0x7F},
            .COL = COLOR_SILVER
        },
        .EV[EXP] = (EVENT) {
            .USB = false,
            .BLE = false,
            .FBK = false,
            .LEN = 3,
            .MSG = {0xB0, 0x14, 0x00},
            .COL = COLOR_SILVER
        },
    }
};
