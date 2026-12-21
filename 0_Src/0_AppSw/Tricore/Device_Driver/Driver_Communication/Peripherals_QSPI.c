/*
 * Peripherals_QSPI.c
 *
 *  Created on: 2018. 10. 09.
 *      Author: Ton Nguyen Hoang
 */


#include "Peripherals.h"
#include "Peripherals_QSPI.h"



/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
// Declare QSPI module and channel handles
IfxQspi_SpiMaster spi;
IfxQspi_SpiMaster_Channel spiChannel;

int watch[3];

/******************************************************************************/
#if QSPI_Module /*-------------------- QSPI_Module ---------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Use For Interrupt-----------------------------*/
/******************************************************************************/
// Transmit interrupts
void qspi0TxISR (void)
{
    IfxQspi_SpiMaster_isrTransmit(&spi);
}
// Receive interrupts
void qspi0RxISR (void)
{
    IfxQspi_SpiMaster_isrReceive(&spi);
}
// Error detection interrupts
void qspi0ErISR (void)
{
    IfxQspi_SpiMaster_isrError(&spi);
}

void qspi0_master_module_initialisation(void)
 {
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Initialize QSPI module. ------------------------------------*/

	// create module config
	IfxQspi_SpiMaster_Config spiMasterConfig;
	IfxQspi_SpiMaster_initModuleConfig(&spiMasterConfig, &MODULE_QSPI0);
	// set the desired mode and maximum baudrate
	spiMasterConfig.base.mode             = SpiIf_Mode_master;
	spiMasterConfig.base.maximumBaudrate  = 20000000;
	// ISR priorities and interrupt target
	spiMasterConfig.base.txPriority       = ISR_PRIORITY_QSPI0_TX;
	spiMasterConfig.base.rxPriority       = ISR_PRIORITY_QSPI0_RX;
	spiMasterConfig.base.erPriority       = ISR_PRIORITY_QSPI0_ER;
	/* CPU provider */
	spiMasterConfig.base.isrProvider      = ISR_PRIORITY_QSPI0_ISR_Provider;


//	IFX_INTERRUPT(qspi0TxISR, 0, ISR_PRIORITY_QSPI0_TX);
//	IFX_INTERRUPT(qspi0RxISR, 0, ISR_PRIORITY_QSPI0_RX);
//	IFX_INTERRUPT(qspi0ErISR, 0, ISR_PRIORITY_QSPI0_ER);

    IfxCpu_Irq_installInterruptHandler(qspi0TxISR, ISR_PRIORITY_QSPI0_TX);
    IfxCpu_Irq_installInterruptHandler(qspi0RxISR, ISR_PRIORITY_QSPI0_RX);
    IfxCpu_Irq_installInterruptHandler(qspi0ErISR, ISR_PRIORITY_QSPI0_ER);


	// pin configuration
	const IfxQspi_SpiMaster_Pins pins = {
			&IfxQspi0_SCLK_P20_11_OUT, IfxPort_OutputMode_pushPull, // SCLK
			&IfxQspi0_MTSR_P20_14_OUT, IfxPort_OutputMode_pushPull, // MTSR: Master transmit Slave receive
			&IfxQspi0_MRSTA_P20_12_IN, IfxPort_InputMode_pullDown,  // MRST: Master receive Slave transmit
			IfxPort_PadDriver_cmosAutomotiveSpeed3 // pad driver mode
			};
	spiMasterConfig.pins = &pins;

	// initialize module
	IfxQspi_SpiMaster_initModule(&spi, &spiMasterConfig);
 }
 
 void qspi0_master_channel_initialisation(void)
 {
		/* Input	: none. ------------------------------------------------------*/
		/* Output	: none. ------------------------------------------------------*/
		/* Jobs		: Initialize QSPI channel. -----------------------------------*/

	// create channel config
	IfxQspi_SpiMaster_ChannelConfig spiMasterChannelConfig;
	IfxQspi_SpiMaster_initChannelConfig(&spiMasterChannelConfig, &spi);
	// set the baudrate for this channel
	spiMasterChannelConfig.base.baudrate = 5000000;
	// select pin configuration
	const IfxQspi_SpiMaster_Output slsOutput = {
			&IfxQspi0_SLSO9_P20_3_OUT,
			IfxPort_OutputMode_pushPull,
			IfxPort_PadDriver_cmosAutomotiveSpeed1
			};
	spiMasterChannelConfig.sls.output = (IfxQspi_SpiMaster_Output)slsOutput;
	// initialize channel
	IfxQspi_SpiMaster_initChannel(&spiChannel, &spiMasterChannelConfig);	


	// Changed by Ton - reconfigure chip select pin
	config_chip_select_IO();
	f_chip_select(1);	// disable QSPI communication
 }

void qspi0_data_communication(uint8*data_tx, uint8*data_rx, uint8 num_of_data)
{
	/* Input	: Tx data, Rx data, number of data. --------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Transmit and receive data. ---------------------------------*/
	uint8 i;
	for (i=0; i<num_of_data; i++)
	{
		// wait until transfer of previous data stream is finished
		while( IfxQspi_SpiMaster_getStatus(&spiChannel) == SpiIf_Status_busy );
		// send/receive new stream
		IfxQspi_SpiMaster_exchange(&spiChannel, &data_tx[i], &data_rx[i], 1);
		Peripheral_delay_us(5);
	}
} 

unsigned int spi_send(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Transmit and receive three data by a buffer. ---------------*/
	unsigned int data = 0;
	uint8 spiTxBuffer[3] = {0x90, 0x00, 0x00};
	uint8 spiRxBuffer[3] = {0, 0 , 0};

	while( IfxQspi_SpiMaster_getStatus(&spiChannel) == SpiIf_Status_busy );
	IfxQspi_SpiMaster_exchange(&spiChannel, &spiTxBuffer[0], &spiRxBuffer[0], 1);

	while( IfxQspi_SpiMaster_getStatus(&spiChannel) == SpiIf_Status_busy );
	IfxQspi_SpiMaster_exchange(&spiChannel, &spiTxBuffer[1], &spiRxBuffer[1], 1);

	while( IfxQspi_SpiMaster_getStatus(&spiChannel) == SpiIf_Status_busy );
	IfxQspi_SpiMaster_exchange(&spiChannel, &spiTxBuffer[2], &spiRxBuffer[2], 1);

	data = spiRxBuffer[1]<<8;
	data = data|spiRxBuffer[2];
	data = data>>3;
	return data;
}



void Peripheral_delay_us(unsigned int tic_us)
{
	/* Input	: time delay in micro seconds. -------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Delay micro seconds. ---------------------------------------*/
	unsigned int tic_sub1, tic_sub2;
		for( tic_sub1 = 0; tic_sub1 < tic_us; tic_sub1++ )
		{
			for( tic_sub2 = 0; tic_sub2 < 100; tic_sub2++ )
			{
				__nop();
			}
		}
}
/******************************************************************************/
#else if !QSPI_Module /*----------------- QSPI_Module dummy ------------------*/
/******************************************************************************/
void qspi0TxISR () {}
void qspi0RxISR () {}
void qspi0ErISR () {}
void qspi0_master_module_initialisation() {}
void qspi0_master_channel_initialisation() {}
void qspi0_data_communication(uint8*data_tx, uint8*data_rx, uint8 num_of_data) {}
unsigned int spi_send() {return 0;}
void Peripheral_delay_us(unsigned int tic_us) {}

#endif


