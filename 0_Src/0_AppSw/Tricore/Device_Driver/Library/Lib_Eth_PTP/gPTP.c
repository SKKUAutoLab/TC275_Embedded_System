/*
 * gPTP.c
 *
 *  Created on: 2018. 7. 31.
 *      Author: Auto-83353
 */
#include "string.h"
#include "stdio.h"
#include <Ifx_Types.h>
#include <Stm/Std/IfxStm.h>
#include <Src/Std/IfxSrc.h>
//#include "ConfigurationIsr.h"
#include "Cpu/Irq/IfxCpu_Irq.h"
#include "IfxPort.h"
//#include "Cpu0_Main.h"
#include "Peripherals_ETH.h"
//#include "AsclinAscDemo.h"
#include "timer.h"
#include "math.h"
#include "arith.h"
#include "stdlib.h"
//#include "app.h"
#include "gPTP.h"
#include "IfxEth.h"

V2MsgHeader Buf_Header; //PTP message header
V2MsgHeader Test_Header;
PTP_Time ptpClock;
PTP_Time ptpClockN2;
PTP_Time ptpClockEth;
PTP_TimeT ptpTime;
Eth_PtpMsg Buf_PtpHdr;

//***********************
uint8 PTP_Header[60];
extern uint8* pTxBuf;
extern Eth_TxMsg gEThTxMsg;
TimeInternal sync_tx_time_t0, sync_tx_time_mt0,sync_tx_time_t1,sync_tx_time_st3, sync_tx_time_mst3, sync_tx_time_t4, sync_tx_time_mt4, slave_time_t5,Offset, Path_Delay;


unsigned int LitToBigEndian(unsigned int x)
{
	return (((x>>24) & 0x000000ff) | ((x>>8) & 0x0000ff00) | ((x<<8) & 0x00ff0000) | ((x<<24) & 0xff000000));		//32 bits
}

void InitPtpHeader2(void)
{
	Buf_PtpHdr.PtpV2.transportSpecificAndMessageType = 0x0;
	Buf_PtpHdr.PtpV2.reserved1AndVersionPTP = 0x02;	// Version 2
	Buf_PtpHdr.PtpV2.messageLength = 0;
	Buf_PtpHdr.PtpV2.domainNumber = 0;
	Buf_PtpHdr.PtpV2.reserved2 = 0;
	Buf_PtpHdr.PtpV2.flags[0] = 0x00;
	Buf_PtpHdr.PtpV2.flags[1] = 0x00;			// Set PTP flags (One Step or Two Step)
	Buf_PtpHdr.PtpV2.correctionField = 0;
	Buf_PtpHdr.PtpV2.correctionField = swap_uint64(Buf_Header.correctionField);
	Buf_PtpHdr.PtpV2.reserved3 = 0;
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[0] = SRC_mMAC[0];				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[1] = SRC_mMAC[1];				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[2] = SRC_mMAC[2];				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[3] = SRC_mMAC[3];				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[4] = SRC_mMAC[4];				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[5] = SRC_mMAC[5];				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[6] = 0xff;				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.clockIdentity[7] = 0xff;				// Check 1??
	Buf_PtpHdr.PtpV2.sourcePortId.portNumber[0] = 0x00;
	Buf_PtpHdr.PtpV2.sourcePortId.portNumber[1] = 0x01;
	Buf_PtpHdr.PtpV2.sequenceId = 0;
	Buf_PtpHdr.PtpV2.control = 0;
	Buf_PtpHdr.PtpV2.logMeanMessageInterval = 0;
}


void InitPtpHeader(void)
{
	/* initialize PTP Header */
	Buf_Header.transportSpecificAndMessageType = 0x0;
	Buf_Header.reserved1AndVersionPTP = 0x02;	// Version 2
	Buf_Header.messageLength = 0;
	Buf_Header.domainNumber = 0;
	Buf_Header.reserved2 = 0;
	Buf_Header.flags[0] = 0x00;
	Buf_Header.flags[1] = 0x00;			// Set PTP flags (One Step or Two Step)
	Buf_Header.correctionField = 0;
	Buf_Header.correctionField = swap_uint64(Buf_Header.correctionField);
	Buf_Header.reserved3 = 0;

	Buf_Header.sourcePortId.clockIdentity[0] = SRC_mMAC[0];				// Check 1??
	Buf_Header.sourcePortId.clockIdentity[1] = SRC_mMAC[1];				// Check 1??
	Buf_Header.sourcePortId.clockIdentity[2] = SRC_mMAC[2];				// Check 1??
	Buf_Header.sourcePortId.clockIdentity[3] = SRC_mMAC[3];				// Check 1??
	Buf_Header.sourcePortId.clockIdentity[4] = SRC_mMAC[4];				// Check 1??
	Buf_Header.sourcePortId.clockIdentity[5] = SRC_mMAC[5];				// Check 1??
	Buf_Header.sourcePortId.clockIdentity[6] = 0xff;				// Check 1??
	Buf_Header.sourcePortId.clockIdentity[7] = 0xff;				// Check 1??
	Buf_Header.sourcePortId.portNumber[0] = 0x00;
	Buf_Header.sourcePortId.portNumber[1] = 0x01;

	Buf_Header.sequenceId = 0;
	Buf_Header.control = 0;

	Buf_Header.logMeanMessageInterval = 0;
}

