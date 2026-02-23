#include "stdafx.h"
#include "EthernetProtocolManager.h"

/************************************************************************/
/*					 Packet                                                                     */
/************************************************************************/

Packet::Packet() : 
	m_nCurPos(0)
{
}

void Packet::AddByte(BYTE aByte)
{
	m_packet[m_nCurPos++]=aByte;
}

void Packet::Clear()
{
	m_nCurPos=0;
}

int Packet::GetSize() const
{
	return m_nCurPos;
}

const char* Packet::GetBuffer() const
{
	return (char*)m_packet;
}

std::string Packet::GetString() const
{
	std::string strPacket((char*)m_packet,m_nCurPos);
	return strPacket;
}

/************************************************************************/
/*             CEthernetProtocolManager						                                                         */
/************************************************************************/
MistControlInfo CEthernetProtocolManager::Parse(const Packet& packet)
{
	MistControlInfo mistInfo;
	std::string packetString = packet.GetString();
	CTime curTime=CTime::GetCurrentTime();

	mistInfo.SetCriticalDistance(atoi(std::string(packetString.c_str()+2, 5).c_str()));		//[R"05000"]
	mistInfo.SetVisibleDistance1(atoi(std::string(packetString.c_str()+10, 5).c_str()));		//S:"02000" 
	mistInfo.SetAuto(packetString.at(17)=='A' ? true : false);						//C"A"5
	mistInfo.SetLampBrightness(packetString.at(18)-'0');														//CA"5"
	mistInfo.SetLampBlink((LampBlink)(packetString.at(22)-'0'));										//DX"0"
	mistInfo.SetYear(curTime.GetYear());
	mistInfo.SetMonth(curTime.GetMonth());
	mistInfo.SetDay(curTime.GetDay());
	mistInfo.SetHour(curTime.GetHour());		
	mistInfo.SetMinute(curTime.GetMinute());
	mistInfo.SetSecond(curTime.GetSecond());

	/*
	TRACE(_T("%d\n"), mistInfo.nCriticalDistance);
	TRACE(_T("%d\n"), mistInfo.nVisibleDistance);
	TRACE(_T("%d\n"), mistInfo.bIsAutoControlMode);
	TRACE(_T("%d\n"), mistInfo.nLampBright);
	TRACE(_T("%d\n"), mistInfo.nYear);
	TRACE(_T("%d\n"), mistInfo.nMonth);
	TRACE(_T("%d\n"), mistInfo.nDay);
	TRACE(_T("%d\n"), mistInfo.nHour);
	TRACE(_T("%d\n"), mistInfo.nMinute);
	TRACE(_T("%d\n"), mistInfo.nSecond);
	*/
	return mistInfo;
}