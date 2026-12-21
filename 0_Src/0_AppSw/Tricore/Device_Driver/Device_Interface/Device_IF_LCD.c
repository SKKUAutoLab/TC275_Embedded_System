/*
 * Device_IF_LCD.c
 *
 *  Created on: 2018. 8. 9.
 *      Author: JW_Park
 */


#include "Device_IF.h"
#include "Peripherals_GPIO.h"
#include "Device_IF_LCD.h"

#include <stdarg.h>
#include <stdio.h>

static unsigned char LCD_Code;
static unsigned char read_LCD_Code1;
static unsigned char read_LCD_Code2;
static unsigned char read_LCD_Code3;

// Color definitions
#define BLACK       0x0000      /*   0,   0,   0 */
#define NAVY        0x000F      /*   0,   0,  15 */
#define DARKGREEN   0x03E0      /*   0,  31,   0 */
#define DARKCYAN    0x03EF      /*   0,  31,  15 */
#define MAROON      0x7800      /*  15,   0,   0 */
#define PURPLE      0x780F      /*  15,   0,  15 */
#define OLIVE       0x7BE0      /*  15,  31,   0 */
#define LIGHTGREY   0xC618      /*  24,  48,  24 */
#define DARKGREY    0x7BEF      /*  15,  31,  15 */
#define BLUE        0x001F      /*   0,   0,  31 */
#define GREEN       0x07E0      /*   0,  63,   0 */
#define CYAN        0x07FF      /*   0,  63,  31 */
#define RED         0xF800      /*  31,   0,   0 */
#define MAGENTA     0xF81F      /*  31,   0,  31 */
#define YELLOW      0xFFE0      /*  31,  63,   0 */
#define WHITE       0xFFFF      /*  31,  63,  31 */
#define ORANGE      0xFD20      /*  31,  41,   0 */
#define GREENYELLOW 0xAFE5      /*  21,  63,   5 */
#define PINK        0xF81F      /*  31,   0,  31 */

#define RGB565CONVERT(red, green, blue) (int) (((red >> 3) << 11) | ((green >> 2) << 5) | (blue >> 3))
/* Initialize Device of LCD --------------------------------------------------*/


uint8 bitmap[32] = {
    0xFF, 0xFF,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0x80, 0x01,
    0xFF, 0xFF
};

// Color definitions
#define BLACK       0x0000      /*   0,   0,   0 */
#define NAVY        0x000F      /*   0,   0,  15 */
#define DARKGREEN   0x03E0      /*   0,  31,   0 */
#define DARKCYAN    0x03EF      /*   0,  31,  15 */
#define MAROON      0x7800      /*  15,   0,   0 */
#define PURPLE      0x780F      /*  15,   0,  15 */
#define OLIVE       0x7BE0      /*  15,  31,   0 */
#define LIGHTGREY   0xC618      /*  24,  48,  24 */
#define DARKGREY    0x7BEF      /*  15,  31,  15 */
#define BLUE        0x001F      /*   0,   0,  31 */
#define GREEN       0x07E0      /*   0,  63,   0 */
#define CYAN        0x07FF      /*   0,  63,  31 */
#define RED         0xF800      /*  31,   0,   0 */
#define MAGENTA     0xF81F      /*  31,   0,  31 */
#define YELLOW      0xFFE0      /*  31,  63,   0 */
#define WHITE       0xFFFF      /*  31,  63,  31 */
#define ORANGE      0xFD20      /*  31,  41,   0 */
#define GREENYELLOW 0xAFE5      /*  21,  63,   5 */
#define PINK        0xF81F      /*  31,   0,  31 */

uint32 data_1;
uint32 data_2;
uint32 data_3;

void IO_set_LCD(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Device setting for LCD line. -------------------------------*/

	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("IO_Set_LCD\t\t\t-> ");
	#endif /*-----------------------------------------------------------------*/

	/* IO Settings for LCD ---------------------------------------------------*/
	setPort_GPIO_LCD();

	//LCD_Code = ILI9325;
	LCD_Code = ILI9341;

	IO_LCD_Initialize();

	// Clear
	IO_LCD_Clear(BLACK);	Delay_ms_LCD(1000);
	//IO_LCD_Clear(BLUE);		Delay_ms_LCD(2000);
	//IO_LCD_Clear(RED);		Delay_ms_LCD(2000);
	//IO_LCD_Clear(GREEN);	Delay_ms_LCD(2000);
	//Delay_ms_LCD(1000);

	// Line
	IO_LCD_Clear(BLACK);	Delay_ms_LCD(1000); 	//Delay
	IO_LCD_GUI_DrawLine(15, 40, 50, 40, WHITE); 		Delay_ms_LCD(1000); 	//Delay
	IO_LCD_GUI_DrawLine(15, 60, 70, 60, DARKCYAN); 		Delay_ms_LCD(1000); 	//Delay
	IO_LCD_GUI_DrawLine(15, 80, 90, 80, ORANGE); 		Delay_ms_LCD(1000); 	//Delay
	IO_LCD_GUI_DrawLine(15, 100, 110, 100, YELLOW); 	Delay_ms_LCD(1000); 	//Delay
	IO_LCD_GUI_DrawLine(15, 120, 130, 120, BLUE);		Delay_ms_LCD(1000); 	//Delay

	// Rect
	IO_LCD_Clear(BLACK);	Delay_ms_LCD(1000); 	//Delay
	IO_LCD_GUI_DrawRect(15, 15, 30, 30, WHITE);		Delay_ms_LCD(1000);
	IO_LCD_GUI_DrawRect(30, 30, 45, 45, DARKCYAN);	Delay_ms_LCD(1000);
	IO_LCD_GUI_DrawRect(45, 45, 60, 60, ORANGE);	Delay_ms_LCD(1000);
	IO_LCD_GUI_DrawRect(60, 60, 75, 75, YELLOW);	Delay_ms_LCD(1000);
	IO_LCD_GUI_DrawRect(75, 75, 90, 90, BLUE);		Delay_ms_LCD(1000);


	// Text
	IO_LCD_Clear(BLACK);
	IO_LCD_GUI_Text(0,0, "This is Automotive Embedded System.",WHITE,BLACK);
	IO_LCD_GUI_Text(20,100,"Created by Automation Lab.",DARKCYAN,BLACK);
	IO_LCD_GUI_Text(20,120,"HYUNDAI NGV Corperation.",ORANGE,BLACK);
	IO_LCD_GUI_Text(100,160,"Please wait!",YELLOW,BLACK);
	IO_LCD_GUI_Text(100,180,"Example [1]",BLUE,BLACK);

	Delay_ms_LCD(2000); 	//Delay

	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("Done.\r\n");
	#endif /*-----------------------------------------------------------------*/
}
/*----------------------------------------------------------------------------*/

/* Sets LCD Index by Word unit -----------------------------------------------*/
void IO_LCD_writeWord_Register(unsigned int word_LCD_reg, unsigned int word_LCD_reg_value)
{
	/* Input	: Word value for LCD Register and LCD Register value. --------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Write LCD Register value to LCD Register. ------------------*/

	/* Enter byte data to LCD Register ---------------------------------------*/
	/* Write 16-bit Index, then Write Register -------------------------------*/
	if(LCD_Code == ILI9341)
	{
		f_Cs(0);
		IO_LCD_writeWord_Index(word_LCD_reg);
		IO_LCD_writeWord_Data(word_LCD_reg_value);
		f_Cs(1);
	}
	else
	{
		f_Cs(0);
		IO_LCD_writeWord_Index(word_LCD_reg);
		/* Write 16-bit Register -------------------------------------------------*/
		IO_LCD_writeWord_Data(word_LCD_reg_value);
		f_Cs(1);
	}

	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
	printf_SysLog("WriteWord_LCD_Register\r\n");
	#endif /*-----------------------------------------------------------------*/
}
/*----------------------------------------------------------------------------*/