uint8 TxTest[100];

void CreatePtpHdr(uint8* SrcBuffer)
{
	InitPtpHeader();

	gEThTxMsg.Eth.PTP.transportSpecificAndMessageType = SYNC_MESSAGE;
	gEThTxMsg.Eth.PTP.messageLength = V2_SYNC_LENGTH;
	gEThTxMsg.Eth.PTP.messageLength = swap_int16(Buf_Header.messageLength);

	gEThTxMsg.Eth.PTP.control = V2_SYNC_CONTROL;
	gEThTxMsg.Eth.PTP.logMeanMessageInterval = LOGMEAN_UNICAST;

	//memcpy(&SrcBuffer, &Buf_PtpHdr, 34+14);

	//We use TimeInternal(32bit sec, 32bit nanosec) so upper 2byte padding to zero
	//pTxBuf[48] = 0; //6th byte position of second
	//pTxBuf[49] = 0; //5th byte position of second

//	memcpy (PTP_Header,&Test_Header,34);
}


void CreateSyncMessage(void)
{
	setEthFrame();

	InitPtpHeader();

//	Buf_Header.transportSpecificAndMessageType = SYNC_MESSAGE;
//	Buf_Header.messageLength = V2_SYNC_LENGTH;
//	Buf_Header.messageLength = swap_int16(Buf_Header.messageLength);
//	Buf_Header.control = V2_SYNC_CONTROL;
//	Buf_Header.logMeanMessageInterval = LOGMEAN_UNICAST;

	Buf_Header.transportSpecificAndMessageType = SYNC_MESSAGE;
	Buf_Header.messageLength = V2_SYNC_LENGTH;
	Buf_Header.messageLength = swap_int16(Buf_Header.messageLength);

	//memcpy(&(gEThTxMsg.Buffer), &Buf_PtpHdr.Buffer, __PP_ETH_PTP_HDR_SIZE);

	Buf_Header.control = V2_SYNC_CONTROL;

	memcpy((pTxBuf+14), &Buf_Header,(PTP_HEADER_OFFSET+14));

	//We use TimeInternal(32bit sec, 32bit nanosec) so upper 2byte padding to zero
	pTxBuf[48] = 0; //6th byte position of second
	pTxBuf[49] = 0; //5th byte position of second

//	memcpy (PTP_Header,&Test_Header,34);

}

void CreateFollowUpMessage(void)
{
	setEthFrame();

	InitPtpHeader();

	Buf_Header.transportSpecificAndMessageType = FOLLOWUP_MESSAGE;
	Buf_Header.messageLength = V2_FOLLOWUP_LENGTH;
	Buf_Header.messageLength = swap_int16(Buf_Header.messageLength);

	Buf_Header.flags[0] = 0;
	Buf_Header.flags[1] = 0x08; // PTP_TIMESCALE

	Buf_Header.control = V2_FOLLOWUP_CONTROL;
//	Buf_Header.logMeanMessageInterval = LOGMEAN_UNICAST;
	Buf_Header.logMeanMessageInterval = 0;

	memcpy((pTxBuf+14), &Buf_Header,(__PP_ETH_PTP_HDR_SIZE+14));
//	memcpy(&Test_Header, &Buf_Header,34);

	//We use TimeInternal(32bit sec, 32bit nanosec) so upper 2byte padding to zero
	pTxBuf[48] = 0; //6th byte position of second
	pTxBuf[49] = 0; //5th byte position of second

//	memcpy (PTP_Header,&Test_Header,34);
}
void CreateAnnounceMessage(void)
{
	setEthFrame();

	InitPtpHeader();

	Buf_Header.transportSpecificAndMessageType = ANNOUNCE_MESSAGE;
	Buf_Header.messageLength = V2_DELAY_RESP_LENGTH ;
	Buf_Header.messageLength = swap_int16(Buf_Header.messageLength);

	Buf_Header.flags[0] = 0;
	Buf_Header.flags[1] = 0x08; // PTP_TIMESCALE

	Buf_Header.control = V2_DELAY_RESP_CONTROL ;
//	Buf_Header.logMeanMessageInterval = LOGMEAN_UNICAST;
	Buf_Header.logMeanMessageInterval = 0;


	memcpy((pTxBuf+14), &Buf_Header,(__PP_ETH_PTP_HDR_SIZE+14));
//	memcpy(&Test_Header, &Buf_Header,34);

	//We use TimeInternal(32bit sec, 32bit nanosec) so upper 2byte padding to zero
	pTxBuf[48] = 0; //6th byte position of second
	pTxBuf[49] = 0; //5th byte position of second

}


