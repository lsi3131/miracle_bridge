#include "stdafx.h"
#include "MistControl2Model.h"

/************************************************************************/
/* CMistControl2Model                                                                     */
/************************************************************************/
MistControlModel::MistControlModel(IView* pView) :
	m_pView(pView)
{

}

MistControlModel::~MistControlModel()
{

}

//void MistControlModel::AttachView(IView* pView)
//{
//	m_pView = pView;
//}
//Ethernet 통신 
bool MistControlModel::Connect(ConnectInfo connectInfo)
{
	return m_pConnector->Connect(connectInfo);
}

//오늘 저장된 데이터 Load
void MistControlModel::LoadTodaySaveData()
{
	ASSERT(m_pView);
	CTime curTime = CTime::GetCurrentTime();
	CString strCurTime;
	strCurTime.Format("%04d%02d%02d",curTime.GetYear(),curTime.GetMonth(),curTime.GetDay());
	m_nCurDay = curTime.GetDay();		//현재 날짜 설정

	m_pView->OnUpdateTodaySaveData(CSaveFileManager::LoadDataFile(strCurTime));	
}
