#include "stdafx.h"
#include "MistControlInfo.h"

MistControlInfo::MistControlInfo() :
	m_bIsAuto(false),
	m_nLampBrightness(0),
	m_bIsAutoDayAndNight(false),
	m_bIsError(false),
	m_strErrorMsg(_T("")),
	m_lampBlink(BLINK_SEQ)
{
}

int MistControlInfo::GetYear() const { return m_nYear; }
int MistControlInfo::GetMonth() const { return m_nMonth; }
int MistControlInfo::GetDay() const { return m_nDay; }
int MistControlInfo::GetHour() const { return m_nHour; }
int MistControlInfo::GetMinute() const { return m_nMinute; }
int MistControlInfo::GetSecond() const { return m_nSecond; }
int MistControlInfo::GetCritialDistance() const { return m_nCriticalDistance; }
int MistControlInfo::GetVisibleDistance1() const { return m_nVisibleDistance1; }
int MistControlInfo::GetVisibleDistance2() const { return m_nVisibleDistance2; }
bool MistControlInfo::IsAuto() const { return m_bIsAuto; }
int MistControlInfo::GetLampBrightness() const { return m_nLampBrightness; }
bool MistControlInfo::IsAutoDayAndNight() const { return m_bIsAutoDayAndNight; }
bool MistControlInfo::IsError() const { return m_bIsError; }
CString MistControlInfo::GetErrorMsg() const { return m_strErrorMsg; }
LampBlink MistControlInfo::GetLampBlink() const { return m_lampBlink; }

void MistControlInfo::SetYear(int nYear) { m_nYear = nYear;}
void MistControlInfo::SetMonth(int nMonth) { m_nMonth = nMonth; }
void MistControlInfo::SetDay(int nDay) { m_nDay = nDay; }
void MistControlInfo::SetHour(int nHour) { m_nHour = nHour; }
void MistControlInfo::SetMinute(int nMinute) { m_nMinute = nMinute; }
void MistControlInfo::SetSecond(int nSecond) { m_nSecond = nSecond; }
void MistControlInfo::SetCriticalDistance(int nCriticalDistance) { m_nCriticalDistance = nCriticalDistance; }
void MistControlInfo::SetVisibleDistance1(int nVisibleDistance1) { m_nVisibleDistance1 = nVisibleDistance1; }
void MistControlInfo::SetVisibleDistance2(int nVisibleDistance2)  { m_nVisibleDistance2 = nVisibleDistance2; }
void MistControlInfo::SetAuto(bool bAuto) { m_bIsAuto = bAuto; }
void MistControlInfo::SetLampBrightness(int nBrightness) { m_nLampBrightness = nBrightness; }
void MistControlInfo::SetAutoDayAndNight(bool bDay) { m_bIsAutoDayAndNight = bDay; }
void MistControlInfo::SetLampBlink(LampBlink lampBlink) { m_lampBlink = lampBlink; }


void MistControlInfo::SetFormattedTimeString(const CString& strFormattedTime)
{
	m_nYear = _ttoi(strFormattedTime.Mid(0,4));
	m_nMonth = _ttoi(strFormattedTime.Mid(4,2));
	m_nDay = _ttoi(strFormattedTime.Mid(6,2));
	m_nHour = _ttoi(strFormattedTime.Mid(8,2));
	m_nMinute = _ttoi(strFormattedTime.Mid(10,2));
	m_nSecond = _ttoi(strFormattedTime.Mid(12,2));
}

void MistControlInfo::SetErrorMsg(const CString& strErrorMsg)
{
	m_bIsError=true;
	m_strErrorMsg = strErrorMsg;
}

CString MistControlInfo::GetFormattedTimeString() const
{
	CString strFormattedTime;
	strFormattedTime.Format(_T("%04d%02d%02d%02d%02d%02d"),m_nYear,m_nMonth,m_nDay,m_nHour,m_nMinute,m_nSecond);
	return strFormattedTime;
}