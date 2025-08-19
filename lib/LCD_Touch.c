/*****************************************************************************
* | File      	:	LCD_Touch.c
* | Author      :   Waveshare team
* | Function    :	LCD Touch Pad Driver and Draw
* | Info        :
*   Image scanning
*      Please use progressive scanning to generate images or fonts
*----------------
* |	This version:   V1.0
* | Date        :   2017-08-16
* | Info        :   Basic version
*
******************************************************************************/

//Touch structure
typedef struct{
	uint16_t screenX;
	uint16_t screenY;
    bool pressed;
} TP_STATE;


TP_STATE sTP_STATE;


/*******************************************************************************
function:
		Read the ADC of the channel
parameter:
	Channel_Cmd :	0x90: Read channel Y +, select the ADC resolution is 12 bits, set to differential mode
					0xd0: Read channel x +, select the ADC resolution is 12 bits, set to differential mode
*******************************************************************************/
static uint16_t TP_Read_ADC(uint8_t CMD)
{
    uint16_t Data = 0;

    //A cycle of at least 400ns.
    DEV_Digital_Write(TP_CS_PIN,0);
    SPI4W_Write_Byte(CMD);
    busy_wait_us(200);

    //dont write 0xff, it will block xpt2046  
    Data = SPI4W_Read_Byte(0X00);
    Data <<= 8;  //7bit
    Data |= SPI4W_Read_Byte(0X00);
    Data >>= 3;  //5bit
    DEV_Digital_Write(TP_CS_PIN,1);
    return Data;
}


/*******************************************************************************
function:
		Read the 5th channel value and exclude the maximum and minimum returns the average
parameter:
	Channel_Cmd :	0x90 :Read channel Y +
					0xd0 :Read channel x +
*******************************************************************************/
#define READ_TIMES  5	//Number of readings
#define LOST_NUM    1	//Discard value
static uint16_t TP_Read_ADC_Average(uint8_t Channel_Cmd)
{
    uint8_t i, j;
    uint16_t Read_Buff[READ_TIMES];
    uint16_t Read_Sum = 0, Read_Temp = 0;

    //LCD SPI speed = 3 MHz
    spi_set_baudrate(SPI_PORT,3000000);

    //Read and save multiple samples
    for(i = 0; i < READ_TIMES; i++){
		Read_Buff[i] = TP_Read_ADC(Channel_Cmd);
		busy_wait_us(200);
	}

    //LCD SPI speed = 18 MHz
    spi_set_baudrate(SPI_PORT,18000000);

    //Sort from small to large
    for (i = 0; i < READ_TIMES  -  1; i ++) {
        for (j = i + 1; j < READ_TIMES; j ++) {
            if (Read_Buff[i] > Read_Buff[j]) {
                Read_Temp = Read_Buff[i];
                Read_Buff[i] = Read_Buff[j];
                Read_Buff[j] = Read_Temp;
            }
        }
    }

    //Exclude the largest and the smallest
    for (i = LOST_NUM; i < READ_TIMES - LOST_NUM; i ++)
        Read_Sum += Read_Buff[i];

    //Averaging
    Read_Temp = Read_Sum / (READ_TIMES - 2 * LOST_NUM);

    return Read_Temp;
}


/*******************************************************************************
function:
		Read X channel and Y channel AD value
parameter:
	Channel_Cmd :	0x90 :Read channel Y +
					0xd0 :Read channel x +
*******************************************************************************/
static void TP_Read_ADC_XY(uint16_t *pXCh_Adc, uint16_t  *pYCh_Adc )
{
    *pXCh_Adc = TP_Read_ADC_Average(0xD0);
    *pYCh_Adc = TP_Read_ADC_Average(0x90);
}


