/*
 * Peripherals_ETH.c
 *
 *  Created on: 2018. 8. 11.
 *      Author: HW_Jin
<<<<<<< HEAD
 */


/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <stdio.h>
#include <stdarg.h>

#include "Peripherals_ETH.h"
#include "Peripherals_CAN.h"
#include "IfxEth_reg.h"
#include "Peripherals_UART.h"
#include "Cpu/Std/IfxCpu.h"
#include "Event_Trigger.h"
#include "Ifx_Cfg.h"

#include "Lib_IPv4.h"
#include "Lib_Converting.h"

#define MEMORY_TRANSFER_NUM_WORDS 1024
#define IFX_INTPRIO_DMA_CH0  1
#define NUM_SCANNED_CHANNELS  8


/* Tx & Rx Variable ----------------------------------------------------------*/
uint8* pRxBuf;
uint8* pTxBuf;
Eth_TxMsg gEThTxMsg;

App_Eth g_Eth; /**< \brief Demo information */
uint32 __attribute__ ((aligned(64))) memoryDestination[MEMORY_TRANSFER_NUM_WORDS];
uint8 messageType = 10;
/*----------------------------------------------------------------------------*/

int tem = 0;

uint8 ETH_mDATA[10];

#if MASTER
uint8 SRC_mMAC[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55}; //SA
uint8 DES_mMAC[6] = {0xE0, 0xCB, 0x4E, 0xEC, 0xEF, 0x73}; //DA

uint8 SRC_mIP[4] = {0xC0, 0xA8, 0x64, 0x64}; // Src_IP : 192.168.100.100
uint8 DES_mIP[4] = {0xC0, 0xA8, 0x64, 0xC8}; // Des_IP : 192.168.100.200

uint16 SRC_mPort = 0x1234; // Src_Port :
uint16 DES_mPort = 0x5678; // Des_Port :
#endif

#if SLAVE
uint8 SRC_mMAC[6] = {0xE0, 0xCB, 0x4E, 0xEC, 0xEF, 0x73}; //DA
uint8 DES_mMAC[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55}; //SA

uint8 SRC_mIP[4] = {0xC0, 0xA8, 0x64, 0xC8}; // Des_IP : 192.168.100.200
uint8 DES_mIP[4] = {0xC0, 0xA8, 0x64, 0x64}; // Src_IP : 192.168.100.100

uint8 SRC_mPort[2] = {0x01, 0x01}; // Src_Port :
uint8 DES_mPort[2] = {0x02, 0x02}; // Des_Port :
#endif


/* Initialize Ethernet Ports -------------------------------------------------*/
void setPort_ETH(void)
{
    /* configure Ethermac */

    boolean interruptState = IfxCpu_disableInterrupts();
    const IfxEth_RmiiPins pins = {	&IfxEth_CRSDVA_P11_11_IN,
									&IfxEth_REFCLK_P11_12_IN,
									&IfxEth_RXD0_P11_10_IN,
									&IfxEth_RXD1_P11_9_IN,
									&IfxEth_MDC_P21_0_OUT,
									&IfxEth_MDIO_P21_1_INOUT,
									&IfxEth_TXD0_P11_3_OUT,
									&IfxEth_TXD1_P11_2_OUT,
									&IfxEth_TXEN_P11_6_OUT		};

    IfxCpu_Irq_installInterruptHandler(EthISR, ISR_PRIORITY_EtherNet_RX);

	volatile Ifx_SRC_SRCR *srcr;

	srcr = &MODULE_SRC.ETH.ETH[0].SR;
	srcr->B.SRPN = ISR_PRIORITY_EtherNet_RX;
	srcr->B.TOS = ISR_PRIORITY_EtherNet_ISR_Provider;
	srcr->B.CLRR = 1;
	srcr->B.SRE = 1;

	IfxEth_Config   config;

	IfxEth_initConfig(&config, &MODULE_ETH);

	config.phyInterfaceMode = 1 ;/*IfxEth_PhyInterfaceMode_rmii;*/
	config.rmiiPins = &pins;
	config.phyInit = &IfxEth_Phy_Pef7071_init;
	config.phyLink = &IfxEth_Phy_Pef7071_link;
	config.isrPriority = ISR_PRIORITY_EtherNet_RX;
	config.isrProvider = ISR_PRIORITY_EtherNet_ISR_Provider;

	//config.rxDescr->items[0].RDES0.A.
	IfxCpu_restoreInterrupts(interruptState);


	IfxEth_init(&g_Eth.drivers.eth, &config);

	//g_Eth.drivers.eth
	/*IfxEth_RxDescr0_Bits Rx0;*/
	/* activate loopback */
	//IfxEth_setLoopbackMode(&g_Eth.drivers.eth, 1);

	//DMA_init();
	/* and enable transmitter/receiver */
	IfxEth_startTransmitter(&g_Eth.drivers.eth);
	IfxEth_startReceiver(&g_Eth.drivers.eth);

}
/*----------------------------------------------------------------------------*/

