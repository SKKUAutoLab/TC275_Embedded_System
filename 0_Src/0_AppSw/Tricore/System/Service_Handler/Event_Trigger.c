/*
 * Event_Trigger.c
 *
 *  Created on: 2018. 10. 18.
 *      Author: JW_Park
 */

#include <Ifx_Types.h>
#include "IfxCan_reg.h"
#include "Peripherals_UART.h";
#include "Application.h"
#include "Peripherals_CAN.h"
#include "Timed_Trigger.h"
#include "Device_IF.h"
#include "Lib_s19.h"
#include "Lib_Converting.h"

static uint8 RxData_CAN[64];
static char RxData_UART[64];
static int RxData_UART_Cnt = 0;
extern Eth_TxMsg gEThTxMsg;
extern uint64 SysTimerCnt;
extern PTP_Time ptpClock;
extern PTP_Time ptpClockN2;
extern PTP_TimeT ptpTime;
extern uint64 g_TimerOffset;
extern uint64 g_SysTimerCnt;
////////////////////////////////////////////////////////////////////////
// [CAN]
////////////////////////////////////////////////////////////////////////

extern uint8 SRC_mMAC[6];
extern uint8 DES_mMAC[6];
extern uint8 ETH_mDATA[10];
#define DF_LIB_S19_ARR_ROW 	20
#define DF_LIB_S19_ARR_COL 	110
#define DF_LIB_S19_HEADER_LENGTH 	200
#define DF_TEST_LEVEL 		1
#define DF_S19_FRAME_LENGTH 74

char arrLibS19Header[DF_LIB_S19_HEADER_LENGTH];
char arrLibS19Data[DF_LIB_S19_ARR_ROW][DF_LIB_S19_ARR_COL];
uint8 nLibS19Length[DF_LIB_S19_ARR_ROW] ;

