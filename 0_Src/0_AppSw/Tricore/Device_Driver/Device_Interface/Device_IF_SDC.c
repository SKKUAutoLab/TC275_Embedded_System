/*
 * Device_IF_SDC.c
 *
 *  Created on: 2020. 8. 24.
 *      Author: Daniel.Do
 */

#include "Device_IF_SDC.h"
#include "Peripherals_QSPI.h"
#include "System_Configuration.h"

//-----------------------------------------------------------------------------------------------//
// INTERNAL FUNCTION DECLATATION(Help Function)
//-----------------------------------------------------------------------------------------------//
void Itn_Sdc_Qspi_Config(void);

const unsigned int g_SDC_QSPI_MODULE_NO = 0;
 Ifx_SDC_SPI_CMD	g_stQspiCmd;

//-----------------------------------------------------------------------------------------------//
// FUNCTION DEFINE
//-----------------------------------------------------------------------------------------------//
void IO_Init_SDC(void)
{
	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("IO_Init_SDC\t\t\t-> ");
	#endif /*-----------------------------------------------------------------*/

	//Itn_Sdc_Qspi_Config();

	qspi0_master_module_initialisation();
	qspi0_master_channel_initialisation();


	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("Done.\r\n");
	#endif /*-----------------------------------------------------------------*/

}

unsigned int spiData;

void IO_Send_Data_Init()
{
	Send_ForSdc_SetInit(g_SDC_QSPI_MODULE_NO);
}

void IO_Send_Data_SetIdle()
{
	g_stQspiCmd.CmdIndex = 0;
	g_stQspiCmd.Argument = 0;
	g_stQspiCmd.CRC7 = 0x95;

	//spi_send();

	spiData = Send_ForSdc(g_SDC_QSPI_MODULE_NO, 0, 0);
}

void IO_Set_Channel_Disable()
{
	Set_Channel_CS_Disable(g_SDC_QSPI_MODULE_NO);
}
void IO_Set_Channel_Eable()
{
	Set_Channel_CS_Eable(g_SDC_QSPI_MODULE_NO);
}



void Itn_Sdc_Qspi_Config(void)
{
/*	// Module
	Clear_QspiN_Module_Config(g_SDC_QSPI_MODULE_NO);
	Set_Qspi_Mode_Master(g_SDC_QSPI_MODULE_NO);
	Set_Qspi_Speed_Low(g_SDC_QSPI_MODULE_NO);
	Set_Qspi_ISR_Priority(g_SDC_QSPI_MODULE_NO, ISR_PRIORITY_QSPI0_TX, ISR_PRIORITY_QSPI0_RX, ISR_PRIORITY_QSPI0_ER);
	Set_Qspi_ISR_Provider(g_SDC_QSPI_MODULE_NO, ISR_PRIORITY_QSPI0_ISR_Provider);
	Set_Qspi_Pin_Number(g_SDC_QSPI_MODULE_NO, &IfxQspi0_SCLK_P20_11_OUT, &IfxQspi0_MTSR_P20_14_OUT, &IfxQspi0_MRSTA_P20_12_IN);
	Init_QspiN_Module(g_SDC_QSPI_MODULE_NO);

	// Channel
	Clear_QspiN_Channel_Config(g_SDC_QSPI_MODULE_NO);
	Set_QspiN_Slove_Pin(g_SDC_QSPI_MODULE_NO, &IfxQspi1_SLSO2_P20_13_OUT);
	Init_QspiN_Channel(g_SDC_QSPI_MODULE_NO);*/
}
