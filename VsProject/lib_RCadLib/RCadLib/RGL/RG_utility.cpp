#include "stdafx.h"
//#include "..\\RG_Header.h"

//---- Selection_Set를 UcEntIdArray로 변환한다.

RgEntIdArray rg_ss2ObjectArray(ads_name ssname)
{
	RgEntIdArray idArry;
	if (rg_isEmpty(ssname))
		return idArry;

    long len = rg_getSSlength(ssname);
    AcDbObjectId objId;
    ads_name ename;

	for (int in=0; in<len; in++){
		if (acedSSName(ssname, in, ename)==RTNORM && rg_getEntId(ename, objId)){
			idArry.Append(objId);
			}
		}
	return idArry;
}


BOOL rg_ss2ObjectArray(ads_name ssname, AcDbObjectIdArray& objIdArr)
{
	objIdArr.removeAll();

	if (ssname[0]==0L && ssname[1]==0L)
		return FALSE;

	long sslen;
	if (acedSSLength(ssname, &sslen) != RTNORM)
		return FALSE;

	AcDbObjectId objId;
	ads_name ename;

	for (int in=0; in<sslen; in++){
		if (acedSSName(ssname, in, ename)==RTNORM && acdbGetObjectId(objId, ename)==Acad::eOk){
			objIdArr.append(objId);
		}
	}

	return TRUE;
}

//---- UcEntIdArray를 Selection_Set로 변환한다.

void rg_ObjectArray2ss(RgEntIdArray& idArr, ads_name eset)
{
	ads_name ename;
	ads_ssadd(NULL,NULL,eset);

	for (int in=0; in<idArr.Length(); in++){
		rg_getEntName(idArr[in], ename);
		ads_ssadd(ename,eset,eset);
		}
}


RgEntIdArray rg_getEntIdArray(AcDbObjectIdArray& ids)
{
	RgEntIdArray IdArr;
	for (int in=0; in<ids.length(); in++)
		IdArr.Append(ids[in]);
	return IdArr;
}


AcDbObjectIdArray rg_getAcDbObjectIdArray(RgEntIdArray& idArr)
{
	AcDbObjectIdArray ids;
	for (int in=0; in<idArr.Length(); in++)
		ids.append(idArr[in]);
	return ids;
}

//--- 현재 도면의 FullPath를 리턴한다.

CString rg_getCurDwgFile()
{
	CString sName, sPath;
	rg_getSysVar(_T("DWGNAME"), sName);
	rg_getSysVar(_T("DWGPREFIX"), sPath);

	return (sPath+sName);
}


CString rg_getCurDwgName()
{
	CString sName;
	rg_getSysVar(_T("DWGNAME"), sName);

	return sName;
}


CString rg_getProductName()
{
	CString productName;
	LPCTSTR pRegKey=acdbHostApplicationServices()->getRegistryProductRootKey();
	
	rg_GetRegValue(HKEY_LOCAL_MACHINE, pRegKey, _T("ProductName"), productName);

	return productName;
}

//--- 화면을 Invalid 하게 한다.

void rg_acadInvalidate()
{
	CRect rect;
	GetWindowRect(adsw_acadMainWnd(), &rect);
	InvalidateRect(adsw_acadMainWnd(), &rect, false);
}

//--- 명령어를 set한다.

void rg_SetCommandString(LPCTSTR lpCommand, BOOL bRedraw)
{
	CString cmd = rg_SetStringSlash(lpCommand, false);
	COPYDATASTRUCT cmdMsg;
	cmdMsg.dwData = (DWORD)1;
	cmdMsg.cbData = (DWORD)_tcslen(cmd) + 1;
	cmdMsg.lpData = cmd.GetBuffer(cmd.GetLength()+1);

	SendMessage(adsw_acadMainWnd(), WM_COPYDATA, (WPARAM)adsw_acadMainWnd(), 
					(LPARAM)&cmdMsg);
	if (bRedraw)
		rg_acadInvalidate();
}

//--- 명령을 중지시킨다.

void rg_SetCommandAbort(BOOL bRedraw)
{
    CWnd *pAcadWnd = acedGetAcadDockCmdLine();
	pAcadWnd->SendMessage(WM_CHAR, (TCHAR)27, 0);
	if (bRedraw)
		pAcadWnd->Invalidate();
}


