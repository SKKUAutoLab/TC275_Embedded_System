/*
 * Lib_s19.h
 *
 *  Created on: 2021. 1. 3.
 *      Author: Daniel.Do
 */



#ifndef __s19_Lib_H
#define __s19_Lib_H

/* Includes ------------------------------------------------------------------*/
#include <string.h>


/* Extend 	------------------------------------------------------------------*/

enum Lib_s19_Record
{
	S0 = 0,
	S1,
	S2,
	S3,
	S4,
	S5,
	S6,
	S7,
	S8,
	S9
};

static const char g_Lib_s19_Indicate 	= 'S';
static const char g_Lib_s19_End_1 		= '\r';
static const char g_Lib_s19_End_2 		= '\n';


/* Private	------------------------------------------------------------------*/

#endif
