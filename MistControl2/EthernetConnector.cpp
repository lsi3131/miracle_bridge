#include "stdafx.h"
#include "EthernetConnector.h"

/************************************************************************/
/* MistControllSocket                                                                     */
/************************************************************************/

MistControllSocket::MistControllSocket(IReceiver *pReceiver) :
m_pReceiver(pReceiver)
{
}

void MistControllSocket::OnReceive(int nErrorCode)
{
	BYTE data[2048];
	int nLength = this->Receive(data, _countof(data));
	m_pReceiver->OnRecvData(data, nLength);
}

void MistControllSocket::OnConnect(int nErrorCode)
{
	if(nErrorCode==0){
		m_pReceiver->OnConnect(true);
	}else{
		m_pReceiver->OnConnect(false);
	}
}

void MistControllSocket::OnClose(int nErrorCode)
{
	m_pReceiver->OnClose();
}

/************************************************************************/
/* EthernetConnector                                                                     */
/************************************************************************/
EthernetConnector::EthernetConnector(IReceiver* pReceiver) :
	m_socket(pReceiver),
	m_bIsConnect(false)
{
	//m_socket.Create();
}

EthernetConnector::~EthernetConnector()
{

}

bool EthernetConnector::Connect(ConnectInfo connectInfo)
{
	m_bIsConnect = false;
	m_socket.ShutDown();
	m_socket.Close();
	m_socket.Create();

	if(m_socket.Connect(connectInfo.GetIP(), connectInfo.GetPort())==false){
		if(GetLastError()!=WSAEWOULDBLOCK){
			return false;
		}
	}
	m_bIsConnect = true;
	return true;
}
void EthernetConnector::Close()
{
	m_socket.Close();
	m_bIsConnect=false;
}
bool EthernetConnector::Send(BYTE* pData, int nLength)
{
	m_socket.Send(pData, nLength);
	return true;
}

bool EthernetConnector::IsConnect() const
{
	return m_bIsConnect;
}