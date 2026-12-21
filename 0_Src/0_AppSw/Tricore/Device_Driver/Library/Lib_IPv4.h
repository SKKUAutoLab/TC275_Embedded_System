/*
 * Lib_s19.h
 *
 *  Created on: 2021. 1. 3.
 *      Author: Daniel.Do
 */



#ifndef __IPv4_Lib_H
#define __IPv4_Lib_H

/* Includes ------------------------------------------------------------------*/


/* Extend 	------------------------------------------------------------------*/

enum Lib_IPv4_Version
{
	LibIPVersion_v4 = 0x4,
	LibIPVersion_v6 = 0x6,
};

enum Lib_IPv4_HdrLngth
{
	LibIPHdrLngth_20Byte = 0x5,		// Default
	LibIPHdrLngth_60Byte = 0x15,
};

enum Lib_IPv4_TypeOfService			// 현재 단계에서는 불필요, 그래서 미구현
{
	LibIPServiceType_1,		// Default
	LibIPServiceType_2,
};

enum Lib_IPv4_Flag
{
	LibIPFlag_DoNotFragment,		// Default
	LibIPFlag_MoreFragment,
};

enum Lib_IPv4_TypeProtocol
{
	LibIPType_ICMP	= 0x1,		// Default
	LibIPType_TCP	= 0x6,
	LibIPType_UDP	= 0x11,
};

/* Private	------------------------------------------------------------------*/

#endif
