#include "stdafx.h"
#include "adslib.h"
#include "geassign.h"
#include "DimMainDlg.h"


/*	- blocked by iknow
#include "extdxflib.h"
#include "dimmake.h"
#include "DimMainDlg.h"
#include "extdxflib.h"
#include "cvar.h"
#include "dimplist.h"
#include "DimDlg.h"
#include "dimmake.h"
*/




extern CDimMainDlg _DimMainDlg;


int OED(void)
{
    TCHAR ans[4], ddpmt[80];	
	static TCHAR ansOld[4]; // added by lado	
    ads_point pt1, pt2, pt3, pt4;
    ads_real ang;	 
    ads_name wdss, wdsn;
    int i, success;
    struct resbuf *rent, *rh, *rh1;
	ads_real ang2, ang3;

	struct resbuf *filter;

	filter = ads_buildlist(RTDXF0, _T("LINE"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return 0;
	}

    ads_printf(_T("\n>> Entity Dimension Draw..."));	

    //strcpy(ans, "A"); // blocked by lado

    i = 0;
/*	strcpy(ddpmt,"\n수평(H)/수직(V)/<경사(A)>: ");
	ads_initget(0, "H V A");
	status = ads_getkword(ddpmt, ans);
	switch (status) {
	case RTCAN  : return 0;
	case RTNORM : break;
	default : strcpy(ans, "A"); break; 
	}
*/	
	// begin-lado
	if (_tcsicmp(ansOld, _T("H"))==0) _tcscpy(ddpmt, _T("\n<수평(H)>/수직(V)/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("V"))==0) _tcscpy(ddpmt, _T("\n수평(H)/<수직(V)>/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("A"))==0) _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: "));	
	else { _tcscpy(ansOld, _T("A")); _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: ")); }	

    ads_initget(RSG_OTHER,_T("H V A"));	
    success = ads_getkword(ddpmt, ans);
    switch(success) {
	case RTERROR :
	case RTCAN  : return 0;
	case RTNORM : _tcscpy(ansOld, ans); break;	
	default     : _tcscpy(ans, ansOld); break;	
    }
	// end-lado - modified by lado

    if (ads_ssget(NULL, NULL, NULL, filter, wdss) == RTCAN) {
        if (!ads_name_nil(wdss)) ads_ssfree(wdss);
        return 0;
    }
//	VarSetShort("ORTHOMODE", 0);
    while (ads_ssname(wdss, i++,wdsn) == RTNORM) {
        rent = ads_entget(wdsn);
        rh = dxf(rent, 10);
        rh1 = dxf(rent, 11);
        ads_point_set(rh->resval.rpoint, pt1);
        ads_point_set(rh1->resval.rpoint, pt2);
		ang3 = ads_angle(pt1, pt2);
		if (!_tcsicmp(ans, _T("H")) && (ang3 == PI/2 || ang3 == PI*3/2)) continue;	
		if (!_tcsicmp(ans, _T("V")) && (ang3 == 0 || ang3 == PI || ang3 == 2*PI))	
			continue;
		ads_redraw(wdsn, 3);
        if ((_tcsicmp(ans,_T("H")) == 0) || (_tcsicmp(ans,_T("V")) == 0)) {	
			success = GetPoint(pt1,_T("\n위치: "), pt3);	
			if (success == RTCAN) {
			   if (!ads_name_nil(wdss)) ads_ssfree(wdss);
			   ads_relrb(rent); 
			   return 0;
			}
			if (success != RTNORM) break;
			
			ang3 = RTD(ads_angle(pt1, pt3));
			if (_tcsicmp(ans, _T("H")) == 0) {	
				if (ang3 >= 0 && ang3 <= 180) ang = 90;
				else ang = 270;
				_tcscpy(ddpmt, _T("Hor"));	
			} else {
				if (ang3 >= 90 && ang3 <= 270) ang = 180;
				else ang = 0;
				_tcscpy(ddpmt, _T("Ver"));	
			}
			if (_DimMainDlg.m_bFixMode)
				ads_polar(pt1, DTR(ang), _DimMainDlg.m_dFixLength, pt3);
//-- by iknow... 2003.06.11 --//
			AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(ang)+PI/2);
			double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
			setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//			DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(ang)+PI/2);

            //ads_command(RTSTR, "dim", RTSTR, ddpmt,
           //                RTPOINT, pt1, RTPOINT, pt2, RTPOINT, pt3,
            //               RTSTR, "", RTSTR, "exit", NULL);
        } else {
			VarSetShort(_T("OSMODE"), 0);	
			VarSetShort(_T("ORTHOMODE"), 0);	
			success = GetPoint(pt1, _T("\n위치: "), pt4);	
			if (success == RTCAN) {
                if (!ads_name_nil(wdss)) ads_ssfree(wdss);
                ads_relrb(rent); 
                return 0;
            }
			ang2 = RTD(ads_angle(pt1, pt2));
			ang3 = RTD(ads_angle(pt1, pt4));
			ang3 = ang3 + 360-ang2;
			if (ang3 > 360) ang3 -= 360;
			if (ang3 >= 0 && ang3 <= 180)
				ang = ang2 + 90;
			else ang = ang2 - 90;
			if (_DimMainDlg.m_bFixMode)  
				ads_polar(pt1, DTR(ang), _DimMainDlg.m_dFixLength, pt4);
			if (success != RTNORM) break;
			
			//ads_command(RTSTR,"dim", RTSTR, "ali",
            //               RTPOINT, pt1, RTPOINT ,pt2, RTPOINT, pt4,
            //               RTSTR,"",    RTSTR, "exit", NULL);
//-- by iknow... 2003.06.11 --//
			AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt4));
			double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
			setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//			DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt4));
        }
		ads_redraw(wdsn, 4);
    }
    if (!ads_name_nil(wdss)) ads_ssfree(wdss);
    return 1;
}




