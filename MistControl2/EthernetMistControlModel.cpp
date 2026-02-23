#include "stdafx.h"
#include "EthernetMistControlModel.h"

CEthernetMistControlModel::CEthernetMistControlModel(IView* pView) :
	MistControlModel(pView)
{
	m_pConnector = new EthernetConnector(this);
}
CEthernetMistControlModel::~CEthernetMistControlModel()
{
	delete m_pConnector;
}

//임계거리 설정
void CEthernetMistControlModel::SetCriticalDistance(int nDistance)
{
	char buffer[16]="";
	sprintf_s(buffer,"[CR%05d]",nDistance);
	m_pConnector->Send((BYTE*)buffer,(int)strlen(buffer));
}

//컨트롤 모드, 램프밝기 설정. 밝기=1~9
void CEthernetMistControlModel::SetControlModeAndLampBright(bool bAuto, int nBright)
{
	char buffer[16]="";
	sprintf_s(buffer,"[C%c%d]",bAuto==true ? 'A' : 'M', nBright);
	TRACE("%s\n",buffer);
	m_pConnector->Send((BYTE*)buffer,(int)strlen(buffer));
}

//램프점등 설정
void CEthernetMistControlModel::SetLampBlink(LampBlink lampBlink)
{
	char buffer[16]="";
	if(lampBlink==BLINK_BASE){
		sprintf_s(buffer,"[DX%d]",3);
	}else if(lampBlink==BLINK_TOTAL){
		sprintf_s(buffer,"[DX%d]",2);
	}else if(lampBlink==BLINK_SEQ){
		sprintf_s(buffer,"[DX%d]",1);
	}

	TRACE("%s\n",buffer);
	m_pConnector->Send((BYTE*)buffer,(int)strlen(buffer));
}

//현재 상태 요청
void CEthernetMistControlModel::RequestMistControlInfo()
{
	char buffer[16]="[CQ]";
	m_pConnector->Send((BYTE*)buffer,(int)strlen(buffer));
}

/**
	소켓으로부터 데이터를 수신했을시
*/
void CEthernetMistControlModel::OnRecvData(BYTE *pData, int nLength)
{
	MistControlInfo mistControlInfo;
	for(int i=0; i<nLength; i++){
		m_packet.AddByte(*(pData+i));
		if(m_packet.GetSize()==Packet::PACKET_LENGTH){
			mistControlInfo = CEthernetProtocolManager::Parse(m_packet);
			//mistControlInfo.nHour=m_nHour++;		//디버깅용.
			CSaveFileManager::SaveDataFile(mistControlInfo);		//파일 저장
			CSaveFileManager::SaveLogFile(mistControlInfo);
			
			if(m_pView!=nullptr){
				m_pView->OnUpdateScreen(mistControlInfo, mistControlInfo.GetDay() != m_nCurDay);		//현재 날짜가 변하였는지 체크
				m_nCurDay = mistControlInfo.GetDay();
			}
			
			m_packet.Clear();
		}
	}
}

/**
	소켓의 연결상태 확인
*/
void CEthernetMistControlModel::OnConnect(bool bSuccess)
{
	if(m_pView!=nullptr){
		m_pView->OnConnectSuccess(bSuccess);
	}
}

/**
	소켓의 연결상태 확인
*/
void CEthernetMistControlModel::OnClose()
{
	if(m_pView!=nullptr){
		m_pView->OnClose();
	}
}
