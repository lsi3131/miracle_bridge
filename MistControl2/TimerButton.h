#pragma once
#include "afxwin.h"

class ITimerButtonReceiver
{
public:
	virtual void OnTimerButtonExpired()=0;
};

class CTimerButton : public CButton
{
private:
	ITimerButtonReceiver* m_pReceiver;
	int m_nExpiredMinute;
	int m_nTimerSecond;
	int m_nTimerMinite;
	int m_nTimerHour;
	bool m_bIsTimerRunning;
public:
	enum {
		ID_TIMER_BUTTON=10000
	};
	CTimerButton(ITimerButtonReceiver* pReceiver);
	void StartTimer(int nSecond);
	void StopTimer();
	bool IsTimerRunning();
	DECLARE_MESSAGE_MAP()
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};

