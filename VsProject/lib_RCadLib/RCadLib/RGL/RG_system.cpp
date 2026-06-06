#include "stdafx.h"
//#include "..\\RG_Header.h"


BOOL rg_setVar(LPCTSTR varName, const resbuf* newVal)
{
    CString str;
    if (acedSetVar(varName, newVal) == RTNORM){
        str.Format(_T("Could not set system variable \"%s\"."), varName);
        return true;
	    }
   
	return false;
}




BOOL rg_getSysVar(LPCTSTR varName, int& val)
{
    resbuf rb;
    if (acedGetVar(varName, &rb)== RTNORM) {
        ASSERT(rb.restype == RTSHORT);
        val = rb.resval.rint;
        return true;
	  }

    return false;
}


BOOL rg_getSysVar(LPCTSTR varName, double& val)
{
    resbuf rb;
    if (acedGetVar(varName, &rb) == RTNORM) {
        ASSERT(rb.restype == RTREAL);
        val = rb.resval.rreal;
        return true;
		}

    return false;
}


BOOL rg_getSysVar(LPCTSTR varName, CString& val)
{
    resbuf rb;
	
    if (acedGetVar(varName, &rb) == RTNORM) {
        ASSERT(rb.restype == RTSTR);
        val = rb.resval.rstring;
#ifndef SDS_MEMORY
        free(rb.resval.rstring);
#endif
        return true;
		}
	return false;
}


BOOL rg_getSysVar(LPCTSTR varName, RgPoint& val)
{
    resbuf rb;
    if (acedGetVar(varName, &rb) == RTNORM) {
		if (rb.restype == RTPOINT){
			val.Set(rb.resval.rpoint[X], rb.resval.rpoint[Y], 0);
			return true;
			}
		else if (rb.restype == RT3DPOINT){
	        val.Set(rb.resval.rpoint[X], rb.resval.rpoint[Y], rb.resval.rpoint[Z]);
			return true;
			}
	    }

	return false;
}


BOOL rg_setSysVar(LPCTSTR varName, int val)
{
    ASSERT(varName != NULL);

    resbuf rb;
    rb.restype = RTSHORT;
    rb.resval.rint = (short)val;

    return rg_setVar(varName, &rb);
}


BOOL rg_setSysVar(LPCTSTR varName, double val)
{
    ASSERT(varName != NULL);

    resbuf rb;
    rb.restype = RTREAL;
    rb.resval.rreal = val;

    return rg_setVar(varName, &rb);
}


BOOL rg_setSysVar(LPCTSTR varName, const TCHAR* val)
{
    ASSERT(varName != NULL);

    resbuf rb;
    rb.restype = RTSTR;
    rb.resval.rstring = const_cast<TCHAR*>(val);

    return rg_setVar(varName, &rb);
}

 
BOOL rg_isPaperSpace(AcDbDatabase* pDb)
{
	if(!pDb)
		pDb = acdbCurDwg();

	if (pDb->tilemode() == 1)
		return FALSE;

	if (pDb->paperSpaceVportId() == acedGetCurViewportObjectId())
		return TRUE;
	else
		return FALSE;
}