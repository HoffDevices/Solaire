/*
* draw.c
* Contains LCD drawing methods
*/


#define LCD_WIDTH 320
#define LCD_HEIGHT 240
#define EDIT_WIDTH 224
#define EDIT_HEIGHT 164

#define BUF_WIDTH 320
#define BUF_HEIGHT 120  //largest font height
#define BUF_ROW_BYTES (BUF_WIDTH / 8)
uint8_t bitBuffer[BUF_HEIGHT][BUF_ROW_BYTES];


typedef struct {
    uint8_t r, g, b;
} RGB;


/*
* Helper function to get RGB values from COLOR_MAP
*/
RGB getColorRGB(COLOR_MAP color) {
    switch (color) {
        case COLOR_WHITE:   return (RGB){0xFF, 0xFF, 0xFF};
        case COLOR_SILVER:  return (RGB){0x8F, 0x8F, 0x8F};
        case COLOR_RED:     return (RGB){0xFF, 0x00, 0x00};
        case COLOR_MAGENTA: return (RGB){0xFF, 0x00, 0xFF};
        case COLOR_BLUE:    return (RGB){0x00, 0x00, 0xFF};
        case COLOR_CYAN:    return (RGB){0x00, 0xFF, 0xFF};
        case COLOR_GREEN:   return (RGB){0x00, 0xFF, 0x00};
        case COLOR_YELLOW:  return (RGB){0xFF, 0xFF, 0x00};
        case COLOR_ORANGE:  return (RGB){0xFF, 0x7F, 0x00};
        case COLOR_GREY:    return (RGB){0x6F, 0x6F, 0x6F};
        default:            return (RGB){0x00, 0x00, 0x00}; // Default to black
    }
}


/*
* Function to return RGB565 color with intensity
*/
uint16_t colorMap565(COLOR_MAP color, uint32_t intensity) {
    RGB rgb = getColorRGB(color);
    rgb.r = (rgb.r * intensity) / 255;
    rgb.g = (rgb.g * intensity) / 255;
    rgb.b = (rgb.b * intensity) / 255;
    return ((rgb.r & 0xF8) << 8) | ((rgb.g & 0xFC) << 3) | (rgb.b >> 3);
}


/*
* Function to return RGB888 color with intensity
*/
uint32_t colorMap888(COLOR_MAP color, uint32_t intensity) {
    RGB rgb = getColorRGB(color);
    rgb.r = (rgb.r * intensity) / 255;
    rgb.g = (rgb.g * intensity) / 255;
    rgb.b = (rgb.b * intensity) / 255;
    return ((uint32_t)rgb.g << 16) | ((uint32_t)rgb.r << 8) | (uint32_t)rgb.b;  //grb, not rgb!
}


/*
* Draw filled rectangle - this is the base LCD drawing access method used by everything else to draw
* We need to pivot the X and Y and reverse the X direction to get a proper landscape LTR setup
*/
void lcdRectangle(int left, int top, int width, int height, COLOR_MAP color) {
    LCD_SetWindow(top, LCD_WIDTH - (left + width), (top + height) - 1, LCD_WIDTH - left - 1);
    LCD_WriteWindow(colorMap565(color,255), (uint32_t)width * (uint32_t)height);
}


