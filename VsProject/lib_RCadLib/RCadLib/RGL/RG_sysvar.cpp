#include "stdafx.h"

//----------------------------------------------------------------
// Short 타입의 시스템 변수값을 가져오고 설정한다.
//----------------------------------------------------------------
bool rg_VarGetShort(const TCHAR *sym, int &s)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return false;
   s = rbb.resval.rint;
   
   return TRUE;
}
bool rg_VarSetShort(const TCHAR *sym, short s)
{
   struct resbuf rbb;

   rbb.restype=RTSHORT;
   rbb.resval.rint=s;

   if(ads_setvar(sym,&rbb)!=RTNORM) return false;

   return true;
}

//----------------------------------------------------------------
// long 타입의 시스템 변수값을 가져오고 설정한다.
//----------------------------------------------------------------
bool rg_VarGetLong(const TCHAR *sym, long& l)
{
	struct resbuf rbb;

	if(ads_getvar(sym,&rbb)!=RTNORM) return false;
	l=rbb.resval.rlong;

	return true;
}
bool rg_VarSetLong(const TCHAR *sym, long l)
{
   struct resbuf rbb;

   rbb.restype=RTLONG;
   rbb.resval.rlong=l;

   if(ads_setvar(sym,&rbb)!=RTNORM) return false;

   return true;
}

//----------------------------------------------------------------
// real 타입의 시스템 변수값을 가져오고 설정한다.
//----------------------------------------------------------------
bool rg_VarGetReal(const TCHAR *sym, ads_real& r)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return false;
   r = rbb.resval.rreal;

   return true;
}
bool rg_VarSetReal(const TCHAR *sym, ads_real r)
{
   struct resbuf rbb;

   rbb.restype=RTREAL;
   rbb.resval.rreal=r;

   if(ads_setvar(sym,&rbb)!=RTNORM) return false;

   return true;
}

//----------------------------------------------------------------
// string 타입의 시스템 변수값을 가져오고 설정한다.
//----------------------------------------------------------------
bool rg_VarGetString(const TCHAR *sym, LPTSTR str)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return false;
   _stprintf(str, _T("%s"), rbb.resval.rstring);
   free(rbb.resval.rstring);

   return true;
}

bool rg_VarGetString(const TCHAR *sym, CString& str)
{
	str.Empty();
	bool ret = rg_VarGetString(sym, str.GetBuffer(_MAX_PATH));
	str.ReleaseBuffer();
	return ret;
}

bool rg_VarSetString(const TCHAR *sym, const TCHAR *str)
{
   struct resbuf rbb;

   rbb.restype=RTSTR;
   rbb.resval.rstring = _tcsdup(str);
   int tmp = ads_setvar(sym,&rbb);
   free(rbb.resval.rstring);

   if(tmp!=RTNORM) return false;

   return true;
}

//----------------------------------------------------------------
// name 타입의 시스템 변수값을 가져오고 설정한다.
//----------------------------------------------------------------
bool rg_VarGetName(const TCHAR *sym, ads_name& name)
{
	struct resbuf rbb;

	if(ads_getvar(sym,&rbb)!=RTNORM) return false;
	name[0]=rbb.resval.rlname[0];
	name[1]=rbb.resval.rlname[1];

	return true;
}
bool rg_VarSetName(const TCHAR *sym, ads_name name)
{
   struct resbuf rbb;

   rbb.restype=RTENAME;
   rbb.resval.rlname[0]=name[0];
   rbb.resval.rlname[1]=name[1];

   if(ads_setvar(sym,&rbb)!=RTNORM) return false;

   return true;
}

//----------------------------------------------------------------
// Point 타입의 시스템 변수값을 가져오고 설정한다.
//----------------------------------------------------------------
bool rg_VarGetPoint(const TCHAR *sym, ads_point& pt)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return false;
   ads_point_set(rbb.resval.rpoint, pt);

   return true;
}
bool rg_VarSetPoint(const TCHAR *sym, ads_point pt)
{
   struct resbuf rbb;

   rbb.restype=RTPOINT;
   ads_point_set(pt,rbb.resval.rpoint);

   if(ads_setvar(sym,&rbb)!=RTNORM) return false;

   return true;
}

//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////

//----------------------------------------------------------------
// VIEWSIZE 시스템 변수의 값을 리턴한다.
//----------------------------------------------------------------
int	rg_GetViewSize() 
{ 
	int iVar;
	rg_VarGetShort(_T("VIEWSIZE"), iVar);
	return iVar;
}

//----------------------------------------------------------------
// SCREENSIZE 시스템 변수의 폭(width)만 리턴한다.
//----------------------------------------------------------------
double	rg_GetScreenWidth() 
{ 
	ads_point pVar;
	rg_VarGetPoint(_T("SCREENSIZE"), pVar);
	return pVar[0];
}

//----------------------------------------------------------------
// SCREENSIZE 시스템 변수의 높이(height)만 리턴한다.
//----------------------------------------------------------------
double	rg_GetScreenHeight() 
{ 
	ads_point pVar;
	rg_VarGetPoint(_T("SCREENSIZE"), pVar);
	return pVar[1];
}

//--- 현재 화면의 Min/Max를 얻는다.
void rg_GetScreenMBox(AcGePoint3d& min, AcGePoint3d& max)
{
	ads_point pcen;
	double scrnx, scrny;
	double vwszx, vwszy;

	rg_VarGetPoint(_T("VIEWCTR"), pcen);      // view center
	
	scrnx=rg_GetScreenWidth();
	scrny=rg_GetScreenHeight();
	rg_VarGetReal(_T("VIEWSIZE"), vwszy);
	vwszx = (scrnx * vwszy)/scrny;

	min.set(pcen[0] - (vwszx/2.0), pcen[1] - (vwszy/2.0), 0);
	max.set(pcen[0] + (vwszx/2.0), pcen[1] + (vwszy/2.0), 0);
}

//----------------------------------------------------------------
// cmdecho 시스템 변수의 값을 설정한다.
//----------------------------------------------------------------
void rg_CmdEchoOnOff(int value)
{
	rg_VarSetShort(_T("cmdecho"), value);
}

//----------------------------------------------------------------
// blipmode 시스템 변수의 값을 설정한다.
//----------------------------------------------------------------
void rg_BlipModeOnOff(int value)
{
	rg_VarSetShort(_T("blipmode"), value);
}

//----------------------------------------------------------------
// pickbox 시스템 변수의 값을 설정한다.
//----------------------------------------------------------------
void rg_PickBoxSet(int value)
{
	rg_VarSetShort(_T("pickbox"), value);
}

//----------------------------------------------------------------
// osmode 시스템 변수의 값을 설정한다.
//----------------------------------------------------------------
void rg_OsModeSet(int value)
{
	rg_VarSetShort(_T("osmode"), value); 
}
