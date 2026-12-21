/*
 * Peripherals_ETH.h
 *
 *  Created on: 2018. 8. 11.
<<<<<<< HEAD
 *      Author: HW_JIN 0966
=======
 *      Author: HW_Jin
>>>>>>> branch 'master' of https://github.com/pjw9307/EvaluationToolkit-AURIX-TriCore-TC275.git
 */

#ifndef PERIPHERALS_ETH_H_
#define PERIPHERALS_ETH_H_


#include <Ifx_Types.h>
#include "Configuration.h"
#include "Cpu/Std/IfxCpu.h"

#include <Eth/Phy_Pef7071/IfxEth_Phy_Pef7071.h>

#include "System_ISR_Priority.h"
#include "gPTP.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define MASTER	 0
#define SLAVE	 1

#define HEADER_SIZE 14
//#define MEMORY_TRANSFER_NUM_WORDS 1024
#define ETH_pre	2
static Ifx_P * const portLED = (Ifx_P *)&MODULE_P33;
extern int tem;
//static Ifx_STM * const stm = (Ifx_STM *)&MODULE_STM0;
/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
#pragma  pack(push, 1)
/** \brief Asc information */
typedef struct
{
    struct
    {
        IfxEth eth;                      /**< \brief ETH interface */
    }drivers;
} App_Eth;

/** \brief MAC Frame */
typedef struct
{
    uint8 Dsap;
    uint8 Ssap;
    uint8 Cntrl;

} _LLC;

typedef struct
{
    uint8 	Oui[3];
    uint16 	Type;
} _SNAP;

typedef struct
{
	char 	chDesAdrr[6];				/*< \brief MAC frame -> MAC Header -> Destination Address 		*/
	char 	chSrcAdrr[6];				/*< \brief MAC frame -> MAC Header -> Source Address 			*/
    uint8 	Type[2];						/*< \brief MAC frame -> MAC Header -> Protocol type or Length 	*/
} _MAC;

typedef struct
{
	_MAC	MacH;
	//_LLC	LLC;
	//_SNAP	SNAP;
} Eth_Frame_Hdr;

typedef struct
{
	uint8	lengthVersion;
	uint8	TypeService;
	uint8	TotalLength[2];
	uint16	Identification;
	uint16	FlagFragmentOffset;
	uint8	TTL;
	uint8	Protocol;
	uint16	HeaderCheckSum;
	uint8	chDesIPAdrr[4];
	uint8	chSrcIPAdrr[4];
} Eth_Datagram_Hdr;

typedef struct
{
	uint16	SrcPort;
	uint16	DesPort;
	uint16	length;
	uint16	HeaderCheckSum;
} Eth_Segment_Hdr;

typedef struct
{
	Eth_Frame_Hdr		Frame;
	//Eth_Datagram_Hdr	Datagram;
	//Eth_Segment_Hdr		Segment;
	V2MsgHeader			PTP;
	TimeInternal		TimeStemp;
} Eth_Hdr;

typedef union
{
	Eth_Hdr				Eth;
    char* 				Buffer;
} Eth_TxMsg;

#pragma pack(pop)

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

IFX_EXTERN App_Eth g_Eth;
extern uint8 messageType;
extern uint8* pRxBuf;
extern Eth_TxMsg gEThTxMsg;
/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
#define __ETH_IP_START_INDEX 		22
#define __PP_ETH_UDP_HDR_SIZE 		42
#define __PP_ETH_PTP_HDR_SIZE 		34

enum Eth_FrameNo
{
	Eth_DesAddr_1 = 0,
	Eth_DesAddr_2,
	Eth_DesAddr_3,
	Eth_DesAddr_4,
	Eth_DesAddr_5,
	Eth_DesAddr_6,
	Eth_SrcAddr_1,
	Eth_SrcAddr_2,
	Eth_SrcAddr_3,
	Eth_SrcAddr_4,
	Eth_SrcAddr_5,	 // 10

	Eth_SrcAddr_6,
	Eth_MacType_1,
	Eth_MacType_2,
	Eth_LlcDsap,
	Eth_LlcSsap,
	Eth_LlcCntrl,
	Eth_SnapOui_1,
	Eth_SnapOui_2,
	Eth_SnapOui_3,
	Eth_SnapType_1,	// 20

	Eth_SnapType_2,
	Eth_Data_Start,
	Eth_IP_Start 			= __ETH_IP_START_INDEX,
	Eth_IP_Version			= __ETH_IP_START_INDEX + 0,
	Eth_IP_TypeOfService	= __ETH_IP_START_INDEX + 1,
	Eth_IP_TotalLength		= __ETH_IP_START_INDEX + 2,
	Eth_IP_Identification	= __ETH_IP_START_INDEX + 4,
	Eth_IP_Protocol			= __ETH_IP_START_INDEX + 9,

	Eth_UDP_Start			= __PP_ETH_UDP_HDR_SIZE,

	Eth_PTP_Start			= __PP_ETH_UDP_HDR_SIZE + __PP_ETH_PTP_HDR_SIZE,
};

enum Eth_Snap_Type
{
	Eth_Snap_XNS 	= 0x0600,
	Eth_Snap_IP 	= 0x0800,
	Eth_Snap_X25 	= 0x0805,
	Eth_Snap_ARP 	= 0x0806,
	Eth_Snap_RARP 	= 0x0835,
	Eth_Snap_IPX 	= 0x8137,
	Eth_Snap_NetBIOS = 0x8191,

	// (...) User

	Eth_Snap_S19s	= 0x9000
};


void setPort_ETH(void);
void setFrame_ETH(uint8 *buf);
void EthISR(void);

IFX_EXTERN uint8 GetPeri_MAC_Des(int Index);
IFX_EXTERN uint8 GetPeri_MAC_Src(int Index);

IFX_EXTERN void setMAC_ETH(uint8* mac);
IFX_EXTERN void setEthFrame();
IFX_EXTERN void printf_ETH(uint8 *SRC_MAC, uint8 *DES_MAC, uint8 *ETH_TYPE, char *fmt, ...);
IFX_EXTERN void printf_ETH_2(char *fmt, ...);
IFX_EXTERN void printf_ETH_3(char *fmt, ...);

IFX_EXTERN void SetEthFrameHdr();

void SetEth_MAC(uint8 *SRC_MAC, uint8 *DES_MAC);
void SetEthType();
void SetEthDatagramHdr(uint8 *SrcIP, uint8 *DesIP);
void SetEthSegmentHdr(uint16 SrcPort, uint16 DesPort);

#endif /* PERIPHERALS_ETH_H_ */
