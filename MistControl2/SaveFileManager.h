#pragma once
#include "Common.h"
#include "StringManager.h"
#include "MistControlInfo.h"
#include <vector>

class CSaveFileManager
{
private:
	static std::vector<MistControlInfo> m_arrayMistLightControllerMsg;
	static CString m_strDataDirectoryPath;
	static CString m_strLogDirectoryPath;
	static CString m_strDataFilePath;
	static CString m_strLogFilePath;
private:
	CSaveFileManager();
public:
	static void Init();
	static void SaveDataFile(MistControlInfo controllerMsg);
	static CString JoinControllerMsgByComma(MistControlInfo controllerMsg);
	static CString GetCurrentDateDataFilePath();
	static std::vector<MistControlInfo> LoadDataFile(CString strFileName);

	static void SaveLogFile(MistControlInfo controllerMsg);
	static CString GetControlModeString(bool bIsAuto);
	static CString GetLogFileFormatByControllerMsg(MistControlInfo controllerMsg);
	static CString GetCurrentDateLogFilePath();

	static void SaveErrorToDataFile(CString strErrorMsg);
	static void SaveErrorToLogFile(CString strErrorMsg);
};

