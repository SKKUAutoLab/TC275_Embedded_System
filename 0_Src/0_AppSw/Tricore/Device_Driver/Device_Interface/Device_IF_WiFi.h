/*
 * Device_IF_WiFi.h
 *
 *  Created on: 2018. 8. 27.
 *      Author: JW_Park
 */

#ifndef DEVICE_IF_WIFI_H_
#define DEVICE_IF_WIFI_H_

#define bool   _Bool
#define false  0
#define true   1

typedef enum _EN_WIFI_MODE
{
	EN_WIFI_MODE_CLIENT = 1,
	EN_WIFI_MODE_HOST,
	EN_WIFI_MODE_DUAL_MODE,
} EN_WIFI_MODE;

typedef enum _EN_WIFI_ECN
{
	EN_WIFI_ECN_OPEN = 0,
	EN_WIFI_MODE_WEP,
	EN_WIFI_MODE_WPA_PSK,
	EN_WIFI_MODE_WPA2_PSK,
	EN_WIFI_MODE_WPA_WPA2_PSK,

} EN_WIFI_ECN;

typedef enum _EN_WIFI_STATE
{
	EN_WIFI_STATE_UNKOWN = 0,
	EN_WIFI_STATE_READY,
	EN_WIFI_STATE_CONNECTING,
	EN_WIFI_STATE_FAIL_CONNECTION,
	EN_WIFI_STATE_CONNECTED_MODULE,

} EN_WIFI_STATE;

typedef struct _DEV_WIFI_TCP_INFO
{
	char 	strIP[15];					// as Host/Client
	char	strPort[5];

} DEV_WIFI_TCP_INFO;

typedef struct _DEV_WIFI_ESP8266
{
	EN_WIFI_STATE	enState;
	bool 	bUseAteMode;				// Disable/Enable echo
	bool	bOnRevData;

	int		nDeepSleepTime;				// time : Time to sleep in milliseconds
	EN_WIFI_MODE	enWifiMode;
	EN_WIFI_ECN 	enEcn;
	char 	strMacAddr[17];				// as Host/Client

	DEV_WIFI_TCP_INFO	stMyTcp;
	DEV_WIFI_TCP_INFO	stTargetTcp;

	char	strModuelId[30];
	char	strModulePw[10];

	int		nSoftApChannelId;
	int		nSendCmdLine;
	bool	bUseDHCP;
	EN_WIFI_MODE	enDhcpMode;
	int		nMultipleConnection;		// Max 4

} DEV_WIFI_ESP8266;

void IO_setWifi_SingleMode(char* strTagetIP, char* strTargetPort, char* strMyIP, char* strMac, char* strID, char* strPW);
void IO_ConnectionWifi_SingleMode();

IFX_EXTERN void printf_WiFi(char *fmt, ...);
void IO_WiFi_Server_open(void);

__inline void Delay_ms_WiFi(unsigned int tic_ms);

#endif /* DEVICE_IF_WIFI_H_ */