void IO_LCD_writeWord_Register_Ex(unsigned int word_LCD_reg, unsigned int word_LCD_reg_value, bool isOnlyCmd)
{
	/* Input	: Word value for LCD Register and LCD Register value. --------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Write LCD Register value to LCD Register. ------------------*/

	/* Enter byte data to LCD Register ---------------------------------------*/
	/* Write 16-bit Index, then Write Register -------------------------------*/
	f_Cs(0);

	IO_LCD_writeWord_Index(word_LCD_reg);
	if(isOnlyCmd == 1)
	{
		IO_LCD_writeWord_Data(word_LCD_reg_value);
	}

	f_Cs(1);
	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
	printf_SysLog("WriteWord_LCD_Register\r\n");
	#endif /*-----------------------------------------------------------------*/
}
/*----------------------------------------------------------------------------*/


/* Sets LCD Index by Word unit -----------------------------------------------*/
void IO_LCD_writeWord_Index(uint16 word_LCD_index)
{
	/* Input	: Word value for LCD Index. ----------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Write value to LCD Index. ----------------------------------*/

	/* Enter byte data to LCD Index ------------------------------------------*/
	if(LCD_Code == ILI9341)
	{
/*		f_Cs(0);
		f_Rs(0);		// CMD

		Delay_ms_LCD(0);
		setWord_GPIO_LCD_d(word_LCD_index);
		Delay_ms_LCD(0);

		f_nWr(0);	// One Clock
		f_nWr(1);	//

*/
		f_Rs(0); 			// CMD
		//f_nRd(1);	 		//RD=0
		Delay_ms_LCD(0); //delay
		setWord_GPIO_LCD_d(word_LCD_index);
		Delay_ms_LCD(0); 	//Delay
		f_nWr(0);			// One Clock
		Delay_ms_LCD(0); //delay
		f_nWr(1);			//
/*
		Clr_Rs; //RS=0
		Set_nRd; //RD=0
		LCD_Delay(0); //Delay
		GPIOB->ODR = index; Write command
		LCD_Delay(0); //Delay
		Clr_nWr; //WR=0
		Set_nWr; //WR=1
*/
	}
	else
	{
		f_Rs(0);
		f_BLCNT(1);
		Delay_ms_LCD(0);
		setWord_GPIO_LCD_d(word_LCD_index);
		Delay_ms_LCD(0);
		f_nWr(0);
		f_nWr(1);
	}


	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
	printf_SysLog("WriteWord_LCD_Index\r\n");
	#endif /*-----------------------------------------------------------------*/
}
/*----------------------------------------------------------------------------*/
uint16 data;

void IO_LCD_writeWord_Data_Contin(uint16 word_LCD_data)
{
	/* Input	: Word value for LCD Data. -----------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Write value to LCD Data. -----------------------------------*/

	/* Enter byte data to LCD Data -------------------------------------------*/
	if(LCD_Code == ILI9341)
	{
		f_Rs(1);		// Data
		data = word_LCD_data;
		setWord_GPIO_LCD_d(word_LCD_data);

		f_nWr(0);		// 데이터 사이에서  Wr (Low -> High) 처리 해야 하지만 타이밍을 위해서 데이터 먼저 넣고 클럭 움직임
		f_nWr(1);

	}
	else
	{
		f_Rs(1);
		Delay_ms_LCD(0);
		setWord_GPIO_LCD_d(word_LCD_data);
		Delay_ms_LCD(0);
		f_nWr(0);
		f_nWr(1);
	}

	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
	printf_SysLog("WriteWord_LCD_Data\r\n");
	#endif /*-----------------------------------------------------------------*/
}

/* Sets LCD Data by Word unit ------------------------------------------------*/
void IO_LCD_writeWord_Data(uint32 word_LCD_data)
{
	/* Input	: Word value for LCD Data. -----------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Write value to LCD Data. -----------------------------------*/

	/* Enter byte data to LCD Data -------------------------------------------*/
	if(LCD_Code == ILI9341)
	{
		f_Rs(1);		// Data
		Delay_ms_LCD(0); //delay
		data = word_LCD_data;
		setWord_GPIO_LCD_d(word_LCD_data);
		Delay_ms_LCD(0); //delay

		f_nWr(0);		// 데이터 사이에서  Wr (Low -> High) 처리 해야 하지만 타이밍을 위해서 데이터 먼저 넣고 클럭 움직임
		Delay_ms_LCD(0); //delay
		f_nWr(1);
/*
		Clr_Cs; //CS=1
		Set_Rs; //RS=1
		LCD_Delay(0); //delay
		GPIOB->ODR = data;  GPIO_Write(GPIOB,data);
		LCD_Delay(0); //delay
		Clr_nWr; //WR=0
		Set_nWr; //WR=1
		Set_Cs; //CS=1
*/

	}
	else
	{
		f_Rs(1);
		Delay_ms_LCD(0);
		setWord_GPIO_LCD_d(word_LCD_data);
		Delay_ms_LCD(0);
		f_nWr(0);
		f_nWr(1);
	}

	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
	printf_SysLog("WriteWord_LCD_Data\r\n");
	#endif /*-----------------------------------------------------------------*/
}
void IO_LCD_writeWord_DataSpecial(unsigned int word_LCD_data)
{
	f_Rs(1);		// Data

	Delay_ms_LCD(0);
	setWord_GPIO_LCD_d(word_LCD_data);
	Delay_ms_LCD(0);

	f_nWr(0);		// 데이터 사이에서  Wr (Low -> High) 처리 해야 하지만 타이밍을 위해서 데이터 먼저 넣고 클럭 움직임
	f_nWr(1);

}
unsigned int Lcd_data[4];

unsigned int IO_LCD_read_DisplayID()
{
	unsigned int result = 0;

	printf_SysLog("IO_LCD_GetModuleID\t -> Start.\r\n");

	f_Cs(0);
	IO_LCD_writeWord_Index(0xD3);
	f_Cs(1);

	f_Cs(0);
	Lcd_data[0] = getWord_GPIO_LCD_d_test(); // Dummy data
	Lcd_data[1] = getWord_GPIO_LCD_d_test();
	Lcd_data[2] = getWord_GPIO_LCD_d_test();
	Lcd_data[3] = getWord_GPIO_LCD_d_test();
	f_Cs(1);

	if(Lcd_data[2] == 0x93 && Lcd_data[3] == 0x41)
	{
		result = ILI9341;
	}
	else
	{
		result = ILI9325;
	}

	printf_SysLog("IO_LCD_GetModuleID\t -> Done.\r\n");
	return result;
}


/*----------------------------------------------------------------------------*/
unsigned int IO_LCD_readWord_Index(unsigned int word_LCD_index)
{
	unsigned int LCD_RAM;

	if(LCD_Code == ILI9341)
	{
		f_Rs(0);

		Delay_ms_LCD(0);
		setWord_GPIO_LCD_d(word_LCD_index);
		Delay_ms_LCD(0);

		f_nWr(0);			// One Clock
		Delay_ms_LCD(0);
		f_nWr(1);			//
	}
	else
	{
		f_Cs(0);
		IO_LCD_writeWord_Index(word_LCD_index);     //Write command; that is, the address of the data to be read;
		Delay_ms_LCD(10);
		LCD_RAM = getWord_GPIO_LCD_d();  //data readout;
		f_Cs(1);
	}

	return LCD_RAM;
}

/* Sets LCD Data by Word unit ------------------------------------------------*/
unsigned int IO_LCD_readWord_Data(unsigned int word_LCD_index)
{
	/* Input	: Word value for LCD Index. ----------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Read value from LCD Data. ----------------------------------*/

	/* Enter byte data to LCD Data -------------------------------------------*/
	unsigned int result;

	/* Write 16-bit Index (then Read Register) -------------------------------*/
	if(LCD_Code == ILI9341)
	{

		result = getWord_GPIO_LCD_d_test();

		return result;
	}
	else
	{
		f_Cs(0);
		IO_LCD_writeWord_Index(word_LCD_index);
		/* Read 16-bit Register --------------------------------------------------*/
		word_LCD_index = getWord_GPIO_LCD_d();
		f_Cs(1);
	}

	return word_LCD_index;

	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
	printf_SysLog("ReadWord_LCD Data\t-> x \r\n");
	#endif /*-----------------------------------------------------------------*/
}
/*----------------------------------------------------------------------------*/

