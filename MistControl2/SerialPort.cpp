#include "stdafx.h"
#include "stdafx.h"
#include "SerialPort.h"

static SerialPort* serialport;

BOOL SerialPort::Srb_ModemInit(CWnd* pParent, CString sPortName, DWORD dwBaud, WORD m_Parity, WORD wPortID, UINT nMsg)
{
	// Local 변수.
	serialport = this;
	COMMTIMEOUTS	timeouts;
	DCB				dcb;
	DWORD			dwThreadID;
	//Soribi Module Init
	m_nMsg = nMsg;
	m_hwnd = pParent->m_hWnd;
	// 변수 초기화
	m_bConnected = FALSE;
	m_wPortID	= wPortID; // COM1-> 0, COM2->1,,,,,

	// overlapped structure 변수 초기화.
	m_osRead.Offset = 0;
	m_osRead.OffsetHigh = 0;
	if(!(m_osRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL))) return FALSE;
	m_osWrite.Offset = 0;
	m_osWrite.OffsetHigh = 0;
	if(!(m_osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL))) return FALSE;
	
	// 포트 열기
	m_sPortName = sPortName;
	m_hComm = CreateFile( m_sPortName, 
						  GENERIC_READ | GENERIC_WRITE, 0, NULL,
						  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);
	if (m_hComm == (HANDLE)-1) return FALSE;

	SetCommMask( m_hComm, EV_RXCHAR);	
	SetupComm( m_hComm, 4096, 4096);

	// 포트 비우기.
	PurgeComm( m_hComm,	PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);

	// timeout 설정.
	
	
	timeouts.ReadIntervalTimeout = 1;
	timeouts.ReadTotalTimeoutMultiplier = 0;
	timeouts.ReadTotalTimeoutConstant = 0;
	timeouts.WriteTotalTimeoutMultiplier = 2*CBR_9600 / dwBaud;
	timeouts.WriteTotalTimeoutConstant = 0;
	SetCommTimeouts(m_hComm, &timeouts);

	// dcb 설정
	dcb.DCBlength = sizeof(DCB);
	GetCommState( m_hComm, &dcb);	// 예전 값을 읽음.
	dcb.BaudRate = dwBaud;
	dcb.ByteSize = 8;
//	dcb.Parity = m_Parity;
	dcb.Parity = 0;
	dcb.StopBits = 0;

/*	dcb.fInX = dcb.fOutX = 1;		// Xon, Xoff 사용.
	dcb.XonChar = ASCII_XON;
	dcb.XoffChar = ASCII_XOFF;
	dcb.XonLim = 100;
	dcb.XoffLim = 100;
	dcb.fBinary = TRUE ;
	dcb.fParity = TRUE ;
*/
	if(!SetCommState( m_hComm, &dcb)) return FALSE;

	m_hThreadWatchComm = CreateThread( NULL, 0, (LPTHREAD_START_ROUTINE)ThreadWatchComm, this, 0, &dwThreadID);
	if(!m_hThreadWatchComm)
	{
		Srb_ModemClose();
		return FALSE;
	}
	m_bConnected = TRUE;
	return TRUE;
}
	
// 포트를 닫는다.
void SerialPort::Srb_ModemClose()
{
	m_bConnected = FALSE;
	SetCommMask( m_hComm, 0);
	PurgeComm( m_hComm,	PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);
	CloseHandle( m_hComm);
}


DWORD SerialPort::Srb_ModemWriteComm(BYTE *pBuff, DWORD nToWrite)
{
	DWORD	dwWritten, dwError, dwErrorFlags;
	COMSTAT	comstat;

	if(!WriteFile( m_hComm, pBuff, nToWrite, &dwWritten, &m_osWrite))
	{
		if(GetLastError() == ERROR_IO_PENDING)
		{
			while(!GetOverlappedResult( m_hComm, &m_osWrite, &dwWritten, TRUE))
			{
				dwError = GetLastError();
				if(dwError != ERROR_IO_INCOMPLETE)
				{
					ClearCommError( m_hComm, &dwErrorFlags, &comstat);
					break;
				}
			}
		}
		else
		{
			dwWritten = 0;
			ClearCommError( m_hComm, &dwErrorFlags, &comstat);
		}
	}

	return dwWritten;
}

