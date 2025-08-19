/*
* button.c
* Contains touch screen button stuff
*/


/*
* Button group contains shortcut functions for all buttons in a group
*/
typedef struct {
    void (*ini)();  //initial setup and draw
    void (*chk)();  //continuous check for INPUT events and call appropriate functions
} BUTTON_GROUP;


static BUTTON_GROUP EDT_MB_GRP;


/*
* Button contains the basic UI building block
*/
typedef struct {
	uint16_t top;  //button top
	uint16_t left;  //button left
	uint16_t width;  //button width
    uint16_t height;  //button height
    uint16_t radius;  //frame rounded corners
    FONT *font;  //button font
    uint8_t expres;  //current expression value
    uint8_t needle;  //previous needle value
    bool touched;  //keep track of being touched (pressed) and released anywhere (inside or outside bounds)
    bool toggled;  //when pressed and CT?_L_M_TOG, set this. If pressed again and toggled==true, unset toggle and cal RLS()
    void (*PRS)();  //function to call when pressed
    void (*RLS)();  //function to call when released
    void (*EXP)();  //function to call when expression
    void (*ini)();  //initial setup and draw
    void (*chk)();  //continuous check for INPUT events and call appropriate functions
} BUTTON;


/*
* Draw button frame
*/
void drawButtonFrame(BUTTON *B, COLOR_MAP cf) {
    drawRoundedRectangle(B->left, B->top, B->width, B->height, B->radius, cf);
}


/*
* Draw button label
*/
void drawButtonLabel(BUTTON *B, char *t, COLOR_MAP ct) {
    drawString((B->left + B->width/2)+1, (B->top + B->height/2)+2, t, B->font, ct);  //offset y+2 because capitals don't need space below the letters
}


/*
* Draw button expression value needle and scale
* Use sepatare label drawing because the layering over the erased area but behind the needle is important
* .expres and .needle range 0..127, but we use 0..254 for the display
*/
void drawButtonNeedle(BUTTON *B, char *t, COLOR_MAP ct, COLOR_MAP cn) {
    uint8_t needleWidth = B->radius/2;  //needle is the indicator for expression value
    uint16_t fingerBuffer = B->width/10;  //finger buffer at ends
    uint16_t scaleWidth = B->width - fingerBuffer*2;
    uint16_t needleValue = B->needle * scaleWidth / 127;  //needle = 0..127
    uint16_t expresValue = B->expres * scaleWidth / 127;  //expres = 0..127
    drawFilledRectangle(B->left + fingerBuffer + needleValue - needleWidth/2, B->top+1, needleWidth, B->height-1, COLOR_BLACK);  //erase previously drawn needle
    uint8_t numMarks = 10;  //number of scale marks
    for (uint8_t s = 0; s <= numMarks; s++) {
        uint16_t markPos = s * (scaleWidth + needleWidth + 1) / numMarks;
        uint8_t markHeight = needleWidth;  //height of scale mark
        if (s==0 || s==10) markHeight = needleWidth*2;  //start and end marks are higher
        drawFilledRectangle(B->left + fingerBuffer + markPos - needleWidth/2 -1, B->top+1, 1, markHeight, cn);  //scale markers same color as needle
        drawFilledRectangle(B->left + fingerBuffer + markPos - needleWidth/2 -1, B->top+B->height-markHeight, 1, markHeight, cn);
    }
    drawString((B->left + B->width/2)+1, (B->top + B->height/2)+2, t, B->font, ct);  //offset y+2 because capitals don't need space below the letters
    drawFilledRectangle(B->left + fingerBuffer + expresValue - needleWidth/2, B->top+1, needleWidth, B->height-1, cn);  //draw new needle
    B->needle = B->expres;  //track changes so we can erase previously drawn needle
}


/*
* Draw line from left menu button to right menu button
*/
void lineFromButtonToButton(BUTTON *startB, BUTTON *finishB) {
    int startX = startB->left + startB->width;
    int startY = startB->top + startB->height/2;
    int gapW = (finishB->left - (startB->left + startB->width))/2;
    int finishX = finishB->left - gapW - 1;
    int finishY = finishB->top + finishB->height/2;
    int gapH = finishB->top - startB->top;
    drawFilledRectangle(startX, startY, gapW, 1, COLOR_WHITE);  //line from startB to vert
    drawFilledRectangle(finishX, finishY, gapW, 1, COLOR_WHITE);  //line from vert to finishB
    if (gapH >= 0) drawFilledRectangle(startX + gapW, startY, 1, gapH, COLOR_WHITE);
    else drawFilledRectangle(startX + gapW, finishY, 1, -gapH, COLOR_WHITE);
}