/* Initialize LCD ------------------------------------------------------------*/
void IO_LCD_Initialize_ILI9325(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Initialize LCD Parameter. ----------------------------------*/

//	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
//	printf_SysLog("IO_LCD_Initilize\t -> Start\r\n");
//	#endif /*-----------------------------------------------------------------*/

	// Original
//	f_reset(0);	Delay_ms_LCD(10);
//	f_reset(1);	Delay_ms_LCD(10);
//	setBit_GPIO_LCD_bl(4, 1);	Delay_ms_LCD(10);

// Changed by Ton
	f_reset(1);
	Delay_ms_LCD(5);
	f_reset(0);
	Delay_ms_LCD(5);
	f_reset(1);
	f_Cs(0);
	f_nRd(1);
	f_nWr(1);
	Delay_ms_LCD(5);
	f_BLCNT(1);

	/* Set MN(multipliers) of PLL, VCO = crystal frequency * (N+1) -----------*/
	/* PLL frequency = VCO/M with 250MHz < VCO < 800MHz ----------------------*/
	/* The max PLL frequency is around 120MHz.
	 * To obtain 120MHz as the PLL frequency ---------------------------------*/

	/* Set MN(multipliers) of PLL, VCO = crystal frequency * (N+1) -----------*/
	/* PLL frequency = VCO/M with 250MHz < VCO < 800MHz ----------------------*/
	/* The max PLL frequency is around 120MHz.
	 * To obtain 120MHz as the PLL frequency ---------------------------------*/

	/* Read LCD ID	----------------------------------------------------------*/
	//unsigned int DeviceCode;
	//DeviceCode = LCD_ReadReg(0x0000);
	//DeviceCode = 0x9325;

	/* Start Initialize LCD --------------------------------------------------*/

	IO_LCD_writeWord_Register(0x00e7,0x0010);
	IO_LCD_writeWord_Register(0x0000,0x0001);  	/* Start Internal OSC --------*/

	IO_LCD_writeWord_Register(0x0001,(0<<10)|(1<<8));

	IO_LCD_writeWord_Register(0x0002,0x0700); 	/* Power On Sequence ---------*/
	#if (DISP_ORIENTATION == 0)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(1<<5)|(1<<4)|(0<<3));
	#elif (DISP_ORIENTATION == 90)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(0<<5)|(1<<4)|(1<<3));
	#elif (DISP_ORIENTATION == 180)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(0<<5)|(0<<4)|(0<<3));
	#elif (DISP_ORIENTATION == 270)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(1<<5)|(0<<4)|(1<<3));
	#endif
	IO_LCD_writeWord_Register(0x0004,0x0000);
	IO_LCD_writeWord_Register(0x0008,0x0207);
	IO_LCD_writeWord_Register(0x0009,0x0000);
	IO_LCD_writeWord_Register(0x000a,0x0000); 	/* Display Setting -----------*/
	IO_LCD_writeWord_Register(0x000c,0x0001);	/* Display Setting -----------*/
	IO_LCD_writeWord_Register(0x000d,0x0000);
	IO_LCD_writeWord_Register(0x000f,0x0000);

	/* Power On Sequence -----------------------------------------------------*/
	IO_LCD_writeWord_Register(0x0010,0x0000);
	IO_LCD_writeWord_Register(0x0011,0x0007);
	IO_LCD_writeWord_Register(0x0012,0x0000);
	IO_LCD_writeWord_Register(0x0013,0x0000);
	Delay_ms_LCD(5);

	IO_LCD_writeWord_Register(0x0010,0x1590);
	IO_LCD_writeWord_Register(0x0011,0x0227);
	Delay_ms_LCD(5);

	IO_LCD_writeWord_Register(0x0012,0x009c);
	Delay_ms_LCD(5);

	IO_LCD_writeWord_Register(0x0013,0x1900);
	IO_LCD_writeWord_Register(0x0029,0x0023);
	IO_LCD_writeWord_Register(0x002b,0x000e);
	Delay_ms_LCD(10);

	IO_LCD_writeWord_Register(0x0030,0x0007);
	IO_LCD_writeWord_Register(0x0031,0x0707);
	IO_LCD_writeWord_Register(0x0032,0x0006);
	IO_LCD_writeWord_Register(0x0035,0x0704);
	IO_LCD_writeWord_Register(0x0036,0x1f04);
	IO_LCD_writeWord_Register(0x0037,0x0004);
	IO_LCD_writeWord_Register(0x0038,0x0000);
	IO_LCD_writeWord_Register(0x0039,0x0706);
	IO_LCD_writeWord_Register(0x003c,0x0701);
	IO_LCD_writeWord_Register(0x003d,0x000f);
	Delay_ms_LCD(5);

	IO_LCD_writeWord_Register(0x0050,0x0000);
	IO_LCD_writeWord_Register(0x0051,0x00ef);
	IO_LCD_writeWord_Register(0x0052,0x0000);
	IO_LCD_writeWord_Register(0x0053,0x013f);
	IO_LCD_writeWord_Register(0x0060,0xa700);
 	IO_LCD_writeWord_Register(0x0061,0x0001);
	IO_LCD_writeWord_Register(0x006a,0x0000);
	IO_LCD_writeWord_Register(0x0080,0x0000);
	IO_LCD_writeWord_Register(0x0081,0x0000);
	IO_LCD_writeWord_Register(0x0082,0x0000);
	IO_LCD_writeWord_Register(0x0083,0x0000);
	IO_LCD_writeWord_Register(0x0084,0x0000);
	IO_LCD_writeWord_Register(0x0085,0x0000);
	IO_LCD_writeWord_Register(0x0090,0x0010);
	IO_LCD_writeWord_Register(0x0092,0x0600);
	IO_LCD_writeWord_Register(0x0093,0x0003);
	IO_LCD_writeWord_Register(0x0095,0x0110);
	IO_LCD_writeWord_Register(0x0097,0x0000);
	IO_LCD_writeWord_Register(0x0098,0x0000);

	/* Display On Sequence ---------------------------------------------------*/
	IO_LCD_writeWord_Register(0x0007,0x0133);
    Delay_ms_LCD(10);

	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
    printf_SysLog("IO_LCD_Initilize\t -> Done.\r\n");
	#endif /*-----------------------------------------------------------------*/
}