void setMAC_ETH(uint8* mac)
{
	IfxEth_setMacAddress(&g_Eth.drivers.eth, mac);
}

uint8 GetPeri_MAC_Des(int Index)
{
	return SRC_mMAC[Index];
}

uint8 GetPeri_MAC_Src(int Index)
{
	return SRC_mMAC[Index];
}

/* Set EtherNet Frame --------------------------------------------------------*/
void setFrame_ETH(uint8 *buf)
{
	/* Input	: ethernet frame buffer. -------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: write destination MAC, source MAC, payload length in buffer.*/

	uint32      i;

	for (i = 0; i < 6; i++)
	{
		buf[i] = DES_mMAC[i];
	}

	/* SA */
	for (i = 0; i < 6; i++)
	{
		buf[i + 6] = SRC_mMAC[i];
	}

	/* length of payload */
	buf[12] = 10;
	buf[13] = 10;
}
/*----------------------------------------------------------------------------*/
void SetEthFrameHdr()
{
	PTP_setup();
	SetEth_MAC(SRC_mMAC, DES_mMAC);
	SetEthType();
	//SetEthDatagramHdr(SRC_mIP, DES_mIP);
	//SetEthSegmentHdr(SRC_mPort, DES_mPort);
	CreatePtpHdr(gEThTxMsg.Buffer+14);

}


/* EtherNet Interrupt Service Routine ----------------------------------------*/
void EthISR(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: generate ethernet ISR function. ----------------------------*/
	int loop;

	printf_SysLog("1_1\r\n");

	IfxCpu_enableInterrupts();
	/*RECEIVE*/
	if(IfxEth_isRxInterrupt(&g_Eth.drivers.eth) == TRUE)
	{
		IfxEth_clearRxInterrupt(&g_Eth.drivers.eth);

		/* we expect that a packet is available -----------------------------*/
		pRxBuf = (uint8 *)IfxEth_getReceiveBuffer(&g_Eth.drivers.eth);
		IfxEth_freeReceiveBuffer(&g_Eth.drivers.eth);

/*		for(loop =0; loop < 12; loop++)
		{
			printf_SysLog("%c-", pRxBuf[21 + loop]);
		}*/

		ISR_EtherNet_Rx(0, pRxBuf); /* without MAC -----------------------*/
	}
}

void SetEth_MAC(uint8 *SRC_MAC, uint8 *DES_MAC)
{
	int i;

	for(i = 0; i < 6; i++)
	{
		gEThTxMsg.Eth.Frame.MacH.chDesAdrr[i] = DES_MAC[i];
		gEThTxMsg.Eth.Frame.MacH.chSrcAdrr[i] = SRC_MAC[i];
	}
}

void SetEthType()
{
	gEThTxMsg.Eth.Frame.MacH.Type[0] = 0x08;
	gEThTxMsg.Eth.Frame.MacH.Type[1] = 0x00;

}
void SetEthSegmentHdr(uint16 SrcPort, uint16 DesPort)
{
	//gEThTxMsg.Eth.Segment.SrcPort = SrcPort;
	//gEThTxMsg.Eth.Segment.DesPort = DesPort;
	//gEThTxMsg.Eth.Segment.length = swap_uint16(100);
}

