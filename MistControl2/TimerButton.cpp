#include "StdAfx.h"
#include "TimerButton.h"



BEGIN_MESSAGE_MAP(CTimerButton, CButton)
	ON_WM_TIMER()
END_MESSAGE_MAP()

CTimerButton::CTimerButton(ITimerButtonReceiver* pReceiver) :
	m_pReceiver(pReceiver),
	m_bIsTimerRunning(false)
{}
void CTimerButton::StartTimer(int nExpiredMinute)
{
	if(!m_bIsTimerRunning)
	{
		m_bIsTimerRunning = true;
		m_nExpiredMinute = nExpiredMinute;
		m_nTimerHour = m_nExpiredMinute / 60;
		m_nTimerMinite = m_nExpiredMinute % 60;
		m_nTimerSecond=0;
		CString strTimerFormat;
		strTimerFormat.Format("수신중.. %02d:%02d:%02d", m_nTimerHour, m_nTimerMinite, m_nTimerSecond);
		this->SetWindowText(strTimerFormat);
		this->SetTimer(ID_TIMER_BUTTON, 1000, NULL);
	}
}

void CTimerButton::StopTimer()
{
	m_nTimerSecond=0;
	m_nTimerMinite=0;
	m_nTimerHour=0;
	m_bIsTimerRunning = false;
	this->SetWindowText(_T("수신시작"));
	this->KillTimer(ID_TIMER_BUTTON);
}

void CTimerButton::OnTimer(UINT_PTR nIDEvent)
{
	CString strTimerFormat;
	switch(nIDEvent)
	{
	case ID_TIMER_BUTTON:
		m_nTimerSecond--;
		if(m_nTimerSecond<0)
		{
			m_nTimerSecond = 59;
			m_nTimerMinite--;
			if(m_nTimerMinite<0)
			{
				m_nTimerMinite=59;
				m_nTimerHour--;
				if(m_nTimerHour<0)
				{
					m_nTimerHour = m_nExpiredMinute / 60;
					m_nTimerMinite = m_nExpiredMinute % 60;
					m_nTimerSecond=0;
					m_pReceiver->OnTimerButtonExpired();
					return;
				}
			}
		}
		strTimerFormat.Format(_T("수신중.. %02d:%02d:%02d"), m_nTimerHour, m_nTimerMinite, m_nTimerSecond);
		this->SetWindowText(strTimerFormat);
		break;
	default:
		break;
	}
	CButton::OnTimer(nIDEvent);
}

bool CTimerButton::IsTimerRunning()
{
	return m_bIsTimerRunning;
}