/*
* Not really a base lcd method, but an internal method with conformitized name :-)
* Draw filled round corners, xw and yh apart
*/
void lcdRoundCorners(int left, int top, int width, int height, int radius, COLOR_MAP c, bool topright, bool topLeft, bool botRight, bool botLeft)
{
    //Draw a circle from(0, R) as a starting point
    uint16_t X_Center = left + width/2;
    uint16_t Y_Center = top + height/2;
    int offsetX = width/2 - radius;
    int offsetY = height/2 - radius;
    int16_t XCurrent, YCurrent;
    XCurrent = 0;
    YCurrent = radius;
    //Cumulative error, judge the next point
    int16_t Esp = 3 - (radius << 1 );
    //draw four corners
    while(XCurrent <= YCurrent ) {
        if (botRight) {
            lcdRectangle(X_Center + XCurrent + offsetX, Y_Center + YCurrent + offsetY, 1, 1, c);
            lcdRectangle(X_Center + YCurrent + offsetX, Y_Center + XCurrent + offsetY, 1, 1, c);
        }
        if (botLeft) {
            lcdRectangle(X_Center - XCurrent - offsetX, Y_Center + YCurrent + offsetY, 1, 1, c);
            lcdRectangle(X_Center - YCurrent - offsetX, Y_Center + XCurrent + offsetY, 1, 1, c);
        }
        if (topLeft) {
            lcdRectangle(X_Center - YCurrent - offsetX, Y_Center - XCurrent - offsetY, 1, 1, c);
            lcdRectangle(X_Center - XCurrent - offsetX, Y_Center - YCurrent - offsetY, 1, 1, c);
        }
        if (topright) {
            lcdRectangle(X_Center + XCurrent + offsetX, Y_Center - YCurrent - offsetY, 1, 1, c);
            lcdRectangle(X_Center + YCurrent + offsetX, Y_Center - XCurrent - offsetY, 1, 1, c);
        }
        if(Esp < 0 )
            Esp += 4 * XCurrent + 6;
        else {
            Esp += 10 + 4 * (XCurrent - YCurrent );
            YCurrent --;
        }
        XCurrent ++;
    }
}


/*
* External used method
* Draw filled rectangle
*/
void drawFilledRectangle(int left, int top, int width, int height, COLOR_MAP color) {
    lcdRectangle(left, top, width, height, color);
}


/*
* External used method
* Draw filled trangle
*/
void drawFilledTriangle(int left, int top, int width, int height, COLOR_MAP color) {
    for (int t = 0; t < height; t++) lcdRectangle(left, top+t, width-t, 1, color);
}


/*
* External used method
* Draw rounded rectangle
*/
void drawRoundedRectangle(int left, int top, int width, int height, int radius, COLOR_MAP color) {
    lcdRoundCorners(left,top,width,height,radius,color, true, true, true, true);
    lcdRectangle(left+radius,top+0,width-radius-radius,1,color);
    lcdRectangle(left+radius,top+height,width-radius-radius,1,color);
    lcdRectangle(left+0,top+radius,1,height-radius-radius,color);
    lcdRectangle(left+width,top+radius,1,height-radius-radius,color);
}


/*
* Clears the entire buffer to zero
*/
void bufClear() {
    memset(bitBuffer, 0, sizeof(bitBuffer));
}


/*
* Sets the buffer bit at (x, y) to 1
*/
void bufSet(int x, int y) {
    if (x < 0 || x >= BUF_WIDTH || y < 0 || y >= BUF_HEIGHT) return;
    int byteIndex = x / 8;
    int bitIndex = x % 8;
    bitBuffer[y][byteIndex] |= (1 << (7 - bitIndex));
}


/*
* Returns true if buffer bit is set at (x, y)
*/
bool bufGet(int x, int y) {
    if (x < 0 || x >= BUF_WIDTH || y < 0 || y >= BUF_HEIGHT) return 0;
    int byteIndex = x / 8;
    int bitIndex = x % 8;
    return (bitBuffer[y][byteIndex] >> (7 - bitIndex)) & 1;
}


