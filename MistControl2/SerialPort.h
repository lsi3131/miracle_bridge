#ifndef __SERIALPORT_H__
#define __SERIALPORT_H__

//---------------------------- 상수 정의 --------------------------//
#define	BUFF_SIZE					8192

#define	ASCII_LF					0x0a
#define	ASCII_CR					0x0d
#define	ASCII_XON					0x11
#define	ASCII_XOFF					0x13

#define BUFLEN						4000

class SerialPort
{

public:
	HWND			m_hwnd;				    //메세지를 전달할 윈도우 플러그
	UINT			m_nMsg;					//보내질 메세지 ID
	HANDLE			m_hComm;				// 통신 포트 파일 핸들
	CString			m_sPortName;			// 포트 이름 (COM1 ..)
	BOOL			m_bConnected;			// 포트가 열렸는지 유무를 나타냄.
	OVERLAPPED		m_osRead, m_osWrite;	// 포트 파일 Overlapped structure
	HANDLE			m_hThreadWatchComm;		// Watch함수 Thread 핸들.
	WORD			m_wPortID;				// WM_COMM_READ와 함께 보내는 인수.


	BYTE			m_RxBuf[BUFLEN+1];
	BYTE			m_TxBuf[BUFLEN+1];
	UINT			m_TxCount;

	BOOL    Srb_ModemInit(CWnd* pParent, CString sPortName, DWORD dwBaud, WORD m_Parity, WORD wPortID, UINT nMsg);
//	BOOL	Srb_ModemInit(CWnd* pParent, CString sPortName, DWORD dwBaud, WORD wParam, UINT nMsg);
	DWORD	Srb_ModemWriteComm(BYTE *pBuff, DWORD nToWrite);
	DWORD	Srb_ModemReadComm(BYTE *pBuff, DWORD nToRead);
	void	Srb_ModemClose();												//포트를 종료할때
	void	Srb_ModemDataSend(char *UDat, UINT CharSize);
};
DWORD ThreadWatchComm(SerialPort* pComm);
#endif