void CreateDelayRespMessage(void)
{
	setEthFrame();

	InitPtpHeader();

	Buf_Header.transportSpecificAndMessageType = DELAY_RESP_MESSAGE;
	Buf_Header.messageLength = V2_DELAY_RESP_LENGTH ;
	Buf_Header.messageLength = swap_int16(Buf_Header.messageLength);

	Buf_Header.flags[0] = 0;
	Buf_Header.flags[1] = 0x08; // PTP_TIMESCALE

	Buf_Header.control = V2_DELAY_RESP_CONTROL ;
//	Buf_Header.logMeanMessageInterval = LOGMEAN_UNICAST;
	Buf_Header.logMeanMessageInterval = 0;


	memcpy((pTxBuf+14), &Buf_Header,(__PP_ETH_PTP_HDR_SIZE+14));
//	memcpy(&Test_Header, &Buf_Header,34);

	//We use TimeInternal(32bit sec, 32bit nanosec) so upper 2byte padding to zero
	pTxBuf[48] = 0; //6th byte position of second
	pTxBuf[49] = 0; //5th byte position of second
}

void issueSync(void)
{
    pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

    CreateSyncMessage();

	sync_tx_time_t0.seconds = ETH_SYSTEM_TIME_SECONDS.B.TSS;
	sync_tx_time_t0.nanoseconds = ETH_SYSTEM_TIME_NANOSECONDS.B.TSSS;

	ptpClockEth.sync_ms_time_sync.seconds = sync_tx_time_t0.seconds;
	ptpClockEth.sync_ms_time_sync.nanoseconds = sync_tx_time_t0.nanoseconds;

	sync_tx_time_mt0.nanoseconds = LitToBigEndian(sync_tx_time_t0.nanoseconds);	//32 bits
	sync_tx_time_mt0.seconds = LitToBigEndian(sync_tx_time_t0.seconds);			//32 bits

	IfxEth_sendTransmitBuffer(&g_Eth.drivers.eth,(V2_SYNC_LENGTH+14));

    while (IfxEth_isTxInterrupt(&g_Eth.drivers.eth) == FALSE)
    {}
    IfxEth_clearTxInterrupt(&g_Eth.drivers.eth);
}


void PTP_Update(void)
{
	ETH_TIMESTAMP_CONTROL.B.TSUPDT = 1;//Time UPdate

}

void PTP_setup(void)
{
	//    	        ETH_TARGET_TIME_NANOSECONDS.B.TTSLO = 2;
	//    	        ETH_TARGET_TIME_SECONDS.B.TSTR = 1;

				ETH_SYSTEM_TIME_NANOSECONDS_UPDATE.B.TSSS = 0;
				ETH_SYSTEM_TIME_NANOSECONDS_UPDATE.B.ADDSUB = 0;			//When this bit is set, the time value is subtracted with the contents
				ETH_SYSTEM_TIME_SECONDS_UPDATE.B.TSS =0;					//of the update register. When this bit is reset,
				ETH_TIMESTAMP_CONTROL.B.TSUPDT = 1;//Time UPdate
//........................................Fine Update..........................................................//
				ETH_TIMESTAMP_CONTROL.B.TSCFUPDT = 1;//Fine Update
				ETH_TIMESTAMP_CONTROL.B.TSCTRLSSR = 1;// set 1 = 1ns/ set 0 =0.465ns
				ETH_SUB_SECOND_INCREMENT.B.SSINC = 20;
				ETH_TIMESTAMP_ADDEND.B.TSAR = 0x80000000;
				ETH_TIMESTAMP_CONTROL.B.TSADDREG = 1; // Using Timestamp Addend Register
//........................................Coarse Update..........................................................//
//				ETH_TIMESTAMP_CONTROL.B.TSCFUPDT = 0;//Coarse Update
//				ETH_TIMESTAMP_CONTROL.B.TSCTRLSSR = 1;
//				ETH_SUB_SECOND_INCREMENT.B.SSINC = 10;
//..............................................................................................................//

	//    	        ETH_TIMESTAMP_CONTROL.B.TSENALL = 1;//Frame all
				ETH_TIMESTAMP_CONTROL.B.TSIPENA = 1;//PTP packets
				ETH_TIMESTAMP_CONTROL.B.TSIPV4ENA = 0; //Disable IPv4
				ETH_TIMESTAMP_CONTROL.B.TSVER2ENA = 1;//PTP version 2
				ETH_TIMESTAMP_CONTROL.B.TSIPENA = 1; //Using Ethernet

//	    	        ETH_TIMESTAMP_CONTROL.B.TSTRIG = 0; //Time Stamp Trigger interrupt enable.

				ETH_TIMESTAMP_CONTROL.B.TSINIT = 1;//initial time
				ETH_TIMESTAMP_CONTROL.B.TSENA = 1;// enable

}


