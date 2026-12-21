/**
 * \file Cpu0_Main.c
 * \brief System initialization and main program implementation.
 *
 * \version iLLD_Demos_1_0_0_8_0
 * \copyright Copyright (c) 2014 Infineon Technologies AG. All rights reserved.
 *
 *
 *                                 IMPORTANT NOTICE
 *
 *
 * Infineon Technologies AG (Infineon) is supplying this file for use
 * exclusively with Infineon's microcontroller products. This file can be freely
 * distributed within development tools that are supporting such microcontroller
 * products.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS".  NO WARRANTIES, WHETHER EXPRESS, IMPLIED
 * OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE.
 * INFINEON SHALL NOT, IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 */

#include "CpuX_Main.h"
#include <SysSe/Bsp/Bsp.h>
#include "SysSe/Time/Ifx_DateTime.h"
#include "IfxLldVersion.h"
#include "SysCFG_Cores.h"
#include "System_Configuration.h"

#include "Device_IF_TFT.h"
#include "GUI.h"
#include "Device_IF.h"
#include "SysCFG_Log.h"

#include "cDataStrcture_Queue.h"
	extern LinkedList g_lstQue_WifiBuffer;			// from cDataStrcture_Queue.h

int core_sync = 0;
int nCnt = 0;

int core0_main(void)
{
	/* !!WATCHDOG0 AND SAFETY WATCHDOG ARE DISABLED HERE!! -------------------*/
    IfxScuWdt_disableCpuWatchdog(IfxScuWdt_getCpuWatchdogPassword());
    IfxScuWdt_disableSafetyWatchdog(IfxScuWdt_getSafetyWatchdogPassword());

    /* Enable the Global Interrupts of this CPU ------------------------------*/
    IfxCpu_enableInterrupts();

    /* Initialize Setting for System Log Line --------------------------------*/
    IO_Set_SysLog();

    /* Print System Log Line -------------------------------------------------*/
    printf_SysLog("\x1b[2JHello World!\r\n\n");
    printf_SysLog("This is Automotive Embedded System.\r\n");
    printf_SysLog("Created by SKKU Automation Lab.\r\n\n");
    printf_SysLog("MCU run...\r\n\n");


    /* Enable(Disable) Core 0 */
#if Enable_Core0
	__enable();
#else
	__disable();
#endif

    initTime();

    InitDoublyLinkedList(&g_lstQue_WifiBuffer, EN_LIST_TYPE_QUEUE, EN_DATA_TYPE_TASK_NODE, 0, true, 300);

    core_sync = SetMCU();

    while(core_sync == 0)   __nop();

    /* background endless loop */


	Node_Data_String_t strWifiData3;

	uint32 TickS;

    while (TRUE)
    {
    	if(1==getState_PBSW(0))
		{

		}
    	else
    	{
    		printf_SysLog("Push SW 0");
    	}


    	// nCnt = GetCount(&g_lstQue_WifiBuffer);

/*		if(nCnt > 1)
		{
			printf_SysLog("MAIN PART \r\n");
	    	Pop(&g_lstQue_WifiBuffer, &strWifiData3);
	    	printf_SysLog(strWifiData3.strData);
	    	printf_SysLog("\r\n");
		}*/

    	//Core0_free();
    	__nop();

    	if(core_sync != 0)
    	{
    		//IO_setByte_LED(0xFF);
    	}

    	//delay_ms(100);
    }
    return 0;
}

__inline void delay_tic(unsigned int tic)
{
	unsigned int tic_sub1, tic_sub2;
		for( tic_sub1 = 0; tic_sub1 < tic; tic_sub1++ )
			for( tic_sub2 = 0; tic_sub2 < 100; tic_sub2++ )
				__nop();
}


__inline void delay_ms(unsigned int tic_ms)
{
	unsigned int tic_sub1, tic_sub2;
	int tic_start, tic_temp = 0;

	for( tic_sub1 = 0; tic_sub1 < tic_ms; tic_sub1++ )
	{
		for( tic_sub2 = 0; tic_sub2 < 7143; tic_sub2++ )
		{
			tic_start = IO_getSTM0Tic();
			while(tic_temp < 500)
			{
				tic_temp = IO_getSTM0Tic() - tic_start;
				if(tic_temp < 0) tic_start = 0;
				__nop();
			}
		}
	}
}



/** \} */