/*
* Draw line between control button and left menu button
*/
void lineFromControlToButton(BUTTON *startB) {
    int startX = EDIT_WIDTH;
    int startY = startB->top + startB->height/2;
    int gapW = startB->left - EDIT_WIDTH;
    drawFilledRectangle(startX, startY, gapW, 1, COLOR_WHITE);  //line from screen to LB
}


/*
* For each event type, call the associated button action
* Any or both INPUT types can activate the same button's actions
*/
void handlePhysicalEvents(BUTTON *B){
    if (INPUT_PHY.PRS == true) {  //only do something if a press has been queued
        if (B->PRS != NULL) B->PRS();  //only call function if it's defined
    }
    if (INPUT_PHY.RLS == true) {  //only do something if a short release has been queued
        if (B->RLS != NULL) B->RLS();  //only call function if it's defined
    }
    if (INPUT_PHY.EXP == true) {  //only do something if expression changed
        B->expres = INPUT_PHY.currExpres;  //get expression value
        if (B->EXP != NULL) B->EXP();  //only call function if it's defined
    }
}


/**
 * Handles touch events.
 * Only accept a press if it started within button bounds.
 * Keep touch active and wait for release and continue expression until released.
 */
void handleTouchingEvents(BUTTON *B){
    if (INPUT_TCH.PRS == true && INPUT_TCH.screenX > (B->left) && INPUT_TCH.screenX < (B->left + B->width) && INPUT_TCH.screenY > (B->top) && INPUT_TCH.screenY < (B->top + B->height)) {  //only do something if a press has been queued when inside bounds
        B->touched = true;  //flag this button to handle next release regardless of boundary
        if (B->PRS != NULL) B->PRS();  //only call function if it's defined
    }
    if (INPUT_TCH.RLS == true && B->touched == true) {  //only do something if a release has been queued after this button was touched
        B->touched = false;  //reset flag
        if (B->RLS != NULL) B->RLS();  //only call function if it's defined
    }
    if (INPUT_TCH.EXP == true && B->touched == true) {  //only do something if an expession update has been queued after this button was touched
        B->expres = INPUT_TCH.currExpres;  //get expression value
        if (B->EXP != NULL) B->EXP();  //only call function if it's defined
    }
}


/*
* Edit a control button label
*/
void editButtonLabel(BUTTON *B, char *label, char *letter, uint8_t max) {
    size_t len = strlen(label);
    if (strcmp(letter, "b") == 0) {  //backspace
        if (len > 0) label[len - 1] = 0x00;  //replace last character with terminator
    }
    else if (len < max) {  //not backspace
        if (strcmp(letter, "s") == 0) letter = " ";  //override with space
        label[len] = letter[0];  //add letter at end - letter should be a zero terminated string
        label[len+1] = 0x00;  //terminate string
    }
    drawFilledRectangle(B->left, B->top, B->width, B->height, COLOR_BLACK);  //blank out control button area
    B->ini();  //and redraw
}


/*
* Replace byte upper or lower nibble
*/
void replaceNibble(uint8_t *original, char* number, bool isUpper) {
    if (!original) return;  // Safety check
    uint8_t nibble = (uint8_t) strtol(number, NULL, 16);  //convert to number from hex
    if (isUpper) *original = (*original & 0x0F) | (nibble << 4);  // Replace upper nibble
    else *original = (*original & 0xF0) | (nibble & 0x0F);  // Replace lower nibble
}


/*
* Check PST_USR if USB is enabled anywhere, so we don't alert the user without cause
*/
bool midiEnabledUSB() {
    bool enabled = false;
    for (uint8_t i = 0; i < 5; i++)
        for (uint8_t j = 0; j < 3; j++)
            if (USR_PST.CT[i].EV[j].USB == true) enabled = true;
    return enabled;
}


/*
* Check PST_USR if BLE is enabled anywhere, so we don't alert the user without cause
*/
bool midiEnabledBLE() {
    bool enabled = false;
    for (uint8_t i = 0; i < 5; i++)
        for (uint8_t j = 0; j < 3; j++)
            if (USR_PST.CT[i].EV[j].BLE == true) enabled = true;
    return enabled;
}


/*
* Check PST_USR if more than one button is enabled for latching
* Handle physical and touch buttons separately (p_t_tog)
*/
bool multipleLatchesEnabled(bool p_t_tog) {
    uint8_t counter = 0;
    for (uint8_t i = 0; i < 5; i++)
        if (USR_PST.CT[i].B_E_TOG == true && USR_PST.CT[i].L_M_TOG == true && USR_PST.CT[i].P_T_TOG == p_t_tog) counter++;
    return counter > 1;
}