void IO_LCD_Initialize_Test2(void)
{
	// 배포된 메뉴얼 내용을 그대로 사용한 경우, 동작이 되지 않음

	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Initialize LCD Parameter. ----------------------------------*/

//	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
//	printf_SysLog("IO_LCD_Initilize\t -> Start\r\n");
//	#endif /*-----------------------------------------------------------------*/

	// Original
	f_reset(1);
	Delay_ms_LCD(5);
	f_reset(0);
	Delay_ms_LCD(5);
	f_reset(1);
	f_Cs(1);
	f_nRd(1);
	f_nWr(1);
	Delay_ms_LCD(5);
	f_BLCNT(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0x3A);
	IO_LCD_writeWord_Data(0x55);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xB5);
	IO_LCD_writeWord_Data(0X04);
	IO_LCD_writeWord_Data(0X04);
	IO_LCD_writeWord_Data(0X0A);
	IO_LCD_writeWord_Data(0x14);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0x35);
	IO_LCD_writeWord_Data(0x00);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xCF);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0xEA);
	IO_LCD_writeWord_Data(0xF0);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xED);
	IO_LCD_writeWord_Data(0x64);
	IO_LCD_writeWord_Data(0x03);
	IO_LCD_writeWord_Data(0x12);
	IO_LCD_writeWord_Data(0x81);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xE8);
	IO_LCD_writeWord_Data(0x85);
	IO_LCD_writeWord_Data(0x10);
	IO_LCD_writeWord_Data(0x78);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xCB);
	IO_LCD_writeWord_Data(0x39);
	IO_LCD_writeWord_Data(0x2C);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x33);
	IO_LCD_writeWord_Data(0x06);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xF7);
	IO_LCD_writeWord_Data(0x20);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xEA);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x00);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xC0); //Power control
	IO_LCD_writeWord_Data(0x21); //VRH[5:0]
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xC1); //Power control
	IO_LCD_writeWord_Data(0x10); //SAP[2:0];BT[3:0]
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xC5); //VCM control
	IO_LCD_writeWord_Data(0x4F); //3F
	IO_LCD_writeWord_Data(0x38); //3C
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xC7); //VCM control2
	IO_LCD_writeWord_Data(0xB7);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0x36); // Memory Access Control
	if (DISP_ORIENTATION == 0)
		IO_LCD_writeWord_Data(0x08 | 0x00);
	else if (DISP_ORIENTATION == 90)
		IO_LCD_writeWord_Data(0x08 | 0xa0);
	else if(DISP_ORIENTATION == 180)
		IO_LCD_writeWord_Data(0x08 | 0xc0);
	else
		IO_LCD_writeWord_Data(0x08 | 0x60);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xB1);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x0013);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xB6); // Display Function Control
	IO_LCD_writeWord_Data(0x0A);
	IO_LCD_writeWord_Data(0xA2);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xF2); // 3Gamma Function Disable
	IO_LCD_writeWord_Data(0x02);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0x26); //Gamma curve selected
	IO_LCD_writeWord_Data(0x01);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xE0); //Set Gamma
	IO_LCD_writeWord_Data(0x0F);
	IO_LCD_writeWord_Data(0x0027);
	IO_LCD_writeWord_Data(0x24);
	IO_LCD_writeWord_Data(0x0C);
	IO_LCD_writeWord_Data(0x10);
	IO_LCD_writeWord_Data(0x08);
	IO_LCD_writeWord_Data(0x55);
	IO_LCD_writeWord_Data(0x87);
	IO_LCD_writeWord_Data(0x45);
	IO_LCD_writeWord_Data(0x08);
	IO_LCD_writeWord_Data(0x14);
	IO_LCD_writeWord_Data(0x07);
	IO_LCD_writeWord_Data(0x13);
	IO_LCD_writeWord_Data(0x08);
	IO_LCD_writeWord_Data(0x00);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0xE1); //Set Gamma
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x0F);
	IO_LCD_writeWord_Data(0x12);
	IO_LCD_writeWord_Data(0x05);
	IO_LCD_writeWord_Data(0x11);
	IO_LCD_writeWord_Data(0x06);
	IO_LCD_writeWord_Data(0x25);
	IO_LCD_writeWord_Data(0x34);
	IO_LCD_writeWord_Data(0x37);
	IO_LCD_writeWord_Data(0x01);
	IO_LCD_writeWord_Data(0x08);
	IO_LCD_writeWord_Data(0x07);
	IO_LCD_writeWord_Data(0x2B);
	IO_LCD_writeWord_Data(0x34);
	IO_LCD_writeWord_Data(0x0F);
	f_Cs(1);

	f_Cs(0);
	IO_LCD_writeWord_Index(0x11); //Exit Sleep
	f_Cs(1);

	delay_ms(120);
	f_Cs(0);
	IO_LCD_writeWord_Index(0x29); //Display on
	f_Cs(1);

	printf_SysLog("IO_LCD_Initilize_Test2\t -> Done.\r\n");

/*
	//POWER CONTROL A
	IO_LCD_writeWord_Index(0xCB);
	IO_LCD_writeWord_Data(0x39);
	IO_LCD_writeWord_Data(0x2C);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x34);
	IO_LCD_writeWord_Data(0x02);
	Delay_ms_LCD(5);

	//POWER CONTROL B
	IO_LCD_writeWord_Index(0xCF);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0xC1);
	IO_LCD_writeWord_Data(0x30);
	Delay_ms_LCD(5);

	//DRIVER TIMING CONTROL A
	IO_LCD_writeWord_Index(0xE8);
	IO_LCD_writeWord_Data(0x85);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x78);
	Delay_ms_LCD(5);

	//DRIVER TIMING CONTROL B
	IO_LCD_writeWord_Index(0xEA);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x00);
	Delay_ms_LCD(5);

	//POWER ON SEQUENCE CONTROL
	IO_LCD_writeWord_Index(0xED);
	IO_LCD_writeWord_Data(0x64);
	IO_LCD_writeWord_Data(0x03);
	IO_LCD_writeWord_Data(0x12);
	IO_LCD_writeWord_Data(0x81);
	Delay_ms_LCD(5);

	//PUMP RATIO CONTROL
	IO_LCD_writeWord_Index(0xF7);
	IO_LCD_writeWord_Data(0x20);
	Delay_ms_LCD(5);

	//POWER CONTROL,VRH[5:0]
	IO_LCD_writeWord_Index(0xC0);
	IO_LCD_writeWord_Data(0x23);
	Delay_ms_LCD(5);

	//POWER CONTROL,SAP[2:0];BT[3:0]
	IO_LCD_writeWord_Index(0xC1);
	IO_LCD_writeWord_Data(0x10);
	Delay_ms_LCD(5);

	//VCM CONTROL
	IO_LCD_writeWord_Index(0xC5);
	IO_LCD_writeWord_Data(0x3E);
	IO_LCD_writeWord_Data(0x28);
	Delay_ms_LCD(5);

	//VCM CONTROL 2
	IO_LCD_writeWord_Index(0xC7);
	IO_LCD_writeWord_Data(0x86);
	Delay_ms_LCD(5);

	//MEMORY ACCESS CONTROL
	IO_LCD_writeWord_Index(0x36);
	IO_LCD_writeWord_Data(0x48);
	Delay_ms_LCD(5);

	//PIXEL FORMAT
	IO_LCD_writeWord_Index(0x3A);
	IO_LCD_writeWord_Data(0x55);
	Delay_ms_LCD(5);

	//FRAME RATIO CONTROL, STANDARD RGB COLOR
	IO_LCD_writeWord_Index(0xB1);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x18);
	Delay_ms_LCD(5);

	//DISPLAY FUNCTION CONTROL
	IO_LCD_writeWord_Index(0xB6);
	IO_LCD_writeWord_Data(0x08);
	IO_LCD_writeWord_Data(0x82);
	IO_LCD_writeWord_Data(0x27);
	Delay_ms_LCD(5);

	//3GAMMA FUNCTION DISABLE
	IO_LCD_writeWord_Index(0xF2);
	IO_LCD_writeWord_Data(0x00);
	Delay_ms_LCD(5);

	//GAMMA CURVE SELECTED
	IO_LCD_writeWord_Index(0x26);
	IO_LCD_writeWord_Data(0x01);
	Delay_ms_LCD(5);

	//POSITIVE GAMMA CORRECTION
	IO_LCD_writeWord_Index(0xE0);
	IO_LCD_writeWord_Data(0x0F);
	IO_LCD_writeWord_Data(0x31);
	IO_LCD_writeWord_Data(0x2B);
	IO_LCD_writeWord_Data(0x0C);
	IO_LCD_writeWord_Data(0x0E);
	IO_LCD_writeWord_Data(0x08);
	IO_LCD_writeWord_Data(0x4E);
	IO_LCD_writeWord_Data(0xF1);
	IO_LCD_writeWord_Data(0x37);
	IO_LCD_writeWord_Data(0x07);
	IO_LCD_writeWord_Data(0x10);
	IO_LCD_writeWord_Data(0x03);
	IO_LCD_writeWord_Data(0x0E);
	IO_LCD_writeWord_Data(0x09);
	IO_LCD_writeWord_Data(0x00);
	Delay_ms_LCD(10);

	//NEGATIVE GAMMA CORRECTION
	IO_LCD_writeWord_Index(0xE1);
	IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data(0x0E);
	IO_LCD_writeWord_Data(0x14);
	IO_LCD_writeWord_Data(0x03);
	IO_LCD_writeWord_Data(0x11);
	IO_LCD_writeWord_Data(0x07);
	IO_LCD_writeWord_Data(0x31);
	IO_LCD_writeWord_Data(0xC1);
	IO_LCD_writeWord_Data(0x48);
	IO_LCD_writeWord_Data(0x08);
	IO_LCD_writeWord_Data(0x0F);
	IO_LCD_writeWord_Data(0x0C);
	IO_LCD_writeWord_Data(0x31);
	IO_LCD_writeWord_Data(0x36);
	IO_LCD_writeWord_Data(0x0F);
	Delay_ms_LCD(10);

	//EXIT SLEEP
	IO_LCD_writeWord_Index(0x11);
	Delay_ms_LCD(120);

	//TURN ON DISPLAY
	IO_LCD_writeWord_Index(0x29);

	f_Cs(1);
*/
}
void IO_LCD_Initialize(void)
{
	// Read module ID
	// 한번만 하면 정상적으로 읽어지지 않음, 두번하니 읽어짐
	IO_LCD_read_DisplayID();
	LCD_Code = IO_LCD_read_DisplayID();

	// init process
	if(LCD_Code == ILI9325)
	{
		IO_LCD_Initialize_ILI9325();
		printf_SysLog("IO_LCD_Initilize_Module ID\t -> ILI9325\r\n");
	}
	else if(LCD_Code == ILI9341)
	{
		IO_LCD_Initialize_ILI9341();
		printf_SysLog("IO_LCD_Initilize_Module ID\t -> ILI9341\r\n");
	}
}

