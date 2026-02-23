#pragma once
#include "MainFrm.h"

class ConnectInfo
{
private:
	CString m_strIP;
	UINT m_nPort;

	UINT m_nComPort;
	UINT m_nBaudRate;
public:
	ConnectInfo(const CString& strIP, UINT nPort, UINT nComport,UINT nBaudRate);
	ConnectInfo(const CString& strIP, UINT nPort);
	ConnectInfo(UINT nComport,UINT m_nBaudRate);
	CString GetIP() const;
	UINT GetPort() const;
	UINT GetComPort() const;
	CString GetComPortStr() const;
	UINT GetBaudrate() const;

	void SetIP(const CString& strIP);
	void SetPort(UINT nPort);
	void SetComPort(UINT nComPort);
	void SetBaudrate(UINT nBaudRate);
};

class IReceiver
{
public:
	virtual void OnRecvData(BYTE *pData, int nLength) = 0;
	virtual void OnConnect(bool bSuccess) = 0;
	virtual void OnClose() = 0;
};

class IConnector
{
public:
	virtual bool Connect(ConnectInfo connectInfo) = 0;
	virtual void Close() = 0;
	virtual bool Send(BYTE* pData, int nLength) = 0;

	virtual bool IsConnect() const=0;
};


