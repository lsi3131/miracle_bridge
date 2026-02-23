#include "StdAfx.h"
#include "SaveFileManager.h"

std::vector<MistControlInfo> CSaveFileManager::m_arrayMistLightControllerMsg;
CString CSaveFileManager::m_strDataDirectoryPath;
CString CSaveFileManager::m_strLogDirectoryPath;
CString CSaveFileManager::m_strDataFilePath;
CString CSaveFileManager::m_strLogFilePath;

void CSaveFileManager::Init()
{
	TCHAR strDirectoryPath[128]="";
	::GetCurrentDirectory(sizeof(strDirectoryPath), strDirectoryPath);
	m_strDataDirectoryPath.Format("%s\\SaveData",strDirectoryPath);
	m_strLogDirectoryPath.Format("%s\\SaveLog",strDirectoryPath);
}

/**
	안개제어기에서 전송한 메시지를 "전송시간,임계거리,가시거리,제어모드,램프상태\n" 포맷으로 문자열을 가공한 후
	윈도우시스템에서에서 현재 시간을 구해서 YYYYMMDD.dat 파일 이름으로 저장한다.
*/
void CSaveFileManager::SaveDataFile(MistControlInfo controllerMsg)
{
	CString strFilePath = GetCurrentDateDataFilePath();
	CString strSaveFormat = JoinControllerMsgByComma(controllerMsg)+"\n";	

	CFile file;
	file.Open(strFilePath,CFile::modeWrite | CFile::modeCreate | CFile::modeNoTruncate);
	file.SeekToEnd();
	file.Write(strSaveFormat, strSaveFormat.GetLength());
	file.Close();
}

/**
	YYYYMMDDhhmmss,임계거리,가시거리,제어모드,램프밝기를 저장한다.
*/
CString CSaveFileManager::JoinControllerMsgByComma(MistControlInfo controllerMsg)
{
	CString strControllerMsgJoinedByComma;
	strControllerMsgJoinedByComma.Format(_T("%s,%d,%d,%d,%d"),
		controllerMsg.GetFormattedTimeString(),controllerMsg.GetCritialDistance(), controllerMsg.GetVisibleDistance1(), (int)controllerMsg.IsAuto(), controllerMsg.GetLampBrightness());

	return strControllerMsgJoinedByComma;
}

/**
	"오늘날짜.dat"를 파일이름으로 데이터 파일 Path를 가져온다. 
*/
CString CSaveFileManager::GetCurrentDateDataFilePath()
{
	CTime curTime = CTime::GetCurrentTime();
	CString strCurrentDateFile;
	strCurrentDateFile.Format(_T("%04d%02d%02d.dat"),curTime.GetYear(),curTime.GetMonth(),curTime.GetDay());
	CString strCurrentDateFilePath;
	strCurrentDateFilePath.Format(_T("%s\\%s"), m_strDataDirectoryPath, strCurrentDateFile);

	return strCurrentDateFilePath;
}


/**
	오늘 날짜를 파일 이름으로 검색하여 값이 존재할 경우
	아래와 같은 파일포맷을 Parsing하여 MistControlInfo 배열을 반환한다.

	YYYYMMDDhhmmss,임계거리,가시거리,제어모드,램프밝기\n
	에러\n
	YYYYMMDDhhmmss,임계거리,가시거리,제어모드,램프밝기\n
*/
std::vector<MistControlInfo> CSaveFileManager::LoadDataFile(CString strFileName)
{
	std::vector<MistControlInfo> arrayControllerMsg;
	std::vector<char> totalRecvBuff;
	char readBuffTemp[1024]=""; 
	UINT nSizeOfReadBuff = (UINT)sizeof(readBuffTemp);

	CString strFilePath;
	strFilePath.Format("%s\\%s.dat", m_strDataDirectoryPath, strFileName);

	CFile file;
	if(file.Open(strFilePath, CFile::modeRead | CFile::modeCreate | CFile::modeNoTruncate) != 0)
	{
		UINT nReadLength=0;
		while((nReadLength = file.Read(readBuffTemp, nSizeOfReadBuff)) >= 
			nSizeOfReadBuff)
		{
			totalRecvBuff.insert(totalRecvBuff.end(), readBuffTemp, readBuffTemp + nReadLength);
			memset(readBuffTemp,NULL, nSizeOfReadBuff);
		}

		totalRecvBuff.insert(totalRecvBuff.end(), readBuffTemp, readBuffTemp+nReadLength);
		totalRecvBuff.push_back(NULL);
		file.Close();

		CStringManager stringManager;
		std::vector<CString> arrayParsedByLineFeed = stringManager.GetSpilt(totalRecvBuff.data(),"\n");

		for(std::vector<CString>::size_type i=0; i< arrayParsedByLineFeed.size(); i++)
		{
			std::vector<CString> arrayParseByComma = stringManager.GetSpilt(arrayParsedByLineFeed[i], ",");
				
			if(arrayParseByComma.size() == 1)							//에러메시지
			{
				MistControlInfo controllerErrorMsgTemp;
				controllerErrorMsgTemp.SetErrorMsg(arrayParseByComma[0]);
				arrayControllerMsg.push_back(controllerErrorMsgTemp);
			}
			else if(arrayParseByComma.size() == 5)					//YYYYMMDDhhmmss,임계거리,가시거리,제어모드,램프밝기
			{
				MistControlInfo controllerMsgTemp;
				controllerMsgTemp.SetFormattedTimeString(arrayParseByComma[0]);
				controllerMsgTemp.SetCriticalDistance(_ttoi(arrayParseByComma[1]));
				controllerMsgTemp.SetVisibleDistance1(_ttoi(arrayParseByComma[2]));
				controllerMsgTemp.SetAuto(_ttoi(arrayParseByComma[3]) != 0);
				controllerMsgTemp.SetLampBrightness(_ttoi(arrayParseByComma[4]));
				arrayControllerMsg.push_back(controllerMsgTemp);
			}
		}
	}	
	return arrayControllerMsg;
}