void IO_LCD_Initialize_ILI9341(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Initialize LCD Parameter. ----------------------------------*/

//	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
//	printf_SysLog("IO_LCD_Initilize\t -> Start\r\n");
//	#endif /*-----------------------------------------------------------------*/

	// Original
/*
	f_reset(1);
	Delay_ms_LCD(5);
	f_reset(0);
	Delay_ms_LCD(5);
	f_reset(1);
	f_Cs(1);
	f_nRd(1);
	f_nWr(1);
	Delay_ms_LCD(500);
	f_BLCNT(1);
*/
	f_Cs(1);
	f_Rs(0);
	f_nWr(1);
	f_nRd(1);
	f_reset(0);
	Delay_ms_LCD(50);
	f_reset(1);
	Delay_ms_LCD(500);

/*    CS_IDLE; // Set all control bits to HIGH (idle)
    CD_DATA; // Signals are ACTIVE LOW
    WR_IDLE;
    RD_IDLE;
    RST_ACTIVE;
    delay(20);
    RST_IDLE;
    delay(500);*/

	/* Set MN(multipliers) of PLL, VCO = crystal frequency * (N+1) -----------*/
	/* PLL frequency = VCO/M with 250MHz < VCO < 800MHz ----------------------*/
	/* The max PLL frequency is around 120MHz.
	 * To obtain 120MHz as the PLL frequency ---------------------------------*/

	/* Set MN(multipliers) of PLL, VCO = crystal frequency * (N+1) -----------*/
	/* PLL frequency = VCO/M with 250MHz < VCO < 800MHz ----------------------*/
	/* The max PLL frequency is around 120MHz.
	 * To obtain 120MHz as the PLL frequency ---------------------------------*/

	/* Read LCD ID	----------------------------------------------------------*/
	//unsigned int DeviceCode;
	//DeviceCode = LCD_ReadReg(0x0000);
	//DeviceCode = 0x9325;

	/* Start Initialize LCD --------------------------------------------------*/

	// Software Reset (01h)
 	IO_LCD_writeWord_Register_Ex(0x01, 0x00, 0);
	Delay_ms_LCD(20);

	// Power Control 1 (C0h)
	// VRH[5:0] 3.3V
	IO_LCD_writeWord_Register_Ex(0xC0, 0X09, 0);

	// Memory Access Control (36h)
	// Column Address Order, RGB-BGR Order
	//IO_LCD_writeWord_Register_Ex(0x36, 0x48, 1);

	// COLMOD: Pixel Format Set (3Ah)
	// 16 bits / pixel
	IO_LCD_writeWord_Register_Ex(0x3A, 0x55, 1);
	// -> 해당 부분을 0x55로 설정하면 LCD가 정상적으로 동작하지 않음

	// Display Inversion OFF (20h)
	IO_LCD_writeWord_Register_Ex(0x20, 0x00, 0);

	// Sleep Out (11h)
	IO_LCD_writeWord_Register_Ex(0x11, 0x00, 1);
	Delay_ms_LCD(20);

	// Display ON (29h)
	IO_LCD_writeWord_Register_Ex(0x29, 0x00, 1);

	// Memory Access Control (36h)
	IO_LCD_SetRotation(DISP_ORIENTATION);

	//printf_SysLog("IO_LCD_Initilize_test1\t -> Done.\r\n");

	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
    printf_SysLog("IO_LCD_Initilize\t -> Done.\r\n");
	#endif /*-----------------------------------------------------------------*/
}

void IO_LCD_Initialize_Test(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Initialize LCD Parameter. ----------------------------------*/

//	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
//	printf_SysLog("IO_LCD_Initilize\t -> Start\r\n");
//	#endif /*-----------------------------------------------------------------*/

	// Original
	f_reset(1);
	Delay_ms_LCD(5);
	f_reset(0);
	Delay_ms_LCD(5);
	f_reset(1);
	f_Cs(0);
	f_nRd(1);
	f_nWr(1);
	Delay_ms_LCD(5);
	f_BLCNT(1);


	/* Set MN(multipliers) of PLL, VCO = crystal frequency * (N+1) -----------*/
	/* PLL frequency = VCO/M with 250MHz < VCO < 800MHz ----------------------*/
	/* The max PLL frequency is around 120MHz.
	 * To obtain 120MHz as the PLL frequency ---------------------------------*/

	/* Set MN(multipliers) of PLL, VCO = crystal frequency * (N+1) -----------*/
	/* PLL frequency = VCO/M with 250MHz < VCO < 800MHz ----------------------*/
	/* The max PLL frequency is around 120MHz.
	 * To obtain 120MHz as the PLL frequency ---------------------------------*/

	/* Read LCD ID	----------------------------------------------------------*/
	//unsigned int DeviceCode;
	//DeviceCode = LCD_ReadReg(0x0000);
	//DeviceCode = 0x9325;

	/* Start Initialize LCD --------------------------------------------------*/

	IO_LCD_writeWord_Index(0x0001);
	Delay_ms_LCD(20);

	IO_LCD_writeWord_Index(0x00C0);
	IO_LCD_writeWord_Data(0X0009);

	IO_LCD_writeWord_Index(0x0036);
	IO_LCD_writeWord_Data(0x0048);

	IO_LCD_writeWord_Index(0x003A);
	IO_LCD_writeWord_Data(0x0055);

	IO_LCD_writeWord_Index(0x0020);

	IO_LCD_writeWord_Index(0x0011);
	Delay_ms_LCD(20);

	IO_LCD_writeWord_Index(0x0029);

	printf_SysLog("IO_LCD_Initilize\t -> Done.\r\n");

	#if SysLog_state_LCD /* System Log state of LCD --------------------------*/
    printf_SysLog("IO_LCD_Initilize\t -> Done.\r\n");
	#endif /*-----------------------------------------------------------------*/
}