//--- AcadCOlorDlg
//    defcolor : default color
//    bylayColor : bylayer color

int rg_GetAcadColor(short defcolor, short bylayColor)
{
	struct resbuf *arglist, *rslt=NULL; 
	short color=defcolor;

	arglist = ads_buildlist(RTSTR, _T("acad_colordlg"), 
							RTSHORT, defcolor, RTSHORT, bylayColor, 0);
	if (arglist != NULL)
	{
		int rc = ads_invoke(arglist, &rslt);
		if (rc == RTNORM && rslt!=NULL)
			color = rslt->resval.rint;

		ads_relrb(rslt);
		ads_relrb(arglist);
	}

	return color;
}


void rg_GetRGB(int color, int& R, int& G, int& B)
{
	unsigned long tmpColor = acedGetRGB(color);

	R = GetRValue(tmpColor);
	G = GetGValue(tmpColor);
	B = GetBValue(tmpColor);
}


COLORREF rg_GetRGB(int color)
{
	int r,g,b;
	rg_GetRGB(color,r,g,b);
	return RGB(r,g,b);
}

//--- application 디렉토리얻기

CString rg_getAppPath(HINSTANCE hInstance)
{
	TCHAR szFullPath[MAX_PATH] = {0};
	TCHAR szDir[_MAX_DIR] = {0};
	TCHAR szDrive[_MAX_DRIVE] = {0};

	::GetModuleFileName(hInstance, szFullPath, MAX_PATH);
	_tsplitpath(szFullPath, szDrive, szDir, NULL, NULL);
	CString spath;
	spath.Format(_T("%s%s"), szDrive, rg_getFilePath(szDir));

	return spath;
}

//--- 현재 디렉토리 변경

CString rg_setCurWorkPath(LPCTSTR spath)
{
	TCHAR sCurDir[256] = {0};
	::GetCurrentDirectory(255,sCurDir);
	::SetCurrentDirectory(spath);
	return CString(sCurDir);
}


CString rg_getArgument()
{
	CString str = GetCommandLine();
	str.TrimLeft();
	str.TrimRight();
	if (str.Find(_T("\""))!=0)	// 첫번째가 "가 아니면
		return CString("");

	str = str.Mid(1,str.GetLength()-1);
	int ipos = str.Find(_T("\""));
	if (ipos!=-1)
		str = str.Mid(ipos+1);
	str.TrimLeft();
	if (str.GetLength()<3)
		return CString(_T(""));
	str = str.Mid(1, str.GetLength()-2);

	return str;
}

//----- 

void rg_strsplit(CString sdata, RgStringArray& slist, TCHAR split, BOOL bTrim)
{
	int ipos;
	CString stok = _T("");
	slist.RemoveAll();
	while(true){
		ipos = sdata.Find(split);
		if (ipos==-1)
			break;
		stok = sdata.Left(ipos);
		if (bTrim)
			stok.TrimLeft();
		slist.Append(stok);
		sdata = sdata.Right( sdata.GetLength()-ipos-1 );
	}
	slist.Append(sdata);
}

//--- 문자 리스트 중에 속한 index를 찾는다.

int rg_getStrIndex(RgStringArray& slist, CString string)
{
	CString str;
	for (int in=0; in<slist.Length(); in++)
	{
		if (string.CompareNoCase(slist[in])==0)
			return in;
	}
	return -1;
}


void rg_strtrim(CString& str)
{
	str.TrimLeft();
	str.TrimRight();
}


void rg_strtrim(RgStringArray& slist)
{
	for (int in=0; in<slist.Length(); in++)
		rg_strtrim(slist[in]);
}

//────────────────────────────────────────────
//  string에서 split를 찾아서 trim 한다.
//  start=0  : 처음부터
//       =-1 : 끝에서
//  dir=+1   : 앞부분
//     =-1   : 뒷부분
//

CString rg_strTrim(CString string, int start, TCHAR split, int dir)
{
	int ipos = (start==-1 ? string.ReverseFind(split) : string.Find(split, start));
	if (ipos==-1)
		return string;

	CString str;
	if (dir==-1) str = string.Left(ipos);
	else		 str = string.Right(string.GetLength() - ipos -1);
	return str;
}