unsigned char CAN_msg[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
unsigned char CANFD_msg[64];

uint8 CAN_ch = 0;
enum GN_CAN_ID_SECTER
{
	GN_CAN_ID_START = 0,
	GN_CAN_ID_PROGRAM,
	GN_CAN_ID_COMPLETE,
};

enum GN_S19_RECORD_TYPE
{
	GN_S19_RECORD_Header = 0,
	GN_S19_RECORD_DataAddr2,
	GN_S19_RECORD_DataAddr3,
	GN_S19_RECORD_DataAddr4,
	GN_S19_RECORD_RecordCnt = 5,
	GN_S19_RECORD_EndAddr4 = 7,
	GN_S19_RECORD_EndAddr3,
	GN_S19_RECORD_EndAddr2,
};

enum GN_S19_FRAME_INDEX
{
	GN_S19_FRAME_INDEX_Indicate = 0,
	GN_S19_FRAME_INDEX_Record,
	GN_S19_FRAME_INDEX_PayloadLength,
	GN_S19_FRAME_INDEX_Addr = 4,		// It will be changed form 4 ~ 8, so it is not fix.
// 	GN_S19_FRAME_INDEX_Payload,
};

enum GN_S19_PARSING_STATUS
{
	GN_S19_PARSING_STATUS_I = 0,		// ( Idle )
	 GN_S19_PARSING_STATUS_H,			// ( Header )
	 GN_S19_PARSING_STATUS_D,			// ( Data )
	 GN_S19_PARSING_STATUS_EB,			// ( EndOfBlock )
};

/* UART Receive Function -----------------------------------------------------*/
void ISR_UART_Rx_SysCom(char *buffer, Ifx_SizeT size)
{
	/* Input	: Receive Buffer address. ------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Rx data receive and Application ----------------------------*/

	/*------------------------------------------------------------------------*/
	/* Test echo -------------------------------------------------------------*/

	// printf_SysLog("B=%c, UART=%c, Cnt = %d \n", *buffer, RxData_UART[RxData_UART_Cnt], RxData_UART_Cnt);
	// printf_SysLog("B=%d\r\n", (int)*buffer);
	TimeInternal Temp;
	TimeInternal Temp2;
	uint64 Swap;
	int n = 0;
	switch((int)*buffer)
	{
	case 49 : // [1] Master -> Slave 1
		// Tick Time을 이용한 시간 데이터 입력 최소 단위 1us

		// [Send Sysn Cmd]  Get t1's Time Stamp
		Temp.seconds = (g_SysTimerCnt/1000000);
		Temp.nanoseconds = (g_SysTimerCnt -(Temp.seconds * 1000000));
		ptpClock.sync_ms_time_sync = Temp;
		ptpTime.t1 = IO_SwepSysmTime(Temp.seconds, Temp.nanoseconds);

		// [Send Sysn Cmd]  Set msg
		memset(CAN_msg, 0, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_0, CAN_msg, 8);

		// Serial 전송
		printf_SysLog("[CAN] TX : Sync \r\n");
		delay_ms(300);

		// [Send Sysn Cmd]  Set msg included t1
		Temp.seconds = swap_uint32(ptpClock.sync_ms_time_sync.seconds);
		Temp.nanoseconds = swap_uint32(ptpClock.sync_ms_time_sync.nanoseconds);
		memcpy(CAN_msg, &Temp, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_1, CAN_msg, 8);

		// Serial 전송
		printf_SysLog("[CAN] TX : 1 Follow_up(t1)\r\n");
		break;

	case 50 : // [2] Master -> Slave 2
		// [Send Sysn Cmd]  Get t1's Time Stamp
		Temp.seconds = (g_SysTimerCnt/1000000);
		Temp.nanoseconds = (g_SysTimerCnt -(Temp.seconds * 1000000));
		ptpClock.sync_ms_time_sync = Temp;
		ptpTime.t1 = IO_SwepSysmTime(Temp.seconds, Temp.nanoseconds);

		// [Send Sysn Cmd]  Set msg
		memset(CAN_msg, 0, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_0, CAN_msg, 8);

		// Serial 전송
		printf_SysLog("[CAN] TX : Sync \r\n");
		delay_ms(300);

		// [Send Sysn Cmd]  Set msg included t1
		Temp.seconds = swap_uint32(ptpClock.sync_ms_time_sync.seconds);
		Temp.nanoseconds = swap_uint32(ptpClock.sync_ms_time_sync.nanoseconds);
		memcpy(CAN_msg, &Temp, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_9, CAN_msg, 8);

		// Serial 전송
		printf_SysLog("[CAN] TX : 2 Follow_up(t1)\r\n");

		break;

		case 51 : // [3] [Salve] -> Master DeleyReq 명령 전달(CAN-FD)
			issueSync();
		    printf_SysLog("[ETH] Sync \r\n");
			delay_ms(1000);
		    issueFollowUp();
		    printf_SysLog("[ETH] FollowUp \r\n");
			break;

		case 52 : // [4] Master -> Salve DeleyResp 전송
			issueDelayReq();
			printf_SysLog("[ETH] DeleyReq \r\n");
			break;

		case 53 : // 5 Response_Follow_up [Master] -> Slave
			issueDelayResp();
			printf_SysLog("[ETH] DeleyResp \r\n");
			// Make Msg & Send
			//Temp.seconds = swap_uint32(ptpClock.sync_ms_time_resp.seconds);
			//Temp.nanoseconds = swap_uint32(ptpClock.sync_ms_time_resp.nanoseconds);
			//memcpy(CAN_msg, &Temp, sizeof(Temp));
			//IO_Send_CAN(CAN_Tx_msgObj_4, CAN_msg, 8);

			// send serial cmd
			//printf_SysLog("[CAN] TX : Resp_Follow_Up \r\n");
			break;

		case 54 : // 6

			// Make Msg & Send
			//IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
			//ptpClock.sync_cur_time = Temp;

			//Temp.seconds = swap_uint32(ptpClock.sync_cur_time.seconds);
			//Temp.nanoseconds = swap_uint32(ptpClock.sync_cur_time.nanoseconds);

			//memcpy(CAN_msg, &Temp, sizeof(Temp));
			//IO_Send_CAN(CAN_Tx_msgObj_5, CAN_msg, 8);

			// send serial cmd
			//printf_SysLog("[CAN] TX : Cureent Time \r\n");
			break;

		case 55 : // 7
			// Make Msg & Send
			IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
			ptpClock.sync_cur_time = Temp;

			Temp2.seconds = swap_uint32(Temp.seconds);
			Temp2.nanoseconds = swap_uint32(Temp.nanoseconds);

			memcpy(CAN_msg, &Temp2, sizeof(Temp2));
			IO_Send_CAN(CAN_Tx_msgObj_8, CAN_msg, 8);

			// send serial cmd
			printf_SysLog("[CAN][TX] Cureent Time  %d:%d \r\n", ptpClock.sync_cur_time.seconds, ptpClock.sync_cur_time.nanoseconds);
			break;

		case 56 : // 8 current time
			ptpTime.TimerPeriodOffset +=1;
			printf_SysLog("[SER] RX Clock ++ \r\n");
			break;

		case 57 : // 9
			ptpTime.TimerPeriodOffset -=1;
			printf_SysLog("[SER] RX Clock -- \r\n");
			break;
		case 48 : // 0
			ptpTime.TimerPeriodOffset = 0;
			g_SysTimerCnt = 0;
			printf_SysLog("[SER] RX Clock Init \r\n");
			break;

		default :
			break;
	}



	//printf_SysLog("List Size = %d\n", GetListCount());
}


/* UART Receive Function -----------------------------------------------------*/
void ISR_SCUERU_SWinput(void)
{
	/* Input	: Do not care. -----------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: SW input Trigger -------------------------------------------*/

	//printf_WiFi("SW_OK!\r\n", 8);
	//printf_SysLog("%s", "Get_sw0\r\n");
}



/* EtherNet Receive Function -------------------------------------------------*/
inline unsigned int Sum2uInt(uint8 uH, uint8 uL)
{
	return ((uH&0x00ff)<<8)|uL;
}
/*  // after, we need to it, i will make it, now we don't need it.
 *
	inline unsigned int Sum3uInt(uint8 u1H, uint8 u1L, uint8 u2H, uint8 u2L, uint8 u3H, uint8 u3L)
	{
		uint16 u1, u2, u3;

		u1 = ((uH&0x00ff)<<8)|uL;

		return
	}
	inline unsigned int Sum4uInt(uint8 uH, uint8 uL)
	{
		return ((uH&0x00ff)<<8)|uL;
	}
 */

void ISR_EtherNet_Rx(int len, char *buffer)
{
	printf_SysLog("ISR_ETH_RX\r\n");
	unsigned int Eth_Type = 0;	// Type or Length ( over 0x600 : DIX, under 0x600 : IEEE 802.3 )
	uint16 payload_len = 0; // Ethernet payload length
	// loop variable.
	uint16 loop = 0;
	uint16 loop2 = 0;
	uint16 loop3 = 0;
	uint16 loopTemp = 0;
	uint16 MsgCnt = 0;
	uint16 MsgMid = 0;
	uint16 uSnapType = 0;
	uint16 uDataLen = 0;		// For 802.3 protocol
	char	chTemp;
	uint16 loop_Row = 0;
	uint16 loop_Col = 0;
	uint16 loop_Col_Hdr = 0;
	uint16 uS19Record =0;
	uint16 uS19PayloadLgth =0;
	uint8 uParsingStatus = GN_S19_PARSING_STATUS_I;
	uint8 uS19PayloadStartPnt = 0;

	memset(arrLibS19Data, 0, sizeof(arrLibS19Data));
	memset(nLibS19Length, 0, sizeof(nLibS19Length));

	// Concatenate 12th byte and 13th byte to make Ethernet Type
	Eth_Type 	= Sum2uInt(buffer[Eth_MacType_1], buffer[Eth_MacType_2]);

	if(Eth_Type >= 0x0600) {
		// Over 0x600(1536) - DIX
		printf_SysLogEx(DF_TEST_LEVEL, "2_DIX \r\n");
		//payload_len = ((buffer[14]&0x00ff)<<8)|buffer[15];

		uSnapType = buffer[14];
		printf_SysLogEx(DF_TEST_LEVEL, "buffer[14] : %d \r\n", uSnapType);

		switch(uSnapType)
		{
		case SYNC_MESSAGE:
			printf_SysLogEx(DF_TEST_LEVEL, "[ETH] SYNC \r\n");
			handleSync();
			break;
		case FOLLOWUP_MESSAGE:
			printf_SysLogEx(DF_TEST_LEVEL, "[ETH] FOLLOWUP_MESSAGE \r\n");
			handleFollowUp();
			break;
		case DELAY_REQ_MESSAGE:
			handleDelayReq();
			printf_SysLogEx(DF_TEST_LEVEL, "[ETH] DELAY_REQ_MESSAGE \r\n");
			break;
		case DELAY_RESP_MESSAGE:
			handleDelayResp();
			printf_SysLogEx(DF_TEST_LEVEL, "[ETH] DELAY_RESP_MESSAGE \r\n");
			break;
		}
	}
	else
	{
		// Under 0x600 - IEEE 802.3 protocol
		// the mean of type becomes data length
		uSnapType	 = Sum2uInt(buffer[Eth_SnapType_1], buffer[Eth_SnapType_2]);
		uDataLen 	 = Eth_Type - (Eth_Data_Start - Eth_LlcDsap);
		printf_SysLogEx(DF_TEST_LEVEL, "2_IEEE 802.3 Protocol : %d, Len : %d \r\n", uSnapType, uDataLen);


		switch(uSnapType)
		{
		case Eth_Snap_S19s :

			printf_SysLogEx(DF_TEST_LEVEL, "2_Use S19 file format \r\n");

			loop_Row = 0; loop_Col = 0;
			for(loop =0; loop < uDataLen; loop++)
			{
				if((buffer[Eth_Data_Start + loop] == 0x0d) && (buffer[Eth_Data_Start + loop + 1] == 0x0a))
				{
					if(loop_Col < DF_S19_FRAME_LENGTH)
					{
						printf_SysLogEx(DF_TEST_LEVEL, "2_Test : Set the deficiency to zero 1 \r\n");

						for(loopTemp = loop_Col; loopTemp < DF_S19_FRAME_LENGTH; loopTemp++)
						{
							printf_SysLogEx(DF_TEST_LEVEL, "%d\r\n", loopTemp);
							//memset((*(arrLibS19Data + loop_Row)+loopTemp), 0x00, sizeof(uint8));
							arrLibS19Data[loop_Row][loopTemp] = 0xFF;
						}

						printf_SysLogEx(DF_TEST_LEVEL, "2_Test : Set the deficiency to zero 2 \r\n");
						loop_Col = loopTemp;
					}

					switch(uParsingStatus)
					{
					case GN_S19_PARSING_STATUS_H :
						arrLibS19Header[loop_Col] = buffer[Eth_Data_Start + loop];		// put record data
						break;

					case GN_S19_PARSING_STATUS_D :
					case GN_S19_PARSING_STATUS_EB :
						arrLibS19Data[loop_Row][loop_Col] = buffer[Eth_Data_Start + loop];
						break;

					default :

						break;
					}

					arrLibS19Data[loop_Row][loop_Col] = '\r';
					nLibS19Length[loop_Row] = loop_Col+1;
					loop_Row++;
					loop_Col = 0;
					loop++;
					// printf_SysLogEx(DF_TEST_LEVEL, "\r\n");
				}
				else
				{
					switch(loop_Col)
					{
					case GN_S19_FRAME_INDEX_Indicate :
						printf_SysLogEx(DF_TEST_LEVEL, "2_Test : Indicate \r\n");
						break;

					case GN_S19_FRAME_INDEX_Record :

						printf_SysLogEx(DF_TEST_LEVEL, "2_Test : Record \r\n");

						uS19Record = ((buffer[Eth_Data_Start + loop]) - '0');

						switch(uS19Record)
						{
							case GN_S19_RECORD_Header :
								printf_SysLogEx(DF_TEST_LEVEL, "2_Test : Record - Header \r\n");
								uParsingStatus = GN_S19_PARSING_STATUS_H;
								arrLibS19Header[0] = 'S';			// put 'S'
								break;

							case GN_S19_RECORD_DataAddr2 :
							case GN_S19_RECORD_DataAddr3 :
							case GN_S19_RECORD_DataAddr4 :
							case GN_S19_RECORD_RecordCnt : 		/* ?? */
								printf_SysLogEx(DF_TEST_LEVEL, "2_Test : Record - Data \r\n");
								uParsingStatus = GN_S19_PARSING_STATUS_D;
								arrLibS19Data[loop_Row][0] = 'S';
								break;
							case GN_S19_RECORD_EndAddr2 :
							case GN_S19_RECORD_EndAddr3 :
							case GN_S19_RECORD_EndAddr4 :
								printf_SysLogEx(DF_TEST_LEVEL, "2_Test : Record - End block \r\n");
								uParsingStatus = GN_S19_PARSING_STATUS_EB;
								arrLibS19Data[loop_Row][0] = 'S';
								break;
							default :
								break;
						}
						break;

					case GN_S19_FRAME_INDEX_PayloadLength :
						uS19PayloadLgth	 = Sum2uInt(buffer[Eth_Data_Start + loop], buffer[Eth_Data_Start + loop + 1]);
						break;
					case GN_S19_FRAME_INDEX_Addr :
						// Differentiate record data.
						/*
						switch(uS19Record)
						{
							case GN_S19_RECORD_DataAddr2 :
							case GN_S19_RECORD_EndAddr2 :
								uS19PayloadStartPnt = GN_S19_FRAME_INDEX_Addr + (2 * 2);
								break;

							case GN_S19_RECORD_DataAddr3 :
							case GN_S19_RECORD_EndAddr3 :
								uS19PayloadStartPnt = GN_S19_FRAME_INDEX_Addr + (2 * 3);
								break;

							case GN_S19_RECORD_DataAddr4 :
							case GN_S19_RECORD_EndAddr4 :
								uS19PayloadStartPnt = GN_S19_FRAME_INDEX_Addr + (2 * 4);
								break;

							case GN_S19_RECORD_RecordCnt :
								break;
							default :
								break;
						}
						*/
						break;

					default :
						break;
					}

					switch(uParsingStatus)
					{
					case GN_S19_PARSING_STATUS_H :
						arrLibS19Header[loop_Col] = buffer[Eth_Data_Start + loop];		// put record data
						break;

					case GN_S19_PARSING_STATUS_D :
					case GN_S19_PARSING_STATUS_EB :
						arrLibS19Data[loop_Row][loop_Col] = buffer[Eth_Data_Start + loop];
						break;

					default :

						break;
					}


					loop_Col++;
				}
			}


			///////////////////////////////////////////////
			// Send start CAN ID Msg
			//
			printf_SysLog("2_2\r\n");

			IO_set_CAN_msgObject(CAN_ch, CAN_ch, GN_CAN_ID_START, 8, FALSE);
			memset(CAN_msg, 0, sizeof(CAN_msg));
			printf_CAN(CAN_ch, CAN_msg);
			delay_ms(300);

			///////////////////////////////////////////////
			// PRE PROCESS
			//
			loop_Col = 0;

			///////////////////////////////////////////////
			// MAIN
			//
			// Send Data
			printf_SysLogEx(DF_TEST_LEVEL, "2_Use S19 - Send CAN Msg \r\n");
			for(loop_Row =0; loop_Row < DF_LIB_S19_ARR_ROW; loop_Row++)
			{
				if(nLibS19Length[loop_Row] == 0)
				{
					break;
				}

				MsgCnt = nLibS19Length[loop_Row] / 8;
				MsgMid = nLibS19Length[loop_Row] - (MsgCnt * 8);
				printf_SysLogEx(DF_TEST_LEVEL, "Send CAN Frame_%d(%d) / Cnt :%d / Mid : %d \r\n", loop_Row, nLibS19Length[loop_Row], MsgCnt, MsgMid);

				for(loop2 = 0; loop2 < MsgCnt; loop2++)
				{
					printf_SysLogEx(DF_TEST_LEVEL, "2_Send CAN Msg_%d : ", loop2);
					for(loop3 = 0; loop3 < 8; loop3++)
					{
						if(loop_Row == 0)
						{
							memcpy((CAN_msg+loop3), (arrLibS19Header + loop_Col), sizeof(uint8));
							//CAN_msg[loop3] = arrLibS19Header[loop_Col];
						}
						else
						{
							memcpy((CAN_msg+loop3), (*(arrLibS19Data + loop_Row)+loop_Col), sizeof(uint8));
							//CAN_msg[loop3] = arrLibS19Data[loop_Row][loop_Col];
						}

						printf_SysLogEx(DF_TEST_LEVEL, "%c-", CAN_msg[loop3]);
						loop_Col++;
					}

					printf_SysLogEx(DF_TEST_LEVEL, "\r\n");
					//printf_SysLogEx(DF_TEST_LEVEL, "%c%c%c%c-%c%c%c%c\r\n", CAN_msg[0], CAN_msg[1], CAN_msg[2], CAN_msg[3], CAN_msg[4], CAN_msg[5], CAN_msg[6], CAN_msg[7]);
					IO_set_CAN_msgObject(0, CAN_ch, GN_CAN_ID_PROGRAM, 8, FALSE);
					delay_ms(20);
					printf_CAN(0, CAN_msg);
				}

				if(MsgMid != 0)
				{
					printf_SysLogEx(DF_TEST_LEVEL, "2_Send CAN Msg ls : ");
					for(loop2 = 0; loop2 < MsgMid; loop2++)
					{
						if(loop_Row == 0)
						{
							CAN_msg[loop2] = arrLibS19Header[loop_Col];
						}
						else
						{
							memcpy((CAN_msg+loop2), (*(arrLibS19Data + loop_Row)+loop_Col), sizeof(uint8));
							// CAN_msg[loop2] = arrLibS19Data[loop_Row][loop_Col];
						}

						printf_SysLogEx(DF_TEST_LEVEL, "%c-", CAN_msg[loop2]);
						loop_Col++;
					}

					printf_SysLogEx(DF_TEST_LEVEL, "\r\n");

					IO_set_CAN_msgObject(0, CAN_ch, GN_CAN_ID_PROGRAM, loop2, FALSE);
					delay_ms(20);
					printf_CAN(0, CAN_msg);
				}

				loop_Col = 0;

			}
			break;

		default:
			printf_SysLogEx(DF_TEST_LEVEL, "2_10 -> Default(%d) \r\n", uSnapType);
			break;
		}

		printf_SysLog("2_3\r\n");
		///////////////////////////////////////////////
		// Send Complete CAN ID Msg
		//
		delay_ms(1000);
		IO_set_CAN_msgObject(CAN_ch, CAN_ch, GN_CAN_ID_COMPLETE, 8, FALSE);
		delay_ms(30);
		printf_CAN(CAN_ch, CAN_msg);

		printf_SysLog("2_4 - Complete \r\n");
	}
}



/* WiFi UART Receive Function ------------------------------------------------*/
void ISR_UART_Rx_WiFi(int len, char *buffer)
{
	/* Input	: Received Buffer address. -----------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Rx data Receive and Application ----------------------------*/

/*	strncpy(strWifiDataUART.strData, buffer, len);

	printf_SysLog("%s", strWifiDataUART.strData);
	printf_SysLog("/CR/");
		//Push(&g_lstQue_WifiBuffer, &strWifiDataUART);

		//printf_SysLog(strWifiDataUART2.strData);
		printf_SysLog("\r\n");*/

	/* Test echo -------------------------------------------------------------*/
	printf_SysLog("WiFi Rx\t-> %s\r\n", buffer);
}

TimeInternal TempTest;
TimeInternal TempCur;
TimeInternal TempCur2;
TimeInternal TempCur3;
TimeInternal Tempt1;
uint64 nMasterClock;
uint64 nSlaveClock;

//#define CAN_NODE_2
#define CAN_MASTER

/* CAN Receive Function -----------------------------------------------------*/
void ISR_CAN_msgObj_0(void)
{
	int number_MessageObject = 20;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);
	TimeInternal Temp;
	TimeInternal Temp2;
	int nCnt = 0;
	int nNum = 1;
	uint32 nIntervla;

	uint64 nTempSec;
	uint64 nTempNanoSec;

	switch(rxID)
	{
	case 0: // Salve에서 [Syn] 명령 수신
		// Get Time Stamp t2
		TempCur3.seconds = (g_SysTimerCnt/1000000);
		TempCur3.nanoseconds = (g_SysTimerCnt -(TempCur3.seconds * 1000000));
		ptpClock.sync_sv_time_sync = (TempCur3);
		ptpTime.t2 = IO_SwepSysmTime(TempCur3.seconds, TempCur3.nanoseconds);
		printf_SysLog("[CAN][S] RX : Sync \r\n");
		break;

	case 1: // Salve에서 [Syn] 명령 수신
#ifdef CAN_NODE_1
		// Get Time Stamp : t3
		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpClock.sync_sv_time_req = Temp;
		ptpTime.t3 = IO_SwepSysmTime(Temp.seconds, Temp.nanoseconds);
		memset(CAN_msg, 0, sizeof(CAN_msg));

		// Get t1 Time from msg
		memcpy(&Tempt1.seconds, &RxData_CAN[0], 4);
		memcpy(&Tempt1.nanoseconds, &RxData_CAN[4], 4);
		ptpClock.sync_ms_time_sync.nanoseconds = swap_uint32(Tempt1.nanoseconds);
		ptpClock.sync_ms_time_sync.seconds = swap_uint32(Tempt1.seconds);
		ptpTime.t1 = IO_SwepSysmTime(ptpClock.sync_ms_time_sync.seconds, ptpClock.sync_ms_time_sync.nanoseconds);
		printf_SysLog("[CAN][S] RX : Follow_Up \r\n");

		delay_ms(500);

		IO_Send_CAN(CAN_Tx_msgObj_2, CAN_msg, 8);
		printf_SysLog("[CAN][S] Tx N1 : req \r\n");
#endif
		break;

	case 2: // [MASTER] CAN NODE 1 - Get Delay_Req msg
#ifdef CAN_MASTER
		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpClock.sync_ms_time_req.seconds = (Temp.seconds);
		ptpClock.sync_ms_time_req.nanoseconds = (Temp.nanoseconds);
		ptpTime.t4_n1 = IO_SwepSysmTime(ptpClock.sync_ms_time_req.seconds, ptpClock.sync_ms_time_req.nanoseconds);
		printf_SysLog("[CAN][M] Rs -> req \r\n");

		delay_ms(500);

		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpClock.sync_ms_time_resp.seconds = (Temp.seconds);
		ptpClock.sync_ms_time_resp.nanoseconds = (Temp.nanoseconds);
		ptpTime.t5_n1 = IO_SwepSysmTime(ptpClock.sync_ms_time_resp.seconds, ptpClock.sync_ms_time_resp.nanoseconds);
		printf_SysLog("[CAN][M] N1_Get t5 \r\n");

		// Send CAN Msg
		Temp.seconds = swap_uint32(ptpClock.sync_ms_time_req.seconds);
		Temp.nanoseconds = swap_uint32(ptpClock.sync_ms_time_req.nanoseconds);
		memcpy(CAN_msg, &Temp, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_4, CAN_msg, 8);
		printf_SysLog("[CAN][M] TX N1 Resp(t4) \r\n");

		delay_ms(500);

		Temp.seconds = swap_uint32(ptpClock.sync_ms_time_resp.seconds);
		Temp.nanoseconds = swap_uint32(ptpClock.sync_ms_time_resp.nanoseconds);
		memcpy(CAN_msg, &Temp, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_6, CAN_msg, 8);
		printf_SysLog("[CAN][M] TX N1 Resp_foll(t5) \r\n");
#endif
		break;

	case 3: // [MASTER] CAN NODE 2 - Get Delay_Req msg
#ifdef CAN_MASTER
		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpClockN2.sync_ms_time_req.seconds = (Temp.seconds);
		ptpClockN2.sync_ms_time_req.nanoseconds = (Temp.nanoseconds);
		ptpTime.t4_n2 = IO_SwepSysmTime(ptpClock.sync_ms_time_req.seconds, ptpClockN2.sync_ms_time_req.nanoseconds);
		printf_SysLog("[CAN][M] Rs N2 -> req \r\n");

		delay_ms(500);

		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpClockN2.sync_ms_time_resp.seconds = (Temp.seconds);
		ptpClockN2.sync_ms_time_resp.nanoseconds = (Temp.nanoseconds);
		ptpTime.t5_n2 = IO_SwepSysmTime(ptpClock.sync_ms_time_resp.seconds, ptpClockN2.sync_ms_time_resp.nanoseconds);
		printf_SysLog("[CAN][M] N1_Get t5 \r\n");

		// Send CAN Msg
		Temp.seconds = swap_uint32(ptpClockN2.sync_ms_time_req.seconds);
		Temp.nanoseconds = swap_uint32(ptpClockN2.sync_ms_time_req.nanoseconds);
		memcpy(CAN_msg, &Temp, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_5, CAN_msg, 8);
		printf_SysLog("[CAN][M] TX N2 Resp(t4) \r\n");

		delay_ms(500);

		Temp.seconds = swap_uint32(ptpClockN2.sync_ms_time_resp.seconds);
		Temp.nanoseconds = swap_uint32(ptpClockN2.sync_ms_time_resp.nanoseconds);
		memcpy(CAN_msg, &Temp, sizeof(Temp));
		IO_Send_CAN(CAN_Tx_msgObj_7, CAN_msg, 8);
		printf_SysLog("[CAN][M] TX N2 Resp_foll(t5) \r\n");
#endif
		break;

	case 4: // [Salve] Node 1 수신 - Delay_Resp 명령 수신
#ifdef CAN_NODE_1
		// Get t6
		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpTime.t6 = IO_SwepSysmTime(Temp.seconds, Temp.nanoseconds);
		printf_SysLog("[CAN][S] RX N1 Get t6 \r\n");

		// Get t4 form Msg
		memcpy(&TempTest.seconds, &RxData_CAN[0], 4);
		memcpy(&TempTest.nanoseconds, &RxData_CAN[4], 4);
		ptpClock.sync_ms_time_req.nanoseconds = swap_uint32(TempTest.nanoseconds);
		ptpClock.sync_ms_time_req.seconds = swap_uint32(TempTest.seconds);
		ptpTime.t4_n1 = IO_SwepSysmTime(ptpClock.sync_ms_time_req.seconds, ptpClock.sync_ms_time_req.nanoseconds);
		// Send Serial Msg
		printf_SysLog("[CAN][S] RX N1 Get Resp(t4) \r\n");
#endif
		break;

	case 5: // [Salve] Node 2 수신 - Delay_Resp 명령 수신
#ifdef CAN_NODE_2
		// Get t6
		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpTime.t6 = IO_SwepSysmTime(Temp.seconds, Temp.nanoseconds);
		printf_SysLog("[CAN][S] RX N2 Get t6 \r\n");

		// Get t4 form Msg
		memcpy(&TempTest.seconds, &RxData_CAN[0], 4);
		memcpy(&TempTest.nanoseconds, &RxData_CAN[4], 4);
		ptpClockN2.sync_ms_time_req.nanoseconds = swap_uint32(TempTest.nanoseconds);
		ptpClockN2.sync_ms_time_req.seconds = swap_uint32(TempTest.seconds);
		ptpTime.t4_n2 = IO_SwepSysmTime(ptpClockN2.sync_ms_time_req.seconds, ptpClockN2.sync_ms_time_req.nanoseconds);
		// Send Serial Msg
		printf_SysLog("[CAN][S] RX N2 Get Resp(t4) \r\n");
#endif
		break;

	case 6: //
#ifdef CAN_NODE_1
		memcpy(&TempTest.seconds, &RxData_CAN[0], 4);
		memcpy(&TempTest.nanoseconds, &RxData_CAN[4], 4);
		ptpClock.sync_ms_time_resp.nanoseconds = swap_uint32(TempTest.nanoseconds);
		ptpClock.sync_ms_time_resp.seconds = swap_uint32(TempTest.seconds);
		ptpTime.t5_n1 = IO_SwepSysmTime(ptpClock.sync_ms_time_resp.seconds, ptpClock.sync_ms_time_resp.nanoseconds);

		// Send Serial Msg
		ptpTime.offset = ptpTime.t1 - ptpTime.t2 - (((ptpTime.t4_n1-ptpTime.t3)+(ptpTime.t6 - ptpTime.t5_n1))/2);
		g_SysTimerCnt += ptpTime.offset;
		printf_SysLog("[CAN][S] RX : N1 req(t4) \r\n");
#endif
		break;

	case 7: // after sync second time check
#ifdef CAN_NODE_2
		memcpy(&TempTest.seconds, &RxData_CAN[0], 4);
		memcpy(&TempTest.nanoseconds, &RxData_CAN[4], 4);
		ptpClockN2.sync_ms_time_resp.nanoseconds = swap_uint32(TempTest.nanoseconds);
		ptpClockN2.sync_ms_time_resp.seconds = swap_uint32(TempTest.seconds);
		ptpTime.t5_n2 = IO_SwepSysmTime(ptpClockN2.sync_ms_time_resp.seconds, ptpClockN2.sync_ms_time_resp.nanoseconds);

		// Send Serial Msg
		ptpTime.offset = ptpTime.t1 - ptpTime.t2 - (((ptpTime.t4_n2-ptpTime.t3)+(ptpTime.t6 - ptpTime.t5_n2))/2);
		g_SysTimerCnt += ptpTime.offset;
		printf_SysLog("[CAN][S] RX : N2 req(t4) \r\n");
#endif
		break;

	case 8: // Current Time
		// Check Clock
		memcpy(&TempCur.seconds, &RxData_CAN[0], 4);
		memcpy(&TempCur.nanoseconds, &RxData_CAN[4], 4);
		TempCur2.nanoseconds = swap_uint32(TempCur.nanoseconds);
		TempCur2.seconds = swap_uint32(TempCur.seconds);

		nMasterClock = IO_SwepSysmTime(TempCur2.seconds, TempCur2.nanoseconds);
		nSlaveClock = IO_getCurSysmTime();
		printf_SysLog("[CAN] RX : [Difference] %d \r\n", (nMasterClock-nSlaveClock));
		break;
	case 9 :
#ifdef CAN_NODE_2
		// Get Time Stamp : t3
		IO_getSysmTime(&Temp.seconds, &Temp.nanoseconds);
		ptpClock.sync_sv_time_req = Temp;
		ptpTime.t3 = IO_SwepSysmTime(Temp.seconds, Temp.nanoseconds);
		memset(CAN_msg, 0, sizeof(CAN_msg));

		// Get t1 Time from msg
		memcpy(&Tempt1.seconds, &RxData_CAN[0], 4);
		memcpy(&Tempt1.nanoseconds, &RxData_CAN[4], 4);
		ptpClock.sync_ms_time_sync.nanoseconds = swap_uint32(Tempt1.nanoseconds);
		ptpClock.sync_ms_time_sync.seconds = swap_uint32(Tempt1.seconds);
		ptpTime.t1 = IO_SwepSysmTime(ptpClock.sync_ms_time_sync.seconds, ptpClock.sync_ms_time_sync.nanoseconds);
		printf_SysLog("[CAN][S] RX : Follow_Up \r\n");

		delay_ms(300);

		IO_Send_CAN(CAN_Tx_msgObj_3, CAN_msg, 8);
		printf_SysLog("[CAN][S] Tx N2 : req \r\n");
#endif
		break;
	}
}


