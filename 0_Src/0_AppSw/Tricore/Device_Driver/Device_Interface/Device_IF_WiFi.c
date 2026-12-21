/*
 * Device_IF_WiFi.c
 *
 *  Created on: 2018. 8. 27.
 *      Author: JW_Park
 */

#include "Device_IF.h"
#include "Peripherals_UART.h"
#include <stdarg.h>
#include <stdio.h>
#include "Application.h"

DEV_WIFI_ESP8266	g_wifiConfig;

void IO_SendWifi_OpenTCP();
void IO_SendWifi_Mode();
void IO_SendWifi_ConntectionModule();
void IO_SendWifi_MyTCP();

void IO_set_WiFi(void);
void IO_setWifi_Module_Info(char* strID, char* strPW);
void IO_setWifi_Mode(EN_WIFI_MODE enMode);
void IO_setWifi_SendCmdLine(int nSendCmdLine);
void IO_setWifi_MyTCP(char* strIP, char* strPort);
void IO_setWifi_TargetTCP(char* strIP, char* strPort);
void IO_setWifi_MAC(char* strMac);


void IO_setWifi_SingleMode(char* strTagetIP, char* strTargetPort, char* strMyIP, char* strMac, char* strID, char* strPW)
{
	IO_setWifi_Mode(EN_WIFI_MODE_CLIENT);
	IO_setWifi_MyTCP(strMyIP, "8080");
	IO_setWifi_TargetTCP(strTagetIP, strTargetPort);
	IO_setWifi_MAC(strMac);
	IO_setWifi_Module_Info(strID, strPW);
	IO_setWifi_SendCmdLine(4);

	g_wifiConfig.enState = EN_WIFI_STATE_READY;
}

void IO_ConnectionWifi_SingleMode()
{
	if(g_wifiConfig.enState == EN_WIFI_STATE_READY)
	{
		IO_SendWifi_Mode();
		Delay_ms_WiFi(1000);

		IO_SendWifi_MyTCP();
		Delay_ms_WiFi(1000);

		IO_SendWifi_ConntectionModule();
		Delay_ms_WiFi(1000);

		IO_SendWifi_OpenTCP();
		Delay_ms_WiFi(1000);
	}
}

void IO_ConnectionWifi_Module(char* strID, char* strPW)
{
	if(g_wifiConfig.enState == EN_WIFI_STATE_READY)
	{
		IO_SendWifi_Mode();
		Delay_ms_WiFi(500);
		IO_SendWifi_OpenTCP();
		Delay_ms_WiFi(3000);
	}
}


void IO_setWifi_Module_Info(char* strID, char* strPW)
{
	strcpy(g_wifiConfig.strModuelId, strID);
	strcpy(g_wifiConfig.strModulePw, strPW);
}

void IO_setWifi_Mode(EN_WIFI_MODE enMode)
{
	g_wifiConfig.enWifiMode = enMode;
}

void IO_setWifi_SendCmdLine(int nSendCmdLine)
{
	g_wifiConfig.nSendCmdLine = nSendCmdLine;
}

void IO_setWifi_MyTCP(char* strIP, char* strPort)
{
	strcpy(g_wifiConfig.stMyTcp.strIP, strIP);
	strcpy(g_wifiConfig.stMyTcp.strPort, strPort);
}

void IO_setWifi_TargetTCP(char* strIP, char* strPort)
{
	strcpy(g_wifiConfig.stTargetTcp.strIP, strIP);
	strcpy(g_wifiConfig.stTargetTcp.strPort, strPort);
}

void IO_setWifi_MAC(char* strMac)
{
	strcpy(g_wifiConfig.strMacAddr, strMac);
}

void IO_SendWifi_OpenTCP()
{
	printf_UART_WiFi("%s", "AT+CIPSTART=");
	printf_UART_WiFi("%c%s%c%c", '"', "TCP", '"', ',');
	printf_UART_WiFi("%c%s%c", '"', g_wifiConfig.stTargetTcp.strIP, '"');
	printf_UART_WiFi(",%s", g_wifiConfig.stTargetTcp.strPort);
	printf_UART_WiFi("%s", "\r\n");
}

