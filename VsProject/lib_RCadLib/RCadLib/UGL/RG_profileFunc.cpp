#include "stdafx.h"
//#include "RG_profileFunc.h"

//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2007.1.17 --// 공용 함수 추가...
BOOL LoadSection(LPCTSTR lpszFile, LPCTSTR lpszSection, CStringArray& rArr)
{
	FILE* fp = _tfopen(lpszFile, _T("rt"));
	if (fp == NULL) 
	{
		CString msg;
		msg.Format(_T("파일을 열지 못했습니다.\n%s"), lpszFile);	
		AfxMessageBox(msg, MB_ICONSTOP);
		return FALSE;
	}

	// 저장 기본은 MBCS로 처리... 2007을 위해 유니코드도 처리..
	BOOL bIsFound = FALSE;
	BOOL bIsValid = FALSE;
	while (!feof(fp))
	{
		char szBuf[_MAX_PATH] = {0};
		fgets(szBuf, _MAX_PATH, fp);
		CString strTmp = CA2T(szBuf);   //
		strTmp.TrimLeft();
		strTmp.TrimRight();

		// 공백이면....
		if (strTmp.GetLength()<2)		continue;

		// 코멘트이면... 계속...
		if (strTmp.Left(1)==_T(";") || strTmp.Left(2)==_T("//"))	continue;		

		// 섹션 구분자이면..  
		if (strTmp.Left(1)==_T("["))
		{
			if (lpszSection==NULL)	continue;	// 섹션구분 없이 전체 로드하는 경우..

			int nEnd = strTmp.Find(_T("]"), 1);
			if (nEnd==-1)	continue;

			strTmp = strTmp.Mid(1, nEnd-1);
			bIsValid = (strTmp.CompareNoCase(lpszSection)==0);
			bIsFound = TRUE;

			continue;
		}
		// 데이터.... 해당 섹션이면.. (// 섹션구분 없이 전체 로드하는 경우..)
		if (bIsValid || lpszSection==NULL)
			rArr.Add(strTmp);
	}
	fclose(fp);

	if (lpszSection==NULL)	return TRUE;	//-- by iknow... 2007.1.17 --//

	return bIsFound;
}

BOOL SaveSection(LPCTSTR lpszFile, LPCTSTR lpszSection, const CStringArray& rArr)
{
	// 복사후 
	TCHAR szTmpFile[_MAX_PATH] = {0};	
	_stprintf(szTmpFile, _T("%s.tmp"), lpszFile); 
	if (!CopyFile(lpszFile, szTmpFile, FALSE)) return FALSE;

	FILE *fp = _tfopen(lpszFile, _T("wt")), *tfp = _tfopen(szTmpFile, _T("rt"));	
	if (fp == NULL || tfp == NULL)	return	FALSE;

	// 저장 기본은 MBCS로 처리... 2007을 위해 유니코드도 처리..
	BOOL bDone = FALSE;			// 
	BOOL bFind = FALSE;		// 타섹션 및 주석...
	while (!feof(tfp))
	{
		char szBuf[_MAX_PATH] = {0};
		fgets(szBuf, _MAX_PATH, tfp);
		CString strTmp = CA2T(szBuf);
		strTmp.TrimLeft();
		strTmp.TrimRight();

		if (strTmp.Left(1)==_T("["))	// 섹션 구분자 처리.
		{
			int nEnd = strTmp.Find(_T("]"), 1);
			if (nEnd==-1)	continue;

			CString strSec = strTmp.Mid(1, nEnd-1);	
			if (strSec.CompareNoCase(lpszSection)==0)	bFind = TRUE;
			else										bFind = FALSE;

			strcpy(szBuf, CT2A(strTmp));
			fprintf(fp, "%s\n", szBuf);
			continue;
		}

		if (bFind)
		{
			if (bDone)	continue;
			else
			{
				bDone = TRUE;
				for (int i=0;i<rArr.GetSize();i++)
				{
					strcpy(szBuf, CT2A(rArr[i]));
					fprintf(fp, "%s\n", szBuf);
				}
			}
		}
		else
		{
			strcpy(szBuf, CT2A(strTmp));
			fprintf(fp, "%s\n", szBuf);			
		}
	}

	if (!bFind && !bDone)	// 파일에 섹션 없을경우 섹션명 및 내용 추가...
	{
		fprintf(fp, "[%s]\n", lpszSection);
		bDone = TRUE;
		for (int i=0;i<rArr.GetSize();i++)
		{
			char szBuf[_MAX_PATH] = {0};
			strcpy(szBuf, CT2A(rArr[i]));
			fprintf(fp, "%s\n", szBuf);										
		}
	}

	fclose(fp);
	fclose(tfp);

	// 파일 삭제..
	::DeleteFile(szTmpFile);

	return TRUE;
}

BOOL SplitSectionLine(LPCTSTR lpszLine, CStringArray& rArr)
{
	CString strSep = _T("|");
	CString strBuf(lpszLine);

	if (strBuf.GetLength()<1)	return FALSE;

	int nCur = -1, nNext = -1;
	int nCount = 0;
	while(1)
	{
		nNext = strBuf.Find(strSep, ++nCur);		
		if (nNext!=-1)
		{
			CString strTmp = strBuf.Mid(nCur, nNext-nCur);
			strTmp.TrimLeft();
			strTmp.TrimRight();
			rArr.Add(strTmp);
			nCur = nNext;
		}
		else
		{
			if (strBuf.Right(1)==strSep)
				rArr.Add(_T(""));
			else
			{
				CString strTmp = strBuf.Mid(nCur);
				strTmp.TrimLeft();
				strTmp.TrimRight();
				rArr.Add(strTmp);
			}
			return TRUE;
		}

		++nCount;
	}

	return TRUE;
}

