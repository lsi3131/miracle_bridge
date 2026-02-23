#pragma once
#include "ATProtocolManager.h"
#include "Connector.h"
//---------------------------- 상수 정의 --------------------------//
#define	BUFF_SIZE		8192

#define	ASCII_LF		0x0a
#define	ASCII_CR		0x0d
#define	ASCII_XON		0x11
#define	ASCII_XOFF		0x13

extern HWND hCommWnd;

// Queue 클래스 정의 //
class	CQueue
{
public:
	BYTE	buff[BUFF_SIZE];
	int		m_iHead, m_iTail;
	CQueue();
	void	Clear();
	int		GetSize();
	BOOL	PutByte(char b);		// 1 byte 넣기
	BOOL	GetByte(char *pb);		// 1 byte 꺼내기
	BYTE* GetBuffer();
};

class ICommReceiver
{
public:
	virtual void OnRecvCommData(BYTE *pBuff, DWORD nToRead)=0;
};

//	통신 클래스	CCommThread 
class	CCommThread
{
public:
	CQueue	m_QueueRead;
	HANDLE		m_hComm;	// 통신 포트 파일 핸들
	BOOL		m_bConnected;	// 포트가 열렸는지 유무를 나타냄.
	HANDLE		m_hThreadWatchComm;		// Watch함수 Thread 핸들.
private:
	//--------- 환경 변수 -----------------------------------------//
	ICommReceiver* m_pCommReceiver;		
	CString		m_sPortName;			// 포트 이름 (COM1 ..)	
	OVERLAPPED	m_osRead, m_osWrite;	// 포트 파일 Overlapped structure
	WORD		m_wPortID;				
public:
	CCommThread(ICommReceiver* pCommReceiver);
	virtual ~CCommThread();

	//--------- 외부 사용 함수 ------------------------------------//
	BOOL	OpenPort(WORD nPortNum, DWORD dwBaud);
	void ClosePort();
	DWORD WriteComm(BYTE *pBuff, DWORD nToWrite);
	//--------- 내부 사용 함수 ------------------------------------//
	DWORD	ReadComm(BYTE *pBuff, DWORD nToRead);

	ICommReceiver* GetCommReceiver();

	//CATProtocolManager m_atProtocolManager;
};

// Thread로 사용할 함수 
DWORD ThreadWatchComm(CCommThread* pComm);