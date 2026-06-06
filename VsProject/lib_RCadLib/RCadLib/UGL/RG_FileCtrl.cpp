// FileCtrol.cpp : implementation of the Drawing class
//

#include "stdafx.h"
//#include "RG_FileCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define IsLegalCodePage(cp) (cp == CP_ACP || cp == CP_MACCP || cp == CP_OEMCP || cp == CP_SYMBOL || cp == CP_THREAD_ACP || cp == CP_UTF7 || cp == CP_UTF8 || IsValidCodePage(cp))

/////////////////////////////////////////////////////////////////////////////
// RgFileCtrl
/////////////////////////////////////////////////////////////////////////////
RgFileCtrl::RgFileCtrl()
{
	m_OpenStatus = false;
	m_bTabConvert = false;
	m_string = NULL;
}

RgFileCtrl::~RgFileCtrl()
{
	if(m_string)
		delete [] m_string;

	fileClose();
}

void RgFileCtrl::fileClose()
{
	if (m_OpenStatus)
		fclose(m_fp);
}

BOOL RgFileCtrl::readOpen(LPCTSTR sFile)
{
	return open(sFile, _T("r"));
}

BOOL RgFileCtrl::writeOpen(LPCTSTR sFile)
{
	return open(sFile, _T("w"));
}

BOOL RgFileCtrl::open(LPCTSTR sFile, LPCTSTR smode)
{
	fileClose();
	
	m_OpenStatus = true;
	if(!(m_fp = _tfopen(sFile, smode)))
		m_OpenStatus = false;
	return m_OpenStatus;
}


double RgFileCtrl::convfloat(LPCTSTR sval)
{
	TCHAR sp[256] = {0};
	_stprintf(sp, _T("%s"), sval);

	if (sval[0]==_T('-'))
		return(-1*_tstof(sp+1));
	else
		return(_tstof(sp));
}

int RgFileCtrl::convint(LPCTSTR sval)
{
	TCHAR sp[256]= {0};
	_stprintf(sp, _T("%s"), sval);

	if (sval[0]==_T('-'))
		return(-1*_ttoi(sp+1));
	else
		return(_ttoi(sp));
}

int RgFileCtrl::getString(CString& str)
{
	char sbuffer[1024] = {0};
	str = _T("");
		
	if(fgets(sbuffer, 1024, m_fp)==NULL) return FALSE;  // error
	
	size_t len_buf=strlen(sbuffer)-1;
	if(len_buf>=0) *(sbuffer+len_buf) = '\0';
	else sbuffer[0]='\0';
		
#ifdef _UNICODE
	str = CA2T(sbuffer);
#else
	str = sbuffer;
#endif	
	return TRUE;
}

/*
int RgFileCtrl::getString(CString& str, TCHAR split)
{
	TCHAR ch = _T('0');
	str = _T("");
	
	ch=_gettc(m_fp);
	if(feof(m_fp))
		return FALSE;

	for(int in=0; TRUE; in++){
		switch(ch){
			case 10 :
				return 10;
			default :
				if (ch==split)
					return TRUE;
				if (ch==9 && m_bTabConvert)
					str += _T("    ");
				else{
					str += ch;
				}
				break;	
			}

		ch=_gettc(m_fp);
		if(feof(m_fp))
			return TRUE;
	}
}
*/

BOOL RgFileCtrl::next()
{
	CString s;
	return getString(s);
}

BOOL RgFileCtrl::nextLine()
{
	CString s;
	return getString(s);
}

BOOL RgFileCtrl::FindString(LPCTSTR sFild, bool bMask)
{
	if (!bMask)
		fseek(m_fp,0,SEEK_SET);  //--- goto Top of file

	CString s;
	int ret;
	while(true){
		ret = getString(s);
		if (ret==false)
			break;
		else if (bMask && s.Left(1)==_T("#"))
			break;
		else if (s==_T("#END"))
			break;
		else if (s==sFild)
			return true;
		else if (ret!=10)
			nextLine();
		}
	return false;
}

int RgFileCtrl::getInt()
{
	CString s;
	if (getString(s)==FALSE || s[0]==_T('#') || s[0]==_T('['))
		return IF_ERROR;
	
	return convint(s);
}

double RgFileCtrl::getReal()
{
	CString s;
	if (getString(s)==FALSE || s[0]==_T('#') || s[0]==_T('['))
		return RF_ERROR;

	return convfloat(s);
}


void RgFileCtrl::setFild(LPCTSTR lpsFild)
{
	m_fild = lpsFild;
}


int RgFileCtrl::getFild(LPCTSTR sFild, CString& String)
{
	//---- 지정하는 항목으로 이동한다..
	if (!FindString(m_fild))
		return false;

	//---- 항목 이후에서 sFild 이름을 찾는다.
	if (!FindString(sFild, true))
		return false;
	return getString(String);
}


BOOL RgFileCtrl::putString(LPCTSTR str)
{
	char* svalue;
	svalue = ConvertWcharTochar(str); // ASCII Format으로 고정
	if (fputs(svalue, m_fp))
		return false;
	return true;
}

BOOL RgFileCtrl::putStringf(PTSTR sz,...)
{
	TCHAR ach[5000] = {0};
    va_list args;
    va_start(args, sz); 
    _vstprintf(ach, sz, args); /* Format the string */

	return putString(ach);
}

void RgFileCtrl::ConvertcharToWchar(const char* from, LPTSTR to, UINT codepage)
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

char* RgFileCtrl::ConvertWcharTochar(LPCTSTR from, UINT codepage)
{
	if(m_string)
		delete [] m_string;

	m_string = new char[1024];
	memset(m_string, 0, 1024);

#ifdef _UNICODE

	ASSERT(IsLegalCodePage(codepage));
	
	int alen = 	WideCharToMultiByte(codepage, 0, from, -1, NULL, 0, NULL, NULL);
	
	char* abuffer = new char[alen+2]; 
	WideCharToMultiByte(codepage, 0, from, -1, abuffer, alen, NULL, NULL);

	strcat(m_string, abuffer);
	delete [] abuffer;

#else
	strcat(m_string, from);
#endif

	return m_string;
}