BOOL CombineSectionLine(CString& rString, int nColNum, LPCTSTR lpszLine, ...)
{
	va_list ap;
	va_start(ap, nColNum);
	for(int i=0;i<nColNum;i++)
	{
		LPCTSTR lpszVal = va_arg(ap, LPCTSTR);
		if (lpszVal != NULL)
			rString += lpszVal;
		else
			rString += _T("");

		if (i<nColNum-1)
			rString += _T("|");
	}
	va_end(ap);

	return TRUE;
}



/////Save////////////////////////////////////////////////////////////////
//void _SavePro(LPCTSTR section, LPCTSTR title, INT_PTR data, LPCTSTR inifile) // 2007.1 x64 Migration
//{
//	TCHAR buffer[256];
//	_stprintf(buffer, _T("%d"), data);
//	::WritePrivateProfileString(section, title, buffer, inifile);
//}

//void _SavePro(LPCTSTR section, LPCTSTR title, BOOL data, LPCTSTR inifile)
//{
//	TCHAR buffer[256];
//	_stprintf(buffer, _T("%s"), data ? _T("true") : _T("false"));
//	::WritePrivateProfileString(section, title, buffer, inifile);
//}
//
void _SavePro(LPCTSTR section, LPCTSTR title, int data, LPCTSTR inifile) 
{
	TCHAR buffer[256] = {0};
	_stprintf(buffer, _T("%d"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}
void _SavePro(LPCTSTR section, LPCTSTR title, bool data, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	_stprintf(buffer, _T("%s"), data ? _T("true") : _T("false"));
	::WritePrivateProfileString(section, title, buffer, inifile);
}


void _SavePro(LPCTSTR section, LPCTSTR title, double data, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	_stprintf(buffer, _T("%lf"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, float data, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	_stprintf(buffer, _T("%lf"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, LPCTSTR buffer, LPCTSTR inifile)
{
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, ULONG data, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	_stprintf(buffer, _T("%ld"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

//-- by iknow... 2007.11.30 --//
void _SavePro(LPCTSTR section, LPCTSTR title, const CPoint& data, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	_stprintf(buffer, _T("(%d,%d)"), data.x, data.y);
	::WritePrivateProfileString(section, title, buffer, inifile);
}
void _SavePro(LPCTSTR section, LPCTSTR title, const CRect& data, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	_stprintf(buffer, _T("(%d,%d,%d,%d)"), data.top, data.left, data.bottom, data.right);
	::WritePrivateProfileString(section, title, buffer, inifile);
}


/////////////Load////////////////////////////////////////////////////
//void _LoadPro(LPCTSTR section, LPCTSTR title, INT_PTR& data, INT_PTR init, LPCTSTR inifile)  // 2007.1 x64 Migration
//{
//	TCHAR buffer[256] = {0};
//	memset(buffer, 0, sizeof(buffer));	//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
//	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
//	if (buffer[0])
//		data = _ttoi(buffer);
//	else
//		data = init;
//}
//void _LoadPro(LPCTSTR section, LPCTSTR title, BOOL& ret, BOOL init, LPCTSTR inifile)
//{
//	TCHAR buffer[256] = {0};
//	memset(buffer, 0, sizeof(buffer));	//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
//	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
//	if (buffer[0]) {
//		if (!_tcsicmp(buffer, _T("true")))
//			ret = true;
//		else
//			ret = false;
//	}
//	else
//		ret = init;
//}

void _LoadPro(LPCTSTR section, LPCTSTR title, int& data, int init, LPCTSTR inifile) 
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));	//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = _ttoi(buffer);
	else
		data = init;
}
void _LoadPro(LPCTSTR section, LPCTSTR title, bool& ret, bool init, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));	//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) {
		if (!_tcsicmp(buffer, _T("true")))
			ret = true;
		else
			ret = false;
	}
	else
		ret = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, double& data, double init, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));	//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = _tstof(buffer);
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, float& data, float init, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = (float)_tstof(buffer);
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, LPTSTR ret, LPCTSTR init, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));	//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		_tcscpy(ret, buffer);
	else
		_tcscpy(ret, init);
//		ret = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, ULONG& ret, ULONG init, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));//-- by iknow... 2006.5.11 --// memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		ret = (ULONG)_ttol(buffer);
	else
		ret = init;
}

// init 형태 _T("(%d,%d)")
void _LoadPro(LPCTSTR section, LPCTSTR title, CPoint& ret, LPCTSTR init, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	
	int nRead = 0;
	if (buffer[0])
		nRead = _stscanf(buffer, _T("(%d,%d)"), &ret.x, &ret.y);
	if (nRead!=2)
		_stscanf(init, _T("(%d,%d)"), &ret.x, &ret.y);
}

// init 형태 _T("(%d,%d,%d,%d)")
void _LoadPro(LPCTSTR section, LPCTSTR title, CRect& ret, LPCTSTR init, LPCTSTR inifile)
{
	TCHAR buffer[256] = {0};
	memset(buffer, 0, sizeof(buffer));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);

	int nRead = 0;
	if (buffer[0])
		nRead = _stscanf(buffer, _T("(%d,%d,%d,%d)"), &ret.top, &ret.left, &ret.bottom, &ret.right);
	if (nRead!=4)
		_stscanf(init, _T("(%d,%d,%d,%d)"), &ret.top, &ret.left, &ret.bottom, &ret.right);
}
