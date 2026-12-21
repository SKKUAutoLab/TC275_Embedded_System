/*
 * Runnable.c
 *
 *  Created on: 2018. 8. 10.
 *      Author: JW_Park
 */
#include "Cpu/Irq/IfxCpu_Irq.h"
#include "IfxPort.h"
#include "Application.h"
#include "SysCFG_Cores.h"
#include "Device_IF.h"
#include "Device_IF_ADC.h"
#include "Device_IF_GUI.h"
#include "Peripherals_CAN.h"
#include "Device_IF_PBSW.h"
#include "math.h"


/* Major Parameters ----------------------------------------------------------*/
pCAN_Msg msgValue1;
pCAN_Msg msgValue2;

int bLEDtoggle[8] = {0, 0, 0, 0, 0, 0, 0, 0};
unsigned char mLEDmask = 0;

/* Task Mapping --------------------------------------------------------------*/

void (*Process_Mapping[12])(void) =
{
	Core0_free,	/* on [Cpu0_main.c]		: Process ID 000 ---------------------*/
	Core1_free,	/* on [Cpu1_main.c]		: Process ID 001 ---------------------*/
	Core2_free,	/* on [Cpu2_main.c]		: Process ID 002 ---------------------*/
	Runn00,		/* on [Timed_Trigger.c]	: Process ID 100 ---------------------*/
	Runn01,		/* on [Timed_Trigger.c]	: Process ID 101 ---------------------*/
	Runn10,		/* on [Timed_Trigger.c]	: Process ID 110 ---------------------*/
	Runn11,		/* on [Timed_Trigger.c]	: Process ID 111 ---------------------*/
	Runn20,		/* on [Timed_Trigger.c]	: Process ID 120 ---------------------*/
	Runn21,		/* on [Timed_Trigger.c]	: Process ID 121 ---------------------*/
	Runn_Dummy,	/* on [xxxxxxxxxxxxx.c]	: Process ID nnn ---------------------*/
	Runn_Dummy,	/* on [xxxxxxxxxxxxx.c]	: Process ID nnn ---------------------*/
	Runn_Dummy,	/* on [xxxxxxxxxxxxx.c]	: Process ID nnn ---------------------*/
};


uint8 Map_STM_Runn[3][2] = {{3, 4},
							{5, 6},
							{7, 8}};
/*----------------------------------------------------------------------------*/
int SetMCU(void)
{
    Device_IF_Setup();

    Configuration_System();

    GUI_Start();

    //Set_CAN_DB();

    printf_SysLog("\nGo...\r\n\n");

    return 1;
}

void Runn_Dummy(void)
{


}


void Core0_free(void)
{
	//To do : free processing in Core0(Loop without cycle time.)
//
//	static uint16 u_count_core0 = 0;
//	u_count_core0++;
//
//
//	msgValue2.dSig[0].data = 0b00;	// start bit 0, length 4
//	msgValue2.dSig[1].data = u_count_core0;
//	msgValue2.dSig[2].data = 0b0000;
//	msgValue2.dSig[3].data = 0b11111111;
//	msgValue2 = Send_CAN_DB_msgObject(msgValue2);
//
//	delay_ms(1000);

	 //printf_SysLog("%d",IO_get_PBSW(0,0));
	IO_setByte_LED(0xFE);
	delay2_ms(1000);
	IO_setByte_LED(0xFF);
	printf_SysLog("Core0 \n");


}


void Core1_free(void)
{
	//To do : free processing in Core1(Loop without cycle time.)

	IO_setByte_LED(0xFD);
	delay2_ms(1000);
	IO_setByte_LED(0xFF);

	printf_SysLog("Core1 \n");
}


void Core2_free(void)
{
	//To do : free processing in Core2(Loop without cycle time.)

	IO_setByte_LED(0xFB);
	delay2_ms(1000);
	IO_setByte_LED(0xFF);
	printf_SysLog("Core2 \n");
}


void Runn00(void)
{
	//To do : Cyclic processing in Core0(Loop by System timer.)

}


void Runn01(void)
{
	//To do : Cyclic processing in Core0(Loop by System timer.)

}


void Runn10(void)
{
	//printf_ETH(DES_uMAC, SRC_uMAC, ETH_uTYPE, "%s", "Hello!");
	//printf_SysLog("\nGo...\r\n\n");
	//To do : Cyclic processing in Core1(Loop by System timer.)

}