double rg_atof(LPCTSTR sval)
{
	if (_tcslen(sval)==0)
		return 0;

	TCHAR* sp = (TCHAR*)sval;
	if (sval[0]==_T('-'))
		return(-1*_tstof(sp+1));
	else
		return(_tstof(sp));
}


int rg_atoi(LPCTSTR sval)
{
	if (_tcslen(sval)==0)
		return 0;

	TCHAR* sp = (TCHAR*)sval;
	if (sval[0]==_T('-'))
		return(-1*_ttoi(sp+1));
	else
		return(_ttoi(sp));
}


long rg_atol(LPCTSTR sval)
{
	if (_tcslen(sval)==0)
		return 0;

	TCHAR* sp = (TCHAR*)sval;
	if (sval[0]==_T('-'))
		return(-1*_ttol(sp+1));
	else
		return(_ttol(sp));
}


BOOL rg_atob(CString sval)
{
	if (sval.CompareNoCase(_T("true"))==0)
		return true;
	else if (sval.CompareNoCase(_T("yes"))==0)
		return true;
	return rg_atoi(sval);
}


CString rg_itoa(int val)
{
	CString str;
	str.Format(_T("%d"), val);
	return str;
}

 
CString rg_btoa(BOOL val)
{
	CString str = (val ? _T("TRUE") : _T("FALSE"));
	return str;
}


int rg_dtoi(double val)
{
	CString str = rg_strFtos(rg_floor(val));
	return rg_atoi(str);
}

//--- str이 숫자이면 자리수를 리턴한다.

int rg_isDigit(CString str)
{
	int CNT = str.GetLength();
	if (CNT==0)
		return 0;
	int start=0;
	int dir = 1;
	if (str.GetAt(0)==_T('-')) { dir=-1; start=1;}
	else if (str.GetAt(0)==_T('+')) { dir=+1; start=1;}

	for (int in=start; in<CNT; in++)
	{
		TCHAR chr = str.GetAt(in);
		if (chr!=_T('.') && _istdigit(chr)==0)
			return 0;
	}
	return (CNT-start);
}


int rg_isAlpha(CString str, BOOL bBig)
{
	int in = 0;
	for(in = 0; in<str.GetLength(); in++)
	{
		if(bBig)
		{
			if( str[in] < 'A'  && 'Z' < str[in])
				return 0;
		}
		else
		{
			if( str[in] < 'a'  && 'z' < str[in])
				return 0;
		}
	}

	return str.GetLength();
}

//---- FullPath 에서 패스를 리턴한다.

CString rg_getFilePath(CString spath, TCHAR split)
{
	CString sdir;
	sdir = spath.Left( spath.ReverseFind(split) );
	// "C:" 드라이브 이면
	if (sdir.GetLength()==2 && sdir.GetAt(1)==_T(':'))
		sdir += _T("\\");

	return sdir;
}

//---- FullPath 에서 이름을 리턴한다.

CString rg_getFileName(CString spath, TCHAR split)
{
	int ipos = spath.ReverseFind(split);
	if (ipos==-1)
		return spath;

	CString sName;
	sName = spath.Right( spath.GetLength() - ipos -1 );
	return sName;
}

//---- FullPath 에서 이름을 리턴한다.

CString rg_getFileNameExt(CString spath, BOOL bExtern, TCHAR split)
{
	CString sName = rg_getFileName(spath, split);
	if (!bExtern && sName.ReverseFind(_T('.'))!=-1)
		sName = rg_getFilePath(sName, _T('.'));
	return sName;
}

//---- FullPath 에서 화일확장자를 리턴한다.

CString rg_getFileExt(CString sfName)
{
	int index = sfName.ReverseFind(_T('.'));
	if (index!=-1)
		sfName = sfName.Mid(index);
	return sfName;
}


//---- FullPath 에서 끝에 "\\'가 있으면 없앤다.

CString rg_getFilePathNoEnd(CString spath, TCHAR split)
{
	if (spath.Right(1)==split)
	{
		if (spath.GetLength()==3 && spath.GetAt(1)==_T(':'))
			return spath.Mid(0,2);
		return rg_getFilePath(spath, split);
	}
	return spath;
}


//---- "C:\program~1\AutoCAD~1" => C:\Prorgram Files\AutoCAD 2000

