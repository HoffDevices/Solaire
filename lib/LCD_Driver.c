/*
* Waveshare 2.8" Resistive Touch LCD
* Streamlined for this specific display
* R. Haarhoff, 2025-05-18
*/


#define LCD_RST_PIN		15	
#define LCD_DC_PIN		8
#define LCD_CS_PIN		9
#define LCD_CLK_PIN		10
#define LCD_BKL_PIN		13
#define LCD_MOSI_PIN	11
#define LCD_MISO_PIN	12
#define TP_CS_PIN		16
#define TP_IRQ_PIN		17
#define SD_CS_PIN		22

#define SPI_PORT		spi1


void DEV_Digital_Write(uint16_t Pin, uint8_t Value)
{
	gpio_put(Pin, Value);
}


uint8_t DEV_Digital_Read(uint16_t Pin)
{
	return gpio_get(Pin);
}


void DEV_GPIO_Mode(uint16_t Pin, uint16_t Mode)
{
    gpio_init(Pin);
    if(Mode == 0 || Mode == GPIO_IN) {
        gpio_set_dir(Pin, GPIO_IN);
    } else {
        gpio_set_dir(Pin, GPIO_OUT);
    }
}

void DEV_GPIO_Init(void)
{
	DEV_GPIO_Mode(LCD_RST_PIN,GPIO_OUT);
    DEV_GPIO_Mode(LCD_DC_PIN, GPIO_OUT);
    DEV_GPIO_Mode(LCD_BKL_PIN, GPIO_OUT);
    DEV_GPIO_Mode(LCD_CS_PIN, GPIO_OUT);
    DEV_GPIO_Mode(TP_CS_PIN,GPIO_OUT);
    DEV_GPIO_Mode(TP_IRQ_PIN,GPIO_IN);
    DEV_GPIO_Mode(SD_CS_PIN,GPIO_OUT);
	gpio_set_pulls(TP_IRQ_PIN,true,false);

    DEV_Digital_Write(TP_CS_PIN, 1);
    DEV_Digital_Write(LCD_CS_PIN, 1);
    DEV_Digital_Write(LCD_BKL_PIN, 0);  //start with backlight off to avoid noise on screen
    DEV_Digital_Write(SD_CS_PIN, 1);
}


/********************************************************************************
function:	System Init
note:
	Initialize the communication method
********************************************************************************/
uint8_t System_Init(void)
{
	DEV_GPIO_Init();
	spi_init(SPI_PORT,8000000);  //was 4000000
	gpio_set_function(LCD_CLK_PIN,GPIO_FUNC_SPI);
	gpio_set_function(LCD_MOSI_PIN,GPIO_FUNC_SPI);
	gpio_set_function(LCD_MISO_PIN,GPIO_FUNC_SPI);

    return 0;
}


/*********************************************
function:	Hardware interface
note:
	SPI4W_Write_Byte(value) : 
		Register hardware SPI
*********************************************/	
uint8_t SPI4W_Write_Byte(uint8_t value)                                    
{   
	uint8_t rxDat;
	spi_write_read_blocking(spi1,&value,&rxDat,1);
    return rxDat;
}


uint8_t SPI4W_Read_Byte(uint8_t value)                                    
{
	return SPI4W_Write_Byte(value);
}


/*******************************************************************************
function:
	Hardware reset
*******************************************************************************/
static void LCD_Reset(void)
{
    DEV_Digital_Write(LCD_RST_PIN,1);
    busy_wait_ms(500);
    DEV_Digital_Write(LCD_RST_PIN,0);
    busy_wait_ms(500);
    DEV_Digital_Write(LCD_RST_PIN,1);
    busy_wait_ms(500);
}

void LCD_SetBackLight(uint8_t Value)
{
    DEV_Digital_Write(LCD_BKL_PIN, Value);
//	PWM_SetValue(value);
}

uint8_t LCD_Read_Id(void)
{
	uint8_t reg = 0xDC;
	uint8_t tx_val = 0x00;
	uint8_t rx_val;
    DEV_Digital_Write(LCD_CS_PIN, 0);
    DEV_Digital_Write(LCD_DC_PIN, 0);
	SPI4W_Write_Byte(reg);
	spi_write_read_blocking(spi1,&tx_val,&rx_val,1);
    DEV_Digital_Write(LCD_CS_PIN, 1);
	return rx_val;
}


/*******************************************************************************
function:
		Write register address and data
*******************************************************************************/
void LCD_WriteReg(uint8_t Reg)
{
    DEV_Digital_Write(LCD_DC_PIN,0);
    DEV_Digital_Write(LCD_CS_PIN,0);
    SPI4W_Write_Byte(Reg);
	DEV_Digital_Write(LCD_CS_PIN,1);
}