void ISR_CAN_msgObj_1(void)
{
	int number_MessageObject = 21;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);



	// To do...
	printf_SysLog("CAN Rx1, ID : 0x%.8x OK!\r\n", rxID);
}


void ISR_CAN_msgObj_2(void)
{
	int number_MessageObject = 22;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);


	// To do...


    //printf_SysLog("CAN Rx2, ID : 0x%.8x OK!\r\n", rxID);
}


void ISR_CAN_msgObj_3(void)
{
	int number_MessageObject = 23;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);

	// To do...


	//printf_SysLog("CAN Rx3, ID : 0x%.8x OK!\r\n", rxID);
}

void ISR_CAN_msgObj_4(void)
{
	int number_MessageObject = 24;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);

	// To do...


    //printf_SysLog("CAN Rx4, ID : 0x%.8x OK!\r\n", rxID);
}

void ISR_CAN_msgObj_5(void)
{
	int number_MessageObject = 25;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);


	// To do...


    //printf_SysLog("CAN Rx5, ID : 0x%.8x OK!\r\n", rxID);
}

void ISR_CAN_msgObj_6(void)
{
	int number_MessageObject = 26;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);

	// To do...


    //printf_SysLog("CAN Rx6, ID : 0x%.8x OK!\r\n", rxID);
}

void ISR_CAN_msgObj_7(void)
{
	int number_MessageObject = 27;
	uint32 rxID = Get_CAN_RxBuffer(number_MessageObject, RxData_CAN);

	// To do...


    // printf_SysLog("CAN Rx7, ID : 0x%.8x OK!\r\n", rxID);
}