DWORD rg_getLongPathName(CString strShortPath, CString& strLongPath)
{
  int iFound = strShortPath.ReverseFind(_T('\\'));
  if (iFound > 1)
  {
    // recurse to peel off components
    //
    if (rg_getLongPathName(strShortPath.Left(iFound), strLongPath) > 0)
    {
      strLongPath += _T('\\');

      if (strShortPath.Right(1) != _T("\\"))
      {
        WIN32_FIND_DATA findData;

        // append the long component name to the path
        //
        if (INVALID_HANDLE_VALUE != ::FindFirstFile(strShortPath, &findData))
        {
          strLongPath += findData.cFileName;
        }
        else
        {
          // if FindFirstFile fails, return the error code
          //
          strLongPath.Empty();
          return 0;
        }
      }
    }
  }
  else
  {
    strLongPath = strShortPath;
  }

  return strLongPath.GetLength();
}

//---- 문자열을 width에 맞게 줄인다.

CString rg_getShortString(CDC* pDC, CString string, int width)
{
	if (pDC->GetTextExtent(string).cx <= width)
	{
		return CString((LPCTSTR)string);
	}

	CString str, szDots = _T("...");
	int nAddLen = pDC->GetTextExtent(szDots).cx;

	for (int i=string.GetLength()-1; i>0; i--)
	{
		str.Format(_T("%s%s"), string.Mid(0, i), szDots);
		if ((pDC->GetTextExtent(str).cx + nAddLen) <= width)
		{
			return str;
		}
	}
	return szDots;
}

void rg_ConvertcharToWchar(const char* from, LPTSTR to, UINT codepage)
{
#ifdef _UNICODE
	
	to = _T("");
	ASSERT(IsLegalCodePage(codepage));
 
	int wlen = MultiByteToWideChar( codepage, 0, from, -1, NULL, 0);

	wchar_t* wbuffer = new wchar_t[wlen+2];

    MultiByteToWideChar(codepage, 0, from, -1, wbuffer, wlen);
	
	to = wbuffer;

	delete [] wbuffer;
#else
	strcat(to, from);
#endif
}

void rg_ConvertWcharTochar(LPCTSTR from, char* to, UINT codepage)
{
	memset(to, 0, 1024);

#ifdef _UNICODE

	ASSERT(IsLegalCodePage(codepage));
	
	int alen = 	WideCharToMultiByte(codepage, 0, from, -1, NULL, 0, NULL, NULL);
	
	char* abuffer = new char[alen+2]; 
	WideCharToMultiByte(codepage, 0, from, -1, abuffer, alen, NULL, NULL);

	strcat(to, abuffer);
	delete [] abuffer;

#else
	strcat(to, from);
#endif

}

#include <io.h>

BOOL rg_ExistFile(LPCTSTR sFilePath)
{
	WIN32_FIND_DATA fd;
	HANDLE hFind = FindFirstFile( sFilePath, &fd );
	if ( hFind != INVALID_HANDLE_VALUE )
		FindClose( hFind );
	return hFind != INVALID_HANDLE_VALUE;
}


int rg__MessageBox(CWnd* pWnd, LPCTSTR sCaption, CString str, UINT nType)
{
	pWnd = (pWnd==NULL ? AfxGetMainWnd() : pWnd);
	CString scap;
	if (!sCaption)
	{
		pWnd->GetWindowText(scap);
		int ipos = scap.Find(_T('-'));
		if (ipos!=-1)
			scap = scap.Mid(0, ipos);
		sCaption = scap;
	}
	return pWnd->MessageBox(str, sCaption, nType);
}



void rg_MessageBox(CWnd* pWnd, LPCTSTR sCaption, LPTSTR sz,...)
{
	TCHAR ach[512]={0};
    va_list args; 
    va_start(args, sz); 
    _vstprintf(ach, sz, args);
	rg__MessageBox(pWnd, sCaption, ach, MB_ICONEXCLAMATION|MB_OK);
}


void rg_MessageBox(CWnd* pWnd, LPCTSTR sCaption, LPCTSTR lpstr)
{
	rg__MessageBox(pWnd, sCaption, lpstr, MB_ICONEXCLAMATION|MB_OK);
}


