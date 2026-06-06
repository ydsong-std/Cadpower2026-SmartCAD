#include "stdafx.h"
#include "aced.h"
#include "adslib.h"
#include "CVar.h"

short VarGetAcadVer(void)
{
   short ver;
   struct resbuf rbb;

   ads_getvar(_T("ACADVER"),&rbb);
   if(ads_wcmatch(rbb.resval.rstring,_T("12*"))==RTNORM)
      ver=ACADR12;
   else if(ads_wcmatch(rbb.resval.rstring,_T("13*"))==RTNORM)
      ver=ACADR13;
   //begin-lado
   else if(ads_wcmatch(rbb.resval.rstring,_T("14*"))==RTNORM)
      ver=ACADR14;
   else if(ads_wcmatch(rbb.resval.rstring,_T("15.06*"))==RTNORM)
      ver=ACAD2002;
   else if(ads_wcmatch(rbb.resval.rstring,_T("15*"))==RTNORM)
      ver=ACAD2000;
   //end-lado
   else
      ver=UNKNOWN;

   return ver;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetReal(const TCHAR *sym, ads_real r)
{
   struct resbuf rbb;

   rbb.restype=RTREAL;
   rbb.resval.rreal=r;
   if(ads_setvar(sym,&rbb)!=RTNORM) return FALSE;
   return TRUE;
}

BOOL VarGetReal(const TCHAR *sym, ads_real& r)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return FALSE;
   r = rbb.resval.rreal;
   return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetPoint(const TCHAR *sym, ads_point pt)
{
   struct resbuf rbb;

   rbb.restype=RTPOINT;
   ads_point_set(pt,rbb.resval.rpoint);
   if(ads_setvar(sym,&rbb)!=RTNORM) return FALSE;
   return TRUE;
}

BOOL VarGetPoint(const TCHAR *sym, ads_point& pt)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return FALSE;
   ads_point_set(rbb.resval.rpoint, pt);
   return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetShort(const TCHAR *sym, short s)
{
   struct resbuf rbb;

   rbb.restype=RTSHORT;
   rbb.resval.rint=s;
   if(ads_setvar(sym,&rbb)!=RTNORM) return FALSE;
   return TRUE;
}

BOOL VarGetShort(const TCHAR *sym, int &s)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return FALSE;
   s = rbb.resval.rint;
   
   return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetString(const TCHAR *sym, const TCHAR *str)
{
   struct resbuf rbb;
   rbb.restype=RTSTR;
   rbb.resval.rstring = _tcsdup(str);
   int tmp = ads_setvar(sym,&rbb);
   free(rbb.resval.rstring);
   if(tmp!=RTNORM) return FALSE;
   return TRUE;
}

BOOL VarGetString(const TCHAR *sym, LPTSTR str)
{
   struct resbuf rbb;
   if(ads_getvar(sym,&rbb)!=RTNORM)
	   return FALSE;
   _stprintf(str, _T("%s"), rbb.resval.rstring);
   free(rbb.resval.rstring);
   return TRUE;
}
/*
BOOL VarGetString(char *sym, CString& str)
{
   struct resbuf rbb;

   if(ads_getvar(sym,&rbb)!=RTNORM) return FALSE;
   str.Format("%s", rbb.resval.rstring);
   return TRUE;
}
*/
/*----------------------------------------------------------------------------*/
BOOL VarSetLong(const TCHAR *sym, long l)
{
   struct resbuf rbb;

   rbb.restype=RTLONG;
   rbb.resval.rlong=l;
   if(ads_setvar(sym,&rbb)!=RTNORM) return FALSE;
   return TRUE;
}

BOOL VarGetLong(const TCHAR *sym, long& l)
{
	struct resbuf rbb;
	if(ads_getvar(sym,&rbb)!=RTNORM) return FALSE;
	l=rbb.resval.rlong;
	return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetName(const TCHAR *sym, ads_name name)
{
   struct resbuf rbb;

   rbb.restype=RTENAME;
   rbb.resval.rlname[0]=name[0];
   rbb.resval.rlname[1]=name[1];
   if(ads_setvar(sym,&rbb)!=RTNORM) return FALSE;
   return TRUE;
}

BOOL VarGetName(const TCHAR *sym, ads_name& name)
{
	struct resbuf rbb;
	if(ads_getvar(sym,&rbb)!=RTNORM) return FALSE;
	name[0]=rbb.resval.rlname[0];
	name[1]=rbb.resval.rlname[1];
	return TRUE;
}
