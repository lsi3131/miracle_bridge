#pragma once
#include "MistControl2Model.h"
#include "CDMAConnector.h"
#include "ATProtocolManager.h"
#include "IniFileManager.h"

class CDMAMistControlModel : public MistControlModel, public IReceiver, public IATReceiver, public IModelTimerReceiver
{
private:
	static const int SEND_EXPIRED_SECOND;
private:
	CATProtocolManager m_atProtocolManager;
	SecondTimer m_secondTimer;
public:
	CDMAMistControlModel(IView* pView);
	virtual ~CDMAMistControlModel();

	//MistControlModel 인터페이스 구현
	virtual void SetCriticalDistance(int nDistance);
	virtual void SetControlModeAndLampBright(bool bAuto, int nBright);
	virtual void SetLampBlink(LampBlink lampBlink);
	virtual void RequestMistControlInfo();

	//IReceiver 인터페이스 구현
	virtual void OnRecvData(BYTE *pData, int nLength);		//Connector로부터 데이터를 Recv받았을 시 호출
	virtual void OnConnect(bool bSuccess);						//Connector로부터 연결이 정상적으로 되었을시 호출
	virtual void OnClose();

	//IATReceiver 인터페이스 구현
	virtual void OnATRecvErrorMsg(const CString& strErrMsg);
	virtual void OnATRecvMistControlInfo(const MistControlInfo& mistControlInfo);
	virtual void OnATRecvBufferMsgExist();
	virtual void OnATRecvCheckBufferMsgStillExist();
	
	//IModelTimerReceiver
	virtual void OnTimerExpired();
	virtual void OnTimerRemainTimer(int nSecond);
private:
	void SendSmsmo(char *pBuff, DWORD nToRead);
	void SendSmsmt();
	void SendTimerStart();
};