// Changed by Ton
void IO_LCD_Initialize_2(void)
{
//	unsigned int DeviceCode;

	f_reset(1);
	Delay_ms_LCD(5);
	f_reset(0);
	Delay_ms_LCD(5);
	f_reset(1);
	f_Cs(0);
	f_nRd(1);
	f_nWr(1);
	Delay_ms_LCD(5);
	f_BLCNT(1);
	//DeviceCode = LCD_ReadReg(0x0000);		/* Read LCD ID	*/
	//	DeviceCode = 0x9325;

	LCD_Code = ILI9325;
	IO_LCD_writeWord_Register(0x00e7,0x0010);
	IO_LCD_writeWord_Register(0x0000,0x0001);  	/* start internal osc */

	IO_LCD_writeWord_Register(0x0001,(0<<10)|(1<<8));

	IO_LCD_writeWord_Register(0x0002,0x0700); 	/* power on sequence */
	#if (DISP_ORIENTATION == 0)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(1<<5)|(1<<4)|(0<<3));
	#elif (DISP_ORIENTATION == 90)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(0<<5)|(1<<4)|(1<<3));
	#elif (DISP_ORIENTATION == 180)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(0<<5)|(0<<4)|(0<<3));
	#elif (DISP_ORIENTATION == 270)
		IO_LCD_writeWord_Register(0x0003,(1<<12)|(1<<5)|(0<<4)|(1<<3));
	#endif
		IO_LCD_writeWord_Register(0x0004,0x0000);
		IO_LCD_writeWord_Register(0x0008,0x0207);
		IO_LCD_writeWord_Register(0x0009,0x0000);
		IO_LCD_writeWord_Register(0x000a,0x0000); 	/* display setting */
		IO_LCD_writeWord_Register(0x000c,0x0001);	/* display setting */
		IO_LCD_writeWord_Register(0x000d,0x0000);
		IO_LCD_writeWord_Register(0x000f,0x0000);

	/* Power On sequence */
		IO_LCD_writeWord_Register(0x0010,0x0000);
		IO_LCD_writeWord_Register(0x0011,0x0007);
		IO_LCD_writeWord_Register(0x0012,0x0000);
		IO_LCD_writeWord_Register(0x0013,0x0000);

	Delay_ms_LCD(50);  /* delay 50 ms */

	IO_LCD_writeWord_Register(0x0010,0x1590);
	IO_LCD_writeWord_Register(0x0011,0x0227);

	Delay_ms_LCD(50);  /* delay 50 ms */

	IO_LCD_writeWord_Register(0x0012,0x009c);

	Delay_ms_LCD(50);  /* delay 50 ms */

	IO_LCD_writeWord_Register(0x0013,0x1900);
	IO_LCD_writeWord_Register(0x0029,0x0023);
	IO_LCD_writeWord_Register(0x002b,0x000e);

	Delay_ms_LCD(50);  /* delay 50 ms */
	Delay_ms_LCD(50);  /* delay 50 ms */

	IO_LCD_writeWord_Register(0x0030,0x0007);
	IO_LCD_writeWord_Register(0x0031,0x0707);
	IO_LCD_writeWord_Register(0x0032,0x0006);
	IO_LCD_writeWord_Register(0x0035,0x0704);
	IO_LCD_writeWord_Register(0x0036,0x1f04);
	IO_LCD_writeWord_Register(0x0037,0x0004);
	IO_LCD_writeWord_Register(0x0038,0x0000);
	IO_LCD_writeWord_Register(0x0039,0x0706);
	IO_LCD_writeWord_Register(0x003c,0x0701);
	IO_LCD_writeWord_Register(0x003d,0x000f);

	Delay_ms_LCD(50);  /* delay 50 ms */

	IO_LCD_writeWord_Register(0x0050,0x0000);
	IO_LCD_writeWord_Register(0x0051,0x00ef);
	IO_LCD_writeWord_Register(0x0052,0x0000);
	IO_LCD_writeWord_Register(0x0053,0x013f);
	IO_LCD_writeWord_Register(0x0060,0xa700);
	IO_LCD_writeWord_Register(0x0061,0x0001);
	IO_LCD_writeWord_Register(0x006a,0x0000);
	IO_LCD_writeWord_Register(0x0080,0x0000);
	IO_LCD_writeWord_Register(0x0081,0x0000);
	IO_LCD_writeWord_Register(0x0082,0x0000);
	IO_LCD_writeWord_Register(0x0083,0x0000);
	IO_LCD_writeWord_Register(0x0084,0x0000);
	IO_LCD_writeWord_Register(0x0085,0x0000);
	IO_LCD_writeWord_Register(0x0090,0x0010);
	IO_LCD_writeWord_Register(0x0092,0x0600);
	IO_LCD_writeWord_Register(0x0093,0x0003);
	IO_LCD_writeWord_Register(0x0095,0x0110);
	IO_LCD_writeWord_Register(0x0097,0x0000);
	IO_LCD_writeWord_Register(0x0098,0x0000);

	/* display on sequence */
	IO_LCD_writeWord_Register(0x0007,0x0133);
    Delay_ms_LCD(10);
}

/*----------------------------------------------------------------------------*/

void IO_LCD_SetRotation(uint32 DisplayDirection)
{
	f_Cs(0);

	IO_LCD_writeWord_Index(0x36); // Memory Access Control

	if (DisplayDirection == 0)
		IO_LCD_writeWord_Data(0x48);
	else if (DisplayDirection == 90)
		IO_LCD_writeWord_Data(0x28);
	else if(DisplayDirection == 180)
		IO_LCD_writeWord_Data(0x88);
	else
		IO_LCD_writeWord_Data(0xE8);

	f_Cs(1);
}

volatile uint16 color_h = 0;
volatile uint16 color_l = 0;
/* IO LCD Clear --------------------------------------------------------------*/
void IO_LCD_Clear(unsigned int Color)
{
	printf_SysLog("IO_LCD_Clear\t -> Start\r\n");
	unsigned int index = 0;

	uint8 i, j;

	if( LCD_Code == HX8347D || LCD_Code == HX8347A )
	{
		IO_LCD_writeWord_Register(0x02,0x00);
		IO_LCD_writeWord_Register(0x03,0x00);

		IO_LCD_writeWord_Register(0x04,0x00);
		IO_LCD_writeWord_Register(0x05,0xEF);

		IO_LCD_writeWord_Register(0x06,0x00);
		IO_LCD_writeWord_Register(0x07,0x00);

		IO_LCD_writeWord_Register(0x08,0x01);
		IO_LCD_writeWord_Register(0x09,0x3F);
	}
	else if(LCD_Code == ILI9341)
	{
		// 검은색으로만 해야지 잘 됨...
		printf_SysLog("IO_LCD_Clear\t -> (1) \r\n");

		if(Color == BLACK)
		{
			f_Cs(0);

			IO_LCD_setAddress(0, 0, MAX_X-1, MAX_Y-1);

			for( index = 0; index < ((MAX_X-1) * (MAX_Y-1)); index++ )
			{
				IO_LCD_writeWord_Data(Color);
				IO_LCD_writeWord_Data((Color & 0x0002) << 15);
				//IO_LCD_writeWord_Data((Color & 0x0002) << 14);
				Delay_ms_LCD(0);
			}

			f_Cs(1);
		}
		else
		{
			f_Cs(0);

			IO_LCD_setAddress(0, 0, MAX_X-1, MAX_Y-1);

			int i, j;
		    for(i=1; i<MAX_X-1; i++){
		        for(j=1; j<MAX_Y-1; j++){
		        	IO_LCD_drawPixel(i, j, Color);
		        	Delay_ms_LCD(0);
		        }
		    }

			f_Cs(1);
		}


		printf_SysLog("IO_LCD_Clear\t -> (2) \r\n");
	}
	else
	{
		IO_LCD_setCursor(0,0);

		setBit_GPIO_LCD_ctl(0,0);
		IO_LCD_writeWord_Index(0x0022);
		for( index = 0; index < MAX_X * MAX_Y; index++ )
		{
			IO_LCD_writeWord_Data(Color);
			Delay_ms_LCD(0);
		}
		setBit_GPIO_LCD_ctl(0,1);
	}

	printf_SysLog("IO_LCD_Clear\t -> Done \r\n");

}
/*----------------------------------------------------------------------------*/

void IO_LCD_setAddress(uint16 x1, uint16 y1, uint16 x2, uint16 y2)
{
	/******************************************************************************
		Set the positions X, and Y of the display window;
	*****************************************************************************/
	// x
	IO_LCD_writeWord_Index(0x2a);//Column address setting
	IO_LCD_writeWord_Data(x1>>8);
	IO_LCD_writeWord_Data(x1&0xff);
	IO_LCD_writeWord_Data(x2>>8);
	IO_LCD_writeWord_Data(x2&0xff);

	// y
	IO_LCD_writeWord_Index(0x2b);//Line address setting
	IO_LCD_writeWord_Data(y1>>8);
	IO_LCD_writeWord_Data(y1&0xff);
	IO_LCD_writeWord_Data(y2>>8);
	IO_LCD_writeWord_Data(y2&0xff);

	IO_LCD_writeWord_Index(0x2c);//Write in memory

}


