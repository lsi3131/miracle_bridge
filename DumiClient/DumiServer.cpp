#include "stdafx.h"
#include "DumiServer.h"

/************************************************************************/
/*           ChildSocket                                                           */
/************************************************************************/
ChildSocket::ChildSocket(ISocketReceiver* pSocketReceiver) :
m_pSocketReceiver(pSocketReceiver)
{
	CAsyncSocket::CAsyncSocket();
}

ChildSocket::~ChildSocket()
{

}

void ChildSocket::OnReceive(int nErrorCode)
{
	BYTE buffer[MAX_BUFFER];
	this->Receive(buffer, MAX_BUFFER);
	m_pSocketReceiver->OnReceiveData(buffer, MAX_BUFFER);
}

/************************************************************************/
/*			DumiServer                                                                 */
/************************************************************************/
DumiServer::DumiServer(ISocketReceiver* pSocketReceiver) :
m_pSocketReceiver(pSocketReceiver)
{
	CAsyncSocket::CAsyncSocket();
}

void DumiServer::OnAccept(int nErrorCode)
{
	TRACE(_T("소켓이 접속했습니다!"));
	m_childSockets.push_back(new ChildSocket(m_pSocketReceiver));
}