void IO_SendWifi_Mode()
{
	printf_UART_WiFi("%s","AT+CWMODE=");
	printf_UART_WiFi("%d", g_wifiConfig.enWifiMode);
	printf_UART_WiFi("%s", "\r\n");
}

void IO_SendWifi_MyTCP()
{
	printf_UART_WiFi("AT+CIPSTA=");
	printf_UART_WiFi("%c%s%c", '"', g_wifiConfig.stMyTcp.strIP, '"');
	printf_UART_WiFi("\r\n");
}

void IO_SendWifi_ConntectionModule()
{
	printf_UART_WiFi("%s", "AT+CWJAP=");
	printf_UART_WiFi("%c%s%c%c", '"', g_wifiConfig.strModuelId, '"', ',');
	printf_UART_WiFi("%c%s%c", '"', g_wifiConfig.strModulePw, '"');
	printf_UART_WiFi("\r\n");
}





/* Initialize Device of WiFi AP Server ---------------------------------------*/
void IO_set_WiFi(void)
{
	/* Input	: none. ------------------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Device setting for WiFi AP Server. -------------------------*/

	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("IO_Set_WiFi\t\t\t-> ");
	#endif /*-----------------------------------------------------------------*/

	Set_UART_WiFi();
	// IO_WiFi_Server_open();

	#if SysLog /* System Log -------------------------------------------------*/
	printf_SysLog("Done.\r\n");
	#endif /*-----------------------------------------------------------------*/
}



void IO_WiFi_Server_open(void)
{
	printf_UART_WiFi("AT\r\n");
	//Delay_ms_WiFi(1000);
	//printf_UART_WiFi("AT+RST\r\n");
	//Delay_ms_WiFi(1000);
	printf_UART_WiFi("AT+UART_DEF=115200,8,1,0,0\r\n");
	//Delay_ms_WiFi(1000);
	printf_UART_WiFi("AT+CWQAP\r\n");
	//Delay_ms_WiFi(100);
	printf_UART_WiFi("AT+CWMODE=2\r\n");
	//Delay_ms_WiFi(100);
	printf_UART_WiFi("%s", "AT+CWSAP=");
	printf_UART_WiFi("%c%s%c%c", '"', "ESP-01", '"', ',');
	printf_UART_WiFi("%c%s%c", '"', "12345678", '"');
	printf_UART_WiFi("%s", ",5,3\r\n");
	//Delay_ms_WiFi(100);
	printf_UART_WiFi("%s", "AT+CIPMUX=1\r\n");
	//Delay_ms_WiFi(100);
	printf_UART_WiFi("%s", "AT+CIPSERVER=1,80\r\n");
}


void printf_WiFi(char *fmt, ...)
{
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
	sint16 length = 0;
	length = strlen(buffer);

	printf_UART_WiFi("AT+CIPSEND=0,%d\r\n", length);
	Delay_ms_WiFi(100);
	printf_UART_WiFi("%s\r\n", buffer);
}



/* Delay by unit ms ----------------------------------------------------------*/
__inline void Delay_ms_WiFi(unsigned int tic_ms)
{
	/* Input	: value of ms unit. ------------------------------------------*/
	/* Output	: none. ------------------------------------------------------*/
	/* Jobs		: Delay. -----------------------------------------------------*/

	unsigned int tic_sub1, tic_sub2, tic_sub3;
		for( tic_sub1 = 0; tic_sub1 < tic_ms; tic_sub1++ )
			for( tic_sub2 = 0; tic_sub2 < 1000; tic_sub2++ )
				for( tic_sub3 = 0; tic_sub3 < 61; tic_sub3++ )
				__nop();
}
/*----------------------------------------------------------------------------*/