void Runn11(void)
{
	//To do : Cyclic processing in Core1(Loop by System timer.)
	printf_SysLog("Runn11\n");
}

IFX_EXTERN void IO_run_TFTLCD(void);
static uint8 vTest_g = 0;
void Runn20(void)
{
	//To do : Cyclic processing in Core2(Loop by System timer.)
//	if(221 == GUI_get_Location())
//	{
//		vTest_g++;
//		GUI_Grpaph((50*sin(vTest_g/256.0)), 0);
//	}
	IO_run_TFTLCD();
}


void Runn21(void)
{
	//To do : Cyclic processing in Core2(Loop by System timer.)

}


/* Communication Parameter Settings ------------------------------------------*/
/* CAN DB Settings -----------------------------------------------------------*/
void Set_CAN_DB(void)
{
	// Maker's comment (Jaewan Park) :
	// "This is example of CAN database settings."
	// "In first, you have to declare a CAN database object pCAN_msg." (Ex : msgValue1)
	// "This case, 8 signals (4, 4, 16, 16, 4, 6, 10, 4 bit size), 8 DLC, and etc."
	msgValue1 = set_CAN_DB_msgObject(CAN_Tx_msgObj_0, CAN_A, 0xAA, 8, 8, 100.0, 100.0);
	msgValue1.dSig[0] = Set_CAN_Sig( 0,  4, 0, 1.0, 0.0);
	msgValue1.dSig[1] = Set_CAN_Sig( 4,  4, 0, 1.0, 0.0);
	msgValue1.dSig[2] = Set_CAN_Sig( 8, 16, 0, 1.0, 0.0);
	msgValue1.dSig[3] = Set_CAN_Sig(24, 16, 0, 1.0, 0.0);
	msgValue1.dSig[4] = Set_CAN_Sig(40,  4, 0, 1.0, 0.0);
	msgValue1.dSig[5] = Set_CAN_Sig(44,  6, 0, 1.0, 0.0);
	msgValue1.dSig[6] = Set_CAN_Sig(50, 10, 0, 1.0, 0.0);
	msgValue1.dSig[7] = Set_CAN_Sig(60,  4, 0, 1.0, 0.0);

	msgValue2 = set_CAN_DB_msgObject(CAN_Tx_msgObj_1, CAN_A, 0xA1, 3, 4, 10.0, 100.0);
	msgValue2.dSig[0] = Set_CAN_Sig( 0,  2, 0, 1.0, 0.0);
	msgValue2.dSig[1] = Set_CAN_Sig( 2, 10, 0, 1.0, 0.0);
	msgValue2.dSig[2] = Set_CAN_Sig(12,  4, 0, 1.0, 0.0);
	msgValue2.dSig[3] = Set_CAN_Sig(16,  8, 0, 1.0, 0.0);
}

void Set_CAN_DB_PTP(void)
{
	IO_set_CAN_msgObject(CAN_Tx_msgObj_0, CAN_A, V2_SYNC_CONTROL, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_1, CAN_A, V2_DELAY_REQ_CONTROL, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_2, CAN_A, V2_FOLLOWUP_CONTROL, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_3, CAN_A, V2_DELAY_RESP_CONTROL, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_4, CAN_A, V2_MANAGEMENT_CONTROL, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_5, CAN_A, V2_ALL_OTHERS_CONTROL, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_6, CAN_A, V2_ALL_OTHERS_CONTROL+1, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_7, CAN_A, V2_ALL_OTHERS_CONTROL+2, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_8, CAN_A, V2_ALL_OTHERS_CONTROL+3, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_9, CAN_A, V2_ALL_OTHERS_CONTROL+4, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_10, CAN_A, V2_ALL_OTHERS_CONTROL+5, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_11, CAN_A, V2_ALL_OTHERS_CONTROL+6, 8, TRUE);
	IO_set_CAN_msgObject(CAN_Tx_msgObj_12, CAN_A, V2_ALL_OTHERS_CONTROL+7, 8, TRUE);

	IO_set_CAN_msgObject(CAN_Tx_msgObj_20, CAN_A, 20, 8, TRUE);

	ISR_set_CAN_Rx(	CAN_Rx_msgObj_0, CAN_A, 0x00000000, 0xFFFFFFFF, FALSE, TRUE,
					ISR_CAN_msgObj_0, INTPRIO_CAN_MsgObj_RX0, 2);

}

