/*
 * Device_IF_ETH.h
 *
 *  Created on: 2018. 8. 27.
 *      Author: JW_Park
 */

#ifndef DEVICE_IF_ETH_H_
#define DEVICE_IF_ETH_H_

#define MASTER	 0
#define SLAVE	 1

void IO_Set_ETH(void);
uint8 GetEth_MAC_Des(int Index);
uint8 GetEth_MAC_Src(int Index);

#endif /* DEVICE_IF_ETH_H_ */