int rg_MessageBoxYesNo(CWnd* pWnd, LPCTSTR sCaption, LPTSTR sz,...)
{
	TCHAR ach[512] = {0};
    va_list args; 
    va_start(args, sz); 
    _vstprintf(ach, sz, args);
	return rg__MessageBox(pWnd, sCaption, ach, MB_ICONQUESTION|MB_YESNO);
}


int rg_MessageBoxYesNo(CWnd* pWnd, LPCTSTR sCaption, LPCTSTR lpstr)
{
	return rg__MessageBox(pWnd, sCaption, lpstr, MB_ICONQUESTION|MB_YESNO);
}


int rg_MessageBoxYesNoCancel(CWnd* pWnd, LPCTSTR sCaption, LPTSTR sz,...)
{
	TCHAR ach[512] = {0};
    va_list args; 
    va_start(args, sz); 
    _vstprintf(ach, sz, args);

	return rg__MessageBox(pWnd, sCaption, ach, MB_ICONQUESTION|MB_YESNOCANCEL);
}


int rg_MessageBoxYesNoCancel(CWnd* pWnd, LPCTSTR sCaption, LPCTSTR lpstr)
{
	return rg__MessageBox(pWnd, sCaption, lpstr, MB_ICONQUESTION|MB_YESNOCANCEL);
}


void rg_MessageBox(LPTSTR sz,...)
{
	TCHAR ach[512] = {0};
    va_list args; 
    va_start(args, sz); 
    _vstprintf (ach, sz, args);
	AfxMessageBox(ach);
}

//────────────────────────────────────────────
//	xmcStrFtos
//────────────────────────────────────────────
//	실수값을 반올림하여 문자열로 변환한다.
//  value  : 실수값
//  ndigit : 소수점 이하 자리수
//  str    : 결과값
//────────────────────────────────────────────


CString rg_strFtos(double value, int ndigit)
{
	CString str;
	int mok,dec,i;
	TCHAR temp[50] = {0},tstr[50] = {0};
	double rval;

	BOOL bZero=false;
	if (ndigit<0)
		bZero = true;
	ndigit = abs(ndigit);

	mok=(int)value;
	_stprintf(temp,_T("%d"),mok);
	dec=(int)_tcslen(temp);

	if(value != 0)
		rval=ROUNDN(value,ndigit);
	else
		rval = value;

	_stprintf(temp,_T("%f"),rval);

	temp[dec+ndigit+1]=_T('\0');

	if(rval>=0) _stprintf(tstr,_T("%s"),temp);
	else{
	  tstr[0]=_T('-');
	  for(i=0;i<(int)_tcslen(temp);i++) tstr[i+1]=temp[i+1];
	  tstr[i+1]=_T('\0');
	}
	if(ndigit==0) tstr[_tcslen(tstr)-1]=_T('\0');
	str=tstr;

	if (!bZero && str.ReverseFind(_T('.'))!=-1)
	   rg_strDelZero(str);
   return str;
}

//────────────────────────────────────────────
//	xmcStrDelZero
//────────────────────────────────────────────
//	문자열의 끝에 붙어있는 '0'을 제거한다.
//────────────────────────────────────────────

void rg_strDelZero(CString& str)
{
	int CNT = str.GetLength();
	for (int in=CNT-1; in>=0; in--)
	{
		TCHAR chr = str.GetAt(in);
		if (chr!=_T('0'))
		{
			if (in>0 && str.GetAt(in)==_T('.'))
				str = str.Left(in);
			break;
		}
		str = str.Left(in);
	}
}

//────────────────────────────────────────────
//	xmcStrFtos
//────────────────────────────────────────────
//	실수값을 문자열로 변환한다.(끝에 '0'은 모두 제거)
//  value  : 실수값
//  str    : 결과값
//────────────────────────────────────────────

CString rg_strFtos(double value)
{
	CString str;
	str.Format(_T("%f"), value);
	rg_strDelZero(str);
	return str;
}

//--- value를 각 Unit에 맞게 문자로 변경한다.
//

