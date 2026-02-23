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
	ChildSocket* socket= new ChildSocket(m_pSocketReceiver);
	if(Accept(*socket)){
		TRACE(_T("socket connect!\n"));
		CString strIP;
		UINT port;
		socket->GetSockName(strIP, port);
		TRACE(_T("IP = %s, port = %d\n"), strIP,port);
		//BYTE buffer[1024]="hello";
		//socket->Send(buffer, sizeof(buffer));
		//m_childSockets.push_back(socket);
	}else{
		TRACE(_T("socket fail!\n"));
	}
	
}