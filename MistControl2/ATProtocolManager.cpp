#include "StdAfx.h"
#include "ATProtocolManager.h"

const LPCTSTR CATProtocolManager::m_strCmdaOk=_T("\r\nOK\r\n");
const LPCTSTR CATProtocolManager::m_strCmdaError=_T("\r\nERROR\r\n");
const LPCTSTR CATProtocolManager::m_strCmda006=_T("$006\r\n");
const LPCTSTR CATProtocolManager::m_strCmda007_0=_T("$007:0\r\n");
const LPCTSTR CATProtocolManager::m_strCmda007_1=_T("$007:1\r\n");
const LPCTSTR CATProtocolManager::m_strCmda007_2=_T("$007:2\r\n");
const LPCTSTR CATProtocolManager::m_strCmda007_3=_T("$007:3\r\n");
const LPCTSTR CATProtocolManager::m_strCmda008_0=_T("$008:0\r\n");

const LPCTSTR CATProtocolManager::AT_ERROR_WRONG_CONTROLLER_MESSAGE_FORMAT=_T("Controller Message Format ERROR");
const LPCTSTR CATProtocolManager::AT_ERROR_WRONG_CDMA_PHONE_NUMBER=_T("Send to Wrong Phone Number ERROR");
const LPCTSTR CATProtocolManager::AT_ERROR_DISCONNECT_TO_CDMA=_T("Disconnect to CDMA ERROR");
const LPCTSTR CATProtocolManager::AT_ERROR_TIME_EXPIRED=_T("ERROR Tranmit Time Expired");
const LPCTSTR CATProtocolManager::AT_ERROR_ETC=_T("ERROR 007:0~007:2");

CATProtocolManager::CATProtocolManager(IATReceiver* pATReceiver) :
	m_nPortNum(-1),
	m_nBaudRate(-1),
	m_bIsRecv008Notification(false),
	m_bIsRecvBufferMsgExist(false),
	m_pATReceiver(pATReceiver)
{
}



void CATProtocolManager::SendRecvCDMAData(const CString& strCDMAData)
{
	m_strSaveBuffer+=strCDMAData;
	TRACE("Recv = %s\n", m_strSaveBuffer);
	CheckRecv008Notification();
	if(m_bIsRecv008Notification)
	{
		FilterWriteCDMAData();
		CheckIsExistRecvBuffer();
	}
	else
	{
		FilterWriteCDMAData();
		if(IsSendMessageFinish())
			m_strSaveBuffer.Empty();
	}	
}

bool CATProtocolManager::IsSendMessageFinish()
{
	if(m_strSaveBuffer.Find(m_strCmda006) != -1)
	{
		return true;
	}
	else if((m_strSaveBuffer.Find(m_strCmda007_0) != -1) || 
		(m_strSaveBuffer.Find(m_strCmda007_1) != -1) ||
		(m_strSaveBuffer.Find(m_strCmda007_2) != -1))
	{
		m_pATReceiver->OnATRecvErrorMsg(AT_ERROR_ETC);
		return true;
	}
	else if(m_strSaveBuffer.Find(m_strCmda007_3) != -1)
	{
		m_pATReceiver->OnATRecvErrorMsg(AT_ERROR_WRONG_CDMA_PHONE_NUMBER);
		return true;
	}
	else
	{
		return false;
	}
}

void CATProtocolManager::CheckRecv008Notification()
{
	if(IsRecv008Notification()) {
		m_bIsRecv008Notification = true;
		RemoveCdmaNotificationMessage(m_strCmda008_0);
		m_pATReceiver->OnATRecvBufferMsgExist();
	}
}

bool CATProtocolManager::IsRecv008Notification()
{
	if(m_strSaveBuffer.Find(m_strCmda008_0) != -1)
		return true;
	else
		return false;
}

void CATProtocolManager::RemoveCdmaNotificationMessage(CString strCdmaNotification)
{
	size_t idx = m_strSaveBuffer.Find(strCdmaNotification);
	m_strSaveBuffer = m_strSaveBuffer.Mid((int)(idx + strCdmaNotification.GetLength()));
}

void CATProtocolManager::FilterWriteCDMAData()
{
	if(IsExistWriteCDMAData())
	{
		int nEndOfWriteCDMADataIndex = m_strSaveBuffer.Find("\r");
		m_strSaveBuffer = m_strSaveBuffer.Mid((int)(nEndOfWriteCDMADataIndex+1));
	}
}

//AT$로 시작하고 \r로 끝나는 문자열은 Write 문자열
bool CATProtocolManager::IsExistWriteCDMAData()
{
	if(m_strSaveBuffer.Find("AT$") !=-1 && m_strSaveBuffer.Find("\r") != -1)
		return true;
	else
		return false;
}