CString rg_strUnitValue(double value, int idigit, UNITS& Units)
{
	if (Units.iDispMode==UT_DECIMAL)  // mm or decimal
	{
		return rg_strFtos(value, idigit);
	}
	else if (Units.iDispMode==UT_ARCHI)  // feet-inch
	{
		int    feet = (int)(value/12);
		double inch = value - feet*12;

		CString str;
		if (feet==0) str.Format(_T("%s\""), rg_strFracttion(inch));
		else if (inch==0) str.Format(_T("%d'"), feet);
		else str.Format(_T("%d'-%s\""), feet, rg_strFracttion(inch));
		return str;
	}
	else// if (Units.iDispMode==UT_FRACT)  // feet-inch
	{
		CString str = rg_strFracttion(value);
		return str;
	}
}


//--- 문자를 각 Unit에 맞게 실수로 변경한다.
//

BOOL rg_convUnitValue(CString str, double& rval, UNITS& Units)
{
	str.TrimLeft();
	str.TrimRight();

	if (Units.iUnitMode==0 || Units.iDispMode==UT_DECIMAL)  // mm or decimal
	{
		rval = rg_atof(str);
	}
	else if (Units.iDispMode==UT_ARCHI) // feet-inch
	{
		int ipos = str.Find(_T('-'));
		CString sfeet,sinch;
		if (ipos!=-1)
		{
			sfeet = str.Mid(0,ipos);
			sinch = str.Mid(ipos+1);
		}
		else
		{
			if (str.Find(_T('\''))!=-1) // feet문자 가 있으면
			{
				sfeet = str;
				sinch = _T("0\"");
			}
			else
			{
				sfeet = _T("0'");
				sinch = str;
			}
		}

		sfeet.TrimLeft();
		sfeet.TrimRight();
		//
		sinch.TrimLeft();
		sinch.TrimRight();

		int CNT;
		//
		CNT = sfeet.GetLength();
		if (CNT && sfeet.GetAt(CNT-1)==_T('\''))
			sfeet = sfeet.Mid(0,CNT-1);
		//
		CNT = sinch.GetLength();
		if (CNT && sinch.GetAt(CNT-1)==_T('\"'))
			sinch = sinch.Mid(0,CNT-1);

		rval = rg_atof(sfeet)*12 + rg_Fracttion2float(sinch);
	}
	else if (Units.iDispMode==UT_FRACT) // feet-inch
	{
		int ipos = str.Find(_T(' '));
		CString s1,s2;
		if (ipos!=-1)
		{
			s1 = str.Mid(0,ipos);
			s2 = str.Mid(ipos+1);
		}
		else
		{
			s1 = str;
			s2 = _T("");
		}
		s1.TrimLeft();
		s1.TrimLeft();

		s2.TrimRight();
		s2.TrimRight();

		rval = rg_atof(s1)*12 + rg_Fracttion2float(s2);
	}

	return true;
}

//--- 분수가 포함된 문자를 실수로 변환한다.
//
//    "1 1/4" => 1.25
//

double rg_Fracttion2float(CString str)
{
	int ipos = str.Find(_T(' '));
	if (ipos==-1)
		return rg_atof(str);

	CString s1,s2,s21,s22;
	s1 = str.Mid(0,ipos); s1.TrimRight(); s1.TrimLeft();
	s2 = str.Mid(ipos+1); s2.TrimRight(); s2.TrimLeft();

	ipos = s2.Find(_T('/'));
	if (ipos==-1)
		return rg_atof(s1);

	s21 = s2.Mid(0,ipos); s21.TrimRight(); s21.TrimLeft();
	s22 = s2.Mid(ipos+1); s22.TrimRight(); s22.TrimLeft();

	double rval = rg_atof(s1) + rg_atof(s21)/rg_atof(s22);
	return rval;
}

//--- 실수를 분수가 포함된 분자형으로 바꾼다.
//
//     1.25 => "1 1/4"
//

CString rg_strFracttion(double rval)
{
	int sign = 1;
	if (rval<0)
	{
		sign=-1;
		rval*=-1;
	}

	CString str;
	double rfloor = rg_floor(rval);
	double round  = rfloor>=1 ? fmod(rval, rfloor) : rval;
	if (round==0)
	{
		str = rg_strFtos(rfloor);
	}
	else
	{
		int bunmo = 16;
		int bunza = (int)floor(bunmo*round + 0.5);

		while(true)
		{
			if (bunmo%2==0 && bunza%2==0)
			{
				bunmo /= 2;
				bunza /= 2; 
			}
			else break;
		}

		CString sbunsu;
		if (bunmo==bunza) rfloor++;
		else sbunsu.Format(_T("%d/%d"), bunza, bunmo);

		if (rfloor==0) str = sbunsu;
		else str.Format(_T("%s %s"), rg_strFtos(rfloor), sbunsu);
		str.TrimRight();
	}
	if (sign==-1)
		str.Insert(0, _T('-'));
	return str;
}