/*
* Draw centered string with fore color
* Optimised for speed, so uses buffer and consolidation
* Expander code added for doubling font size on Font120x69
*/
void drawString(int cenX, int cenY, const char* text, FONT *font, COLOR_MAP fore) {
    bufClear();  //clear bit buffer
    int row = 0;  //text row counter
    int col = 0;  //text column counter
    int charLft = 0;  //calculated for each character placement
    int charTop = 0;  //calculated for each character placement
    //draw text to bit buffer
    for (int t = 0; text[t] != '\0'; t++) {
        charLft = (col) * (font->Width);
        charTop = (row) * (font->Height);
        uint32_t chrOffset = (text[t] - ' ') * font->Height * (font->Width / 8 + (font->Width % 8 ? 1 : 0));
        const unsigned char *ptr = &font->table[chrOffset];
        for (int y = 0; y < font->Height; y++) {
            for (int x = 0; x < font->Width; x++) {
                if (*ptr & (0x80 >> (x % 8))) {
                    bufSet((charLft + x), (charTop + y));  //buffer coordinates, not screen
                    bufSet((charLft + x+1), (charTop + y));  //double wide = bolder
                }
                if (x % 8 == 7) ptr++;  //One pixel is 8 bits
            }
            if(font->Width % 8 != 0) ptr++;
        }
        col++;
    }
    //get screen coords
    int textLft = cenX-1 - strlen(text) * (font->Width) / 2;  //left of entire text block
    int textTop = cenY-1 - (font->Height) / 2;  //top of entire text block
    //draw bit buffer to screen, optimise calls for consolidated blocks
    for (int y = 0; y < BUF_HEIGHT; y++) {  //do entire buffer and let bit activation determine performance
        bool track = false;
        int startX = 0;
        int finisX = 0;
        for (int x = 0; x < BUF_WIDTH; x++) {
            if (bufGet(x,y) == true && track == false) {  //start tracking
                startX = x;
                finisX = x;
                track = true;
            }
            else if (bufGet(x,y) == true && track == true) {  //keep tracking
                finisX = x;
            }
            else if (bufGet(x,y) == false && track == true) {  //end tracking and draw consolidated line
                if (font->Height == 80 || font->Height == 120) lcdRectangle((textLft - (font->Width) + startX*3), (textTop - (font->Height) + y*3 + 1), (finisX - startX)*3, 3, fore);  //extra large fonts
                else lcdRectangle((textLft + startX), (textTop + y), (finisX - startX), 1, fore);
                track = false;
            }
        }
    }
}


/*
* Draw logo
*/
void drawLogo() {
    lcdRectangle(0,0,LCD_WIDTH,LCD_HEIGHT,COLOR_BLACK);
    int a = 20;
    int b = 6;
    for (int r=(a); r<(a+b); r++) {
        lcdRoundCorners(LCD_WIDTH/2-r,LCD_HEIGHT/2-r,r*2,r*2,r,COLOR_RED, true, true, true, true);  //middle o
    }
    lcdRectangle(LCD_WIDTH/2-(a-b), LCD_HEIGHT/2-(b/2), (a-b)*2, (b), COLOR_RED);  //middle -
    lcdRectangle(LCD_WIDTH/2-(a+b*3), LCD_HEIGHT/2-(a+b), (b), (a+b)*2, COLOR_RED);  //left |
    lcdRectangle(LCD_WIDTH/2+(a+b*2), LCD_HEIGHT/2-(a+b), (b), (a+b)*2, COLOR_RED);  //right |
    lcdRectangle(LCD_WIDTH/2-(a+b*4)-(a/2), LCD_HEIGHT/2-(b/2), (a/2), (b), COLOR_RED);  // left mini -
    lcdRectangle(LCD_WIDTH/2+(a+b*4), LCD_HEIGHT/2-(b/2), (a/2), (b), COLOR_RED);  //right mini -
    lcdRectangle(LCD_WIDTH/2-(a+b*4+a+b-1), LCD_HEIGHT/2-(a+b), (b), (a+b)/2, COLOR_RED);  //left mini |
    lcdRectangle(LCD_WIDTH/2+(a+b*4+a-1), LCD_HEIGHT/2+(a+b)/2, (b), (a+b)/2, COLOR_RED);  //right mini |
    for (int r=(a/2); r<(a/2+b); r++) {
        lcdRoundCorners(LCD_WIDTH/2-r-(a+b*4+a/2),LCD_HEIGHT/2-r-(a+b)/2,r*2,r*2,r,COLOR_RED, false, false, false, true);  //top left quarter
        lcdRoundCorners(LCD_WIDTH/2-r+(a+b*4+a/2)-1,LCD_HEIGHT/2-r+(a+b)/2-1,r*2,r*2,r,COLOR_RED, true, false, false, false);  //bottom right quarter
    }
    LCD_SetBackLight(1);  //turn on backlight
}


/*
* Show info for (t) ms
* Used for logging issues
*/
void drawInfo(char *text, int t) {
    drawFilledRectangle(0,0,LCD_WIDTH,LCD_HEIGHT,COLOR_BLACK);
    drawString(160, 120, text, &Font30x17, COLOR_RED);
    busy_wait_ms(t);
}


/*
* Quick and dirty value draw method
*/
void drawValue(int x, int y, int v) {
    char valText[4];  //3 digits + 0x00
    sprintf(valText, "%d", v);
    drawString(x, y, valText, &Font20x12, COLOR_RED);
}
