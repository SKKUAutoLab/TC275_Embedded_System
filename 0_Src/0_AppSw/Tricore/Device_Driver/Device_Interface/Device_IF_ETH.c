/*
 * Device_IF_ETH.c
 *
 *  Created on: 2018. 8. 27.
 *      Author: JW_Park
 */


#include "Device_IF.h"
#include "Peripherals_ETH.h"

/* Initialize Device of EtherNet ---------------------------------------------*/
void IO_set_ETH(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Device setting for EtherNet line. --------------------------*/

	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("IO_Set_EtherNet\t\t\t-> ");
	#endif /*-----------------------------------------------------------------*/

	setPort_ETH();

	// PTP
	PTP_setup();

	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("Done.\r\n");
	#endif /*-----------------------------------------------------------------*/
}

IFX_EXTERN uint8 GetEth_MAC_Des(int Index)
{
	return GetPeri_MAC_Des(Index);
}

IFX_EXTERN uint8 GetEth_MAC_Src(int Index)
{
	return GetPeri_MAC_Src(Index);
}