double rg_floor(double val)
{
	CString sval = rg_strFtos(val);
	if (sval.Find(_T('.'))==-1)
		return floor(val + 0.5);
	else
		return floor(val);
}

//--- 역슬래쉬<=>슬래쉬로 바꾼다.
//    bRevers=false : 슬래쉬로
//           =true  : 역슬래쉬로

CString rg_SetStringSlash(LPCTSTR lpstr, BOOL bRevers)
{
	CString str = lpstr;
	int CNT = str.GetLength();
	for (int in=0; in<CNT; in++)
	{
		if (bRevers && str.GetAt(in)==_T('/'))  // 역슬래쉬로
			str.SetAt(in, _T('\\'));
		else if (!bRevers && str.GetAt(in)==_T('\\')) // 슬래쉬로
			str.SetAt(in, +_T('/'));
	}
	return str;
}

//--- 문자열중에서 lpstr1를 lpstr2로 바꾼다.

CString rg_SetChangeString(CString str, CString str1, CString str2)
{
	CString s,sch,stp;
	int CNT = str.GetLength();
	for (int in=0; in<CNT; in++)
	{
		s.Format(_T("%c"), str.GetAt(in)); sch+=s;
		int index = sch.Find(str1);
		if (index!=-1)
		{
			stp = sch.Left(index);
			sch = stp + str2;
		}
	}
	return sch;
}

//--- 숫자로변환 가능한지 검사.

BOOL rg_isValidValue(LPCTSTR lpstr)
{
	if (!lpstr)
		return false;
	for (TCHAR* sp=(LPTSTR)lpstr; *sp; sp++)
	{
		if (*sp==_T('+') || *sp==_T('-') || *sp==_T('.'));
		else 
			if (_istalpha(*sp))
			return false;
	}
	return true;
}

//--- 현재 프린터의 종이크기를 얻는다.

void rg_getPrinterPageSize(CSize &pageSize, short& dmOrientation)
{
	CPrintInfo PrintInfo;
	pageSize = CSize(2100, 2960);		// default to A4
	if (AfxGetApp()->GetPrinterDeviceDefaults(&PrintInfo.m_pPD->m_pd))
	{
		if (PrintInfo.m_pPD->CreatePrinterDC() != NULL)
		{
			if (PrintInfo.m_pPD->m_pd.hDC == NULL)
				PrintInfo.m_pPD->CreatePrinterDC();
		
			// attach printer dc and retreive docSize
			CDC dcPrint;
			dcPrint.Attach(PrintInfo.m_pPD->m_pd.hDC);
			pageSize.cx = dcPrint.GetDeviceCaps(HORZSIZE);
			pageSize.cy = dcPrint.GetDeviceCaps(VERTSIZE);

			LPDEVMODE mode = PrintInfo.m_pPD->GetDevMode();
			dmOrientation = mode->dmOrientation;	// 인쇄종이 방향
		}
	}
}

//--- slist -> VARIANT

VARIANT rg_getVariant(RgStringArray& slist)
{
	VARIANT var;
	VariantInit(&var);
	var.parray = NULL;

	int CNT = slist.Length();
	SAFEARRAY* psa = SafeArrayCreateVector(VT_BSTR, 0, CNT);
	if (psa == NULL)
		return var;

	BSTR bstrTemp;
	HRESULT hr;
	for (long in=0; in<CNT; in++) 
	{
		bstrTemp = T2BSTR(slist[in]);
		if (FAILED(hr = SafeArrayPutElement(psa, &in, bstrTemp))) 
		{
			SafeArrayDestroy(psa);
			return var;
		}
	}

	var.vt = (VT_ARRAY | VT_BSTR);
	var.parray = psa;
	return var;
}


//--- Child Frame의 갯수를 얻는다.