void SetEthDatagramHdr(uint8 *SrcIP, uint8 *DesIP)
{
	//gEThTxMsg.Eth.Datagram.lengthVersion = (LibIPVersion_v4<<4) | LibIPHdrLngth_20Byte;
	//gEThTxMsg.Eth.Datagram.TotalLength[1] =  swap_uint16(100);
	//gEThTxMsg.Eth.Datagram.TypeService = 0; // QoS(Quality of Service)
	//gEThTxMsg.Eth.Datagram.Protocol = LibIPType_UDP;

	int n;

	for(n = 0; n < 4; n++)
	{
		//gEThTxMsg.Eth.Datagram.chDesIPAdrr[n] = DesIP[n];
		//gEThTxMsg.Eth.Datagram.chSrcIPAdrr[n] = SrcIP[n];
	}

}
/*----------------------------------------------------------------------------*/
uint8 TxBuf2[2400];
void printf_ETH_3(char *fmt, ...)
{
	int      i, size;

	pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

	memcpy(pTxBuf,&gEThTxMsg.Buffer,14+34+10);
	memcpy(&TxBuf2,pTxBuf,100);

	/* Define temp address of the data ---------------------------------------*/
	char buffer[100];
	va_list ap;

	/* Get start address of the data -----------------------------------------*/
	va_start(ap, fmt);

	/* Copy data input to buffer ---------------------------------------------*/
	vsprintf(buffer, fmt, ap);

	/* Get end address of the data -------------------------------------------*/
	va_end(ap);

	/* Get length of the Tx data ---------------------------------------------*/

	size = strlen(buffer);

	memcpy((pTxBuf + 14 + 34 + 10),buffer,(size));

    IfxEth_sendTransmitBuffer(&g_Eth.drivers.eth,(size + 14 + 34 + 10));
    IfxEth_clearTxInterrupt(&g_Eth.drivers.eth);
    while (IfxEth_isTxInterrupt(&g_Eth.drivers.eth) == FALSE);
}

IFX_EXTERN void setEthFrame()
{
	int      i, size;

	pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

	for (i = 0; i < 6; i++)
	{
		pTxBuf[i]	= DES_mMAC[i];
		pTxBuf[i+6]	= SRC_mMAC[i];
	}

	pTxBuf[12] = 0x08;
	pTxBuf[13] = 0x00;
}

/*----------------------------------------------------------------------------*/
void printf_ETH_2(char *fmt, ...)
{
	int      i, size;

	pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

	for (i = 0; i < 6; i++)
	{
		pTxBuf[i]	= DES_mMAC[i];
		pTxBuf[i+6]	= SRC_mMAC[i];
	}

	pTxBuf[12] = 0x08;
	pTxBuf[13] = 0x00;

	/* Define temp address of the data ---------------------------------------*/
	char buffer[100];
	va_list ap;

	/* Get start address of the data -----------------------------------------*/
	va_start(ap, fmt);

	/* Copy data input to buffer ---------------------------------------------*/
	vsprintf(buffer, fmt, ap);

	/* Get end address of the data -------------------------------------------*/
	va_end(ap);

	/* Get length of the Tx data ---------------------------------------------*/

	size = strlen(buffer);

	memcpy((pTxBuf+14),buffer,(size));

    IfxEth_sendTransmitBuffer(&g_Eth.drivers.eth,(size+14));
    IfxEth_clearTxInterrupt(&g_Eth.drivers.eth);
    while (IfxEth_isTxInterrupt(&g_Eth.drivers.eth) == FALSE);
}


/* Send EtherNet Message -----------------------------------------------------*/
void printf_ETH(uint8 *SRC_MAC, uint8 *DES_MAC, uint8 *ETH_TYPE, char *fmt, ...)
{
	/* Input	: source MAC, destination MAC, message, payload length. ------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: send ethernet message. -------------------------------------*/

	uint32      i, size;

	pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

	for (i = 0; i < 6; i++)
	{
		pTxBuf[i]	= DES_MAC[i];
		pTxBuf[i+6]	= SRC_MAC[i];
	}
	pTxBuf[12] = ETH_TYPE[0];
	pTxBuf[13] = ETH_TYPE[1];

	/* Define temp address of the data ---------------------------------------*/
	char buffer[100];
	va_list ap;

	/* Get start address of the data -----------------------------------------*/
	va_start(ap, fmt);

	/* Copy data input to buffer ---------------------------------------------*/
	vsprintf(buffer, fmt, ap);

	/* Get end address of the data -------------------------------------------*/
	va_end(ap);

	/* Get length of the Tx data ---------------------------------------------*/

	size = strlen(buffer);

	memcpy((pTxBuf+14),buffer,(size));


    IfxEth_sendTransmitBuffer(&g_Eth.drivers.eth,(size+14));
    IfxEth_clearTxInterrupt(&g_Eth.drivers.eth);
    while (IfxEth_isTxInterrupt(&g_Eth.drivers.eth) == FALSE);
}
/*----------------------------------------------------------------------------*/