/* IO Set LCD Cursor ---------------------------------------------------------*/
void IO_LCD_setCursor(unsigned int Xpos, unsigned int Ypos)
{
	/* Input	: Position X and Y on LCD. -----------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Set Cursor on LCD. -----------------------------------------*/

	unsigned int temp;

	#if (DISP_ORIENTATION == 0)

	#elif (DISP_ORIENTATION == 90)
		temp = Xpos;
		Xpos = Ypos;
		Ypos = MAX_X - 1 - temp;
	#elif (DISP_ORIENTATION == 180)
		Xpos = MAX_X - 1 - Xpos;
		Ypos = MAX_Y - 1 - Ypos;
	#elif (DISP_ORIENTATION == 270)
		temp = Ypos;
		Ypos = Xpos;
		Xpos = MAX_Y - 1 - temp;
	#endif

	if (LCD_Code == SSD1289)
	{
		IO_LCD_writeWord_Register(0x004e, Xpos);
	    IO_LCD_writeWord_Register(0x004f, Ypos);
	}
	else if(LCD_Code == ILI9341)
	{
		// x
		IO_LCD_writeWord_Index(0x2a);//Column address setting
		IO_LCD_writeWord_Data(Xpos>>8);
		IO_LCD_writeWord_Data(Xpos&0xff);

		// y
		IO_LCD_writeWord_Index(0x2b);//Line address setting
		IO_LCD_writeWord_Data(Ypos>>8);
		IO_LCD_writeWord_Data(Ypos&0xff);

		IO_LCD_writeWord_Index(0x2c);

	}
	else
	{
		IO_LCD_writeWord_Register(0x0020, Xpos);
		IO_LCD_writeWord_Register(0x0021, Ypos);
	}
}

uint16 drawColor;

void IO_LCD_drawRange(uint16 x1, uint16 y1, uint16 x2, uint16 y2, uint16 color)
{
	/******************************************************************************
		Set the positions X, and Y of the display window;
	*****************************************************************************/
	f_Cs(0);
	// x
	IO_LCD_writeWord_Index(0x2a);//Column address setting
	IO_LCD_writeWord_Data(x1>>8);
	IO_LCD_writeWord_Data(x1&0xff);
	IO_LCD_writeWord_Data(x2>>8);
	IO_LCD_writeWord_Data(x2&0xff);

	// y
	IO_LCD_writeWord_Index(0x2b);//Line address setting
	IO_LCD_writeWord_Data(y1>>8);
	IO_LCD_writeWord_Data(y1&0xff);
	IO_LCD_writeWord_Data(y2>>8);
	IO_LCD_writeWord_Data(y2&0xff);

	IO_LCD_writeWord_Index(0x2c);//Write in memory

	drawColor = color;

	int index;

	for(index = 0; index < ((MAX_X-1) * (MAX_Y-1)); index++ )
	{
		IO_LCD_writeWord_Data(color >> 8);
		IO_LCD_writeWord_Data(color & 0xFF);
	}

	f_Cs(1);
}
/*----------------------------------------------------------------------------*/

void IO_LCD_drawPixel(uint16 x, uint16 y, uint16 color)
{
	f_Cs(0);

	// x
	IO_LCD_writeWord_Index(0x2a);//Column address setting
	IO_LCD_writeWord_Data(x>>8);
	IO_LCD_writeWord_Data(x&0xff);

	// y
	IO_LCD_writeWord_Index(0x2b);//Line address setting
	IO_LCD_writeWord_Data(y>>8);
	IO_LCD_writeWord_Data(y&0xff);

	IO_LCD_writeWord_Index(0x2c);//Write in memory

	drawColor = color;

	IO_LCD_writeWord_Data(color);
	//IO_LCD_writeWord_Data(0x00);
	IO_LCD_writeWord_Data((color & 0x0003) << 15);	// 두번째 데이터를 한번 더 보내지 않으면 LCD에 Error가 발생함, 왜 그런지 모르겠음..
	f_Cs(1);
}

/* IO Get LCD Point ----------------------------------------------------------*/
unsigned int IO_LCD_GetPoint(unsigned int Xpos,unsigned int Ypos)
{
	/* Input	: Position X and Y on LCD. -----------------------------------*/
	/* Output	: Point on Position(x,y) of LCD. -----------------------------*/
	/* Jobs		: Get Point on LCD. ------------------------------------------*/

	unsigned int dummy;

	IO_LCD_setCursor(Xpos,Ypos);

	f_Cs(0);
	IO_LCD_writeWord_Index(0x0022);

	switch(LCD_Code)
	{
		case ST7781:
		case LGDP4531:
		case LGDP4535:
		case SSD1289:
		case SSD1298:
			dummy = getWord_GPIO_LCD_d();
			dummy = getWord_GPIO_LCD_d();
			f_Cs(1);
			return  dummy;
		case HX8347A:
		case HX8347D:
		{
			unsigned char red,green,blue;
			red = getWord_GPIO_LCD_d()>>3;
			green = getWord_GPIO_LCD_d()>>3;
			blue = getWord_GPIO_LCD_d()>>2;
			dummy = ( green << 11 ) | (blue << 5 ) | red;
		}
		f_Cs(1);
		return  dummy;
		default: /* 0x9320 0x9325 0x9328 0x9331 0x5408 0x1505 0x0505 0x9919 --*/
			dummy = getWord_GPIO_LCD_d();
			dummy = getWord_GPIO_LCD_d();
			f_Cs(1);
			return  GUI_LCD_BGR2RGB( dummy );
	}
}
/*----------------------------------------------------------------------------*/

/* IO Set LCD Point ----------------------------------------------------------*/
void IO_LCD_SetPoint(unsigned int Xpos, unsigned int Ypos, unsigned int color)
{
	/* Input	: Position X and Y on LCD and Point Value --------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Set Point on LCD. ------------------------------------------*/

	if( Xpos >= MAX_X || Ypos >= MAX_Y )
	{
		return;
	}
	if(LCD_Code == ILI9341)
	{
		f_Cs(0);
		IO_LCD_drawPixel(Xpos, Ypos, color);
		f_Cs(1);
	}
	else
	{
		IO_LCD_setCursor(Xpos, Ypos);
		IO_LCD_writeWord_Register(0x0022, color);
	}

}
/*----------------------------------------------------------------------------*/
void IO_LCD_GUI_DrawRect( unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2 , unsigned int color )
{

	// rudimentary clipping (drawChar w/big text requires this)
	if ((x1 >= MAX_X) || (y1 >= MAX_Y || x2 < 1 || y2 < 1)) return;
	if ((x1 + x2 - 1) >= MAX_X)  x2 = MAX_X  - x1;
	if ((y1 + y2 - 1) >= MAX_Y)  y2 = MAX_Y - y1;
	if (x2 == 1 &&  y2== 1) {
		if(LCD_Code == ILI9341)
		{
			IO_LCD_drawPixel(x1, y1, color);
		}
		else if(LCD_Code == ILI9325)
		{
			IO_LCD_setCursor(x1, y1);
			IO_LCD_writeWord_Register(0x0022, color);
		}
	    return;
	}

	int x, y;

    for(y=y1; y<y2; y++)
    {
      for(x=x1; x<x2; x++)
      {
  		if(LCD_Code == ILI9341)
  		{
  			IO_LCD_drawPixel(x, y, color);
  		}
		else if(LCD_Code == ILI9325)
		{
			IO_LCD_setCursor(x, y);
			IO_LCD_writeWord_Register(0x0022, color);
		}
      }
    }
}


