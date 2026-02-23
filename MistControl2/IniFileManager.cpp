#include "StdAfx.h"
#include "IniFileManager.h"

/************************************************************************/
/*           IniFileInfo									                                                           */
/************************************************************************/
IniFileInfo::IniFileInfo() :
	m_bEthernet(false),
	m_connectInfo(_T(""),0,1,9600),			//IP는 NULL로, COM 정보는 COM1, 9600으로 초기화
	m_nRecvCycle(60)
{}
IniFileInfo::~IniFileInfo()
{}

bool IniFileInfo::IsEthernet() const { return m_bEthernet; }
ConnectInfo IniFileInfo::GetConnectInfo() const { return m_connectInfo; }
CString IniFileInfo::GetControllerPhoneNum() const { return m_strControllerPhoneNum; }
CString IniFileInfo::GetPCPhoneNum() const { return m_strPCPhoneNum; }
int IniFileInfo::GetRecvCycle() const { return m_nRecvCycle; }

void IniFileInfo::SetEthernet(bool bEthernet) { m_bEthernet = bEthernet; }
void IniFileInfo::SetConnectInfo(const ConnectInfo& connectInfo) { m_connectInfo = connectInfo; }
void IniFileInfo::SetControllerPhoneNum(const CString& strControllerPhoneNum) { m_strControllerPhoneNum = strControllerPhoneNum; }
void IniFileInfo::SetPCPhoneNum(const CString& strPCPhoneNum) { m_strPCPhoneNum = strPCPhoneNum; }
void IniFileInfo::SetRecvCycle(int nRecvCycle) { m_nRecvCycle = nRecvCycle; }

/************************************************************************/
/*				 CurrentInitFileInfo											                                          */
/************************************************************************/
IniFileInfo CurrentInitFileInfo::m_iniFileInfo;

void CurrentInitFileInfo::Init(const IniFileInfo& iniFileInfo)
{
	m_iniFileInfo = iniFileInfo;
}

IniFileInfo& CurrentInitFileInfo::Get()
{
	return m_iniFileInfo;
}

/************************************************************************/
/*                 CIniFileManager								                                                     */
/************************************************************************/

CString CIniFileManager::m_strFilePath=_T("");

const CString CIniFileManager::APP_NAME=_T("MistControl");
const CString CIniFileManager::KEYNAME_IS_ETHERNET=_T("UseEthernet");
const CString CIniFileManager::KEYNAME_IP=_T("IP");
const CString CIniFileManager::KEYNAME_PORT=_T("PORT");
const CString CIniFileManager::KEYNAME_COM=_T("COM");
const CString CIniFileManager::KEYNAME_BAUDRATE=_T("BaudRate");
const CString CIniFileManager::KEYNAME_CONTROLLER_PHONE=_T("ControllerPhone");
const CString CIniFileManager::KEYNAME_PC_PHONE=_T("PCPhone");
const CString CIniFileManager::KEYNAME_RECV_CYCLE=_T("ReceiveCycle");

void CIniFileManager::Init()
{
	CString strDirectoryPath;
	::GetCurrentDirectory(128,strDirectoryPath.GetBuffer(128));
	m_strFilePath.Format("%s\\MistControl.ini", strDirectoryPath);
}

void CIniFileManager::Write(IniFileInfo iniFileInfo)
{
	WritePrivateProfileString(APP_NAME, KEYNAME_IS_ETHERNET, iniFileInfo.IsEthernet()==true ? _T("1") : _T("0"), m_strFilePath);
	WritePrivateProfileString(APP_NAME, KEYNAME_IP, iniFileInfo.GetConnectInfo().GetIP(), m_strFilePath);
	WritePrivateProfileString(APP_NAME, KEYNAME_PORT, IntToString(iniFileInfo.GetConnectInfo().GetPort()), m_strFilePath);
	WritePrivateProfileString(APP_NAME, KEYNAME_COM, IntToString(iniFileInfo.GetConnectInfo().GetComPort()), m_strFilePath);
	WritePrivateProfileString(APP_NAME, KEYNAME_BAUDRATE, IntToString(iniFileInfo.GetConnectInfo().GetBaudrate()), m_strFilePath);
	WritePrivateProfileString(APP_NAME, KEYNAME_CONTROLLER_PHONE, iniFileInfo.GetControllerPhoneNum(), m_strFilePath);
	WritePrivateProfileString(APP_NAME, KEYNAME_PC_PHONE, iniFileInfo.GetPCPhoneNum(), m_strFilePath);
	WritePrivateProfileString(APP_NAME, KEYNAME_RECV_CYCLE, IntToString(iniFileInfo.GetRecvCycle()), m_strFilePath);
}