// 포트로부터 pBuff에 nToWrite만큼 읽는다.
// 실제로 읽혀진 Byte수를 리턴한다.
DWORD SerialPort::Srb_ModemReadComm(BYTE *pBuff, DWORD nToRead)
{
	DWORD	dwRead, dwError, dwErrorFlags;
	COMSTAT	comstat;

	//----------------- system queue에 도착한 byte수만 미리 읽는다.
	ClearCommError(m_hComm, &dwErrorFlags, &comstat);
	dwRead = comstat.cbInQue;
	
	if(dwRead > 0)
	{
		if(!ReadFile( m_hComm, pBuff, nToRead, &dwRead, &m_osRead))
		{
			if(GetLastError() == ERROR_IO_PENDING)
			{
				//--------- timeouts에 정해준 시간만큼 기다려준다.
				while(!GetOverlappedResult( m_hComm, &m_osRead, &dwRead, TRUE))
				{
					dwError = GetLastError();
					if(dwError != ERROR_IO_INCOMPLETE)
					{
						ClearCommError( m_hComm, &dwErrorFlags, &comstat);
						break;
					}
				}
			}
			else
			{
				dwRead = 0;
				ClearCommError( m_hComm, &dwErrorFlags, &comstat);
			}
		}
	}
	
	return dwRead;
}

// 포트를 감시하고, 읽힌 내용이 있으면 
// m_ReadData에 저장한 뒤에 MainWnd에 메시지를 보내어 Buffer의 내용을
// 읽어가라고 신고한다.

DWORD ThreadWatchComm(SerialPort* pComm)
{
	DWORD		dwEvent;
	OVERLAPPED	os;
	BOOL		bOk = TRUE;
	DWORD		dwRead;	 // 읽은 바이트수.

	// Event, OS 설정.
	memset(&os, 0, sizeof(OVERLAPPED));
	if (!(os.hEvent = CreateEvent( NULL, TRUE, FALSE, NULL))) bOk = FALSE;
	if (!SetCommMask( pComm->m_hComm, EV_RXCHAR)) bOk = FALSE;
	if (!bOk)
	{
		AfxMessageBox("Error Errwhile creating ThreadWatchComm, " + pComm->m_sPortName);
		return FALSE;
	}
	// 포트를 감시하는 루프.
	while(pComm->m_bConnected)
	{
		dwEvent = 0;
		
		// 포트에 읽을 거리가 올때까지 기다린다.
		WaitCommEvent(pComm->m_hComm, &dwEvent, NULL);
//		AfxMessageBox("Test", NULL, NULL);
		if((dwEvent & EV_RXCHAR) == EV_RXCHAR)
		{
			// 포트에서 읽을 수 있는 만큼 읽는다.
			do	
			{
				dwRead = pComm->Srb_ModemReadComm(pComm->m_RxBuf, 2048);
				if(dwRead) ::PostMessage(pComm->m_hwnd, pComm->m_nMsg, WPARAM(dwRead), LPARAM(&(pComm->m_RxBuf)));
			} while(dwRead);
			
/*
			do	
			{
				dwRead = pComm->Srb_ModemReadComm(pComm->m_RxBuf, 1);
				if(dwRead) ::PostMessage(pComm->m_hwnd, pComm->m_nMsg, WPARAM(dwRead), LPARAM(&(pComm->m_RxBuf)));
			} while(dwRead);
*/
		}
	}	
	CloseHandle(os.hEvent);
	pComm->m_hThreadWatchComm = NULL;
	return TRUE;
}


void SerialPort::Srb_ModemDataSend(char *UDat, UINT CharSize)
{
	Srb_ModemWriteComm((BYTE *)UDat, CharSize);
}
