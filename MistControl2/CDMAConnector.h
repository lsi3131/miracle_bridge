#pragma once

#include "Connector.h"
#include "CommThread.h"

class CDMAConnector : public IConnector, public ICommReceiver
{
	IReceiver* m_pReceiver;
	CCommThread m_commThread;
public:
	CDMAConnector(IReceiver* pReceiver);
	virtual ~CDMAConnector();
	 
	//IConnector 구현
	virtual bool Connect(ConnectInfo connectInfo);
	virtual void Close();
	virtual bool Send(BYTE* pData, int nLength);
	virtual bool IsConnect() const;

	//ICommReceiver 구현
	virtual void OnRecvCommData(BYTE *pBuff, DWORD nToRead);
};