void issueFollowUp(void)
{
	 pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

	    CreateFollowUpMessage();

		sync_tx_time_t1.nanoseconds = sync_tx_time_mt0.nanoseconds;	//32 bits
		sync_tx_time_t1.seconds = sync_tx_time_mt0.seconds;			//32 bits

		memcpy((pTxBuf+50),&sync_tx_time_t1, 8);

	    IfxEth_sendTransmitBuffer(&g_Eth.drivers.eth,(V2_FOLLOWUP_LENGTH+14));

	    while (IfxEth_isTxInterrupt(&g_Eth.drivers.eth) == FALSE)
	    {}
	    IfxEth_clearTxInterrupt(&g_Eth.drivers.eth);
}

void handleDelayReq(void)
{
	sync_tx_time_t4.seconds = ETH_SYSTEM_TIME_SECONDS.B.TSS;
	sync_tx_time_t4.nanoseconds = ETH_SYSTEM_TIME_NANOSECONDS.B.TSSS;

	ptpClockEth.sync_ms_time_req.seconds = sync_tx_time_t4.seconds;
	ptpClockEth.sync_ms_time_req.nanoseconds = sync_tx_time_t4.nanoseconds;

	sync_tx_time_mt4.nanoseconds = LitToBigEndian(sync_tx_time_t4.nanoseconds);	//32 bits
	sync_tx_time_mt4.seconds = LitToBigEndian(sync_tx_time_t4.seconds);			//32 bits

}


void SetMSyncTimeStamp()
{
	TimeInternal Temp;

	IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
	ptpClockEth.sync_ms_time_sync = Temp;
	ptpTime.t1 = IO_SwepSysmTime(Temp.seconds, Temp.nanoseconds);
}

void issueDelayResp(void)
{
    pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

    CreateDelayRespMessage();

	memcpy((pTxBuf+50),&sync_tx_time_mt4, 8);


    IfxEth_sendTransmitBuffer(&g_Eth.drivers.eth,(V2_DELAY_RESP_LENGTH+14));

    while (IfxEth_isTxInterrupt(&g_Eth.drivers.eth) == FALSE)
    {}
    IfxEth_clearTxInterrupt(&g_Eth.drivers.eth);
}

void issueAnnounce(void)
{


}


void CreateDelayReqMessage(void)
{
	setEthFrame();

	InitPtpHeader();

	Buf_Header.transportSpecificAndMessageType = DELAY_REQ_MESSAGE;
	Buf_Header.messageLength = V2_DELAY_REQ_LENGTH;
	Buf_Header.messageLength = swap_int16(Buf_Header.messageLength);

	Buf_Header.flags[0] = 0;
	Buf_Header.flags[1] = 0x08; // PTP_TIMESCALE

	Buf_Header.control = V2_DELAY_REQ_CONTROL;
//	Buf_Header.logMeanMessageInterval = LOGMEAN_UNICAST;
	Buf_Header.logMeanMessageInterval = 0;


	memcpy((pTxBuf+14), &Buf_Header,(PTP_HEADER_OFFSET+14));
//	memcpy(&Test_Header, &Buf_Header,34);

	//We use TimeInternal(32bit sec, 32bit nanosec) so upper 2byte padding to zero
	pTxBuf[48] = 0; //6th byte position of second
	pTxBuf[49] = 0; //5th byte position of second
}



