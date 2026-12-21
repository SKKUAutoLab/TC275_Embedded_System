/*
 * Lib_Converting.h
 *
 *  Created on: Oct 16, 2018
 *      Author: HaNguyen
 */

#ifndef LIB_CONVERTING_H_
#define LIB_CONVERTING_H_

#include "CpuX_Main.h"

void _itoa(int n, unsigned char s[]);
void reverse(unsigned char s[]);
int strlength(unsigned char s[]);
int _atoi(unsigned char s[]);
void convert_str(char buffer[], char *fmt, ...);


void* Mmemcpy(void* dext, void*src, uint32 n);
void* Mmemset(void* src, int c, uint32 n);
uint64 swap_uint64( uint64 val );
sint64 swap_int64( sint64 val );
sint32 swap_int32( sint32 val );
uint32 swap_uint32( uint32 val );
sint16 swap_int16( sint16 val );
uint16 swap_uint16( uint16 val );

#endif /* LIB_CONVERTING_H_ */