uint8 cmd_dxl_ready = FALSE;

unsigned char MsgE_DestMac[6][1];
unsigned char MsgE_SourceMac[6][1];
uint16 MsgE_Ethtype[30];
uint16 MsgE_vid[30];
unsigned char MsgE_Payload[15][1];

void App_CHAT_Receive(uint16 length, uint8 *RxData)
{
	int i, j;
	uint16 vid, offset = 14;

	IO_LCD_Clear(0x000);
	IO_LCD_GUI_Text(5,25,"Ethernet received",0xfff,0x000);

	IO_LCD_GUI_Text(5,45,"Destination MAC:",0xfff,0x000);
	IO_LCD_GUI_Text(5,65,"Source MAC:",0xfff,0x000);
	for(i = 0; i < 6; i++) {
		sprintf(MsgE_DestMac[i], "%x", (unsigned char)RxData[i]);
		sprintf(MsgE_SourceMac[i], "%x", (unsigned char)RxData[6+i]);
		IO_LCD_GUI_Text(140 + (30*i),45,MsgE_DestMac[i],0xfff,0x000);
		IO_LCD_GUI_Text(140 + (30*i),65,MsgE_SourceMac[i],0xfff,0x000);
	}

	if(RxData[12] == 0x81 && RxData[13] == 0x00 ) {
		sprintf(MsgE_Ethtype, "Ethernet type: 0x%02x", RxData[16]);
		IO_LCD_GUI_Text(5,85,MsgE_Ethtype,0xfff,0x000);
		sprintf(MsgE_Ethtype, "%02x", RxData[17]);
		IO_LCD_GUI_Text(157,85,MsgE_Ethtype,0xfff,0x000);
		vid = ((RxData[14] & 0x0f) << 8) | RxData[15];
		sprintf(MsgE_vid, "VID: %d", vid);
		IO_LCD_GUI_Text(5,105,MsgE_vid,0xfff,0x000);
		offset = 18;
	}
	else {
		sprintf(MsgE_Ethtype, "Ethernet type: 0x%02x", RxData[12]);
		IO_LCD_GUI_Text(5,85,MsgE_Ethtype,0xfff,0x000);
		sprintf(MsgE_Ethtype, "%02x", RxData[13]);
		IO_LCD_GUI_Text(157,85,MsgE_Ethtype,0xfff,0x000);

		IO_LCD_GUI_Text(157,85,MsgE_Ethtype,0xfff,0x000);
	}

	for(j = 0; j < length/15; j++) {
		for(i = 0; i < 15; i++) {
			sprintf(MsgE_Payload[i], "%02x", (unsigned char)RxData[i+offset+j*15]);
			IO_LCD_GUI_Text(5+i*20,125 + 20*j,MsgE_Payload[i],0xfff,0x000);
		}
	}
	for(i = 0; i < length%15; i++) {
		sprintf(MsgE_Payload[i], "%02x", (unsigned char)RxData[i+offset+j*15]);
		IO_LCD_GUI_Text(5+i*20,125 + 20*j,MsgE_Payload[i],0xfff,0x000);
	}

	if(RxData[offset+2] == 's')
	{
		if((RxData[offset+3] == 'D')&&(RxData[offset+4] == 'x')&&(RxData[offset+5] == 'l'))
		{
			int pos;
			pos = (RxData[offset+6]-'0') * 100;
			pos += (RxData[offset+7]-'0') * 10;
			pos += (RxData[offset+8]-'0') * 1;

			IO_dxl_Turn_sync_sub(1, pos, 0);
			IO_dxl_Turn_sync(1000);
		}
		cmd_dxl_ready = TRUE;
	}
	else if((RxData[offset+2] == 'L')&&(RxData[offset+3] == 'D'))
	{
		unsigned char maskLED = 0;
		maskLED  = (RxData[offset+4] - '0') *   1;
		maskLED += (RxData[offset+5] - '0') *   2;
		maskLED += (RxData[offset+6] - '0') *   4;
		maskLED += (RxData[offset+7] - '0') *   8;
		maskLED += (RxData[offset+8] - '0') *  16;
		maskLED += (RxData[offset+9] - '0') *  32;
		maskLED += (RxData[offset+10] - '0') *  64;
		maskLED += (RxData[offset+11] - '0') * 128;
		IO_setByte_LED(~maskLED);
	}
}

