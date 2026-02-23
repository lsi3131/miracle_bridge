#pragma once
#include "stdafx.h"

enum {
	BRIGHT_MIN=0,
	BRIGHT_MAX=9
};

inline CString IntToString(int nInt)
{
	CString strInt;
	strInt.Format(_T("%d"), nInt);
	return strInt;
}

inline bool IsNumber(TCHAR tChar)
{
	if(0x30 <= tChar &&  tChar <= 0x39)
		return true;
	else
		return false;
}

inline bool IsDigitString(CString strDigit)
{
	for(int i=0; i < strDigit.GetLength(); i++)
	{
		if(!isdigit(strDigit.GetAt(i)))
			return false;
	}
	return true;
}

inline CString HexToAscii(const CString strHex)
{
	char Temp1, Temp2, Temp3;
	CString strAscii;
	int i=0, j=0;
	while(i < strHex.GetLength()-1)
	{
		Temp1=strHex.GetAt(i++);
		Temp2=strHex.GetAt(i++);
		if(Temp1 > '9')						//16진수 중 A,B,C,D,E,F일 경우..
			Temp1 = Temp1-'A'+10;
		else									//16진수 중 1~9 숫자일 경우..
			Temp1 -= '0';

		Temp1 = Temp1<<4;

		if(Temp2 > '9')
			Temp2 = Temp2-'A'+10;
		else
			Temp2 -= '0';

		Temp3 = Temp1 | Temp2;
		strAscii+=Temp3;

		j++;
	}
	strAscii += _T("");
	return strAscii;
}

inline CString AsciiToHex(const CString strAscii)
{
	CString strHexTemp;
	CString strHex;
	int i=0;
	while(strAscii.GetAt(i) != NULL)
	{	
		strHexTemp.Format("%x", strAscii.GetAt(i));
		strHex += strHexTemp;
		i++;
	}
	strHex.MakeUpper();
	return strHex;
}