void issueDelayReq(void)
{

    pTxBuf = (uint8 *)IfxEth_waitTransmitBuffer(&g_Eth.drivers.eth);

    CreateDelayReqMessage();

	sync_tx_time_st3.seconds = ETH_SYSTEM_TIME_SECONDS.B.TSS;
	sync_tx_time_st3.nanoseconds = ETH_SYSTEM_TIME_NANOSECONDS.B.TSSS;
	ptpClockEth.sync_sv_time_resp.seconds = sync_tx_time_st3.seconds;
	ptpClockEth.sync_sv_time_resp.nanoseconds = sync_tx_time_st3.nanoseconds;

	sync_tx_time_mst3.nanoseconds = LitToBigEndian(sync_tx_time_st3.nanoseconds);	//32 bits
	sync_tx_time_mst3.seconds = LitToBigEndian(sync_tx_time_st3.seconds);			//32 bits
    memcpy((pTxBuf+50),&sync_tx_time_mst3, 8);

    IfxEth_sendTransmitBuffer(&g_Eth.drivers.eth,(V2_DELAY_REQ_LENGTH+14));


    while (IfxEth_isTxInterrupt(&g_Eth.drivers.eth) == FALSE)
    {}

    IfxEth_clearTxInterrupt(&g_Eth.drivers.eth);
}


void handleSync(void)
{
	TimeInternal sync_tx_time_st2;			//st2 (t2 of slave)

    sync_tx_time_st2.seconds = ETH_SYSTEM_TIME_SECONDS.B.TSS;
    sync_tx_time_st2.nanoseconds = ETH_SYSTEM_TIME_NANOSECONDS.B.TSSS;

    ptpClockEth.sync_sv_time_sync.seconds = sync_tx_time_st2.seconds;
    ptpClockEth.sync_sv_time_sync.nanoseconds = sync_tx_time_st2.nanoseconds;

}


void handleFollowUp(void)
{
	memcpy (&ptpClockEth.sync_sv_time_sync,(pRxBuf+50),8);		//t1
	ptpClockEth.sync_sv_time_sync.seconds = LitToBigEndian(ptpClockEth.sync_sv_time_sync.seconds);
	ptpClockEth.sync_sv_time_sync.nanoseconds = LitToBigEndian(ptpClockEth.sync_sv_time_sync.nanoseconds);
}


void handleDelayResp(void)
{
	memcpy (&ptpClockEth.sync_sv_time_resp,(pRxBuf+50),8);		//t4
	ptpClockEth.sync_sv_time_resp.seconds = LitToBigEndian(ptpClockEth.sync_sv_time_resp.seconds);
	ptpClockEth.sync_sv_time_resp.nanoseconds = LitToBigEndian(ptpClockEth.sync_sv_time_resp.nanoseconds);

	Path_Delay.seconds = ptpClockEth.sync_ms_time_sync.seconds-ptpClockEth.sync_sv_time_sync.seconds+ptpClockEth.sync_ms_time_resp.seconds-ptpClockEth.sync_ms_time_req.seconds;
	Path_Delay.nanoseconds = ptpClockEth.sync_ms_time_sync.nanoseconds-ptpClockEth.sync_sv_time_sync.nanoseconds + ptpClockEth.sync_ms_time_resp.nanoseconds-ptpClockEth.sync_ms_time_req.nanoseconds ;
	Path_Delay.seconds = Path_Delay.seconds >>1;
	Path_Delay.nanoseconds  = Path_Delay.nanoseconds >>1;

	Offset.seconds = ptpClockEth.sync_ms_time_sync.seconds-ptpClockEth.sync_sv_time_sync.seconds+ptpClockEth.sync_sv_time_req.seconds-ptpClockEth.sync_sv_time_resp.seconds;
	Offset.nanoseconds = ptpClockEth.sync_ms_time_sync.nanoseconds-ptpClockEth.sync_sv_time_sync.nanoseconds + ptpClockEth.sync_sv_time_req.nanoseconds-ptpClockEth.sync_sv_time_resp.nanoseconds ;
	Offset.seconds = Offset.seconds >>1;
	Offset.nanoseconds = Offset.nanoseconds >>1;

	ETH_SYSTEM_TIME_SECONDS_UPDATE.B.TSS = ETH_SYSTEM_TIME_SECONDS.B.TSS - Offset.seconds;
	ETH_SYSTEM_TIME_NANOSECONDS_UPDATE.B.TSSS = (ETH_SYSTEM_TIME_NANOSECONDS.B.TSSS - Offset.nanoseconds)+700;
	ETH_TIMESTAMP_CONTROL.B.TSUPDT = 1;//Time UPdate
	ETH_TIMESTAMP_CONTROL.B.TSINIT = 1;//initial time

}

