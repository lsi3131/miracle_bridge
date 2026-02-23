#include "stdafx.h"
#include "SecondTimer.h"
#include "MainViewPtr.h"

BEGIN_MESSAGE_MAP(SecondTimer, CWnd)
	ON_WM_TIMER()
END_MESSAGE_MAP()

SecondTimer::SecondTimer(IModelTimerReceiver* pReceiver) :
	m_pReceiver(pReceiver),
	m_bTimerOn(false),
	m_bCreate(false),
	m_nCurSecond(0)
{
	
}

void SecondTimer::Init()
{
	if(!m_bCreate){
		m_bCreate=true;
		if(!this->Create(NULL,_T(""), WS_CHILD , CRect(1,1,10,10), CMainViewPtr::Get(),0)){
			ASSERT(FALSE);
		}
	}
}
 
void SecondTimer::StartTimer(int nSecond)
{
	Init();
	if(!m_bTimerOn){
		m_bTimerOn=true;
	}else{
		StopTimer();
	}
	m_nCurSecond = nSecond;
	//TRACE(_T("%d\n"),CMainViewPtr::Get());
	this->SetTimer((UINT_PTR)ID_TIMER, 1000, NULL);
}
void SecondTimer::StopTimer()
{
	Init();
	KillTimer(ID_TIMER);
}

bool SecondTimer::IsTimerOn()
{
	Init();
	return m_bTimerOn;
}

void SecondTimer::OnTimer(UINT_PTR nIDEvent)
{
	m_nCurSecond--;
	if(m_nCurSecond < 0){
		//AfxMessageBox(_T("OnTimer"));
		KillTimer(ID_TIMER);
		m_pReceiver->OnTimerExpired();
		m_bTimerOn = false;
	}else{
		m_pReceiver->OnTimerRemainTimer(m_nCurSecond);
	}
}