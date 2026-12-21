//-----------------------------------------------------------------------------
//  File: Device_IF_SDC
//-----------------------------------------------------------------------------
//
//  Abstract
//	 - Created on: 2020. 8. 24.
//   - SDC : SD Card
//
//  Authors
//		By Daniel.Do
//
//  Revision History
//
//-----------------------------------------------------------------------------
#include <Ifx_Types.h>

typedef enum _enSDC_SPI_CMD
{
	EN_SDC_SPI_C0_GO_IDLE_STATE 	= 0,
	EN_SDC_SPI_C1_SEND_OP_COND,

	EN_SDC_SPI_C6_SWITCH_FUNC 		= 6,

	EN_SDC_SPI_C8_SEND_IF_COND 	= 8,
	EN_SDC_SPI_C9_SEND_CSD,
	EN_SDC_SPI_C10_SEND_CID,

	EN_SDC_SPI_C12_STOP_TRANSMISSION = 12,
	EN_SDC_SPI_C13_SEND_STATUS,

	EN_SDC_SPI_C16_SET_BLOCKLEN		= 16,
	EN_SDC_SPI_C17_READ_SINGLE_BLOCK,
	EN_SDC_SPI_C18_READ_READ_MULTIPLE_BLOCK,

	EN_SDC_SPI_C24_WRITE_BLOCK		= 24,
	EN_SDC_SPI_C25_WRITE_MULTIPLE_BLOCK,

	EN_SDC_SPI_C27_PROGRAM_CSD		= 27,
	EN_SDC_SPI_C28_SET_WRITE_PROT,
	EN_SDC_SPI_C29_CLR_WRITE_PROT,
	EN_SDC_SPI_C30_SEND_WRITE_PROT,

	EN_SDC_SPI_C32_ERASE_WR_BLK_START_ADDR	= 32,
	EN_SDC_SPI_C33_ERASE_WR_BLK_END_ADDR,

	EN_SDC_SPI_C38_ERASE			= 38,

	EN_SDC_SPI_C42_LOCK_UNLOCK		= 42,

	EN_SDC_SPI_C55_APP_CMD			= 55,
	EN_SDC_SPI_C56_GEN_CMD,

	EN_SDC_SPI_C58_READ_OCR			= 58,
	EN_SDC_CRC_C59_ON_OFF,
}enSDC_SPI_CMD;

typedef enum _enSDC_SPI_ACMD
{
	EN_SDC_SPI_AC13_SD_STATUS 			= 13,

	EN_SDC_SPI_AC22_SEND_NUM_WR_BLOCKS	= 22,
	EN_SDC_SPI_AC23_SET_WR_BLK_ERASE_CON,

	EN_SDC_SPI_AC41_SD_SEND_OP_COND		= 41,
	EN_SDC_SPI_AC42_SET_CLR_CARD_DETECT,

	EN_SDC_SPI_AC51_SEND_SCR			= 51,

}_enSDC_SPI_ACMD;


typedef struct _Ifx_SDC_SPI_CMD_Bits {
	unsigned int StartBit :1;                // Always 0
	unsigned int TransBit :1;                // Always 1
	unsigned int CmdIndex :6;
	unsigned int Argument;
	unsigned int CRC7 :7;
	unsigned int EndBit :1;
} Ifx_SDC_SPI_CMD_Bits;

typedef struct _Ifx_SDC_SPI_CMD_Byte {
	uint8 Byte1;
	uint8 Byte2;
	uint8 Byte3;
	uint8 Byte4;
	uint8 Byte5;
	uint8 Byte6;
	uint8 Byte[6];
} Ifx_SDC_SPI_CMD_Byte;


typedef struct
{
	unsigned int CmdIndex;
	unsigned int Argument;
	unsigned int CRC7;
} Ifx_SDC_SPI_CMD;



#ifndef DEVICE_IF_SDC_H_
#define DEVICE_IF_SDC_H_


//-----------------------------------------------------------------------------------------------//
// EXTERNAL FUNCTION DECLATATION
//-----------------------------------------------------------------------------------------------//

void IO_Init_SDC(void);

void IO_Init_Idle_State(int nCmd);
void IO_Send_Data_Init();
void IO_Send_Data_SetIdle();
void IO_Set_Channel_Disable();
void IO_Set_Channel_Eable();

#endif /* DEVICE_IF_SDC_H_ */
