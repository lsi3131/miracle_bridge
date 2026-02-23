#pragma once

#include "StdAfx.h"
#include <vector>
class CStringManager
{
private:
	char m_cDefaultDelimiter;
	std::vector<CString> m_vectorSplitString;	
public:
	CStringManager(void);
	~CStringManager(void);

	void SetSplit(CString strToSpilt, CString strDelimiter)
	{
		CString strSetByDefaultDelimiter = SetDelimiterToDefault(strToSpilt, strDelimiter);
		SpiltToVector(strSetByDefaultDelimiter);
	}

	CString SetDelimiterToDefault(CString strToSpilt, CString strDelimiters)
	{
		for(int i=0;i<strDelimiters.GetLength();i++)
		{
			for(int j=0;j<strToSpilt.GetLength();j++)
			{
				if(strToSpilt.GetAt(j)==strDelimiters.GetAt(i))
					strToSpilt.SetAt(j, m_cDefaultDelimiter);
			}
		}
		return strToSpilt;
	}

	void SpiltToVector(CString strToSpilt)
	{
		int nStartIndex=0;
		int nDelimiterIndex;
		int nSpiltStringLength;
		CString strTempSpilted;
		while((nDelimiterIndex=strToSpilt.Find(m_cDefaultDelimiter,nStartIndex)) != -1)
		{
			nSpiltStringLength = nDelimiterIndex - nStartIndex;
			strTempSpilted = strToSpilt.Mid(nStartIndex, nSpiltStringLength);

			if(strTempSpilted != _T(""))
				m_vectorSplitString.emplace_back(strTempSpilted);

			nStartIndex = nDelimiterIndex+1;
		}
		strTempSpilted = strToSpilt.Mid(nStartIndex);

		if(strTempSpilted != _T(""))
			m_vectorSplitString.emplace_back(strTempSpilted);
	}

	std::vector<CString> GetSpilt(CString strToSpilt, CString strDelimiter)
	{
		m_vectorSplitString.clear();
		SetSplit(strToSpilt, strDelimiter);
		return m_vectorSplitString;
	}
};