void CATProtocolManager::CheckIsExistRecvBuffer()
{
	TRACE(_T("Recv = %s\n"),m_strSaveBuffer);
	if(IsRecvBufferMsgExist())			//"OK\r\n" 메시지가 있으면 SMSMT를 재호출
	{
		m_strRecvNotParsedControllerMsg =  RemoveDelimeterAndExtractControllerMsg();
		RemoveCdmaResultMessage(m_strCmdaOk);
		m_pATReceiver->OnATRecvCheckBufferMsgStillExist();
		m_strSaveBuffer = _T("");
	}
	else if(IsRecvBufferMsgNotExist())		//"ERROR\r\n" 메시지가 있으면 SMSMT 호출 X
	{
		m_bIsRecv008Notification=false;
		
		int result = ParseControllerMsg(m_strRecvNotParsedControllerMsg);
		if(result==SUCCESS)
		{
			m_pATReceiver->OnATRecvMistControlInfo(m_controlInfo);
		}
		else if(result==RECV_DATA_FROM_114)
		{
			m_pATReceiver->OnATRecvErrorMsg(AT_ERROR_WRONG_CDMA_PHONE_NUMBER);
		}
		else if(result==WRONG_DATA_FORMAT)
		{
			m_pATReceiver->OnATRecvErrorMsg(AT_ERROR_WRONG_CONTROLLER_MESSAGE_FORMAT);
		}
		RemoveCdmaResultMessage(m_strCmdaError);
		m_strSaveBuffer = _T("");
	}
} 

bool CATProtocolManager::IsRecvBufferMsgExist()
{
	if(m_strSaveBuffer.Find(m_strCmdaOk) != -1)
		return true;
	else
		return false;
}


bool CATProtocolManager::IsRecvBufferMsgNotExist()
{
	if(m_strSaveBuffer.Find(m_strCmdaError) != -1)
		return true;
	else
		return false;
}

CString CATProtocolManager::RemoveDelimeterAndExtractControllerMsg()
{
	CString strDelimeterRemovedSmsmtMessage;
	int nStartIdx, nEndIdx;

	nStartIdx = m_strSaveBuffer.Find("\r\n", 0) + 2;
	nEndIdx = m_strSaveBuffer.Find("\r\n", 3) - 1;
	strDelimeterRemovedSmsmtMessage = m_strSaveBuffer.Mid(nStartIdx, nEndIdx);
	return strDelimeterRemovedSmsmtMessage;
}

int CATProtocolManager::ParseControllerMsg(CString strSmsmtData)
{
	CStringManager stringManager;
	std::vector<CString> splitedSmsmtDataVector = stringManager.GetSpilt(strSmsmtData,",");

	m_controlInfo.SetFormattedTimeString(splitedSmsmtDataVector[0]);	//송신 시간 데이터
	if(splitedSmsmtDataVector[1]==_T("114"))	//수신번호
	{
		return RECV_DATA_FROM_114;
	}
	return ParseControllerDataMsg(HexToAscii(splitedSmsmtDataVector[5])); //안개 Controller가 송신한 데이터
}

/**
	@detail 안개제어 컨트롤러에서 송신한 데이터를 Parse한다. 송신메시지 포맷은 다음과 같다.
	ex) [R00500,S:04000,CA1,DX0]
	- R00500 = 임계거리 500m
	- S:04000 = 가시거리1 4000m
	- CA1 = 제어모드, 램프상태. 
	 CA0 제어모드 : Auto, 램프생태 : Off
	 CA1 제어모드 : Auto, 램프상태 : On
	 CM0 제어모드 : Manual, 램프상태 : Off
	 CM1 제어모드 : Manual, 램프상태 : On
	- DX0 주야간 자동모드(사용하지 않음)
*/

int CATProtocolManager::ParseControllerDataMsg(CString strControllerData)
{
	TRACE(_T("%s\n"),strControllerData);
	if(strControllerData.Left(1) != "[" || strControllerData.Right(1) != "]"){
		return WRONG_DATA_FORMAT;
	}

	if(IsDigitString(strControllerData.Mid(2,5))){
		m_controlInfo.SetCriticalDistance(_ttoi(strControllerData.Mid(2,5)));		//임계거리
	}else{
		return WRONG_DATA_FORMAT;
	}
	
	if(IsDigitString(strControllerData.Mid(10,5))){
		m_controlInfo.SetVisibleDistance1(_ttoi(strControllerData.Mid(10,5)));		//가시거리1
	}else{
		return WRONG_DATA_FORMAT;
	}
	//m_controlInfo.SetVisibleDistance2(_ttoi(strControllerData.Mid(20,5)));		//가시거리2
		
	if(strControllerData.Mid(17,1)==_T("A")){	//제어모드
		m_controlInfo.SetAuto(true);
	}else if(strControllerData.Mid(17,1)==_T("M")){
		m_controlInfo.SetAuto(false);
	}else{
		return WRONG_DATA_FORMAT;
	}

	if(IsNumber(strControllerData.Mid(18,1).GetAt(0))) {
		m_controlInfo.SetLampBrightness(_ttoi(strControllerData.Mid(18,1)));
	} else{
		return WRONG_DATA_FORMAT;
	}
	if(strControllerData.Mid(21,1)==_T("A"))	//주야간 자동모드
		m_controlInfo.SetAutoDayAndNight(true);
	else if(strControllerData.Mid(21,1)==_T("X")){
		m_controlInfo.SetAutoDayAndNight(false);
	}else{
		return WRONG_DATA_FORMAT;
	}

	return SUCCESS;
}

void CATProtocolManager::RemoveCdmaResultMessage(CString strCdmaResult)
{
	size_t idx = m_strSaveBuffer.Find(strCdmaResult);
	m_strSaveBuffer = m_strSaveBuffer.Mid((int)(idx + strlen(strCdmaResult)));
	TRACE(_T("RemoveCdmaResultMessage = %s\n"), m_strSaveBuffer);
}