int ED()
{
    TCHAR ans[4], ddpmt[80];	
	static TCHAR ansOld[4]; // added by lado	

    int success;

    ads_printf(_T("\n>> Entity Dimension Draw..."));	
 
	// begin-lado
	if (_tcsicmp(ansOld, _T("H"))==0) _tcscpy(ddpmt, _T("\n<수평(H)>/수직(V)/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("V"))==0) _tcscpy(ddpmt, _T("\n수평(H)/<수직(V)>/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("A"))==0) _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: "));	
	else { _tcscpy(ansOld, _T("A")); _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: ")); }	

    ads_initget(RSG_OTHER,_T("H V A"));	
    success = ads_getkword(ddpmt, ans);
    switch(success) {
	case RTERROR :
	case RTCAN  : return 0;
	case RTNORM : _tcscpy(ansOld, ans); break;	
	default     : _tcscpy(ans, ansOld); break;	
    }
	// end-lado - modified by lado

	return _edVar(ans);
}



int _edVar(TCHAR input[10])	
{
    TCHAR ddpmt[80];	
	static TCHAR ansOld[4]; // added by lado	
    ads_point pt1, pt2, pt3, pt4;
    ads_real ang;	 
    ads_name wdss, wdsn;
    int i, success;
    struct resbuf *rent, *rh, *rh1;
	ads_real ang2, ang3;

	struct resbuf *filter;

	filter = ads_buildlist(RTDXF0, _T("LINE"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return 0;
	}

    if (ads_ssget(NULL, NULL, NULL, filter, wdss) == RTCAN) {
        if (!ads_name_nil(wdss)) ads_ssfree(wdss);
        return 0;
    }

//	VarSetShort("ORTHOMODE", 0);
	i = 0;
    while (ads_ssname(wdss, i++,wdsn) == RTNORM) {
        rent = ads_entget(wdsn);
        rh = dxf(rent, 10);
        rh1 = dxf(rent, 11);
        ads_point_set(rh->resval.rpoint, pt1);
        ads_point_set(rh1->resval.rpoint, pt2);
		ang3 = ads_angle(pt1, pt2);
		if (!_tcsicmp(input, _T("H")) && (ang3 == PI/2 || ang3 == PI*3/2)) continue;	
		if (!_tcsicmp(input, _T("V")) && (ang3 == 0 || ang3 == PI || ang3 == 2*PI))		
			continue;
		ads_redraw(wdsn, 3);
        if ((_tcsicmp(input,_T("H")) == 0) || (_tcsicmp(input,_T("V")) == 0)) {	
			success = GetPoint(pt1,_T("\n위치: "), pt3);	
			if (success == RTCAN) {
			   if (!ads_name_nil(wdss)) ads_ssfree(wdss);
			   ads_relrb(rent); 
			   return 0;
			}
			if (success != RTNORM) break;
			
			ang3 = RTD(ads_angle(pt1, pt3));
			if (_tcsicmp(input, _T("H")) == 0) {	
				if (ang3 >= 0 && ang3 <= 180) ang = 90;
				else ang = 270;
				_tcscpy(ddpmt, _T("Hor"));	
			} else {
				if (ang3 >= 90 && ang3 <= 270) ang = 180;
				else ang = 0;
				_tcscpy(ddpmt, _T("Ver"));	
			}
			if (_DimMainDlg.m_bFixMode) 
				ads_polar(pt1, DTR(ang), _DimMainDlg.m_dFixLength, pt3);
//-- by iknow... 2003.06.11 --//
			AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(ang)+PI/2);
			double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
			setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//			DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(ang)+PI/2);
            //ads_command(RTSTR, "dim", RTSTR, ddpmt,
           //                RTPOINT, pt1, RTPOINT, pt2, RTPOINT, pt3,
            //               RTSTR, "", RTSTR, "exit", NULL);
        } else {
			VarSetShort(_T("OSMODE"), 0);	
			VarSetShort(_T("ORTHOMODE"), 0);	
			success = GetPoint(pt1, _T("\n위치: "), pt4);	
			if (success == RTCAN) {
                if (!ads_name_nil(wdss)) ads_ssfree(wdss);
                ads_relrb(rent); 
                return 0;
            }
			ang2 = RTD(ads_angle(pt1, pt2));
			ang3 = RTD(ads_angle(pt1, pt4));
			ang3 = ang3 + 360-ang2;
			if (ang3 > 360) ang3 -= 360;
			if (ang3 >= 0 && ang3 <= 180)
				ang = ang2 + 90;
			else ang = ang2 - 90;
			if (_DimMainDlg.m_bFixMode)
				ads_polar(pt1, DTR(ang), _DimMainDlg.m_dFixLength, pt4);
			if (success != RTNORM) break;
			
			//ads_command(RTSTR,"dim", RTSTR, "ali",
            //               RTPOINT, pt1, RTPOINT ,pt2, RTPOINT, pt4,
            //               RTSTR,"",    RTSTR, "exit", NULL);
//-- by iknow... 2003.06.11 --//
			AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt4));
			double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
			setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//			DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt4));
        }
		ads_redraw(wdsn, 4);
    }
    if (!ads_name_nil(wdss)) ads_ssfree(wdss);
    return 1;
}

