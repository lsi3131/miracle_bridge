#include "stdafx.h"
#include "Connector.h"

/************************************************************************/
/* IConnector                                                                     */
/************************************************************************/
ConnectInfo::ConnectInfo(const CString& strIP, UINT nPort, UINT nComport,UINT nBaudRate) :
	m_strIP(strIP),
	m_nPort(nPort),
	m_nComPort(nComport),
	m_nBaudRate(nBaudRate)
{

}

ConnectInfo::ConnectInfo(const CString& strIP, UINT nPort) :
	m_strIP(strIP),
	m_nPort(nPort),
	m_nComPort(0),
	m_nBaudRate(0)
{
}
ConnectInfo::ConnectInfo(UINT nComport,UINT nBaudRate) :
	m_strIP(_T("")),
	m_nPort(-1),
	m_nComPort(nComport),
	m_nBaudRate(nBaudRate)
{
}

CString ConnectInfo::GetIP() const
{
	return m_strIP;
}
UINT ConnectInfo::GetPort() const
{
	return m_nPort;
}

UINT ConnectInfo::GetComPort() const
{
	return m_nComPort;
}

CString ConnectInfo::GetComPortStr() const
{
	CString strComPort;
	strComPort.Format(_T("COM%d"), m_nComPort);
	return strComPort;
}

UINT ConnectInfo::GetBaudrate() const
{
	return m_nBaudRate;
}

void ConnectInfo::SetIP(const CString& strIP)
{
	m_strIP = strIP;
}
void ConnectInfo::SetPort(UINT nPort)
{
	m_nPort = nPort;
}
void ConnectInfo::SetComPort(UINT nComPort)
{
	m_nComPort = nComPort;
}
void ConnectInfo::SetBaudrate(UINT nBaudRate)
{
	m_nBaudRate = nBaudRate;
}