#pragma once

class IModelTimerReceiver
{
public:
	virtual void OnTimerExpired()=0;
	virtual void OnTimerRemainTimer(int nSecond)=0;
};

class SecondTimer : public CWnd
{
private:
	enum {
		ID_TIMER=10000
	};
private:
	IModelTimerReceiver* m_pReceiver;
	bool m_bTimerOn;
	bool m_bCreate;
	int m_nCurSecond;
	
public:
	SecondTimer(IModelTimerReceiver* pReceiver);
	void Init();
	void StartTimer(int nSecond);
	void StopTimer();
	bool IsTimerOn();

	DECLARE_MESSAGE_MAP()
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};