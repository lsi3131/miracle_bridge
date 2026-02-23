#pragma once
#include "MistControl2Model.h"

class CEthernetMistControlModel : public IReceiver, public MistControlModel
{
public:
	CEthernetMistControlModel(IView* pView);
	virtual ~CEthernetMistControlModel();

	//MistControlModel
	virtual void SetCriticalDistance(int nDistance);
	virtual void SetControlModeAndLampBright(bool bAuto, int nBright);
	virtual void SetLampBlink(LampBlink lampBlink);
	virtual void RequestMistControlInfo();

	//IReceiver 인터페이스 구현
	virtual void OnRecvData(BYTE *pData, int nLength);		//Connector로부터 데이터를 Recv받았을 시 호출
	virtual void OnConnect(bool bSuccess);						//Connector로부터 연결이 정상적으로 되었을시 호출
	virtual void OnClose();
};