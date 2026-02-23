#pragma once
#include "Connector.h"




class MistControllSocket : public CAsyncSocket
{
private:
	IReceiver *m_pReceiver;
public:
	MistControllSocket(IReceiver *pReceiver);
protected:
	virtual void OnReceive(int nErrorCode);
	virtual void OnConnect(int nErrorCode);
	virtual void OnClose(int nErrorCode);
};

class EthernetConnector : public IConnector
{
private:
	MistControllSocket m_socket;
	bool m_bIsConnect;
public:
	EthernetConnector(IReceiver* pReceiver);
	virtual ~EthernetConnector();
	virtual bool Connect(ConnectInfo connectInfo);
	virtual void Close();
	virtual bool Send(BYTE* pData, int nLength);

	virtual bool IsConnect() const;
};
