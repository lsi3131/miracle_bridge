#include "stdafx.h"
#include "CDMAMistControlModel.h"

const int CDMAMistControlModel::SEND_EXPIRED_SECOND=60;

CDMAMistControlModel::CDMAMistControlModel(IView* pView) :
	MistControlModel(pView),
	m_atProtocolManager(this),
	m_secondTimer(this)
{
	m_pConnector = new CDMAConnector(this);
}
CDMAMistControlModel::~CDMAMistControlModel()
{
	delete m_pConnector;
}

//IReceiver 인터페이스 구현
//Connector로부터 데이터를 Recv받았을 시 호출
void CDMAMistControlModel::OnRecvData(BYTE *pData, int nLength)
{
	CString strData((char*)pData, nLength);
	m_atProtocolManager.SendRecvCDMAData(strData);
}

//Connector로부터 연결이 정상적으로 되었을시 호출
void CDMAMistControlModel::OnConnect(bool bSuccess)
{
	m_pView->OnConnectSuccess(bSuccess);
}

void CDMAMistControlModel::OnClose()
{

}
//MistControlModel 인터페이스 구현
void CDMAMistControlModel::SetCriticalDistance(int nDistance)
{
	m_pView->OnUpdateSendStatus(CSetupButton::TRANSMIT);
	SendTimerStart();
	char buffer[16]="";
	sprintf_s(buffer,"[CR%05d]",nDistance);
	SendSmsmo(buffer, (int)strlen(buffer));
}
void CDMAMistControlModel::SetControlModeAndLampBright(bool bAuto, int nBright)
{
	m_pView->OnUpdateSendStatus(CSetupButton::TRANSMIT);
	SendTimerStart();
	char buffer[16]="";
	sprintf_s(buffer,"[C%c%d]",bAuto==true ? 'A' : 'M', nBright);
	SendSmsmo(buffer, (int)strlen(buffer));	
}

void CDMAMistControlModel::RequestMistControlInfo()
{
	m_pView->OnUpdateSendStatus(CSetupButton::TRANSMIT);
	SendTimerStart();
	char buffer[16]="[CQ]";
	SendSmsmo(buffer, (int)strlen(buffer));
}

void CDMAMistControlModel::SetLampBlink(LampBlink lampBlink)
{
	char buffer[16]="";
	if(lampBlink==BLINK_BASE){
		sprintf_s(buffer,"[DX%d]",3);
	}else if(lampBlink==BLINK_TOTAL){
		sprintf_s(buffer,"[DX%d]",2);
	}else if(lampBlink==BLINK_SEQ){
		sprintf_s(buffer,"[DX%d]",1);
	}

	SendSmsmo(buffer, (int)strlen(buffer));
}

//IATReceiver 인터페이스 구현
void CDMAMistControlModel::OnATRecvErrorMsg(const CString& strErrMsg)
{
	CSaveFileManager::SaveErrorToDataFile(strErrMsg);
	CSaveFileManager::SaveErrorToLogFile(strErrMsg);
	m_pView->OnUpdateErrorMsg(strErrMsg);
	m_pView->OnUpdateSendStatus(CSetupButton::ERROR_TO_TRANSMIT);
	m_pView->OnShowSendTimer(false);
	m_secondTimer.StopTimer();
}

void CDMAMistControlModel::OnATRecvMistControlInfo(const MistControlInfo& mistControlInfo)
{
	CSaveFileManager::SaveDataFile(mistControlInfo);
	CSaveFileManager::SaveLogFile(mistControlInfo);
	m_pView->OnUpdateScreen(mistControlInfo, mistControlInfo.GetDay() != m_nCurDay);		//현재 날짜가 변하였는지 체크
	m_nCurDay = mistControlInfo.GetDay();
	m_pView->OnUpdateSendStatus(CSetupButton::SETUP);
	m_pView->OnShowSendTimer(false);
	m_secondTimer.StopTimer();
}

void CDMAMistControlModel::OnATRecvBufferMsgExist()
{
	SendSmsmt();
}


void CDMAMistControlModel::OnATRecvCheckBufferMsgStillExist()
{
	SendSmsmt();
}

void CDMAMistControlModel::OnTimerExpired()
{
	m_pView->OnShowSendTimer(false);
	m_pView->OnUpdateErrorMsg(_T("Send Timer Expired"));
}

void CDMAMistControlModel::OnTimerRemainTimer(int nSecond)
{
	m_pView->OnUpdateSendTimerSecond(nSecond);
}

void CDMAMistControlModel::SendSmsmo(char *pBuff, DWORD nToRead)
{
	CString strSendData(pBuff, nToRead);
	CString strSendFormatData;
	strSendFormatData.Format(_T("AT$SMSMO=%s,%s,4098,16,,,%s\r"), 
		CurrentInitFileInfo::Get().GetControllerPhoneNum(), 
		CurrentInitFileInfo::Get().GetPCPhoneNum(),
		AsciiToHex(strSendData));

	char* pSendBuff = (LPSTR)(LPCTSTR)strSendFormatData;

	//TRACE(_T("%s\n"), pSendBuff);
	m_pConnector->Send((BYTE*)pSendBuff, strSendFormatData.GetLength());
}

void CDMAMistControlModel::SendSmsmt()
{
	CString strSendFormatData=_T("AT$SMSMT=1?\r");
	char* pSendBuff = (LPSTR)(LPCTSTR)strSendFormatData;
	//TRACE(_T("%s\n"), pSendBuff);

	m_pConnector->Send((BYTE*)pSendBuff, strSendFormatData.GetLength());
}

void CDMAMistControlModel::SendTimerStart()
{
	//1분(60초) 동안 시작한다.
	m_pView->OnShowSendTimer(true);
	m_secondTimer.StartTimer(SEND_EXPIRED_SECOND);
}