IniFileInfo CIniFileManager::Read()
{
	IniFileInfo iniFileInfo;
	int nMaxBuffer=1024;
	CString strIsEthernet(_T(""),nMaxBuffer);
	CString strIP(_T(""),nMaxBuffer);
	CString strPort(_T(""),nMaxBuffer);
	CString strComPort(_T(""),nMaxBuffer);
	CString strBaudRate(_T(""),nMaxBuffer);
	CString strControllerPhone(_T(""),nMaxBuffer);
	CString strPCPhone(_T(""),nMaxBuffer);
	CString strRecvCycle(_T(""),nMaxBuffer);
	
	GetPrivateProfileString(APP_NAME, KEYNAME_IS_ETHERNET, _T(""), strIsEthernet.GetBufferSetLength(strIsEthernet.GetLength()), strIsEthernet.GetLength(), (LPCTSTR)m_strFilePath);
	GetPrivateProfileString(APP_NAME, KEYNAME_IP, _T(""), strIP.GetBufferSetLength(strIP.GetLength()), strIP.GetLength(), (LPCTSTR)m_strFilePath);
	GetPrivateProfileString(APP_NAME, KEYNAME_PORT, _T(""), strPort.GetBufferSetLength(strPort.GetLength()), strPort.GetLength(), (LPCTSTR)m_strFilePath);
	GetPrivateProfileString(APP_NAME, KEYNAME_COM, _T(""), strComPort.GetBufferSetLength(strComPort.GetLength()), strComPort.GetLength(), (LPCTSTR)m_strFilePath);
	GetPrivateProfileString(APP_NAME, KEYNAME_BAUDRATE, _T(""), strBaudRate.GetBufferSetLength(strBaudRate.GetLength()), strBaudRate.GetLength(), (LPCTSTR)m_strFilePath);
	GetPrivateProfileString(APP_NAME, KEYNAME_CONTROLLER_PHONE, _T(""), strControllerPhone.GetBufferSetLength(strControllerPhone.GetLength()), strControllerPhone.GetLength(), (LPCTSTR)m_strFilePath);
	GetPrivateProfileString(APP_NAME, KEYNAME_PC_PHONE, _T(""), strPCPhone.GetBufferSetLength(strPCPhone.GetLength()), strPCPhone.GetLength(), (LPCTSTR)m_strFilePath);
	GetPrivateProfileString(APP_NAME, KEYNAME_RECV_CYCLE, _T(""), strRecvCycle.GetBufferSetLength(strRecvCycle.GetLength()), strRecvCycle.GetLength(), (LPCTSTR)m_strFilePath);

	if(strIsEthernet==""){
		strIsEthernet = _T("");
		WritePrivateProfileString (APP_NAME, KEYNAME_IS_ETHERNET, strIsEthernet, (LPCTSTR)m_strFilePath); 
	}
	if(strIP==""){
		strIP = _T("");
		WritePrivateProfileString (APP_NAME, KEYNAME_IP, strIP, (LPCTSTR)m_strFilePath); 
	}
	if(strPort==""){
		strPort = _T("");
		WritePrivateProfileString (APP_NAME, KEYNAME_PORT, strPort, (LPCTSTR)m_strFilePath); 
	}
	if(strComPort==""){
		strComPort = _T("1");
		WritePrivateProfileString (APP_NAME, KEYNAME_COM, strComPort, (LPCTSTR)m_strFilePath); 
	}
	if(strBaudRate==""){
		strBaudRate = _T("115200");
		WritePrivateProfileString (APP_NAME, KEYNAME_BAUDRATE, strBaudRate, (LPCTSTR)m_strFilePath); 
	}
	if(strControllerPhone==""){
		strControllerPhone = _T("");
		WritePrivateProfileString (APP_NAME, KEYNAME_CONTROLLER_PHONE, strControllerPhone, (LPCTSTR)m_strFilePath); 
	}
	if(strPCPhone==""){
		strPCPhone = _T("");
		WritePrivateProfileString (APP_NAME, KEYNAME_PC_PHONE, strPCPhone, (LPCTSTR)m_strFilePath); 
	}
	if(strRecvCycle==""){
		strRecvCycle = _T("1");
		WritePrivateProfileString (APP_NAME, KEYNAME_RECV_CYCLE, strRecvCycle, (LPCTSTR)m_strFilePath); 
	}
	//COM Port, Baudrate값이 설정되어 있지 않으면 Default값으로 설정을한다.

	iniFileInfo.SetEthernet(_ttoi(strIsEthernet)==0 ? false : true);
	iniFileInfo.SetConnectInfo(ConnectInfo(strIP, _ttoi(strPort), _ttoi(strComPort), _ttoi(strBaudRate)));
	iniFileInfo.SetControllerPhoneNum(strControllerPhone);
	iniFileInfo.SetPCPhoneNum(strPCPhone);
	iniFileInfo.SetRecvCycle(_ttoi(strRecvCycle));

	return iniFileInfo;
}