/* IO DrawLine on LCD --------------------------------------------------------*/
void IO_LCD_GUI_DrawLine( unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2 , unsigned int color )
{
	/* Input	: Position x1, y1, x2, y2 and Color of Line ------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Draw Line on LCD. ------------------------------------------*/

	short dx, dy;
	short temp;

	if( x1 > x2 )
	{	/* To make x2 larger than x1 always ----------------------------------*/
		temp = x2;
		x2 = x1;
		x1 = temp;
	}

	if( y1 > y2 )
	{	/* To make x2 larger than x1 always ----------------------------------*/
		temp = y2;
		y2 = y1;
		y1 = temp;
	}

	dx = x2 - x1;	/* Delta of X Coordinate ---------------------------------*/
	dy = y2 - y1;	/* Delta of Y Coordinate ---------------------------------*/

	if( dx == 0 )
	{	/* When x1 == x2, Draw a vertical line -------------------------------*/
		do
		{
			IO_LCD_SetPoint(x1, y1++, color);
		}
		while( y2 >= y1 );

		return;
	}

	if( dy == 0 )
	{	/* When y1 == y2, Draw a horizontal line -----------------------------*/
		do
		{
			IO_LCD_SetPoint(x1++, y1, color);
		}
		while( x2 >= x1 );

		return;
	}

	/* Bresenham's Line Algorithm --------------------------------------------*/
	temp = 2 * dy - dx;

	while( x1 != x2 )
	{
		IO_LCD_SetPoint(x1++, y1, color);

		if( temp > 0 )
		{	/* When Y coordinate increases */
			y1++;
			temp += 2 * dy - 2 * dx;
		}
		else
		{	/* Y coordinate remains constant */
			temp += 2 * dy;
		}
	}
	IO_LCD_SetPoint(x1, y1, color);
}
/*----------------------------------------------------------------------------*/

void IO_LCD_GUI_DrawCross(unsigned int Xpos, unsigned int Ypos)
{
	IO_LCD_GUI_DrawLine(Xpos-15,Ypos,Xpos-2,Ypos,0xF800);
	IO_LCD_GUI_DrawLine(Xpos+2,Ypos,Xpos+15,Ypos,0xF800);
	IO_LCD_GUI_DrawLine(Xpos,Ypos-15,Xpos,Ypos-2,0xF800);
	IO_LCD_GUI_DrawLine(Xpos,Ypos+2,Xpos,Ypos+15,0xF800);

	IO_LCD_GUI_DrawLine(Xpos-15,Ypos+15,Xpos-7,Ypos+15,RGB565CONVERT(184,158,131));
	IO_LCD_GUI_DrawLine(Xpos-15,Ypos+7,Xpos-15,Ypos+15,RGB565CONVERT(184,158,131));

	IO_LCD_GUI_DrawLine(Xpos-15,Ypos-15,Xpos-7,Ypos-15,RGB565CONVERT(184,158,131));
	IO_LCD_GUI_DrawLine(Xpos-15,Ypos-7,Xpos-15,Ypos-15,RGB565CONVERT(184,158,131));

	IO_LCD_GUI_DrawLine(Xpos+7,Ypos+15,Xpos+15,Ypos+15,RGB565CONVERT(184,158,131));
	IO_LCD_GUI_DrawLine(Xpos+15,Ypos+7,Xpos+15,Ypos+15,RGB565CONVERT(184,158,131));

	IO_LCD_GUI_DrawLine(Xpos+7,Ypos-15,Xpos+15,Ypos-15,RGB565CONVERT(184,158,131));
	IO_LCD_GUI_DrawLine(Xpos+15,Ypos-15,Xpos+15,Ypos-7,RGB565CONVERT(184,158,131));
}

/* IO Write Character on LCD Point -------------------------------------------*/
void IO_LCD_GUI_PutChar(unsigned int Xpos, unsigned int Ypos,
						unsigned char ASCI, unsigned int charColor, unsigned int bkColor )
{
	/* Input	: Position x, y and Character with Color ---------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Write Character on LCD. ------------------------------------*/

	unsigned int i, j;
    unsigned char buffer[16], tmp_char;

    GetASCIICode(buffer,ASCI);

    for(i = 0; i < 16; i++)
    {
        tmp_char = buffer[i];

        for(j = 0; j < 8; j++)
        {
            if((tmp_char >> 7 - j) & 0x01 == 0x01)
            {	/* If the bit is 1, Color a Point with charColor. ------------*/
            	if(LCD_Code == ILI9341)
            	{
            		IO_LCD_drawPixel(Xpos + j, Ypos + i, charColor);
            	}
            	else
            	{
            		IO_LCD_SetPoint(Xpos + j, Ypos + i, charColor);
            	}

            }
            else
            {	/* If the bit is 0, Color a Point with bkColor. --------------*/
            	if(LCD_Code == ILI9341)
            	{
            		IO_LCD_drawPixel(Xpos + j, Ypos + i, bkColor);
            	}
            	else
            	{
                    IO_LCD_SetPoint(Xpos + j, Ypos + i, bkColor);
            	}
            }
        }
    }
}
/*----------------------------------------------------------------------------*/

void IO_LCD_GUI_TextEx(unsigned int Xpos, unsigned int Ypos, char *fmt, ...)
{
	/* Define temp address of the data ---------------------------------------*/
	char buffer[100];
	va_list ap;

	/* Get start address of the data -----------------------------------------*/
	va_start(ap, fmt);

	/* Copy data input to buffer ---------------------------------------------*/
	vsprintf(buffer, fmt, ap);

	/* Get end address of the data -------------------------------------------*/
	va_end(ap);

	/* Get length of the Tx data ---------------------------------------------*/
	sint16 length = 0;
	length = strlen(buffer);

	int nCnt;

	for(nCnt = 0; nCnt < length; nCnt++)
	{

		IO_LCD_GUI_PutChar( Xpos, Ypos, buffer[nCnt], 0xFFFF,0x0000);	/* Print out a character */

        if( Xpos < MAX_X - 8 )
        {
            Xpos += 8;
        }
        else if ( Ypos < MAX_Y - 16 )
        {
            Xpos = 0;
            Ypos += 16;
        }
        else
        {
            Xpos = 0;
            Ypos = 0;
        }
	}
}


void IO_LCD_GUI_Text(unsigned int Xpos, unsigned int Ypos, unsigned char *str, unsigned int Color, unsigned int bkColor)
{
	/* Input	: Position x, y and Text with Color --------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Write Text on LCD. -----------------------------------------*/

    unsigned char TempChar;

    if(LCD_Code == ILI9341)
    {
    	f_Cs(0);
    	IO_LCD_setAddress(0, 0, MAX_X-1, MAX_Y-1);
    	f_Cs(1);
    }

    do
    {
        TempChar = *str++;
        IO_LCD_GUI_PutChar( Xpos, Ypos, TempChar, Color, bkColor );	/* Print out a character */

        if( Xpos < MAX_X - 8 )
        {
            Xpos += 8;
        }
        else if ( Ypos < MAX_Y - 16 )
        {
            Xpos = 0;
            Ypos += 16;
        }
        else
        {
            Xpos = 0;
            Ypos = 0;
        }
    }
    while ( *str != 0 );	/* Repeat it until all the characters are printed */
}
/*----------------------------------------------------------------------------*/

/* Transfer BGR to RGB -------------------------------------------------------*/
unsigned int GUI_LCD_BGR2RGB(unsigned int color)
{
	/* Input	: BGR Color. -------------------------------------------------*/
	/* Output	: RGB Color. -------------------------------------------------*/
	/* Jobs		: Transfer Color BGR to RGB. ---------------------------------*/

	unsigned int  r, g, b, rgb;

	b = ( color>>0 )  & 0x1f;
	g = ( color>>5 )  & 0x3f;
	r = ( color>>11 ) & 0x1f;

	rgb =  (b<<11) + (g<<5) + (r<<0);

	return rgb;
}
/*----------------------------------------------------------------------------*/

/* Delay by unit ms ----------------------------------------------------------*/
__inline void Delay_ms_LCD(unsigned int tic_ms)
{
	/* Input	: value of ms unit. ------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Delay. -----------------------------------------------------*/

	unsigned int tic_sub1, tic_sub2, tic_sub3;
		for( tic_sub1 = 0; tic_sub1 < tic_ms; tic_sub1++ )
			for( tic_sub2 = 0; tic_sub2 < 1000; tic_sub2++ )
				for( tic_sub3 = 0; tic_sub3 < 61; tic_sub3++ )
				__nop();
}
/*----------------------------------------------------------------------------*/

