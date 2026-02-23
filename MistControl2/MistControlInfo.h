/**
	데이터를 CDMA에 전송하기위한 메시지 객체
*/

#pragma once

enum LampBlink{
	BLINK_BASE=3,
	BLINK_TOTAL=2,
	BLINK_SEQ=1
};

class MistControlInfo
{
private:
	int m_nYear;
	int m_nMonth;
	int m_nDay;
	int m_nHour;
	int m_nMinute;
	int m_nSecond;
	int m_nCriticalDistance;
	int m_nVisibleDistance1;
	int m_nVisibleDistance2;
	bool m_bIsAuto;
	int m_nLampBrightness;
	bool m_bIsAutoDayAndNight;
	bool m_bIsError;
	CString m_strErrorMsg;
	LampBlink m_lampBlink;
public:
	MistControlInfo();

	int GetYear() const;
	int GetMonth() const;
	int GetDay() const;
	int GetHour() const;
	int GetMinute() const;
	int GetSecond() const;
	int GetCritialDistance() const;
	int GetVisibleDistance1() const;
	int GetVisibleDistance2() const;
	bool IsAuto() const;
	int GetLampBrightness() const;
	bool IsAutoDayAndNight() const;
	bool IsError() const;
	CString GetErrorMsg() const;
	LampBlink GetLampBlink() const;

	void SetYear(int nYear);
	void SetMonth(int nMonth);
	void SetDay(int nDay);
	void SetHour(int nHour);
	void SetMinute(int nMinute);
	void SetSecond(int nSecond);
	void SetCriticalDistance(int nCriticalDistance);
	void SetVisibleDistance1(int nVisibleDistance1);
	void SetVisibleDistance2(int nVisibleDistance2);
	void SetAuto(bool bAuto);
	void SetLampBrightness(int nBrightness);
	void SetAutoDayAndNight(bool bDay);
	void SetLampBlink(LampBlink lampBlink);

	void SetFormattedTimeString(const CString& nFormattedTime);
	void SetErrorMsg(const CString& nErrorMsg);
	CString GetFormattedTimeString() const;
};