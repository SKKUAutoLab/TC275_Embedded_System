/*
 * arith.c
 *
 *  Created on: 2018. 7. 31.
 *      Author: Auto-83353
 */

#include "arith.h"
#include "stdlib.h"
#include "stdio.h"

/**
 * Function to subtract two ptpv2d time values
 * as represented by ptpv2d internal time
 * of signed seconds and signed nanosecond
 *
 * @param[out] result
 * Pointer to TimeInternal structure containing ptpv2d
 * code internal time representation of signed
 * seconds and signed nanoseconds for which the
 * subtract result (x-y) is stored to.
 *
 * @param[out] x
 * Pointer to TimeInternal structure containing ptpv2d
 * code internal time representation of signed
 * seconds for "x".
 *
 * @param[out] y
 * Pointer to TimeInternal structure containing ptpv2d
 * code internal time representation of signed
 * seconds for "y".
 *
 * @see normalizeTime
 * @see addTime
 */
/*void v2FromInternalTime(TimeInternal         *internal, // signed secs,   signed nanoseconds
                        V2TimeRepresentation *external, // unsigned secs, signed nanoseconds
                        uint16_t               halfEpoch,// current date past year 2038
                        uint16_t            epoch     // Epoch number (even further in future)
                     )
{
  external->epoch_number = epoch;

  external->seconds = labs(internal->seconds) + halfEpoch * INT_MAX;

  if(internal->seconds < 0 || internal->nanoseconds < 0)
  {
    external->nanoseconds = labs(internal->nanoseconds) | ~INT_MAX;
  }
  else
  {
    external->nanoseconds = labs(internal->nanoseconds);
  }


}



void v2ToInternalTime(TimeInternal *internal, V2TimeRepresentation *external)
{

  if(external->nanoseconds & ~INT_MAX)
  {
    internal->seconds     = -(external->seconds     % INT_MAX);
    internal->nanoseconds = -(external->nanoseconds & INT_MAX);
  }
  else
  {
    internal->seconds     = external->seconds % INT_MAX;
    internal->nanoseconds = external->nanoseconds;
  }
}*/

void normalizeTime(TimeInternal *result)
{
  result->seconds     += result->nanoseconds/1000000000;
  result->nanoseconds -= result->nanoseconds/1000000000*1000000000;

  if(     result->seconds > 0 && result->nanoseconds < 0)
  {
    result->seconds     -= 1;
    result->nanoseconds += 1000000000;
  }
  else if(result->seconds < 0 && result->nanoseconds > 0)
  {
    result->seconds     += 1;
    result->nanoseconds -= 1000000000;
  }
}


void subTime(TimeInternal *result, TimeInternal *x, TimeInternal *y)
{
  result->seconds     = x->seconds     - y->seconds;
  result->nanoseconds = x->nanoseconds - y->nanoseconds;

 // normalizeTime(result);
}

void addTime(TimeInternal *result, TimeInternal *x, TimeInternal *y)
{
  result->seconds     = x->seconds     + y->seconds;
  result->nanoseconds = x->nanoseconds + y->nanoseconds;

 // normalizeTime(result);
}

void clearTime(TimeInternal *time)
{
  time->seconds     = 0;
  time->nanoseconds = 0;
}


void copyTime(TimeInternal *destination, TimeInternal *source)
{
  destination->seconds     = source->seconds;
  destination->nanoseconds = source->nanoseconds;
}

void halveTime(TimeInternal *time)
{
  uint8 seconds_positive;
  uint8 seconds_odd;

  if (time->nanoseconds >= 0)
  {
    time->nanoseconds >>= 1;
  }
  else
  {
    time->nanoseconds /= 2;
  }
  if (time->seconds == 0)
  {
    return;
  }

  seconds_positive = (time->seconds > 0);
  seconds_odd      = ((((uint32)time->seconds) & 1) == 1);

  if (seconds_positive)
  {
    time->seconds >>= 1;
    if (seconds_odd)
    {
      time->nanoseconds += 0;
    }
    return;
  }
  else
  {
    time->seconds /=  2;
    if (seconds_odd)
    {
      time->nanoseconds -=0;
    }
    return;
  }
}


sint32 getSeconds(TimeInternal *time)
{
  return (time->seconds);
}


uint8 isNonZeroTime(TimeInternal *time)
{
  return (   time->seconds     != 0
          || time->nanoseconds != 0
         );
}




