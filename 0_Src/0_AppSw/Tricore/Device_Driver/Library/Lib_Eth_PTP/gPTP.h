/*
 * gPTP.h
 *
 *  Created on: 2018. 7. 31.
 *      Author: Auto-83353
 */

#ifndef GPTP_H_
#define GPTP_H_
#include <Ifx_Types.h>

/* SOURCE MAC ADDRESS */


#define PTP_HEADER_OFFSET	34

extern uint8 SRC_mMAC[6]; //SA
extern uint8 DES_mMAC[6]; //DA

//#define SRCMAC1 0xE0
//#define SRCMAC2 0xCB
//#define SRCMAC3 0x4E
//#define SRCMAC4 0xEC
//#define SRCMAC5 0xEF
//#define SRCMAC6 0x73 // 0x03 for MASTER, 0x04 for SLAVE1, 0x05 for SLAVE2


enum MessageType {
	SYNC_MESSAGE = 0,
	DELAY_REQ_MESSAGE = 1,
	PATH_DELAY_REQ_MESSAGE = 2,
	PATH_DELAY_RESP_MESSAGE = 3,
	OFFSET_SEND_MESSAGE = 4,
	FOLLOWUP_MESSAGE = 8,
	DELAY_RESP_MESSAGE = 9,
	PATH_DELAY_FOLLOWUP_MESSAGE = 0xA,
	ANNOUNCE_MESSAGE = 0xB,
	SIGNALLING_MESSAGE = 0xC,
	MANAGEMENT_MESSAGE = 0xD,
};

typedef struct
{
	  sint32 seconds;		//LSB (index lower than others)
	  sint32 nanoseconds;	//MSB

}TimeInternal;

typedef struct
{
  uint32 seconds;
  sint32 nanoseconds;
  uint8  clockIdentity[8];
  uint16 portNumber:16;
}TimeInternal_Resp;

typedef struct V2TimeRepresentation_t
{
  uint16 padding;
//  uint16 epoch_number;
  uint32 seconds;
  sint32 nanoseconds;
}V2TimeRepresentation;

typedef struct
{
  uint8        clockIdentity[8];
  uint8       portNumber[2];
} PortIdentity;

typedef struct
{
  uint8        clockClass;
  uint8        clockAccuracy;
  uint16       offsetScaledLogVariance;
} ClockQuality;

/** IEEE 1588 and IEEE 802.1AS PTP Version 2 common Message header structure */
typedef struct
{
                                                  // Offset  Length (bytes)
  uint8    transportSpecificAndMessageType;       // 00       1 (2 4-bit fields)
  uint8    reserved1AndVersionPTP;                // 01       1 (2 4-bit fields)
  uint16   messageLength;                         // 02       2
  uint8    domainNumber;                          // 04       1
  uint8    reserved2;                             // 05       1
  uint8    flags[2];                              // 06       2
  uint64    correctionField;                      // 08       8
  uint32   reserved3;                             // 16       4
  PortIdentity sourcePortId;                      // 20      10
  uint16   sequenceId;                            // 30       2
  uint8    control;                               // 32       1
  uint8    logMeanMessageInterval;                // 33       1
} V2MsgHeader;

typedef struct
{                                                      // Offset  Length (bytes)
	V2TimeRepresentation originTimestamp;               // 34       10
}V2MsgSync;


typedef struct
{
  //Offset  Length (bytes)
  V2TimeRepresentation originTimestamp;             // 34       10
  sint16       	   currentUTCOffset;            // 44        2
  uint8            reserved;                      // 46        1
  uint8            grandmasterPriority1;          // 47        1
  ClockQuality     grandmasterClockQuality;     // 48        4
  uint8            grandmasterPriority2;          // 52        1
  uint8            grandmasterIdentity[8];    // 53        8
  uint16           stepsRemoved;                  // 61*       2
  uint8            timeSource;                       // 63        1

/* *Note: stepsRemoved is a 16 bit field, but it is
 * not 16 bit aligned in the announce message
 */
}MsgAnnounce;


typedef struct
{
  V2TimeRepresentation preciseOriginTimestamp;	// Offset  Length (bytes)
} V2MsgFollowUp;								// 34       10


typedef struct V2MsgDelayResp_t
{
  V2TimeRepresentation  ReceiveTimestamp;
  PortIdentity         requestingPortId;
}V2MsgDelayResp;


typedef struct V2MsgPDelayResp_t
{
  V2TimeRepresentation  requestReceiptTimestamp;
  PortIdentity         requestingPortId;
}V2MsgPDelayResp;



typedef struct
{
  V2TimeRepresentation responseOriginTimestamp;
  PortIdentity         requestingPortId;
}V2MsgPDelayRespFollowUp;


typedef struct
{
  sint32  nsec_prev;
  sint32  y;
}offset_from_master_filter;

typedef struct
{
  sint32  nsec_prev;
  sint32  y;
  sint32  s_exp;
}one_way_delay_filter;

