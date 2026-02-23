#pragma once
#include "Connector.h"
#include "Common.h"

class IniFileInfo
{
private:
	bool m_bEthernet;
	ConnectInfo m_connectInfo;
	CString m_strControllerPhoneNum;
	CString m_strPCPhoneNum;
	int m_nRecvCycle;
public:
	IniFileInfo();
	virtual ~IniFileInfo();

	bool IsEthernet() const;
	ConnectInfo GetConnectInfo() const;
	CString GetControllerPhoneNum() const;
	CString GetPCPhoneNum() const;
	int GetRecvCycle() const;

	void SetEthernet(bool bEthernet);
	void SetConnectInfo(const ConnectInfo& connectInfo);
	void SetControllerPhoneNum(const CString& strControllerPhoneNum);
	void SetPCPhoneNum(const CString& strPCPhoneNum);
	void SetRecvCycle(int nRecvCycle);
};

class CurrentInitFileInfo
{
private:
	static IniFileInfo m_iniFileInfo;
public:
	static void Init(const IniFileInfo& iniFileInfo);
	static IniFileInfo& Get();
};

class CIniFileManager
{
private:
	const static CString APP_NAME;
	const static CString KEYNAME_IS_ETHERNET;
	const static CString KEYNAME_IP;
	const static CString KEYNAME_PORT;
	const static CString KEYNAME_COM;
	const static CString KEYNAME_BAUDRATE;
	const static CString KEYNAME_CONTROLLER_PHONE;
	const static CString KEYNAME_PC_PHONE;
	const static CString KEYNAME_RECV_CYCLE;
private:
	static CString m_strFilePath;
public:
	static void Init();
	static void Write(IniFileInfo iniFileInfo);
	static IniFileInfo Read();
};

