/*
* screen.c
* Contains screen definitions and utility functions
*/


void initScreen() {
	LCD_Init();  //init LCD
}


/*
* Screen to edit preset
*/
void EDT_PST_SCR() {
    LCD_SetBackLight(0);  //turn off backlight
    drawFilledRectangle(0,0,LCD_WIDTH,LCD_HEIGHT,COLOR_GREY);  //clear screen - GREY
    EDITOR.LB = -1;  //by default select none of the left buttons
    EDITOR.RB = -1;  //and none of the right buttons
    EDITOR.HB = -1;  //and none of the hex buttons
    EDT_CT_GRP.ini();  //init edit control buttons
    EDT_MB_GRP.ini();  //init edit menu buttons
    EDT_SB_GRP.ini();  //init edit system buttons
    LCD_SetBackLight(1);  //turn on backlight
    while (SCREEN == EDT_PST_SCR) {
        INPUT_TCH.check();  //check for touch input
        INPUT_PHY.check();  //check for physical input
        NEOPIXELS.check();  //update neopixels;
        EDT_CT_GRP.chk();  //check edit control buttons
        EDT_MB_GRP.chk();  //check edit menu buttons
        EDT_SB_GRP.chk();  //check edit system buttons
        EDT_TB_GRP.chk();  //check edit toggle buttons
        EDT_KB_GRP.chk();  //check edit keyboard buttons
        EDT_EB_GRP.chk();  //check edit event menu buttons
        EDT_HB_GRP.chk();  //check edit hex buttons
        EDT_CB_GRP.chk();  //check edit color buttons
    }
}


/*
* Screen to show preset
*/
void ACT_PST_SCR() {
    LCD_SetBackLight(0);  //turn off backlight
    drawFilledRectangle(0,0,LCD_WIDTH,LCD_HEIGHT,COLOR_BLACK);  //clear screen - BLACK
    ACT_SB_GRP.ini();  //connection monitor - do first so it gets precedence
    ACT_CT_GRP.ini();  //active control buttons
    LCD_SetBackLight(1);  //turn on backlight
    while (SCREEN == ACT_PST_SCR) {
        INPUT_TCH.check();  //check for touch input
        INPUT_PHY.check();  //check for physical input
        NEOPIXELS.check();  //update neopixels;
        ACT_SB_GRP.chk();  //connection monitor - do first so it gets precedence
        ACT_CT_GRP.chk();  //check active control buttons
    }
}