void LCD_WriteData(uint16_t Data)
{
    DEV_Digital_Write(LCD_DC_PIN,1);
    DEV_Digital_Write(LCD_CS_PIN,0);
    SPI4W_Write_Byte((uint8_t)Data);
    DEV_Digital_Write(LCD_CS_PIN,1);
}


/*******************************************************************************
function:
		Common register initialization
*******************************************************************************/
static void LCD_InitReg(void)
{
    LCD_WriteReg(0x11);
    busy_wait_ms(100);
    LCD_WriteReg(0x36);
    LCD_WriteData(0x00);
    LCD_WriteReg(0x3a);
    LCD_WriteData(0x55);
    LCD_WriteReg(0xb2);
    LCD_WriteData(0x0c);
    LCD_WriteData(0x0c);
    LCD_WriteData(0x00);
    LCD_WriteData(0x33);
    LCD_WriteData(0x33);
    LCD_WriteReg(0xb7);
    LCD_WriteData(0x35);
    LCD_WriteReg(0xbb);
    LCD_WriteData(0x28);
    LCD_WriteReg(0xc0);
    LCD_WriteData(0x3c);
    LCD_WriteReg(0xc2);
    LCD_WriteData(0x01);
    LCD_WriteReg(0xc3);
    LCD_WriteData(0x0b);
    LCD_WriteReg(0xc4);
    LCD_WriteData(0x20);
    LCD_WriteReg(0xc6);
    LCD_WriteData(0x0f);
    LCD_WriteReg(0xD0);
    LCD_WriteData(0xa4);
    LCD_WriteData(0xa1);
    LCD_WriteReg(0xe0);
    LCD_WriteData(0xd0);
    LCD_WriteData(0x01);
    LCD_WriteData(0x08);
    LCD_WriteData(0x0f);
    LCD_WriteData(0x11);
    LCD_WriteData(0x2a);
    LCD_WriteData(0x36);
    LCD_WriteData(0x55);
    LCD_WriteData(0x44);
    LCD_WriteData(0x3a);
    LCD_WriteData(0x0b);
    LCD_WriteData(0x06);
    LCD_WriteData(0x11);
    LCD_WriteData(0x20);
    LCD_WriteReg(0xe1);
    LCD_WriteData(0xd0);
    LCD_WriteData(0x02);
    LCD_WriteData(0x07);
    LCD_WriteData(0x0a);
    LCD_WriteData(0x0b);
    LCD_WriteData(0x18);
    LCD_WriteData(0x34);
    LCD_WriteData(0x43);
    LCD_WriteData(0x4a);
    LCD_WriteData(0x2b);
    LCD_WriteData(0x1b);
    LCD_WriteData(0x1c);
    LCD_WriteData(0x22);
    LCD_WriteData(0x1f);
    LCD_WriteReg(0x55);
    LCD_WriteData(0xB0);
    LCD_WriteReg(0x29);
}


/********************************************************************************
function:
	initialization
********************************************************************************/
void LCD_Init()
{
    System_Init();  //LCD GPIO setup
    LCD_Reset();  //Hardware reset
    LCD_InitReg();  //Set the initialization register
	busy_wait_ms(200);
}

/********************************************************************************
function:	Sets the start position and size of the display area
parameter:
	Xstart 	:   X direction Start coordinates
	Ystart  :   Y direction Start coordinates
	Xend    :   X direction end coordinates
	Yend    :   Y direction end coordinates
********************************************************************************/
void LCD_SetWindow(uint16_t Xstart, uint16_t Ystart,	uint16_t Xend, uint16_t Yend)
{	

	//set the X coordinates
	LCD_WriteReg(0x2A);
	LCD_WriteData(Xstart >> 8);	 		//Set the horizontal starting point to the high octet
	LCD_WriteData(Xstart & 0xff);	 	//Set the horizontal starting point to the low octet
	LCD_WriteData((Xend) >> 8);		//Set the horizontal end to the high octet
	LCD_WriteData((Xend) & 0xff);	//Set the horizontal end to the low octet

	//set the Y coordinates
	LCD_WriteReg(0x2B);
	LCD_WriteData(Ystart >> 8);
	LCD_WriteData(Ystart & 0xff );
	LCD_WriteData((Yend) >> 8);
	LCD_WriteData((Yend) & 0xff);

    LCD_WriteReg(0x2C);
}

/*******************************************************************************
function:
		Write register data to window
*******************************************************************************/
void LCD_WriteWindow(uint16_t Data, uint32_t DataLen)
{
    uint32_t i;
    DEV_Digital_Write(LCD_DC_PIN,1);
    DEV_Digital_Write(LCD_CS_PIN,0);
    for(i = 0; i < DataLen; i++) {
        SPI4W_Write_Byte(Data >> 8);
        SPI4W_Write_Byte(Data & 0XFF);
    }
	DEV_Digital_Write(LCD_CS_PIN,1);
}

