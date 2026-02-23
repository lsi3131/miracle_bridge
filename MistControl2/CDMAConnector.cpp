#include "stdafx.h"
#include "CDMAConnector.h"

CDMAConnector::CDMAConnector(IReceiver* pReceiver) :
	m_pReceiver(pReceiver),
	m_commThread(this)
{
}

CDMAConnector::~CDMAConnector()
{

}

bool CDMAConnector::Connect(ConnectInfo connectInfo)
{
	bool bConnectSuccess = m_commThread.OpenPort(connectInfo.GetComPort(), connectInfo.GetBaudrate())==TRUE ? true : false;
	m_pReceiver->OnConnect(bConnectSuccess);
	return bConnectSuccess;
}

void CDMAConnector::Close()
{
	m_commThread.ClosePort();
}

bool CDMAConnector::Send(BYTE* pData, int nLength)
{
	m_commThread.WriteComm(pData, nLength);
	return true;
}

bool CDMAConnector::IsConnect() const
{
	return true;
}

void CDMAConnector::OnRecvCommData(BYTE *pBuff, DWORD nToRead)
{
	m_pReceiver->OnRecvData(pBuff, nToRead);
}