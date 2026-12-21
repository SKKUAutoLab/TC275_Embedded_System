/*
 * ISR.c
 *
 *  Created on: 2018. 8. 27.
 *      Author: JW_Park
 */



#include "SysCFG_Cores.h"
#include "Cpu/Irq/IfxCpu_Irq.h"
#include "IfxPort.h"
#include "Application.h"
#include "Device_IF_dxl.h"
#include "Peripherals_PWM.h"
#include "Device_IF_LED.h"
#include "Timed_Trigger.h"

extern PTP_TimeT ptpTime;

void ServiceHandler_STM00(void)
{
	// 5분(60s * 5 = 300s)마다 값을 Reset 하도록 설정
//	if(SysTimerCnt/1000000 == 300)
	{
//		SysTimerCnt = 0;
	}

	//Process_Mapping[Map_STM_Runn[0][0]]();
}

void ServiceHandler_STM01(void)
{

	//Process_Mapping[Map_STM_Runn[0][1]]();
}

void ServiceHandler_STM10(void)
{

	Process_Mapping[Map_STM_Runn[1][0]]();
}

void ServiceHandler_STM11(void)
{

	//Process_Mapping[Map_STM_Runn[1][1]]();
}

void ServiceHandler_STM20(void)
{
/*
	int nListCnt = GetListCount();
	Node_t TmpNode;

	if(nListCnt != 0)
	{
		// TmpNode = Pop_front();
		//printf_SysLog("List Pop \n");
		Process_Mapping[TmpNode.nValue]();
	}
*/

	//Process_Mapping[Map_STM_Runn[2][0]]();
}

void ServiceHandler_STM21(void)
{
	//Process_Mapping[Map_STM_Runn[2][1]]();

}