/*******************************************************************************
function:
		2 times to read the touch screen IC, and the two can not exceed the deviation,
		ERR_RANGE, meet the conditions, then that the correct reading, otherwise the reading error.
parameter:
	Channel_Cmd :	pYCh_Adc = 0x90 :Read channel Y +
					pXCh_Adc = 0xd0 :Read channel x +
*******************************************************************************/
#define ERR_RANGE 50	//tolerance scope
static bool TP_Read_TwiceADC(uint16_t *pXCh_Adc, uint16_t  *pYCh_Adc )
{
    uint16_t XCh_Adc1, YCh_Adc1, XCh_Adc2, YCh_Adc2;

    //Read the ADC values Read the ADC values twice
    TP_Read_ADC_XY(&XCh_Adc1, &YCh_Adc1);
	busy_wait_us(10);
    TP_Read_ADC_XY(&XCh_Adc2, &YCh_Adc2);
	busy_wait_us(10);
	
    //The ADC error used twice is greater than ERR_RANGE to take the average
    if( ((XCh_Adc2 <= XCh_Adc1 && XCh_Adc1 < XCh_Adc2 + ERR_RANGE) ||
         (XCh_Adc1 <= XCh_Adc2 && XCh_Adc2 < XCh_Adc1 + ERR_RANGE))
        && ((YCh_Adc2 <= YCh_Adc1 && YCh_Adc1 < YCh_Adc2 + ERR_RANGE) ||
            (YCh_Adc1 <= YCh_Adc2 && YCh_Adc2 < YCh_Adc1 + ERR_RANGE))) {
        *pXCh_Adc = (XCh_Adc1 + XCh_Adc2) / 2;
        *pYCh_Adc = (YCh_Adc1 + YCh_Adc2) / 2;
        return true;
    }

    //The ADC error used twice is less than ERR_RANGE returns failed
    return false;
}


/*******************************************************************************
function:
		Touch pad initialization
*******************************************************************************/
void TP_Init()
{
    DEV_Digital_Write(TP_CS_PIN,1);
}


//Get screen coordinates for Hoff 2.8 screen
//Custom coordinates because we're using landscape mode
//In X, Y coordinate measurement, IRQ is disabled and output is low
/*
yP:  4500 - 8040 (x=0-320)
xP:  4300 - 7940 (y=240-0)
*/
#define TOUCH_PHY_X_MIN 4300
#define TOUCH_PHY_X_MAX 7940
#define TOUCH_PHY_Y_MIN 4500
#define TOUCH_PHY_Y_MAX 8040
#define TOUCH_LOG_X_RANGE 320
#define TOUCH_LOG_Y_RANGE 240

void TP_Touch()
{
    //check touch pad
    if (!DEV_Digital_Read(TP_IRQ_PIN)) {  //Touch pad activated
        uint16_t phyX = 0;
        uint16_t phyY = 0;
        if (TP_Read_TwiceADC(&phyX, &phyY)) {  //returns true if error is acceptable - read the physical coordinates

            if (phyX < TOUCH_PHY_X_MIN) phyX = TOUCH_PHY_X_MIN;
            if (phyX > TOUCH_PHY_X_MAX) phyX = TOUCH_PHY_X_MAX;
            if (phyY < TOUCH_PHY_Y_MIN) phyY = TOUCH_PHY_Y_MIN;
            if (phyY > TOUCH_PHY_Y_MAX) phyX = TOUCH_PHY_Y_MAX;
            
            sTP_STATE.screenX = TOUCH_LOG_X_RANGE * (phyY-TOUCH_PHY_Y_MIN) / (TOUCH_PHY_Y_MAX-TOUCH_PHY_Y_MIN);  //adjust with offset and factor
            sTP_STATE.screenY = TOUCH_LOG_Y_RANGE - TOUCH_LOG_Y_RANGE * (phyX-TOUCH_PHY_X_MIN) / (TOUCH_PHY_X_MAX-TOUCH_PHY_X_MIN);  //adjust with offset and factor
            sTP_STATE.pressed = true;

		}
    }
    else {
        sTP_STATE.screenX = 0;
        sTP_STATE.screenY = 0;
        sTP_STATE.pressed = false;
    }
}
