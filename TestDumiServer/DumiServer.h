#pragma once
#include <vector>


enum SOCKET_MESSAGE{
	WM_RECV_DATA
};

//inline void OnRecvSocketData(UINT, UINT, UINT);

#define ON_RECV_SOCKET_DATA(memberFxn) \
{ WM_RECV_DATA, 0, 0, 0, AfxSig_lwl, \
	(AFX_PMSG)(AFX_PMSGW) \
	(static_cast< LRESULT (AFX_MSG_CALL CWnd::*)(TCHAR*,int) > \
	(memberFxn)) },

enum {
	MAX_BUFFER=2048
};

/************************************************************************/
/*			ISocketReceiver                                                                     */
/************************************************************************/
class ISocketReceiver
{
public:
	virtual void OnReceiveData(BYTE *pReceiveData, int nLength) = 0;
};

/************************************************************************/
/*          ChildSocket                                                            */
/************************************************************************/
class ChildSocket : public CAsyncSocket
{
private:
	ISocketReceiver* m_pSocketReceiver;
public:
	ChildSocket(ISocketReceiver* pSocketReceiver);
	virtual ~ChildSocket();
		
	virtual void OnReceive(int nErrorCode);
};

/************************************************************************/
/*          DumiServer                                                           */
/************************************************************************/
class DumiServer : public CAsyncSocket
{
private:
	std::vector<ChildSocket*> m_childSockets;
	ISocketReceiver* m_pSocketReceiver;
public:
	DumiServer(ISocketReceiver* pSocketReceiver);
	virtual void OnAccept(int nErrorCode);
};