int rg_GetMDICount(CMDIFrameWnd* pFrame)
{
	HWND hWnd = ::GetWindow(pFrame->m_hWndMDIClient, GW_CHILD);
	int in;
	for (in=0; hWnd != NULL; in++)
	{
		hWnd=::GetWindow(hWnd, GW_HWNDNEXT);
	}
	return in-1;
}


AcDb::LineWeight rg_GetLineWiehgt(CString str)
{
	if(str == _T("Default"))
		return AcDb::kLnWtByLwDefault;
	else if(str == _T("ByLayer"))
		return AcDb::kLnWtByLayer;
	else if(str == _T("ByBlock"))
		return AcDb::kLnWtByBlock;
	else if(str == _T("0.00"))
		return AcDb::kLnWt000;
	else if(str == _T("0.05"))
		return AcDb::kLnWt005;
	else if(str == _T("0.09"))
		return AcDb::kLnWt009;
	else if(str == _T("0.13"))
		return AcDb::kLnWt013;
	else if(str == _T("0.15"))
		return AcDb::kLnWt015;
	else if(str == _T("0.18"))
		return AcDb::kLnWt018;
	else if(str == _T("0.20"))
		return AcDb::kLnWt020;
	else if(str == _T("0.25"))
		return AcDb::kLnWt025;
	else if(str == _T("0.30"))
		return AcDb::kLnWt030;
	else if(str == _T("0.35"))
		return AcDb::kLnWt035;
	else if(str == _T("0.40"))
		return AcDb::kLnWt040;
	else if(str == _T("0.50"))
		return AcDb::kLnWt050;
	else if(str == _T("0.53"))
		return AcDb::kLnWt053;
	else if(str == _T("0.60"))
		return AcDb::kLnWt060;
	else if(str == _T("0.70"))
		return AcDb::kLnWt070;
	else if(str == _T("0.80"))
		return AcDb::kLnWt080;
	else if(str == _T("0.90"))
		return AcDb::kLnWt090;
	else if(str == _T("1.00"))
		return AcDb::kLnWt100;
	else if(str == _T("1.06"))
		return AcDb::kLnWt106;
	else if(str == _T("1.20"))
		return AcDb::kLnWt120;
	else if(str == _T("1.40"))
		return AcDb::kLnWt140;
	else if(str == _T("1.58"))
		return AcDb::kLnWt158;
	else if(str == _T("2.00"))
		return AcDb::kLnWt200;
	else if(str == _T("2.11"))
		return AcDb::kLnWt211;
	else
		return AcDb::kLnWtByLwDefault;
}


CString rg_GetLineWiehgt(AcDb::LineWeight acLW)
{
	switch(acLW)
	{
		case AcDb::kLnWtByLwDefault : return _T("Default");
		case AcDb::kLnWtByLayer : return _T("ByLayer");
		case AcDb::kLnWtByBlock : return _T("ByBlock");
		case AcDb::kLnWt000 : return _T("0.00");
		case AcDb::kLnWt005 : return _T("0.05");
		case AcDb::kLnWt009 : return _T("0.09");
		case AcDb::kLnWt013 : return _T("0.13");
		case AcDb::kLnWt015 : return _T("0.15");
		case AcDb::kLnWt018 : return _T("0.18");
		case AcDb::kLnWt020 : return _T("0.20");
		case AcDb::kLnWt025 : return _T("0.25");
		case AcDb::kLnWt030 : return _T("0.30");
		case AcDb::kLnWt035 : return _T("0.35");
		case AcDb::kLnWt040 : return _T("0.40");
		case AcDb::kLnWt050 : return _T("0.50");
		case AcDb::kLnWt053 : return _T("0.53");
		case AcDb::kLnWt060 : return _T("0.60");
		case AcDb::kLnWt070 : return _T("0.70");
		case AcDb::kLnWt080 : return _T("0.80");
		case AcDb::kLnWt090 : return _T("0.90");
		case AcDb::kLnWt100 : return _T("1.00");
		case AcDb::kLnWt106 : return _T("1.06");
		case AcDb::kLnWt120 : return _T("1.20");
		case AcDb::kLnWt140 : return _T("1.40");
		case AcDb::kLnWt158 : return _T("1.58");
		case AcDb::kLnWt200 : return _T("2.00");
		case AcDb::kLnWt211 : return _T("2.11");
		default: return _T("Default");
	}
}
