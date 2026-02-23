#pragma once
#include "EthernetConnector.h"
#include "EthernetProtocolManager.h"
#include "SaveFileManager.h"
#include "MistControlInfo.h"
#include "SecondTimer.h"
#include "SetupButton.h"

class IView
{
public:
	virtual void OnUpdateScreen(MistControlInfo mistControlInfo,bool bIsDateChange)=0;
	virtual void OnUpdateErrorMsg(const CString& strErrMsg)=0;
	virtual void OnUpdateTodaySaveData(const std::vector<MistControlInfo>& mistControlInfos)=0;
	virtual void OnUpdateSendTimerSecond(int nSecond)=0;
	virtual void OnUpdateSendStatus(CSetupButton::ButtonCondition buttonCondition)=0;
	virtual void OnConnectSuccess(bool bSuccess)=0;
	virtual void OnShowSendTimer(bool bShow)=0;
	virtual void OnClose()=0;
};

class MistControlModel
{
protected:
	Packet m_packet;
	IView* m_pView;
	IConnector* m_pConnector;
	int m_nCurDay;
public:
	MistControlModel(IView* pView);
	virtual ~MistControlModel();

	//Ethernet 통신 
	bool Connect(ConnectInfo connectInfo);
	//오늘 저장된 데이터 Load
	void LoadTodaySaveData();


	//임계거리 설정
	virtual void SetCriticalDistance(int nDistance)=0;

	//컨트롤 모드, 램프밝기 설정. 밝기=1~9
	virtual void SetControlModeAndLampBright(bool bAuto, int nBright)=0;

	//램프점등 설정
	virtual void SetLampBlink(LampBlink lampBlink)=0;

	//현재 상태 요청
	virtual void RequestMistControlInfo()=0;
};

