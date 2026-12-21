/*
 * System_Log.h
 *
 *  Created on: 2018. 8. 9.
 *      Author: JW_Park
 */

#ifndef SYSTEM_LOG_H_
#define SYSTEM_LOG_H_


#include "Peripherals_UART.h"

#define DF_LOG_SYS_LEVEL_UART_DEG 1
#define DF_LOG_SYS_LEVEL_RELEASE 2


void printf_SysLog(char *fmt, ...);
void printf_SysLogEx(uint8 nSysLevel, char *fmt, ...);
void IO_Set_SysLog(void);

#endif /* SYSTEM_LOG_H_ */
