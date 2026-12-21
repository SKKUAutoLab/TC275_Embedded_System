/*
 * arith.h
 *
 *  Created on: 2018. 7. 31.
 *      Author: Auto-83353
 */

#ifndef ARITH_H_
#define ARITH_H_

#include <Ifx_Types.h>
#include "gPTP.h"
//void v2FromInternalTime(TimeInternal *internal, V2TimeRepresentation *external,
//						uint16  halfEpoch, uint16 epoch);
//void v2ToInternalTime(TimeInternal *internal, V2TimeRepresentation *external);
void normalizeTime(TimeInternal *result);
void subTime(TimeInternal *result, TimeInternal *x, TimeInternal *y);
void addTime(TimeInternal *result, TimeInternal *x, TimeInternal *y);
void clearTime(TimeInternal *time);
void copyTime(TimeInternal *destination, TimeInternal *source);
void halveTime(TimeInternal *time);
uint8 isNonZeroTime(TimeInternal *time);
sint32 getSeconds(TimeInternal *time);


#endif /* ARITH_H_ */