typedef struct {

	TimeInternal sync_ms_time_sync;
	TimeInternal sync_sv_time_sync;
	TimeInternal sync_sv_time_req;
	TimeInternal sync_ms_time_req;
	TimeInternal sync_ms_time_resp;
	TimeInternal sync_sv_time_resp;
	TimeInternal sync_cur_time;
	TimeInternal sync_after_sync_frist;
	TimeInternal sync_after_sync_second;
}PTP_Time;

typedef struct {
	signed int		t1;
	signed int 	t2;
	signed int 	t3;
	signed int 	t4_n1;
	signed int 	t5_n1;
	signed int 	t4_n2;
	signed int 	t5_n2;
	signed int 	t6;
	signed int 	Delay;
	signed int 	offset;
	signed int 	fristDiff;
	signed int 	secondDiff;
	signed int 	afterSyncFristTime;
	int 	TimerPeriodOffset;
}PTP_TimeT;

typedef union
{
	V2MsgHeader			PtpV2;
    char* 				Buffer;
} Eth_PtpMsg;

/*.....................................PTP_V2 Message..........................................................*/


typedef V2MsgSync V2_MsgSync;

typedef V2MsgFollowUp V2_MsgFollowUp;

typedef V2MsgSync V2_MsgDelayReq;

typedef V2MsgDelayResp V2_MsgDelayResp;

/*.............................................................................................................*/

/* Event messages */
#define V2_SYNC_LENGTH                 44	//Use
#define V2_DELAY_REQ_LENGTH            44	//Use
#define V2_PDELAY_REQ_LENGTH           54
#define V2_PDELAY_RESP_LENGTH          54

/* General messages */
#define V2_FOLLOWUP_LENGTH             44	//Use
#define V2_DELAY_RESP_LENGTH           54	//Use
#define V2_PDELAY_RESP_FOLLOWUP_LENGTH 54
#define V2_ANNOUNCE_LENGTH             64
#define V2_SIGNALING_LENGTH            44  /**< NOTE:Base length not including any TLVs */
#define V2_MANAGEMENT_LENGTH           48  /**< NOTE:Base length not including any TLVs */


/* V2 PTP Header flags, 1st byte */

#define V2_ALTERNATE_MASTER_FLAG        0x01  // Bit 0
#define V2_TWO_STEP_FLAG                0x02  // Bit 1
#define V2_UNICAST_FLAG                 0x04  // Bit 2
/* bits 3 and 4 not defined */
#define V2_PTP_PROFILE_SPECIFIC_1_FLAG  0x20  // Bit 5
#define V2_PTP_PROFILE_SPECIFIC_2_FLAG  0x40  // Bit 6
#define V2_RESERVED_FLAG                0x80  // Bit 7

/* Version 2 control field values */

#define V2_SYNC_CONTROL               0x00	//Use
#define V2_DELAY_REQ_CONTROL          0x01	//Use
#define V2_FOLLOWUP_CONTROL           0x02	//Use
#define V2_DELAY_RESP_CONTROL         0x03	//Use
#define V2_MANAGEMENT_CONTROL         0x04
#define V2_ALL_OTHERS_CONTROL         0x05

#define LOGMEAN_UNICAST               0x7f  // For unicast SYNC, FOLLOWUP and DELAY_RESP
#define LOGMEAN_DELAY_REQ             0x7f
#define LOGMEAN_DELAY_RESP            0x7f
#define LOGMEAN_SIGNALING             0x7f
#define LOGMEAN_MANAGEMENT            0x7f
#define LOGMEAN_PDELAY_REQ            0x7f
#define LOGMEAN_PDELAY_RESP           0x7f
#define LOGMEAN_PDELAY_RESP_FOLLOWUP  0x7f


/* PTP Rx Status */
#define PTP_RX_SYNC						0x01
#define PTP_RX_FOLLOWUP					0x02
#define PTP_RX_DELAYREQ		    		0x04
#define PTP_RX_DELAYRESP				0x08
#define PTP_RX_PDELAYREQ				0x10
#define PTP_RX_PDELAYRESP				0x20
#define PTP_RX_PDELAYRESP_FOLLOWUP		0x40

/* PTP Tx Status */
#define PTP_TX_READY_PDELAYREQ			0x01
#define PTP_TX_PDELAYREQ				0x02
#define PTP_TX_PDELAYRESP				0x04
#define PTP_TX_COMPLETE_PDELAYREQ		0x10

void handleSync(void);
void handleFollowUp(void);
void handleDelayReq(void);
void handleDelayResp(void);

void issueSync(void);
void issueFollowUp(void);
void issueDelayReq(void);
void issueDelayResp(void);
void issueAnnounce(void);

void InitPtpHeader();
void InitPtpHeader2(void);

void SetMSyncTimeStamp();

/*-------------------------EXTERN FUNCTION--------------------------------*/
void CreatePtpHdr(uint8* SrcBuffer);

 void CreateSyncMessage(void);
 void CreateFollowUpMessage(void);
 void CreateDelayReqMessage(void);
 void CreateDelayRespMessage(void);
 void CreateAnnounceMessage(void);


void PTP_setup(void);
void PTP_Update(void);


#endif /* GPTP_H_ */