void CSaveFileManager::SaveLogFile(MistControlInfo controllerMsg)
{
	CString strSaveFormat = GetLogFileFormatByControllerMsg(controllerMsg);
	CString strFilePath = GetCurrentDateLogFilePath();

	CFile file;
	file.Open(strFilePath,CFile::modeWrite | CFile::modeCreate | CFile::modeNoTruncate);
	file.SeekToEnd();
	file.Write(strSaveFormat,strSaveFormat.GetLength());
	file.Close();
}

CString CSaveFileManager::GetLogFileFormatByControllerMsg(MistControlInfo controllerMsg)
{
	CString strControlMode = GetControlModeString(controllerMsg.IsAuto());
	CString strLampCondition = IntToString(controllerMsg.GetLampBlink());

	CString strLogFileFormat;
	strLogFileFormat.Format("%d년 %d월 %d일 %d시 %d분, 임계거리:%d, 가시거리:%d, 제어모드:%s, 램프밝기:%s\n",
		controllerMsg.GetYear(), controllerMsg.GetMonth(), controllerMsg.GetDay(), controllerMsg.GetHour(), controllerMsg.GetMinute(),
		controllerMsg.GetCritialDistance(), controllerMsg.GetVisibleDistance1(), strControlMode, strLampCondition);

	return strLogFileFormat;
}

CString CSaveFileManager::GetControlModeString(bool bIsAuto)
{
	return bIsAuto ? _T("자동") : _T("수동");
}

CString CSaveFileManager::GetCurrentDateLogFilePath()
{
	CTime curTime = CTime::GetCurrentTime();
	CString strCurrentDateLogFile;
	strCurrentDateLogFile.Format("%04d%02d%02d.csv",curTime.GetYear(),curTime.GetMonth(),curTime.GetDay());

	CString strCurrentDateLogFilePath;
	strCurrentDateLogFilePath.Format("%s\\%s", m_strLogDirectoryPath, strCurrentDateLogFile);

	return strCurrentDateLogFilePath;
}
	
void CSaveFileManager::SaveErrorToDataFile(CString strErrorMsg)
{
	CString strSaveFormat = strErrorMsg+"\n";
	CString strFilePath = GetCurrentDateDataFilePath();

	CFile file;
	file.Open(strFilePath,CFile::modeWrite | CFile::modeCreate | CFile::modeNoTruncate);
	file.SeekToEnd();
	file.Write(strSaveFormat, strSaveFormat.GetLength());
	file.Close();
}

void CSaveFileManager::SaveErrorToLogFile(CString strErrorMsg)
{
	CString strSaveFormat = "에러메시지 : " + strErrorMsg + "\r\n";
	CString strFilePath = GetCurrentDateLogFilePath();

	CFile file;
	file.Open(strFilePath,CFile::modeWrite | CFile::modeCreate | CFile::modeNoTruncate);
	file.SeekToEnd();
	file.Write(strSaveFormat, strSaveFormat.GetLength());
	file.Close();
}