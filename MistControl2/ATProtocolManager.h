#pragma once
#include "stdafx.h"
#include "Common.h"
#include "StringManager.h"
#include "MistControlInfo.h"
#include <vector>

class IATReceiver
{
public:
	virtual void OnATRecvErrorMsg(const CString& strErrMsg)=0;
	virtual void OnATRecvMistControlInfo(const MistControlInfo& mistControlInfo)=0;
	virtual void OnATRecvBufferMsgExist()=0;
	virtual void OnATRecvCheckBufferMsgStillExist()=0;
};

#define	WM_COMM_READ	(WM_USER+1)

enum msgSend
{
	/*
	AT_START_TIMER,
	AT_RECV_BUFFER_MSG_EXIST,
	AT_CHECK_RECV_BUFFER_MSG_STILL_EXIST,
	AT_RECV_BUFFER_MSG_EMPTY,
	AT_ERROR_WRONG_CONTROLLER_MESSAGE_FORMAT,
	AT_ERROR_WRONG_CDMA_PHONE_NUMBER,
	AT_ERROR_DISCONNECT_TO_CDMA,
	AT_ERROR_TIME_EXPIRED,
	AT_ERROR_ETC
	*/
};

enum ControllerMsgParseResult
{
	SUCCESS,
	RECV_DATA_FROM_114,
	WRONG_DATA_FORMAT
};


/**
	안개제어프로그램 프로토콜 정리
	<송신>
	--컨트롤 모드, 램프상태 수정--
	[CM0] : 수동, 램프Off 
	[CM1] : 수동, 램프On
	[CA0] : 자동, 램프Off
	[CA1] : 자동, 램프On

	--임계거리 수정-- 
	[CRXXXXX] : XXXXX로 임계거리 수정

	--현재 상태정보 요청--
	[CQ] : 현재 상태정보 요청

	<수신>
	--컨트롤러 메시지--
	[R00500,S1:04000,S2:00000,CA1,DX0] :
	- R00500 = 임계거리 500m
	- S1:04000 = 가시거리1 4000m
	- S2:00000 = 가시거리2 0000m(사용하지 않음)
	- CA0 제어모드 : Auto, 램프생태 : Off
	  CA1 제어모드 : Auto, 램프상태 : On
	  CM0 제어모드 : Manual, 램프상태 : Off
	  CM1 제어모드 : Manual, 램프상태 : On
	- DX0 주야간 자동모드(사용하지 않음)

	CMDA 프로토콜. 
	[CR] = "\r", [LF] = "\n"

	**메시지 송신 포맷**
	-- AT$SMSMO=<call number>,<call back>,<T1>,<meesage encode>,<reply>,<priority>,<data>[CR] --
	<call number> : 메시지를 받을 상대방 전화번호. 안개제어 Controller와 연결된  CDMA 전화번호. 
	<call back> : 응답받을 전화번호. PC와 연결된 CDMA 전화번호
	<T1> : Teleservice ID. "4098"으로 고정.
	<message encode> : 메시지 인코드. "16"으로 고정
	<reply> : 사용하지않음. NULL로 비워둔다.
	<priority> : 사용하지 않음. NULL로 비워둔다.
	<data> : 전송할 메시지. 2Digit Hex Code 형태로 전송한다. "abc"를 전송하려면 "616263"으로 치환해야한다.

	<송신 완료시 받을 Notification>

	ex) AT$SMSMO=01099084212,01062540754,4098,16,,,616263 -> "01099084212" CDMA번호로 "abc" 메시지를 보낸다. "01062540754" CMDA번호로 <RESULT> 값을 받는다.
	
*/

class CATProtocolManager
{
private:
	int m_nPortNum;
	int m_nBaudRate;
	bool m_bIsRecv008Notification;
	bool m_bIsRecvBufferMsgExist;
	CString m_strSaveBuffer;
	CString m_strRecvNotParsedControllerMsg;
	MistControlInfo m_controlInfo;
	IATReceiver* m_pATReceiver;
public:
	const static LPCTSTR m_strCmdaOk;
	const static LPCTSTR m_strCmdaError;
	const static LPCTSTR m_strCmda006;
	const static LPCTSTR m_strCmda007_0;
	const static LPCTSTR m_strCmda007_1;
	const static LPCTSTR m_strCmda007_2;
	const static LPCTSTR m_strCmda007_3;
	const static LPCTSTR m_strCmda008_0;

	const static LPCTSTR AT_ERROR_WRONG_CONTROLLER_MESSAGE_FORMAT;
	const static LPCTSTR AT_ERROR_WRONG_CDMA_PHONE_NUMBER;
	const static LPCTSTR AT_ERROR_DISCONNECT_TO_CDMA;
	const static LPCTSTR AT_ERROR_TIME_EXPIRED;
	const static LPCTSTR AT_ERROR_ETC;

	CATProtocolManager(IATReceiver* pATReceiver);
public:
	void SendRecvCDMAData(const CString& strCDMAData);
private:
	bool IsSendMessageFinish();
	void CheckRecv008Notification();
	bool IsRecv008Notification();
	void RemoveCdmaNotificationMessage(CString strCdmaNotification);
	void FilterWriteCDMAData();
	bool IsExistWriteCDMAData();
	void CheckIsExistRecvBuffer();
	bool IsRecvBufferMsgExist();
	bool IsRecvBufferMsgNotExist();
	CString RemoveDelimeterAndExtractControllerMsg();
	int ParseControllerMsg(CString strSmsmtData);
	int ParseControllerDataMsg(CString strControllerData);
	void RemoveCdmaResultMessage(CString strCdmaResult);
};

