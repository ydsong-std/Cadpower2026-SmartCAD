#include "stdafx.h"				    
#include <math.h>
#include "dbsymtb.h"
#include "adslib.h"
#include "adsdlg.h"
#include "acestext.h"	//-- by iknow... 2006.4.10 --//

#include "common.h"
#include "commonvar.h"

#ifndef _ACR14
#include "dbapserv.h"
#include "migrtion.h"
#endif

#include "CVar.h"
#include "CpMacro.h"

//
//#include "../CpVersion/CpCoVariable.h"
//#include "../CpVersion/CpVersion.h"



int DMA_TableLen; 
int  m_bLayerSelectCheck;
int	 GetLayerLength;
TCHAR SingleMulti[2];
TCHAR ListKey[15];
TCHAR NameKey[15];
TCHAR _DFT_SHEET[100]=_T("\0"), _DFT_LAYER[MAX_PATH]=_T("\0");


struct STYTable {     
    TCHAR StyleName[100];
}STYArray[300];

//void iterateLinetypes();		// out of use
//void StyleSearchAx();
//int MyCleaning(ads_point, ads_point, char* , char* , char* );
//void CleanUP();

/////////////////////////DRAG//////////////////////////////
#define NORMAL_CURSOR  0
#define NO_CROSSHAIR   1
#define SELECT_CURSOR  2

#define DRAG_MOVE     1
#define DRAG_SCALE    2
#define DRAG_ROTATEX  3
#define DRAG_ROTATEY  4
#define DRAG_ROTATEZ  5


ads_point __basept;
ads_point __nextpt;
ads_matrix __matrix;


int drag_move(ads_point pt,ads_matrix mat);
int drag_scale(ads_point pt,ads_matrix mat);
int drag_rotatex(ads_point pt,ads_matrix mat);
int drag_rotatey(ads_point pt,ads_matrix mat);
int drag_rotatez(ads_point pt,ads_matrix mat);
void drag_mat_ident(ads_matrix matrix);
void drag_subvec(ads_point pt1,ads_point pt2,ads_point dp);
ads_real drag_fabsv(ads_point pt);
ads_real drag_dist(ads_point p1, ads_point p2);
void drag_mat_ixlate(ads_point vec, ads_matrix result);
void drag_mat_rot(ads_real angle, int axis, ads_matrix m);
void drag_mat_scale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m);
void drag_mat_x_pt(ads_matrix mat, ads_point pin, ads_point pout);
void drag_mat_x_vec(ads_matrix mat, ads_point pin, ads_point pout);
void drag_mat_x_mat(ads_matrix mata, ads_matrix matb, ads_matrix matout);
///////////////////////////////////////////////////////////////////////////



//-- by iknow... 2006.5.23 --// data 파일 관련은 아스키로 유지...
char *str_trim(char *s)
{
	return str_rtrim(str_ltrim(s));
}
//
//void trim(char *str)
//{
//	char *sp, *head, *tail;
//	if(str == NULL) return;
//	sp = str;
//	head = tail = NULL;
//
//	while(*sp) {
//		if(*sp != ' ') {
//			tail = sp;
//			if(head == NULL)
//				head = sp;
//		}
//		sp++;
//	}
//	if(tail) {
//		*(tail + 1) = '\0';
//		while(*head) *str++ = *head++;
//	}
//	*str = '\0';
//}

char *str_ltrim(char *s)
{
	while(*(s++)==32);
	return --s;
}

char *str_rtrim(char *s)
{
	int i;
	i=strlen(s)-1;
	while(isspace(*(s+i)))	i--;
	*(s+i+1)='\0';
	return s;
}


TCHAR *ComStrTrim(TCHAR *s)
{
	return ComStrLTrim(ComStrRTrim(s));
}

TCHAR *ComStrLTrim(TCHAR *s)
{
	while(_istspace(*s++));
	return --s;
}

TCHAR *ComStrRTrim(TCHAR *s)
{
	int i;
	i=_tcslen(s)-1;
	while(_istspace((_TUCHAR)*(s+i)))	i--;	//-- by iknow... 2006.6.12 --// //while(_istspace(*(s+i))) i--;
	*(s+i+1)=_T('\0');
	return s;
}



/*----------------------------------------------------------------------------*/
void cpads_init()
{
    unsigned short sunitValueX = 1, sunitValueY = 1;
    struct resbuf snapUnit;

	ads_getvar(_T("CMDNAMES"), &snapUnit);    
    ads_getvar(_T("CECOLOR"),   &cu_oco);
    ads_getvar(_T("CELTYPE"),   &cu_oli);
    ads_getvar(_T("CLAYER"),    &cu_ola);
    ads_getvar(_T("ORTHOMODE"), &cu_oor);
    ads_getvar(_T("SNAPANG"),   &cu_osa);
    ads_getvar(_T("HIGHLIGHT"), &cu_ohl);
    ads_getvar(_T("SNAPBASE"),  &cu_osb);    
    ads_getvar(_T("PICKBOX"),   &cu_pic);    
    ads_getvar(_T("SNAPUNIT"),  &cu_sunit);
    ads_getvar(_T("SNAPMODE"),  &cu_smode);
    ads_getvar(_T("DIMSCALE"),  &cu_dsc);
    ads_getvar(_T("DIMDLI"),  &cu_dli);
    ads_getvar(_T("LTSCALE"),  &cu_ltscl);
    ads_getvar(_T("TEXTSTYLE"),  &cu_ost);
    ads_getvar(_T("DIMSE1"),  &cu_se1);
    ads_getvar(_T("DIMSE2"),  &cu_se2);
	ads_getvar(_T("BLIPMODE"),  &cu_obi);
	ads_getvar(_T("PLINEWID"),  &cu_pwid);
	ads_getvar(_T("OSMODE"),    &cu_osm);
	ads_getvar(_T("DIMUNIT"),    &cu_dunit);

    set_var_int(_T("CMDECHO"),0);
    set_var_int(_T("BLIPMODE"),0);
    set_var_int(_T("OSMODE"),0);
    set_var_real(_T("PLINEWID"),0);
    set_color(256);

    //ads_command(RTSTR, "undo", RTSTR, "group", RTNONE);
}

/*----------------------------------------------------------------------------*/
void cpads_reco()
{    
	//ads_command(RTSTR, "undo", RTSTR, "_en", RTNONE);

    ads_setvar(_T("CECOLOR"),   &cu_oco);
    ads_setvar(_T("CELTYPE"),   &cu_oli);
    ads_setvar(_T("CLAYER"),    &cu_ola);
    ads_setvar(_T("ORTHOMODE"), &cu_oor);
    ads_setvar(_T("SNAPANG"),   &cu_osa);
    ads_setvar(_T("HIGHLIGHT"), &cu_ohl);
    ads_setvar(_T("SNAPBASE"),  &cu_osb);    
    ads_setvar(_T("PICKBOX"),   &cu_pic);    
    ads_setvar(_T("SNAPUNIT"),  &cu_sunit);
    ads_setvar(_T("DIMDLI"),	&cu_dli);
    ads_setvar(_T("SNAPMODE"),  &cu_smode);
    ads_setvar(_T("DIMSE1"),	&cu_se1);
    ads_setvar(_T("DIMSE2"),	&cu_se2);
	ads_setvar(_T("BLIPMODE"),  &cu_obi);
	ads_setvar(_T("PLINEWID"),  &cu_pwid);
	ads_setvar(_T("OSMODE"),    &cu_osm);
	ads_setvar(_T("DIMUNIT"),	&cu_dunit);
	
	set_var_int(_T("USERI1"), 0);
	set_var_int(_T("FILEDIA"), 1);
	set_var_int(_T("CMDDIA"), 1);    
}

/*----------------------------------------------------------------------------*/
void c_sld_image(ads_hdlg HDLG, TCHAR *SLD_KEY, TCHAR *SLD_NAME)
{
    short x, y;

    int nRes = ads_dimensions_tile(HDLG, SLD_KEY, &x, &y);
	nRes = ads_start_image(HDLG, SLD_KEY);
    if (_tcsicmp(SLD_KEY, _T("logo")) == 0)
		nRes = ads_fill_image(0, 0, x, y, 252);
    else
		nRes = ads_fill_image(0, 0, x, y, 0);

	CString strSldName = SLD_NAME;
	int nFind = strSldName.Find(L"(");
	if (nFind > 0)
	{
		int nFend = strSldName.Find(L")");

		CString strTemp = strSldName.Mid(nFind + 1, nFend - (nFind + 1));
		nRes = ads_slide_image(0, 0, x, y, strTemp);
	}
	else
		nRes = ads_slide_image(0, 0, x, y, SLD_NAME);

	nRes = ads_end_image();
}
/*----------------------------------------------------------------------------*/
struct resbuf *assoc(struct resbuf *rchain, short gcode)
{
    while ((rchain != NULL) && (rchain->restype != gcode))
        rchain = rchain->rbnext;
    return rchain;
}
/*----------------------------------------------------------------------------*/

//-- by iknow... 2006.8.9 --// 복원...
struct resbuf *lastrb(struct resbuf *rb)
{
	while (rb->rbnext != NULL)
		rb = rb->rbnext;
	return rb;
}

/*------ Single line draw ----------------------------------------------------*/
//void sline_draw(ads_point spt, ads_point ept)
//{
//	ads_command(RTSTR, "line", RTPOINT, spt, RTPOINT, ept, RTSTR, "", 0);
//}

/*------ Compare point -------------------------------------------------------*/

//-- by iknow... 2006.8.9 --// 복원...
int point_cmp(ads_point pt1, ads_point pt2)
{
	if ((long)pt1[0] == (long)pt2[0] && (long)pt1[1] == (long)pt2[1]
	&& (long)pt1[2] == (long)pt2[2])
		return 1;
	else
		return 0;
}

/*----------------------------------------------------------------------------*/
//int autoscale_xdata(char *asc_str)
//{
//    ads_name ssGet, ssName;
//    struct resbuf *rbList = NULL, *rbtail = NULL, *xdata = NULL;
//
//    if (ads_ssget("L", NULL, NULL, NULL, ssGet) != RTNORM)
//        return FALSE;
//    ads_ssname(ssGet, 0L, ssName);
//    if ((rbList = ads_entget(ssName)) != NULL)
//    {
//        if (ads_tblsearch("APPID", asc_str, 0) == NULL)
//            ads_regapp(asc_str);
//
//        xdata = ads_buildlist(-3,1001,asc_str,1000,"AUTOSCALE",0);
//        rbtail = lastrb(rbList);
//        rbtail->rbnext = xdata;
//
//        if (ads_entmod(rbList) != RTNORM)
//        {
//            ads_relrb(xdata);
//            ads_relrb(rbList);
//            ads_ssfree(ssGet);
//            return FALSE;
//        }
//    }
//    ads_ssfree(ssGet);
//    return TRUE;
//}

/*----------------------------------------------------------------------------*/
//int autoscale_erase(char *asc_str)
//{
//    struct resbuf *xdata = NULL;
//    ads_name ssGet;
//
//    xdata = ads_buildlist(-3,1001,asc_str,0);
//
//    if (ads_ssget("X",NULL,NULL, xdata, ssGet) != RTNORM)
//    {
//        ads_relrb(xdata);
//        return FALSE;
//    }
//    ads_command(RTSTR, "erase", RTPICKS, ssGet, RTSTR, "", RTNONE);
//    ads_relrb(xdata);
//    return TRUE;
//}
/*----------------------------------------------------------------------------*/


//char *setlayer(char *s_code)
//{
//    char *Ret = NULL, BUF[80]="\0",tmpb[100];
//    char Code[4]="\0", Note[34]="\0", Name[16]="\0", Color[13]="\0", Line[11]="\0";
//    FILE *fp;
//
//    if ((fp = fopen(_DFT_LAYER, "rt")) == NULL) {
//        ads_printf("\n<*ERROR*> default.lah 파일을 열지 못했습니다.");
//        return NULL;
//    }
//    while (TRUE) {
//        if (feof(fp)) break;
//        fgets(BUF, 80, fp);
//        strncpy(Code, BUF, 3);     strncpy(Note, BUF+3, 33);
//        strncpy(Name, BUF+36, 15); strncpy(Color, BUF+51, 12);
//        strncpy(Line, BUF+63, 10);
//        if (strcmpi(str_trim(Code), s_code) == 0)
//		{
//			if(ads_tblsearch("LAYER",str_trim(Name),0) == NULL)
//            {
//				if (ads_tblsearch("LTYPE", str_trim(Line), 0) == NULL) {
//					ads_command( RTSTR,"-layer",RTSTR,"n",RTSTR,str_trim(Name), RTSTR,"c",
//                            RTSTR,str_trim(Color), RTSTR,str_trim(Name),
//                            RTSTR,"",NULL);
//				} else {
//					ads_command( RTSTR,"-layer",RTSTR,"n",RTSTR,str_trim(Name), RTSTR,"c",
//                            RTSTR,str_trim(Color), RTSTR,str_trim(Name),
//                            RTSTR,"l", RTSTR,str_trim(Line), RTSTR,str_trim(Name), RTSTR,"",NULL);
//				}
//            }
//			Make_Clayer(str_trim(Name));
//            break;
//        }
//    }
//    fclose(fp);
//    sprintf(tmpb, "%s", str_trim(Name));
//    Ret=&tmpb[0];
//    return Ret;
//}

//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.12.7 --// cp10main 프로젝트 설정 관련... 추가...

CString GetCurrentProjectName()
{
	CString strRet(_T(""));
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE, TRUE);
	if ((HKEY)rKey)
		strRet = rKey.GetString(_T("CurrentProject"));
	return strRet;
}

void SetCurrentProjectName(LPCTSTR lpszProject)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE, FALSE);
	if ((HKEY)rKey)
		rKey.SetValue(_T("CurrentProject"), lpszProject);
}

CString GetCurrentWorkPath()
{
	CString strRet(_T(""));
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE, TRUE);
	if ((HKEY)rKey)
		strRet = rKey.GetString(_T("WorkPath"));
	return strRet;
}

void SetCurrentWorkPath(LPCTSTR lpszPath)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE, FALSE);
	if ((HKEY)rKey)
		rKey.SetValue(_T("WorkPath"), lpszPath);
}

CString GetProjectRootPath()
{
	return acpxLocation() + _T("\\standard");
}


CString GetCurrentProjectPath()
{
	CString strPrj = GetCurrentProjectName();
	if (strPrj.IsEmpty())
		return strPrj;
	return GetProjectRootPath() + _T("\\") + strPrj;
}

//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.12.7 --// 주택공사 관련...
BOOL ChLayerMakeProcess()
{
	CStringArray strArrayStd;
	CString strDataFile = GetCurrentProjectPath() + _T("\\") + LAYER_CODE_XML_NAME;
	if (!LoadSection(strDataFile, NULL, strArrayStd))		return FALSE;

	for (int i=0;i<strArrayStd.GetSize();i++)
	{
		CStringArray strArrayLine;
		SplitSectionLine(strArrayStd[i], strArrayLine);
		if (strArrayLine.GetSize() < 3)		continue;

		CreateLayer(strArrayLine[0], strArrayLine[2], _ttoi(strArrayLine[1]));
	}

	return TRUE;
}

// 벽, 창, 문 레이어 구하기..
bool GetWalWinDorLayer(CStringArray& rArr)
{
	rArr.Add(_T("A-MAIN-CON"));
	rArr.Add(_T("A-MAIN-BLO"));		//-- by iknow... 2007.2.5 --//
	rArr.Add(_T("A-MAIN-PAR"));
	rArr.Add(_T("A-SUBP-FIN"));
	rArr.Add(_T("A-SUBP-INS"));
	rArr.Add(_T("A-WIND-WID"));
	return true;	
}

bool GetWalLayer(CStringArray& rArr)
{
	rArr.Add(_T("A-MAIN-CON"));
	rArr.Add(_T("A-MAIN-BLO"));
	rArr.Add(_T("A-MAIN-PAR"));
	rArr.Add(_T("A-SUBP-FIN"));
	rArr.Add(_T("A-SUBP-INS"));
	return true;	
}

// 선택 Entity가 벽체인지..
bool ChIsWalLayer(AcDbObjectId objId)
{
	TCHAR szLayer[_MAX_PATH] = {0};
	if (!GetLayerName(objId, szLayer))	return false;
	if (_tcsicmp(_T("A-MAIN-CON"), szLayer)==0 ||	
		_tcsicmp(_T("A-MAIN-BLO"), szLayer)==0 ||
		_tcsicmp(_T("A-MAIN-PAR"), szLayer)==0 ||
		_tcsicmp(_T("A-SUBP-FIN"), szLayer)==0 ||
		_tcsicmp(_T("A-SUBP-INS"), szLayer)==0 )
		return true;
	else
		return false;
}

bool ChIsWalLayer(ads_name ename)
{
	AcDbObjectId idObj;
	acdbGetObjectId(idObj, ename);
	return ChIsWalLayer(idObj);
}


bool ChIsFinLayer(AcDbObjectId objId)
{
	TCHAR szLayer[_MAX_PATH] = {0};
	if (!GetLayerName(objId, szLayer))	return false;
	if (_tcsicmp(_T("A-SUBP-FIN"), szLayer)==0) 
		return true;
	else
		return false;
}

bool ChIsFinLayer(ads_name ename)
{
	AcDbObjectId idObj;
	acdbGetObjectId(idObj, ename);
	return ChIsFinLayer(idObj);
}

bool ChIsCenLayer(AcDbObjectId objId)
{
	TCHAR szLayer[_MAX_PATH] = {0};
	if (!GetLayerName(objId, szLayer))	return false;
	if (_tcsicmp(_T("A-LINE-CEN"), szLayer)==0) 
		return true;
	else
		return false;
}

bool ChIsCenLayer(ads_name ename)
{
	AcDbObjectId idObj;
	acdbGetObjectId(idObj, ename);
	return ChIsCenLayer(idObj);
}

//-- by iknow... 2007.1.16 --// 레이어 정보 미발견시 false...
bool ChLayerInfo(LPCTSTR lpszLayer, int& nColor, LPTSTR lpszLineType, LPTSTR lpszTitle)
{
	CString strPath = GetCurrentProjectPath() + _T("\\") + LAYER_CODE_XML_NAME;

	FILE* fp = _tfopen(strPath, _T("rt"));
	if (fp == NULL) 
	{
		CString msg;
		msg.Format(_T("레이어 정보 파일을 열지 못했습니다.\n%s"), strPath);	
		AfxMessageBox(msg, MB_ICONSTOP);
		return false;
	}

	bool bFind = false;	
	// 저장 기본은 MBCS로 처리... 2007을 위해 유니코드도 처리..
	while (!feof(fp))
	{
		char szBuf[_MAX_PATH] = {0};
		fgets(szBuf, _MAX_PATH, fp);
		CString strTmp = CA2T(szBuf);   //
		strTmp.TrimLeft();
		strTmp.TrimRight();

		// 공백이면....
		if (strTmp.GetLength()<2)		continue;

		// 코멘트 및 섹션 이면... 계속...
		if (strTmp.Left(1)==_T(";") || strTmp.Left(2)==_T("//"))	continue;

		// 섹션 구분자이면 계속..
		if (strTmp.Left(1)==_T("["))	continue;

		// 데이터이면 레이어 이름 확인후 정보 등록..
		int nLen = _tcslen(lpszLayer);
		if (_tcsnicmp(lpszLayer, strTmp, nLen)==0)		// 1차확인..
		{
			CToken tok(strTmp, _T("|"));
			TSTDSTRING token;
			for (int i=0;tok.Next(token);i++)
			{
				CString strTmp = token.c_str();
				strTmp.TrimLeft();
				strTmp.TrimRight();
				if (i==0)
				{
					if (_tcsicmp(lpszLayer, strTmp)!=0)	// 2차확인..
						break;
				}
				if (i==1)
					nColor = _ttoi(strTmp);
				if (i==2)
				{
					if (lpszLineType!=NULL)
						_tcscpy(lpszLineType, strTmp);
				}
				if (i==3)
				{
					if (lpszTitle!=NULL)
						_tcscpy(lpszTitle, strTmp);
					bFind = true;
				}
			}
		}
	}
	fclose(fp);

	return bFind;
}

int ChLayerColor(LPCTSTR lpszLayer)
{
	int nColor = 0;
	TCHAR szLineType[_MAX_PATH] = {0};
	TCHAR szTitle[_MAX_PATH] = {0};
	ChLayerInfo(lpszLayer, nColor, szLineType, szTitle);
	return nColor;
}

bool ChSetLayer(LPCTSTR lpszLayer, BOOL bMakeCurrent)
{
	int nColor = 0;
	TCHAR szLineType[_MAX_PATH] = {0};
	TCHAR szTitle[_MAX_PATH] = {0};
	bool bOk = ChLayerInfo(lpszLayer, nColor, szLineType, szTitle);
	if (!bOk)	return false;

	Acad::ErrorStatus es = CreateLayer(lpszLayer, szLineType, nColor);
	if (es != Acad::eOk)
	{
		ads_printf(_T("\n도면층 생성 실패 : %s - %s"), lpszLayer, acadErrorStatusText(es));			
		return false;
	}
	if (bMakeCurrent)
		VarSetString(_T("CLAYER"), lpszLayer);

	return true;
}



////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.4.10 --// 레이어 생성함수...
// 라인타입 미적재시?	기본선으로 대체 생성..
Acad::ErrorStatus CreateLayer(LPCTSTR lpszLayer, LPCTSTR lpszLinetype, int nColor, BOOL bUpdateIfExist)
{
	Acad::ErrorStatus es;
	AcCmColor cmColor;				// 레이어에 설정할 내용 셋.
	cmColor.setColorIndex(nColor);

	AcDbObjectId idLtype;
	if (acdbTblSearch(_T("LTYPE"), lpszLinetype, 0) == NULL)	// 라인타입이 로드 되지 않았으면...
	{
		TCHAR szLinFile[_MAX_PATH]={0};
		CpCoVariable varLinFile(_T("StartUp\\LineTypeFile"));
		if (varLinFile.Type())
		{
			_stprintf(szLinFile, _T("%s\\%s.lin"), acpxLocation(4), (const TCHAR*)varLinFile);
			acdbLoadLineTypeFile(lpszLinetype, szLinFile, acdbCurDwg());
		}
	}

	AcDbLinetypeTable *pLTbl;
	if (acdbCurDwg()->getLinetypeTable(pLTbl, AcDb::kForRead)==Acad::eOk)
	{
		if (pLTbl->getAt(lpszLinetype, idLtype)!=Acad::eOk)
			ads_printf(_T("\n<*WARNING*>\"%s\"도면층의 \"%s\"라인타입 로드실패!"), lpszLayer, lpszLinetype);
		pLTbl->close();
	}

	AcDbLayerTable *pTbl = NULL;		
	es = acdbCurDwg()->getLayerTable(pTbl, AcDb::kForWrite);
	if (es != Acad::eOk)	return es;

	AcDbLayerTableRecord *pRec = NULL;
	if (pTbl->has(lpszLayer))
	{
		if (bUpdateIfExist)
		{
			if((es=pTbl->getAt(lpszLayer, pRec, AcDb::kForWrite))==Acad::eOk)
			{
				pRec->setColor(cmColor);
				pRec->setLinetypeObjectId(idLtype);
				pRec->close();
			}
		}
	} 
	else
	{
		pRec = new AcDbLayerTableRecord;
		pRec->setName(lpszLayer);
		pRec->setColor(cmColor);
		pRec->setLinetypeObjectId(idLtype);
		es=pTbl->add(pRec);
		pTbl->close();

		if (es==Acad::eOk)	
			pRec->close();
		else
			delete pRec;
	}
	pTbl->close();
	return es;

}

//-- by iknow... 2006.4.10 --// 레이어 코드 개편 함수...
//////////////////////////////////////////////////////////////////////////
bool SetLayer(LPCTSTR lpszCode, BOOL bUseCodeMap, BOOL bMakeCurrent, LPTSTR lpszLayer)
{
	CString strCode(lpszCode);
	CString strKey = acpxProductKey() + _T("\\LayerInfo\\");
	RegKey rKey;

	if (bUseCodeMap)	// 매핑 데이터 사용시..
	{
		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		rKey.Open(strKey + _T("CodeMap"), HKEY_LOCAL_MACHINE, TRUE);
		if ((HKEY)rKey)
		{
			CString strTmp = rKey.GetString(lpszCode);
			if (!strTmp.IsEmpty())
				strCode = strTmp;
			rKey.Close();
		}
	}

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	rKey.Open(acpxProductKey() + _T("\\LayerInfo\\CodeData\\") + strCode, HKEY_LOCAL_MACHINE, TRUE);
	if (!(HKEY)rKey)		return false;

	CString strLayer = rKey.GetString(_T("LAYER"));
	CString strLtype = rKey.GetString(_T("LINETYPE"));
	CString strColor = rKey.GetString(_T("COLOR"));
	if (strLayer.IsEmpty()||strLtype.IsEmpty()||strColor.IsEmpty())		return false;

	// 레이어 생성후.. 현재 레이어로...
//AfxMessageBox("%s, %s, %d", strLayer, strLtype, _ttoi(strColor));

	Acad::ErrorStatus es = CreateLayer(strLayer, strLtype, _ttoi(strColor));
	if (es != Acad::eOk)
	{
		ads_printf(_T("\n도면층 생성 실패 : %s - %s"), strLayer, acadErrorStatusText(es));			
		return false;
	}
	if (bMakeCurrent)
		VarSetString(_T("CLAYER"), strLayer);

	if (lpszLayer != NULL)
		_stprintf(lpszLayer, _T("%s"), strLayer);

	return true;
}


//-- by iknow... 2006.6.12 --// 실행시 라인타입 적재 하도록 수정...
bool setlayer(const TCHAR *s_code, TCHAR *layername)
{
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));
	if (!varLayerFile.Type()) 
	{
		ads_printf(_T("\n<*ERROR*> 레이어 파일 이름이 유효하지 않습니다"));
		return false;
	}
	CpCoVariable varLinFile(_T("StartUp\\LineTypeFile"));	//-- by iknow... 2006.6.12 --//
	if (!varLinFile.Type()) 
	{
		ads_printf(_T("\n<*ERROR*> 라인타입 파일 이름이 유효하지 않습니다"));
		return false;
	}
	TCHAR szLayerFile[_MAX_PATH]={0};
	TCHAR szLinFile[_MAX_PATH]={0};
	_stprintf(szLayerFile, _T("%s\\%s.lah"), acpxDataLocation(8), (const TCHAR*)varLayerFile);
	_stprintf(szLinFile, _T("%s\\%s.lin"), acpxLocation(4), (const TCHAR*)varLinFile);


	FILE *fp = NULL;
	if ((fp = _tfopen(szLayerFile, _T("rt"))) == NULL) 
	{
		ads_printf(_T("\n<*ERROR*> 레이어 정보 파일을 열지 못했습니다"));
		return false;
	}

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	char BUF[80] = {0};
	char Code[4]={0}, Note[34]={0}, Name[16]={0}, Color[13]={0}, Line[11]={0};
    while (TRUE) {
        if (feof(fp)) break;
		fgets(BUF, 80, fp);
		strncpy(Code, BUF, 3);    
		strncpy(Note, BUF+3, 33);
		strncpy(Name, BUF+36, 15);
		strncpy(Color, BUF+51, 12);
		strncpy(Line, BUF+63, 10);
        if (stricmp(str_trim(Code), CT2A(s_code)) == 0) 
		{
			str_trim(Name);
			str_trim(Line);
			str_trim(Color);

			if (ads_tblsearch(_T("LTYPE"), CA2T(Line), 0) == NULL)	// 라인타입 미적재시 적재 시도..
				acdbLoadLineTypeFile(CA2T(Line), szLinFile, acdbCurDwg());

			const wchar_t * pName = CA2T(Name);
			Acad::ErrorStatus es = CreateLayer(pName, CA2T(Line), atoi(Color));
			if (es != Acad::eOk)
			{
				ads_printf(_T("\n도면층 생성 실패 : %s - %s"), pName, acadErrorStatusText(es));
				return false;
			}
			VarSetString(_T("CLAYER"), CA2T(Name));
			break;
        }
    }
    fclose(fp);

	if (layername != NULL)
	{
		_tcscpy(layername, CA2T(Name));	// 2007.1 x64 Migration
	}
    return true;
}

//////////////////////////////////////////////////////////////////////////

/*-----------  Make_Clayer() ---------------------*/
int Make_Clayer(TCHAR *layname)
{
   struct resbuf *lay_item, *com;

   if((lay_item = ads_tblsearch(_T("LAYER"),layname,0)) == NULL)
   {
	  LayerProcess();
      lay_item = ads_tblsearch(_T("LAYER"),layname,0);
   }
   if (!lay_item) return RTNONE;
   com = assoc(lay_item,70);
   if(com->resval.rint == 1 || com->resval.rint == 65)
      ads_command(RTSTR, _T("-layer"),RTSTR,_T("t"),RTSTR,layname,RTSTR,_T("S"),
                  RTSTR,layname,RTSTR,_T(""),NULL);
   else
	   set_var_char(_T("CLAYER"), layname);
      //ads_command(RTSTR, "-layer",RTSTR,"s",RTSTR,layname,RTSTR,"",NULL);

    ads_relrb(lay_item);
   return RTNORM;
}
/*------------------------------------------------------------------------------*/
//int Search_Clayer(char *layname)
//{
//    struct resbuf *lay_item;
//    
//    if ( (lay_item = ads_tblsearch("LAYER", layname, 0)) == NULL )
//    {
//        return RTERROR;
//    }
//    
//    ads_relrb(lay_item);
//    return RTNORM;
//}

/*----------------------------------------------------------------------------*/
int col_strtonum(TCHAR *ss_col)
{
    short colnum;
    if (_tcsicmp(_tcsupr(ss_col),_T("BYBLOCK")) == 0) colnum = 0;
    else if (_tcsicmp(_tcsupr(ss_col),_T("RED")) == 0) colnum = 1;
    else if (_tcsicmp(_tcsupr(ss_col),_T("YELLOW")) == 0) colnum = 2;
    else if (_tcsicmp(_tcsupr(ss_col),_T("GREEN")) == 0) colnum = 3;
    else if (_tcsicmp(_tcsupr(ss_col),_T("CYAN")) == 0) colnum = 4;
    else if (_tcsicmp(_tcsupr(ss_col),_T("BLUE")) == 0) colnum = 5;
    else if (_tcsicmp(_tcsupr(ss_col),_T("MAGENTA")) == 0) colnum = 6;
    else if (_tcsicmp(_tcsupr(ss_col),_T("WHITE")) == 0) colnum = 7;
    else if (_tcsicmp(_tcsupr(ss_col),_T("BYLAYER")) == 0) colnum = 256;
    else colnum = (short)_ttoi(ss_col);
    return colnum;
}
/*----------------------------------------------------------------------------*/
TCHAR *col_numtostr(short ns_col)
{
    TCHAR COL_STR[255]=_T("\0"), *tmp = NULL, temp[100];
    switch(ns_col)
    {
        case 0   : _tcscpy(COL_STR, _T("BYBLOCK")); break;
        case 1   : _tcscpy(COL_STR, _T("RED")); break;
        case 2   : _tcscpy(COL_STR, _T("YELLOW")); break;
        case 3   : _tcscpy(COL_STR, _T("GREEN")); break;
        case 4   : _tcscpy(COL_STR, _T("CYAN")); break;
        case 5   : _tcscpy(COL_STR, _T("BLUE")); break;
        case 6   : _tcscpy(COL_STR, _T("MAGENTA")); break;
        case 7   : _tcscpy(COL_STR, _T("WHITE")); break;
        case 256 : _tcscpy(COL_STR, _T("BYLAYER")); break;
        default  : _itot(ns_col, COL_STR, 10); break;
    }
    _tcscpy(temp,COL_STR);
    tmp = &temp[0];
    return tmp;
}
/*----------------------------------------------------------------------------*/
void col_settile(ads_hdlg colhdlg, short s_col, TCHAR *k_col, TCHAR *t_col)
{
    short x, y;
    TCHAR colStr[255]=_T("\0");

    _tcscpy(colStr,col_numtostr(s_col));
    ads_set_tile(colhdlg, t_col, colStr);
    ads_dimensions_tile(colhdlg, k_col, &x, &y);
    ads_start_image(colhdlg, k_col);
    ads_fill_image(0, 0, x, y, 0);
    ads_fill_image(1, 1, (short)(x - 2), (short)(y - 2), s_col);
    ads_end_image();
}
/*----------------------------------------------------------------------------*/
//void currentImage(ads_hdlg HDLG, char *ACT_NAME, int TIF)
//{
//    short img_x, img_x1, img_x2;
//    short img_y, img_y1, img_y2;
//
//    ads_dimensions_tile(HDLG, ACT_NAME, &img_x, &img_y);
//    img_x1 = (short)(img_x / 40); 
//	img_x2 = (short)(img_x - img_x1);
//    img_y1 = (short)(img_y / 30); 
//	img_y2 = (short)(img_y - img_y1);
//    if (TIF != 1)
//    {
//        ads_start_image(HDLG, ACT_NAME);
//        ads_vector_image(img_x1, img_y1, img_x2, img_y1, 0);
//        ads_vector_image(img_x1, img_y1, img_x1, img_y2, 0);
//        ads_vector_image(img_x1, img_y2, img_x2, img_y2, 0);
//        ads_vector_image(img_x2, img_y1, img_x2, img_y2, 0);
//        ads_end_image();
//    }
//    else
//    {
//        ads_start_image(HDLG, ACT_NAME);
//        ads_vector_image(img_x1, img_y1, img_x2, img_y1, 1);
//        ads_vector_image(img_x1, img_y1, img_x1, img_y2, 1);
//        ads_vector_image(img_x1, img_y2, img_x2, img_y2, 1);
//        ads_vector_image(img_x2, img_y1, img_x2, img_y2, 1);
//        ads_end_image();
//    }
//}

//
///*----------------------------------------------------------------------------*/
//struct DIM_STYLE *dimAlloc(void)
//{
//    return ((struct DIM_STYLE *) malloc(sizeof(struct DIM_STYLE)));
//}
//
//


//void dimheadset(ads_hdlg HDLG,char *k_style)
//{
//    struct resbuf *ret=NULL, *asso=NULL;
//    struct DIM_STYLE *TMP_P=NULL, *TMP_OLD=NULL;
//	int cnt=0;
//
////    if(DIM_HEAD == NULL)
////    {
//       DIM_HEAD = dimAlloc();
//       ads_start_list(HDLG, k_style, LIST_NEW, 0);
//       ret = ads_tblnext("STYLE", 1);
//       asso = assoc(ret, 2);
//       strcpy(DIM_HEAD->_STYLE_LIST, asso->resval.rstring);
//	   strcpy(STYArray[cnt].StyleName, asso->resval.rstring);
//       ads_add_list(asso->resval.rstring);
//       TMP_OLD = DIM_HEAD;
//       while (TRUE)
//       {
//		   ret = ads_tblnext("STYLE", 0);
//           if (ret == NULL) break;
//           cnt++;
//           asso = assoc(ret, 2);
//           TMP_P = dimAlloc();
//           strcpy(TMP_P->_STYLE_LIST, asso->resval.rstring);
//		   strcpy(STYArray[cnt].StyleName, asso->resval.rstring);
//           ads_add_list(asso->resval.rstring);
//           TMP_OLD->next = TMP_P;
//           TMP_OLD = TMP_P;
//       }
//       TMP_OLD->next = NULL;
//       ads_end_list();
//       ads_relrb(ret);
//}
/*----------------------------------------------------------------------------*/
/*char *_MSGTable (short code)
{
    return MsgArray[code];
} */

TCHAR * _MSGTable (short code)
{
	TCHAR BUF[80]=_T("\0");
	TCHAR filename[30]=_T("\0");	   
	int i;
	FILE *fp;


	_stprintf(filename, _T("%s\\message.dat"), acpxLocation());
	if ( (fp = _tfopen(filename, _T("rt"))) == NULL )
	{
		//sprintf(BUF, "\n%s file not found", filename);
		_stprintf(BUF, _T("\n<*ERROR*> %s 파일을 찾을 수 없습니다."), filename);
		ads_printf(BUF);
		return NULL;
	}

	for(i=0; i<=code; i++) {
		if ( feof(fp) ) break;
		_fgetts(BUF, 100, fp);
		_tcscpy(BUF, _tcstok(BUF, _T("\"")));
	}
	_stprintf(MsgBUF, _T("\n%s"), BUF);
	fclose(fp);
	return MsgBUF;
}


/*----------------------------------------------------------------------------*/
//ads_real DTR1(ads_real a)
//{
//    return (PI * (a / 180.0));
//}
 
/*----------------------------------------------------------------------------*/
//ads_real RTD1(ads_real a)
//{
//    return ((a * 180.0) / PI);
//}
/**************************************************************/



//
//
//void bkin (char bdir[20], char bname[50], int flag, char lcode[20])
//{
//    char nbname[_MAX_PATH]="\0",bdir1[_MAX_PATH] ="\0",
//		boname[_MAX_PATH]="\0", get_key[_MAX_PATH]="\0";
//    char tmp_name[_MAX_PATH]="\0", pathLIB[_MAX_PATH]="\0", 
//		i_lin[_MAX_PATH]="\0", i_lay[_MAX_PATH]="\0", actgo[_MAX_PATH]="\0";
//    int ins_type ,loop, loop1 = 1, r_pt2 =0, Ret;
//    int sc_int, retcode, type_case = 0, pnt = 0;
//    ads_real sc_fac, ro_ang, InScale;
//    ads_name ss;
//    ads_point ins_pt,cmd, pt2;
//    ads_name last_sel;
//    struct resbuf *rblist_list, *Spoint;
//    int rc;
//    struct resbuf *argList, *rslt = NULL;
//	struct resbuf *pCmdList=NULL;
//
//    cpads_init();
//
//    sprintf(pathLIB, "%s", acpxLocation());
//    strcpy(bdir1, bdir);
//    strcpy(boname, bname);
//    strcpy(tmp_name, bname);
//    sprintf(nbname,"%s\\libr\\%s\\%s\0",pathLIB, bdir1, tmp_name);
//	if (ads_wcmatch(bname, "*-e*") == RTNORM 
//		&& ads_wcmatch(bname, "*-e.*") != RTNORM) //form의 a1-1-e.dwg 때문..
//		sprintf(nbname, "%s\\libr\\etc\\%s\0",pathLIB,tmp_name);
//    strcpy(i_lay,setlayer(lcode));
//
//    sc_fac = cu_ltscl.resval.rreal;
//
//	//if (nbname != "\0") {
//	if (strcmp(nbname, "") != 0) {
//        if (((strcmpi(bdir1, "DOOR")) == 0) || ((strcmpi(bdir1, "WIND")) == 0)) {
//            if (toupper(tmp_name[1]) == 'P')
//                ins_type = 2;
//            else
//                ins_type = 1;
//        }
//        else
//            ins_type = 1;
//    }
//    else
//       ins_type = 0;
//    
//	// door나 window일 경우..
//	if (ins_type == 2) {
//		if (WOT()==0) {
//           //_MSGTable(607);
//			//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick insert point <*END*> : "*/, ins_pt) != RTNORM) {
//			if (ads_getpoint(NULL,"\n삽입점: ", ins_pt) != RTNORM) {				
//               cpads_reco();
//               return;
//            }
//
//            sc_fac = 1.0;
//            ro_ang = 0.0;
//
//			strcpy(i_lay,setlayer(lcode));
//
//			pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//									 RTREAL, sc_fac,			// X scale
//									 RTSTR, "",					// Y scale
//									 RTREAL, RTD(ro_ang),		// rotation angle
//									 RTNONE);
//			ads_cmd(pCmdList);
//			ads_relrb(pCmdList);
//
//            cpads_reco();
//            return;
//        }
//
//		strcpy(i_lay,setlayer(lcode));
//
//		if (bkin_pt) {
//			/* 회전문 일때 insert point값을 조절한다.*/
//			if (strstr(strupr(nbname), strupr("2P-D305.dwg")) != NULL) {
//				ads_real tmp_ang;
//				tmp_ang = (int)RTD(bkin_ang) % 360;
//				ads_polar(bkin_pt, DTR(tmp_ang), wot_o_wid/2, bkin_pt);//open_ang
//			}
//			/* wall의 double문 일때 insert point값을 조절한다.*/
//			if (strstr(strupr(nbname), strupr("WIND")) != NULL) {
//				if(strstr(strupr(nbname), strupr("2P-W3")) != NULL) {
//					Cpoint(bkin_pt, lm_base_pt);
//				}
//			}
//			
//			if ((strstr(strupr(nbname), strupr("DOOR")) != NULL && strstr(strupr(nbname), strupr("2P-D305.dwg")) == NULL) || (strstr(strupr(nbname), strupr("WIND")) != NULL && strstr(strupr(nbname), strupr("2P-W3")) != NULL)) {
//				if (ang_chk == 0) {
//					// 1999.03.09 수정
//					//ads_polar(bkin_pt, bkin_ang, wot_o_wid, bkin_pt);
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, bkin_pt,
//											RTSTR, "", RTSTR, "", RTREAL, RTD(bkin_ang), RTNONE);
//				}
//				else {
//					// 1999.03.09 수정
//					ads_polar(bkin_pt, bkin_ang, wot_o_wid, bkin_pt);
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, bkin_pt,
//						RTSTR, "", RTSTR, "", RTREAL, RTD(bkin_ang)-180, RTNONE);
//				}
//
//			}
//			else {				
//				pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, bkin_pt,
//											RTSTR, "", RTSTR, "", RTREAL, RTD(bkin_ang), RTNONE);
//			}			
//			ads_cmd(pCmdList);
//			ads_relrb(pCmdList);
//
//			/*if(strstr(strupr(nbname), strupr("WIND")) != NULL && strstr(strupr(nbname), strupr("2P-W3")) != NULL) {
//				ads_point tmp_pt;
//				ads_polar(bkin_pt, bkin_ang, 100, tmp_pt);
//			    set_var_int("osmode",0);
//				ads_command(RTSTR, "mirror", RTSTR, "l", RTSTR, "", RTPOINT, bkin_pt,RTPOINT, tmp_pt, RTSTR, "y", RTNONE);		
//			}*/
//        } // end statement if (bkin_pt)
//        else {
//          ins_type = 1;
//          flag = 2;
//        }
//    } // ins_type == 2  Door & Window 인 경우
//    
//	if (ins_type == 1) {     
//		set_var_int("osmode", 33);
//
//		if (flag == 10) {
//			if (strcmpi(OptionMessage, "0") == 0) 
//				loop = 0;
//			else if (strcmpi(OptionMessage, "1") == 0) 
//				loop = 1;
//			
//			if (loop == 0) {
//				//_MSGTable(607);
//				//if (ads_getpoint(NULL, MsgBUF, ins_pt) != RTNORM) {
//				if (ads_getpoint(NULL, "\n삽입점: ", ins_pt) != RTNORM) {
//					cpads_reco(); 
//					return;
//				}
//
//				char szBuf[50];
//				sprintf(szBuf, "\n축척 <%.0f>: ", sc_fac);
//				//Ret = ads_getreal("\n>> Scale Factor <1.0> : ", &InScale);				
//				Ret = ads_getreal(szBuf, &InScale);				
//				switch(Ret) {
//				case RTERROR : 
//				case RTCAN :  
//                    cpads_reco(); 
//					return;   
//				case RTNONE :
//                    InScale = 1.0;
//                    //ads_printf("\n>> Rotation Angle <0.00> : ");
//					ads_printf("\n회전 각도 <0.00>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//											 RTREAL, InScale,			// X scale
//											 RTSTR, "",					// Y scale
//											 RTSTR, PAUSE,
//											 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//                    break;
//				case RTNORM  :
//                    //ads_printf("\n>> Rotation Angle <0.00> : ");
//					ads_printf("\n회전 각도 <0.00>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//											 RTREAL, InScale,			// X scale
//											 RTSTR, "",					// Y scale
//											 RTSTR, PAUSE,
//											 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//                    break;
//				}
//			}
//		} // end statement if (flag == 10)
//		else {
//			if (strcmpi(libmsgof,"0\0") == 0) {
//				loop = 0;
//				//_MSGTable(607);
//				//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick insert point <*END*> : "*/, ins_pt) != RTNORM) {
//				if (ads_getpoint(NULL,"\n삽입점: ", ins_pt) != RTNORM) {
//					cpads_reco();
//					return;
//				}
//				
//				switch(flag) {
//				case 1 : 
//					sc_fac = 1.0;
//					ro_ang = 0.0;
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//											 RTREAL, sc_fac,			// X scale
//											 RTSTR, "",					// Y scale
//											 RTREAL, RTD(ro_ang),		// rotation angle					
//											 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				case 2 : 
//					sc_fac = 1.0;
//					//_MSGTable(659);
//					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//					ads_printf("\n회전 각도 <0.00>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//											 RTREAL, sc_fac,			// X scale
//											 RTREAL, sc_fac,			// Y scale
//											 RTSTR, PAUSE,				// rotation angle					
//											 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				case 3 : 
//					ro_ang = 0.0;
//					_MSGTable(665);
//					//ads_printf(MsgBUF/*"\n>> Scale factor <1> : "*/);
//					ads_printf("\n축척 <1>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//											 RTSTR, PAUSE,				// X scale
//											 RTSTR, "",					// Y scale
//											 RTREAL, RTD(ro_ang),		// rotation angle					
//											 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				case 4 : 
//					if (strcmpi(boname,"2p-s120.dwg") == 0)
//						sc_fac = 1.0;
//					else {
//						if (cu_ltscl.resval.rreal == 1.0) {
//							//_MSGTable(665);
//							//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
//							sc_int = ads_getreal("\n축척 <1>: ", &sc_fac);
//						}
//						else
//							sc_fac = cu_ltscl.resval.rreal;
//					}
//					
//					if ((strcmpi(boname,"2p-s105.dwg") == 0) || (strcmpi(boname,"2p-s106.dwg") == 0) ||
//						(strcmpi(boname,"2p-s114.dwg") == 0) || (strcmpi(boname,"2p-s115.dwg") == 0)) {
//						strcpy(actgo, i_lay);
//					}
//					else {
//						//_MSGTable(659);
//						//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//						ads_printf("\n회전 각도 <0.00>: ");
//						pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//												 RTREAL, sc_fac,				// X scale
//												 RTSTR, "",						// Y scale
//												 RTSTR, PAUSE,					// rotation angle					
//												 RTNONE);
//						ads_cmd(pCmdList);
//						ads_relrb(pCmdList);
//					}
//					break;
//				case 5 : 
//					//_MSGTable(665);
//					//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
//					sc_int = ads_getreal("\n축척 <1>: ", &sc_fac);
//					if (!sc_fac)
//						sc_fac = 1.0;
//					//_MSGTable(659);
//					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//					ads_printf("\n회전 각도 <0.00>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//												 RTREAL, sc_fac,				// X scale
//												 RTSTR, "",						// Y scale
//												 RTSTR, PAUSE,					// rotation angle					
//												 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				default : 
//					break;
//				} // end switch
//			} // if
//			else 
//				loop = 1;
//		}
//
//		while (loop) {
//			//_MSGTable(912);
//			//ads_printf(MsgBUF/*"\n>> This block insert to %s layer."*/, i_lay);
//			ads_initget(8,"Layer Color LType Quit");
//			//if ((retcode = ads_getpoint(NULL,"\n>> Layer/Color/LType/Quit/<Insert point> : ", cmd)) < 0) {
//			if ((retcode = ads_getpoint(NULL,"\n레이어(L)/색상(C)/선유형(LT)/종료(Q)/<삽입점>: ", cmd)) < 0) {
//				if (retcode == RTKWORD && ads_getinput(get_key) == RTNORM) {
//					if (!strcmpi(get_key, "Layer")) 
//						type_case = 1;
//					if (!strcmpi(get_key, "Color")) 
//						type_case = 2;
//					if (!strcmpi(get_key, "LType")) 
//						type_case = 3;
//					if (!strcmpi(get_key, "Quit"))  
//						type_case = 4;
//				}
//			}
//			else
//				type_case = 0;
//			
//			switch(type_case) {
//			case 0 : 
//				Cpoint(ins_pt,cmd);
//				switch(flag) {
//				case 1 : 
//					sc_fac = 1.0;
//					ro_ang = 0.0;
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//												 RTREAL, sc_fac,				// X scale
//												 RTSTR, "",						// Y scale
//												 RTREAL, RTD(ro_ang),			// rotation angle					
//												 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				case 2 : 
//					sc_fac = 1.0;
//					//_MSGTable(659);
//					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//					ads_printf("\n회전 각도 <0.00>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//												 RTREAL, sc_fac,				// X scale
//												 RTSTR, "",						// Y scale
//												 RTSTR, PAUSE,			// rotation angle					
//												 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				case 3 : 
//					ro_ang = 0.0;
//					//_MSGTable(665);
//					//ads_printf(MsgBUF/*"\n>> Scale factor <1> : "*/);
//					ads_printf("\n축척 <1>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//												 RTSTR, PAUSE,				// X scale
//												 RTSTR, "",						// Y scale
//												 RTREAL, RTD(ro_ang),			// rotation angle					
//												 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				case 4 : 
//					if (strcmpi(boname,"2p-s120.dwg") == 0)
//						sc_fac = 1.0;
//					else {
//						if (cu_ltscl.resval.rreal == 1.0) {
//							//_MSGTable(665);
//							//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
//							sc_int = ads_getreal("\n축척 <1>: ", &sc_fac);
//						}
//						else
//							sc_fac = cu_ltscl.resval.rreal;
//					}
//					if ((strcmpi(boname,"2p-s105.dwg") == 0) || (strcmpi(boname,"2p-s106.dwg") == 0) ||
//						(strcmpi(boname,"2p-s114.dwg") == 0) || (strcmpi(boname,"2p-s115.dwg") == 0)) {
//						strcpy(actgo, i_lay);
//					}
//					else {
//						//_MSGTable(659);
//						//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//						ads_printf("\n회전 각도 <0.00>: ");
//						pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//														 RTREAL, sc_fac,				// X scale
//														 RTSTR, "",						// Y scale
//														 RTSTR, PAUSE,			// rotation angle					
//														 RTNONE);
//						ads_cmd(pCmdList);
//						ads_relrb(pCmdList);
//					}
//					break;
//				case 5 : 
//					//_MSGTable(665);
//					//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
//					sc_int = ads_getreal("\n축척 <1>: ", &sc_fac);
//					if (!sc_fac)
//						sc_fac = 1.0;
//					//_MSGTable(659);
//					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//					ads_printf("\n회전 각도 <0.00>: ");
//					pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//														 RTREAL, sc_fac,				// X scale
//														 RTSTR, "",						// Y scale
//														 RTSTR, PAUSE,			// rotation angle					
//														 RTNONE);
//					ads_cmd(pCmdList);
//					ads_relrb(pCmdList);
//					break;
//				case 10 : 
//					//Ret = ads_getreal("\n>> Scale Factor <1.0> : ", &InScale);
//					Ret = ads_getreal("\n축척 <1>: ", &InScale);
//					switch(Ret) {
//					case RTERROR : 
//					case RTCAN : 
//						cpads_reco(); 
//						return; 
//					case RTNONE :
//						InScale = 1.0;
//						//ads_printf("\n>> Rotation Angle <0.00> : ");
//						ads_printf("\n회전 각도 <0.00>: ");
//						pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//														 RTREAL, InScale,				// X scale
//														 RTSTR, "",						// Y scale
//														 RTSTR, PAUSE,			// rotation angle					
//														 RTNONE);
//						ads_cmd(pCmdList);
//						ads_relrb(pCmdList);
//						break;                                                  
//					case RTNORM  :
//						//ads_printf("\n>> Rotation Angle <0.00> : ");
//						ads_printf("\n회전 각도 <0.00>: ");
//						pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//														 RTREAL, InScale,				// X scale
//														 RTSTR, "",						// Y scale
//														 RTSTR, PAUSE,			// rotation angle					
//														 RTNONE);
//						ads_cmd(pCmdList);
//						ads_relrb(pCmdList);
//						break;
//					}
//					break;
//					default : 
//						break;
//                 }
//				 loop = 0;
//				 break;
//          case 1 : 
//			  get_layer("LAYER",i_lay,"S");
//			  strcpy(i_lay, CommonTable[GetLayerPos].List);
//			  ads_command(RTSTR, "-layer",RTSTR,"s",RTSTR,i_lay,RTSTR,"",0);
//			  break;
//          case 2 : 
//			  argList = ads_buildlist(RTSTR,"acad_colordlg", RTSHORT,libcolor, 0);
//			  rc = ads_invoke(argList, &rslt);
//			  if ((rc != RTNORM) || (rslt == NULL))
//				  ads_alert("\nACAD_COLORDLG Function call failed.");
//			  else if ( rslt->resval.rint >= 0 && rslt->resval.rint <= 256)
//				  libcolor = rslt->resval.rint;
//			  ads_relrb(argList);
//			  //ads_relrb(rslt);
//			  set_color((short)libcolor);
//			  break;
//          case 3 : 
//			  get_layer("LTYPE","CONTINUOUS","S");
//			  strcpy(i_lin, CommonTable[GetLayerPos].List);
//			  ads_command(RTSTR,"-linetype",RTSTR,"s",RTSTR,i_lin,RTSTR,"",0);
//			  break;
//          case 4 : 
//			  loop = 0; 
//			  break;
//          default : 
//			  break;
//        }
//      } // while end
//
//      if (strcmpi(libmsgof,"0\0") == 0) 
//		  loop1 = 0;
//      if (strcmpi(actgo,"\0") != 0) 
//		  loop1 = 0;
//      if (strcmpi(OptionMessage, "1") == 0) 
//		  loop1 = 1;
//      while (loop1) {
//		  ads_initget(RSG_OTHER,"Copy mIrror Move Rotate Scale Undo Quit");
//		  //if ((retcode=ads_getkword("\n>> Copy/mIrror/Move/Rotate/Scale/Undo/<Quit> : ", get_key)) == RTNORM) {
//		  if ((retcode=ads_getkword("\n복사(C)/반사(I)/이동(M)/회전(R)/축척(S)/취소(U)/종료(Q): ", get_key)) == RTNORM) {
//			  if (!strcmpi(get_key, "Copy"))   
//				  type_case = 1;
//			  if (!strcmpi(get_key, "mIrror")) 
//				  type_case = 2;
//			  if (!strcmpi(get_key, "Move"))   
//				  type_case = 3;
//			  if (!strcmpi(get_key, "Rotate")) 
//				  type_case = 4;
//			  if (!strcmpi(get_key, "Scale"))  
//				  type_case = 5;
//			  if (!strcmpi(get_key, "Undo"))   
//				  type_case = 6;
//			  if (!strcmpi(get_key, "Quit"))   
//				  type_case = 7;
//			  
//			  ads_entlast(last_sel);
//			  rblist_list = ads_entget(last_sel);
//			  Spoint = assoc(rblist_list, 10);
//			  ins_pt[0] = Spoint->resval.rpoint[0];
//			  ins_pt[1] = Spoint->resval.rpoint[1];
//			  ins_pt[2] = Spoint->resval.rpoint[2];
//
//			  switch(type_case) {
//			  case 1: 
//				  pnt = 1;
//				  if (ads_entlast(ss) != RTNORM) {
//					  //_MSGTable(381);
//					  //ads_printf(MsgBUF/*"entity not found"*/);
//					  ads_printf("<*ERROR*> 엔티티를 찾을 수 없습니다.");
//				  }
//				  while (pnt) {
//					  //_MSGTable(383);
//					  //if ((r_pt2 = ads_getpoint(ins_pt,MsgBUF/*"\n>> Second point of displacement [2.P] : "*/,pt2)) != RTNORM) {
//					  if ((r_pt2 = ads_getpoint(ins_pt,"\n변위점: ",pt2)) != RTNORM) {
//						  cpads_reco();
//						  ads_relrb(rblist_list);
//						  return;
//					  }
//					  if (r_pt2 != 0) {
//						  //_MSGTable(383);
//						  //ads_getpoint(ins_pt,MsgBUF/*"\n>> Second point of displacement [2.P] : "*/, pt2);
//						  ads_getpoint(ins_pt,"\n변위점: ", pt2);
//						  cpads_reco();
//						  ads_relrb(rblist_list);
//						  return;
//					  }
//					  ads_command(RTSTR, "copy", RTENAME, ss, RTSTR, "", RTPOINT, ins_pt, RTPOINT, pt2, RTNONE);
//				  }
//				  break;
//			  case 2: 
//				  //_MSGTable(913);
//				  //ads_printf(MsgBUF/*"\n>> First point of mirror line [1.P] : "*/);
//				  ads_printf("\nMirror선의 첫번째 점: ");
//				  ads_command(RTSTR, "mirror", RTSTR, "l", RTSTR, "",RTSTR, PAUSE,RTSTR, PAUSE,RTSTR, "y",RTNONE);
//				  break;
//			  case 3: 
//				  //_MSGTable(383);
//				  //ads_printf(MsgBUF/*"\n>> Second point of displacemenr [2.P] : "*/);
//				  ads_printf("\nMirror선의 두번째 점: ");
//				  ads_command(RTSTR, "move", RTSTR, "l", RTSTR, "", RTPOINT, ins_pt, RTSTR, PAUSE,RTNONE);
//				  break;
//			  case 4: 
//				  //_MSGTable(659);
//				  //ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//				  ads_printf("\n회전 각도 <0.00>: ");
//				  ads_command(RTSTR, "rotate", RTSTR, "l", RTSTR, "", RTPOINT, ins_pt, RTSTR, PAUSE,RTNONE);
//				  break;
//			  case 5: 
//				  //_MSGTable(665);
//				  //ads_printf(MsgBUF/*"\n>> Scale factor <1.0> : "*/);
//				  ads_printf("\n축척 <1>: ");
//				  ads_command(RTSTR, "scale", RTSTR, "l", RTSTR, "", RTPOINT, ins_pt, RTSTR, PAUSE, RTNONE);
//				  break;
//			  case 6: 
//				  ads_command(RTSTR, "u", RTNONE);
//				  ads_redraw(NULL, 0);
//				  break;
//			  case 7: 
//				  type_case = 0;
//				  break;
//			  default : 
//				  break;
//			  }
//			  ads_relrb(rblist_list);
//			  //ads_relrb(Spoint);
//		  }
//		  
//		  loop1 = 0;
//		  sc_fac = 1.0;
//      }
//    }
//    
//	if (strcmpi(actgo,"\0") != 0) {
//		set_var_int("ATTDIA",1);
//		ads_command(RTSTR, "-layer",RTSTR,"s",RTSTR,actgo,RTSTR,"",0);
//		//_MSGTable(659);
//		//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
//		ads_printf("\n회전 각도 <0.00>: ");
//		pCmdList = ads_buildlist(RTSTR, "insert", RTSTR, nbname, RTPOINT, ins_pt,
//								 RTREAL, sc_fac,				// X scale
//								 RTSTR, "",						// Y scale
//								 RTSTR, PAUSE,					// rotation angle					
//								 RTNONE);
//		ads_cmd(pCmdList);
//		ads_relrb(pCmdList);
//    }
//
//    cpads_reco();  
//}
//
//
//


///*********************************************************/
//int igetsym(char *lvar)
//{
//    struct resbuf *rb = NULL;
//    long value=0;
//    ads_getsym(lvar, &rb);
//    value = rb->resval.rint;
//    ads_relrb(rb);
//    return value;
//}
///*********************************************************/
//ads_real rgetsym(char *lvar)
//{
//    struct resbuf *rb = NULL;
//    ads_real value;
//    ads_getsym(lvar, &rb);
//    value = rb->resval.rreal;
//    ads_relrb(rb);
//    return value;
//}
///*********************************************************/
//char *sgetsym(char *lvar)
//{
//    struct resbuf *rb = NULL;
//    char value[30]="\0", *tmp = NULL;
//    ads_getsym(lvar, &rb);
//    strcpy(value,rb->resval.rstring);
//    //strcpy(tmp,value);
//    tmp=&value[0];
//    ads_relrb(rb);
//    return tmp;
//}
///*********************************************************/



void set_color(short set_color)
{
	//-- by iknow... 2006.4.19 --//
	TCHAR szBuf[_MAX_PATH] = {0};
	_itot(set_color, szBuf, 10);
	VarSetString(_T("CECOLOR"), szBuf);

    //if(set_color > 256)
    //   set_color = 256;
    //switch(set_color)
    //{
    //  case 0:   ads_command(RTSTR, _T("color"), RTSTR, _T("byblock"), RTNONE); 
		  //      break;
    //  case 256: ads_command(RTSTR, _T("color"), RTSTR, _T("bylayer"), RTNONE); 
		  //      break;
    //  default:  com_rtstart(set_color, 0, 0, 0, 0, 0); 
				//ads_command(RTSTR, _T("color"), RTSTR_S,s1 , RTNONE);
    //            com_rtsend();
		  //      break;
    //}
}
/*----------------------------------------------------------------------------*/
//void get_layer(char *Type, char *Name, char *DCL)
void get_layer(TCHAR *pType, TCHAR *Name, TCHAR *DCL) // modified by lado
{
   int mem_layer_pos = 0;
   int i, ID, Status, flag = TRUE;
   TCHAR DclType[7];
   ads_hdlg hdlg;
   struct resbuf *Table=NULL;
   struct resbuf *lName1=NULL, *lName2=NULL, *Com1=NULL, *Com2=NULL;
   TCHAR *ent_list[] = { _T("LINE"),_T("POLYLINE"), _T("ARC"), _T("CIRCLE"), _T("DIMENSION"),
                        _T("INSERT"), _T("TEXT"), _T("SOLID"), _T("POINT"), _T("3DFACE"),
                        _T("ATTDEF"), _T("ATTRIB"), _T("SEQEND"), _T("SHAPE"), _T("TRACE"),
                        _T("VERTEX"), _T("VIEWPORT") };
   Acad::ErrorStatus es;

   TCHAR Type[8] = {0}; _tcscpy(Type, pType); // added by lado

   GetLayerLength = GetLayerPos = 0;
   _tcscpy(SingleMulti, DCL);
   if (_tcsicmp(_tcsupr(Type), _T("LAYER")) == 0) {
      _tcscpy(ListKey, _T("layer_lst")); _tcscpy(NameKey, _T("layer_name"));
      if (_tcsicmp(DCL, _T("S")) == 0) _tcscpy(DclType, _T("slayer"));
      else if (_tcsicmp(DCL, _T("M")) == 0) _tcscpy(DclType, _T("mlayer"));
   }
   else if (_tcsicmp(_tcsupr(Type), _T("ENTITY")) == 0) {
      _tcscpy(ListKey, _T("et_list")); _tcscpy(NameKey, _T("et_name")); _tcscpy(DclType, _T("mentity"));
   }
   else {
      // Linetype Process
      if (_tcsicmp(_tcsupr(Type), _T("LTYPE")) == 0) {
         _tcscpy(ListKey, _T("lt_list")); _tcscpy(NameKey, _T("lt_name"));
         if (_tcsicmp(DCL, _T("S")) == 0) _tcscpy(DclType, _T("sltype"));
         else if (_tcsicmp(DCL, _T("M")) == 0) _tcscpy(DclType, _T("mltype"));
      }
      // Style Process
      else if (_tcsicmp(_tcsupr(Type), _T("STYLE")) == 0) {
         _tcscpy(ListKey, _T("ts_list")); _tcscpy(NameKey, _T("ts_name"));
         if (_tcsicmp(_tcsupr(DCL), _T("S")) == 0) _tcscpy(DclType, _T("sstyle"));
         else if (_tcsicmp(_tcsupr(DCL), _T("M")) == 0) _tcscpy(DclType, _T("mstyle"));
      }
      // Block Process
      else if (_tcsicmp(_tcsupr(Type), _T("BLOCK")) == 0) {
         _tcscpy(ListKey, _T("bk_list")); _tcscpy(NameKey, _T("bk_name"));
         if (_tcsicmp(DCL, _T("S")) == 0) _tcscpy(DclType, _T("sblock"));
         else if (_tcsicmp(DCL, _T("M")) == 0) _tcscpy(DclType, _T("mblock"));
      }
   }

   // Layer Process
   if (_tcsicmp(Type, _T("LAYER")) == 0) {          //-------- R14 BY HAN
       struct resbuf *result=NULL;

	   // modified by merlin
	   // 
//	   list=ads_buildlist(RTSTR, "C:cadp_lylist", RTSTR, "LAYER", RTNONE);
		AcDbLayerTable* pTable = NULL;
		es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return;

		AcDbLayerTableIterator* pIter = NULL;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) {
			pTable->close();
			return;	
		}
		AcDbLayerTableRecord* pRecord = NULL;
		TCHAR *layername=NULL;
		for(; !pIter->done(); pIter->step()) 
		{
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) {
				delete pIter;
				pTable->close();
				return;
			}
			pRecord->getName(layername);
			pRecord->close();
			
			//CString str;
			//str.Format(_T("%d_%s"), GetLayerLength, layername);
			//AfxMessageBox(str);

			_tcscpy(CommonTable[GetLayerLength++].List, layername);
		}
		delete pIter;
		pTable->close();
		GetLayerSort();
   }
   // Entity Process
   else if (_tcsicmp(Type, _T("ENTITY")) == 0) {
      for(i = 0; i < 17;i++)
         _tcscpy(CommonTable[i].List, ent_list[i]);
      GetLayerLength = 17;
      GetLayerSort();
   }
   // Other Process
   else if (_tcsicmp(Type, _T("STYLE")) == 0) {
		AcDbTextStyleTable *pTable = NULL;
		es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return;
		AcDbTextStyleTableIterator *pIter = NULL;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) {
			pTable->close();
			return;
		}
		TCHAR *stylename=NULL;
		AcDbTextStyleTableRecord *pRecord = NULL;
		for (; !pIter->done(); pIter->step()) {
			pIter->getRecord(pRecord, AcDb::kForRead);
			pRecord->getName(stylename);
			_tcscpy(CommonTable[GetLayerLength++].List, stylename);
			pRecord->close();
		}
		delete pIter;
		pTable->close();
		GetLayerSort();
   } else if (_tcsicmp(Type, _T("LTYPE")) == 0) {
	   AcDbLinetypeTable *pTable = NULL;
		es = acdbCurDwg()->getLinetypeTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return;
		AcDbLinetypeTableIterator *pIter = NULL;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) {
			pTable->close();
			return;
		}
		TCHAR *ltypename=NULL;
		AcDbLinetypeTableRecord *pRecord = NULL;
		for (; !pIter->done(); pIter->step()) {
			pIter->getRecord(pRecord, AcDb::kForRead);
			pRecord->getName(ltypename);
			_tcscpy(CommonTable[GetLayerLength++].List, ltypename);
			pRecord->close();
		}
		delete pIter;
		pTable->close();
		GetLayerSort();
   } else if (_tcsicmp(Type, _T("BLOCK")) == 0) {
	   AcDbBlockTable *pTable = NULL;
		es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return;
		AcDbBlockTableIterator *pIter = NULL;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) {
			pTable->close();
			return;
		}
		TCHAR *blockname=NULL;
		AcDbBlockTableRecord *pRecord = NULL;
		for (; !pIter->done(); pIter->step()) {
			pIter->getRecord(pRecord, AcDb::kForRead);
			pRecord->getName(blockname);
			_tcscpy(CommonTable[GetLayerLength++].List, blockname);
			pRecord->close();
		}
		delete pIter;
		pTable->close();
		GetLayerSort();
   }

	// DCL Process
	TCHAR str[_MAX_PATH];
	SearchDCLPath(_T("layer.dcl"), str);
	if (ads_load_dialog(str, &ID) == RTNORM) {
//	if (ads_load_dialog(SearchDCLPath("layer.dcl"), &ID) == RTNORM) {
      while (flag) {
        if (ads_new_dialog(DclType, ID, (CLIENTFUNC)0, &hdlg) == RTNORM) {
         GetLayerInit(hdlg, Name);
			mem_layer_pos = GetLayerPos;
            GetLayerActionTile(hdlg);
            ads_start_dialog(hdlg, &Status);
            switch(Status) {
               case 0 :	GetLayerPos = mem_layer_pos; 
						_tcscpy(mValue, _T("-1"));
						ads_unload_dialog(ID);		
						m_bLayerSelectCheck = 0;
						return ;
               case 1 : ads_unload_dialog(ID);
						m_bLayerSelectCheck = 1;
						return ;
            }
         } // if loop
		 else
		 {
			 return ;
		 }
      } // while loop
      ads_unload_dialog(ID);
   }
}



/*----------------------------------------------------------------------------*/
//Boolean get_layer_for_LON(char *Type, char *Name, char *DCL, int ltORlf)
//{
//   int mem_layer_pos = 0;
//   int ID, Status, flag = TRUE;
//   char DclType[7];
//   ads_hdlg hdlg;
//   struct resbuf *Table=NULL;
//   struct resbuf *lName1=NULL, *lName2=NULL, *Com1=NULL, *Com2=NULL;
//
////   strcpy(mValue, "0");
//   GetLayerLength = GetLayerPos = 0;
//   strcpy(SingleMulti, DCL);
//   if (strcmpi(strupr(Type), "LAYER") == 0) {
//      strcpy(ListKey, "layer_lst"); strcpy(NameKey, "layer_name");
//      if (strcmpi(DCL, "S") == 0) strcpy(DclType, "slayer");
//      else if (strcmpi(DCL, "M") == 0) strcpy(DclType, "mlayer");
//   }
//
//    switch(ltORlf)
//	{
//	case 0: //LOF
//		if (strcmpi(Type, "LAYER") == 0) 
//		{
//           struct resbuf *result=NULL, *list, *hpt1, *hpt2;     //--- R14 BY HAN
//	   // modified by merlin
//	   // 
////           list=ads_buildlist(RTSTR, "C:cadp_lylist", RTSTR, "LOF", RTNONE);
//		   list=ads_buildlist(RTSTR, "C:CADP_LYLIST", RTSTR, "LOF", RTNONE);
//		   
//           if (list!=NULL){
//              ads_invoke(list, &result); 
//              ads_relrb(list);
//              }
//
//           if (result != NULL){
//              hpt1=result;
//              strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//    
//              while (hpt1->rbnext != NULL){
//                 hpt2 = hpt1->rbnext;
//                 hpt1 = hpt2;
//                 strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//                 }
//              ads_relrb(result);
//    	      GetLayerSort();
//		      if (Name == NULL) strcpy(Name, CommonTable[0].List);
//              }
//		}
//		break;
//	case 1: //LON
//		if (strcmpi(Type, "LAYER") == 0) {
//           struct resbuf *result=NULL, *list, *hpt1, *hpt2;     //--- R14 BY HAN
//	   // modified by merlin
//	   // 
////           list=ads_buildlist(RTSTR, "C:cadp_lylist", RTSTR, "LON", RTNONE);
//		   list=ads_buildlist(RTSTR, "C:CADP_LYLIST", RTSTR, "LON", RTNONE);
//           if (list!=NULL){
//              ads_invoke(list, &result); 
//              ads_relrb(list);
//              }
//
//           if (result != NULL) {
//              hpt1=result;
//              strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//    
//              while (hpt1->rbnext != NULL){
//                 hpt2 = hpt1->rbnext;
//                 hpt1 = hpt2;
//                 strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//                 }
//              ads_relrb(result);
//              GetLayerSort();
//              if (Name == NULL) strcpy(Name, CommonTable[0].List);
//              }
//		}
//		break;
//	case 2:	//LT
//		if (strcmpi(Type, "LAYER") == 0) {
//           struct resbuf *result=NULL, *list, *hpt1, *hpt2;     //--- R14 BY HAN
//	   // modified by merlin
//	   // 
////           list=ads_buildlist(RTSTR, "C:cadp_lylist", RTSTR, "LT", RTNONE);
//		   list=ads_buildlist(RTSTR, "C:CADP_LYLIST", RTSTR, "LT", RTNONE);
//           if (list!=NULL){
//              ads_invoke(list, &result); 
//              ads_relrb(list);
//              }
//
//           if (result != NULL){
//              hpt1=result;
//              strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//    
//              while (hpt1->rbnext != NULL){
//                 hpt2 = hpt1->rbnext;
//                 hpt1 = hpt2;
//                 strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//                 }
//              ads_relrb(result);
//		      GetLayerSort();
//		      if (Name == NULL) strcpy(Name, CommonTable[0].List);
//              }
//		}
//		break;
//	case 3: //LF
//		if(strcmpi(Type, "LAYER") == 0) {
//           struct resbuf *result=NULL, *list, *hpt1, *hpt2;     //--- R14 BY HAN
//	   // modified by merlin
//	   // 
////           list=ads_buildlist(RTSTR, "C:cadp_lylist", RTSTR, "LF", RTNONE);
//		   list=ads_buildlist(RTSTR, "C:CADP_LYLIST", RTSTR, "LF", RTNONE);
//           if (list!=NULL){
//              ads_invoke(list, &result); 
//              ads_relrb(list);
//              }
//
//           if (result != NULL){
//              hpt1=result;
//              strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//    
//              while (hpt1->rbnext != NULL){
//                 hpt2 = hpt1->rbnext;
//                 hpt1 = hpt2;
//                 strcpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
//                 }
//              ads_relrb(result);
//			  GetLayerSort();
//			  if (Name == NULL) strcpy(Name, CommonTable[0].List);
//              }
//		}
//		break;
//	default:	break;
//	}
//   
//   // DCL Process
//   if (ads_load_dialog(SearchDCLPath("layer.dcl"), &ID) == RTNORM) {
//      while (TRUE) {
//         if (ads_new_dialog(DclType, ID, (CLIENTFUNC)0, &hdlg) == RTNORM) {
//            GetLayerInit(hdlg, Name);
//			mem_layer_pos = GetLayerPos;
//            GetLayerActionTile(hdlg);
//            ads_start_dialog(hdlg, &Status);
//            switch(Status) {
//               case 0 :	GetLayerPos = mem_layer_pos; 
//						ads_unload_dialog(ID);		
//						return FALSE;
//               case 1 : ads_unload_dialog(ID);
//						return TRUE;
//            }
//         } // if loop
//      } // while loop
//     
//   }
//	return FALSE;
//}		   


/*----------------------------------------------------------------------------*/
void GetLayerSort(void)
{
   int i, j;
   TCHAR Tmp[100]={0};

   for(i = 1;i < GetLayerLength;i++) {
      for(j = i-1;j >= 0;j--) {
         if (*(CommonTable[j].List) > *(CommonTable[j+1].List)) {
            _tcscpy(Tmp, CommonTable[j].List);
            _tcscpy(CommonTable[j].List, CommonTable[j+1].List);
            _tcscpy(CommonTable[j+1].List, Tmp);
         }
         else
            break;
      }
   }
}

/*----------------------------------------------------------------------------*/
void GetLayerInit(ads_hdlg InitHdlg, TCHAR *Name)
{
   int i, Same=FALSE;
   TCHAR NO[4];

   // List Box Process
   ads_start_list(InitHdlg, ListKey, LIST_NEW, 0);
   for(i = 0;i < GetLayerLength;i++)
      ads_add_list(CommonTable[i].List);
   ads_end_list();

   // Set Tile Process
   for(i = 0;i < GetLayerLength;i++) {
      if (_tcsicmp(Name, CommonTable[i].List) == 0) {
         Same = TRUE;
         GetLayerPos = i;
      }
   }

   switch(Same) {
      case TRUE  : _itot(GetLayerPos, NO, 10); break;
      case FALSE : GetLayerPos = 0;
                   _itot(GetLayerPos, NO, 10); break;
   }
   ads_set_tile(InitHdlg, ListKey, NO);
   ads_set_tile(InitHdlg, NameKey, CommonTable[GetLayerPos].List);

   _tcscpy(mValue, NO);
}

/*----------------------------------------------------------------------------*/
void GetLayerActionTile(ads_hdlg ActionHdlg)
{
   ads_action_tile(ActionHdlg, ListKey,  (CLIENTFUNC)GetLayerList);
   ads_action_tile(ActionHdlg, NameKey, (CLIENTFUNC)GetLayerName);

   ads_action_tile(ActionHdlg, _T("accept"), dlg_OK);
   ads_action_tile(ActionHdlg, _T("cancel"), dlg_CANCEL);

}
void CALLB dlg_OK(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, 1);
}
void CALLB dlg_CANCEL(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, 0);
}
/*----------------------------------------------------------------------------*/
void CALLB GetLayerList(ads_callback_packet *cpkt)
{
   if (_tcsicmp(SingleMulti, _T("S")) == 0) {
      GetLayerPos = _ttoi(cpkt->value);
      ads_set_tile(cpkt->dialog, NameKey, CommonTable[GetLayerPos].List);
   }
   else if (_tcsicmp(SingleMulti, _T("M")) == 0)
      _tcscpy(mValue, cpkt->value);
}

/*----------------------------------------------------------------------------*/
void CALLB GetLayerName(ads_callback_packet *cpkt)
{
   int i;
   TCHAR NO[4], tmp[5];										   

   for(i = 0;i < GetLayerLength;i++) {
      if (_tcsicmp(_tcsupr(cpkt->value), CommonTable[i].List) == 0) {
		GetLayerPos = i;
		if (_tcsicmp(SingleMulti, _T("M")) == 0)
		{
		   _itot(i, tmp, 10);
		   _tcscpy(mValue, tmp);        
		}
         _itot(GetLayerPos, NO, 10);
         ads_set_tile(cpkt->dialog, ListKey, NO);
         ads_set_tile(cpkt->dialog, NameKey, CommonTable[GetLayerPos].List);
         break;
      }
   }
}

/*
void set_var_int(char *var, int value)
{
    struct resbuf rb;

    rb.restype = RTSHORT;
    rb.resval.rint = (short)value;
    ads_setvar(var, &rb);
}

void set_var_real(char *var, ads_real value)
{
    struct resbuf rb;

    rb.restype = RTREAL;
    rb.resval.rreal = value;
    ads_setvar(var, &rb);
}

void set_var_char(char *var, char *value)
{
    struct resbuf rb;

    rb.restype = RTSTR;
    rb.resval.rstring = (char *)malloc(sizeof(char[20]));
    strcpy(rb.resval.rstring,value);
    ads_setvar(var, &rb);
    free(rb.resval.rstring);
}
*/

///*----------  CADP_BOX()  -------------------------*/
//void Cadp_Box(char *up_list1,struct resbuf *up_list2)
//{
//  ads_start_list(hdlg,up_list1,LIST_NEW,0);
//  while(up_list2){
//    ads_add_list(up_list2->resval.rstring);
//    up_list2 = up_list2->rbnext;
//    }
//  ads_end_list();
//}


///*---------------  CHAR *ADS_SUBSTR() ----------------------*/
//char *ads_substr(char *string,int location,int length)
//{
//  char *temp1, *result;
//
//  if(length) result = (char *) malloc ((sizeof(char))*length+1);
//  temp1 = string+(location-1);
//
//  if(length) { strncpy(result,temp1,length);
//               result[length] = '\0';
//            }
//  else       strcpy(result,temp1);
//  return (result);
//}


int acolordlg(int a_col)
{
    int rc;
    struct resbuf *argList, *rslt = NULL;

    argList = ads_buildlist(RTSTR, _T("acad_colordlg"), RTSHORT, a_col, 0);
    rc = ads_invoke(argList, &rslt);
    if ((rc != RTNORM) || (rslt == NULL))
	{
        //_MSGTable(3);
		//ads_printf(MsgBUF/*"\nACAD_COLORDLG Function call failed."*/);
		ads_printf(_T("\n<*ERROR*> ACAD_COLORDLG를 실행할 수 없습니다."));
	}
    else if ( rslt->resval.rint >= 0 && rslt->resval.rint <= 256)
        a_col = rslt->resval.rint;
    ads_relrb(argList);
    ads_relrb(rslt);
    return a_col;
}


//void sel_ename(ads_name bename)
//{
//  ads_ssadd(NULL,NULL,sename);
//  while (ads_entnext(bename,bename) == RTNORM)
//     ads_ssadd(bename,sename,sename);
//}




//int cadp_help(char *cmd_name,short sld_exist)
//{
//   int dbstatus,dclid;
//   ads_hdlg hdlg;
//
//   sld_START=0;
//
//   //if(ads_load_dialog("CADPHLP.DCL",&dclid)!=RTNORM){
//   if(ads_load_dialog(SearchDCLPath("CADPHLP.DCL"),&dclid)!=RTNORM){
//       //ads_printf("\nCan't find 'CADPHLP.DCL' file\n");
//	   ads_printf("\n<*ERROR*> 'CADPHLP.DCL' 파일을 찾을 수 없습니다.");
//       return RTERROR;
//   }
//   if(!sld_exist){
//      if(ads_new_dialog("no_slide_help",dclid,NULLCB,&hdlg) != RTNORM){
//          ads_fail("Unable to initialize dialogue box called!\n");
//          ads_unload_dialog(dclid);
//          return RTERROR;
//      }
//   }
//   else{
//      if(ads_new_dialog("slide_help",dclid,NULLCB,&hdlg) != RTNORM){
//          ads_fail("Unable to initialize dialogue box called!\n");
//          ads_unload_dialog(dclid);
//          return RTERROR;
//      }
//   }
//
//   if(sld_exist){
//       ads_action_tile(hdlg,"next",help_next);
//       ads_action_tile(hdlg,"prev",help_previous);
//       ads_set_tile(hdlg,"text1",sld_TEXT[sld_START]);
//       ads_set_tile(hdlg,"text2",sld_TEXT[sld_START+1]);
//       ads_set_tile(hdlg,"help_list","1");
//
//       c_sld_image(hdlg,"help_image1",sld_NAME[sld_START]);
//       c_sld_image(hdlg,"help_image2",sld_NAME[sld_START+1]);
//
//       if(sld_NUM > 2)
//          ads_mode_tile(hdlg,"prev",MODE_DISABLE);
//       else
//       {
//          ads_mode_tile(hdlg,"prev",MODE_DISABLE);
//          ads_mode_tile(hdlg,"next",MODE_DISABLE);
//       }
//   }
//
//   set_help_list(hdlg,cmd_name);
//
//   ads_start_dialog(hdlg,&dbstatus);
//   ads_unload_dialog(dclid);
//
//   return RTNORM;
//}



//void set_help_list(ads_hdlg hdlg,char *cmd_name)
//{
//    char help_fname[_MAX_PATH],*cmd_key,temp[_MAX_PATH],tmp_env[_MAX_PATH]="\0"; //
//    FILE *fp;
//
//    sprintf(tmp_env ,"%s", acpxLocation());
//    sprintf(help_fname,"%s\\CADP.HLP",tmp_env);
//    if((fp=fopen(help_fname,"rt"))==NULL){
//        //ads_printf("\nCan't open CADP.HLP file!\n");
//		ads_printf("\n<*ERROR*> 'CADP.HLP' 파일을 열 수 없습니다.");
//        return;
//    }
//    ads_start_list(hdlg,"help_list",LIST_NEW,0);
//    while(1){
//        fgets(temp,100,fp);
//        if(feof(fp)) break;
//        if(temp[0]!='\\') continue;
//        cmd_key = strtok(temp+1, "\n\0");	  //str_trim(&temp[1])
//		if( cmd_key != NULL )
//		{
//			if(!strcmpi(cmd_key,cmd_name)){
//				while(1){
//					fgets(temp,100,fp);
//					if(temp[0]=='\\') break;
//					temp[strlen(temp)-1]='\0';
//					ads_add_list(temp);
//				}
//				break;
//			}
//		}
//    }
//    fclose(fp);
//    ads_end_list();
//}
//


//static void CALLB help_next(ads_callback_packet *cpkt)
//{
//
//    sld_START=(short)(sld_START+2);
//    if(sld_START>0) ads_mode_tile(cpkt->dialog,"prev",MODE_ENABLE);
//    if(sld_START>=sld_NUM){
//       ads_mode_tile(cpkt->dialog,"next",MODE_DISABLE);
//       sld_START=(short)(sld_START-2);
//    }
//    else{
//       c_sld_image(cpkt->dialog,"help_image1","");
//       c_sld_image(cpkt->dialog,"help_image2","");
//       c_sld_image(cpkt->dialog,"help_image1",sld_NAME[sld_START]);
//       c_sld_image(cpkt->dialog,"help_image2",sld_NAME[sld_START+1]);
//
//       ads_set_tile(cpkt->dialog,"text1",sld_TEXT[sld_START]);
//       ads_set_tile(cpkt->dialog,"text2",sld_TEXT[sld_START+1]);
//    }
//}
//
//
//static void CALLB help_previous(ads_callback_packet *cpkt)
//{
//
//    sld_START=(short)(sld_START-2);
//    if(sld_START<sld_NUM) ads_mode_tile(cpkt->dialog,"next",MODE_ENABLE);
//    if(sld_START<0){
//       ads_mode_tile(cpkt->dialog,"prev",MODE_DISABLE);
//       sld_START=0;
//    }
//    else{
//       c_sld_image(cpkt->dialog,"help_image1","");
//       c_sld_image(cpkt->dialog,"help_image2","");
//       c_sld_image(cpkt->dialog,"help_image1",sld_NAME[sld_START]);
//       c_sld_image(cpkt->dialog,"help_image2",sld_NAME[sld_START+1]);
//
//       ads_set_tile(cpkt->dialog,"text1",sld_TEXT[sld_START]);
//       ads_set_tile(cpkt->dialog,"text2",sld_TEXT[sld_START+1]);
//    }
//}



/*------------------------------------------------------------------------------*/
/* 				New Commom Function      96.6.5    By Park Chong Suk			*/
/*------------------------------------------------------------------------------*/

//char* Get_Current_LayerName()
//{
//	char* TMP;
//	
//	ads_getvar("CLAYER", &cu_ola);
//	TMP = cu_ola.resval.rstring;
//
//	return TMP;
//}




//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.12.6 --// Korean Express 레이어 코드 체계..

// 객체가 분류에 속해 있는지 여부 리턴..

BOOL CheckEntity(LPCTSTR lpszSectionCode, UINT nMode, AcDbObjectId objId)
{
	CStringArray codeArray, layerArray;
	if (!CheckLayer(lpszSectionCode, nMode, codeArray, layerArray))		return FALSE;

	int nLen = layerArray.GetSize();
	for (int i=0;i<nLen;i++)
	{
		CString strLayer = layerArray.GetAt(i);
		if (strLayer.IsEmpty())	continue;

		AcDbEntity* pEnt = NULL;
		if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead)==Acad::eOk)
		{	
			TCHAR* pszLayer = pEnt->layer();
			int nRet = strLayer.CompareNoCase(pszLayer);
			acutDelString(pszLayer);
			pEnt->close();
			if (nRet==0)	return TRUE;
		}
	}

	return FALSE;
}

BOOL CheckEntity(LPCTSTR lpszSectionCode, UINT nMode, ads_name ename)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);

	return CheckEntity(lpszSectionCode, nMode, objId);
}

bool CheckEntity(LPCTSTR lpszCode, AcDbObjectId objId)
{
	TCHAR szLayer[_MAX_PATH] = {0};
	if (!CheckLayer(lpszCode, szLayer))		return FALSE;

	AcDbEntity* pEnt = NULL;
	if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead)==Acad::eOk)
	{	
		TCHAR* pszEntLayer = pEnt->layer();		
		int nRet = _tcsicmp(szLayer, pszEntLayer);
		acutDelString(pszEntLayer);
		pEnt->close();
		if (nRet==0)	
			return TRUE;
	}
	return FALSE;
}

bool CheckEntity(LPCTSTR lpszCode, ads_name ename)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);
	return CheckEntity(lpszCode, objId);
}

//-- by iknow... 2006.8.10 --// 엔티티 레이어 이름 얻기
bool GetLayerName(AcDbObjectId objId, LPTSTR szLayer)
{
	AcDbEntity* pEnt = NULL;
	if(acdbOpenObject(pEnt, objId, AcDb::kForRead)==Acad::eOk)
	{		
		_tcscpy(szLayer, pEnt->layer());
		pEnt->close();
		return true;
	}
	return false;
}

bool GetLayerName(ads_name ename, LPTSTR szLayer)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);
	return GetLayerName(objId, szLayer);
}

//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.10.17 --// 레이어 정보를 구하기 위한 함수..
bool CheckLayerInfo(LPCTSTR lpszCode, LPTSTR lpszLayer, int& nColor, LPTSTR lpszLineType, LPTSTR lpszTitle, LPTSTR lpszDesc, BOOL bUseCodeMap)
{
	RegKey rKey;
	CString strCode(lpszCode);
	CString strKey = acpxProductKey() + _T("\\LayerInfo\\");

	if (bUseCodeMap)	// 매핑 데이터 사용시..
	{
		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		rKey.Open(strKey + _T("CodeMap"), HKEY_LOCAL_MACHINE, TRUE);
		if ((HKEY)rKey)
		{
			CString strTmp = rKey.GetString(lpszCode);
			if (!strTmp.IsEmpty())
				strCode = strTmp;
			rKey.Close();
		}
	}

	// 설정에 따른 레이어코드 찾기..
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	rKey.Open(strKey + _T("CodeData\\") + strCode, HKEY_LOCAL_MACHINE, TRUE);
	if (!(HKEY)rKey)		return false;

	CString strColor = rKey.GetString(_T("COLOR"));
	CString strLineType = rKey.GetString(_T("LINETYPE"));
	CString strTitle = rKey.GetString(_T("TITLE"));
	CString strLayer = rKey.GetString(_T("LAYER"));
	CString strDesc = rKey.GetString(_T("DESC"));

	if (strColor.IsEmpty()||strLayer.IsEmpty())		return false;

	if (lpszLayer!=NULL)
		_stprintf(lpszLayer, _T("%s"), strLayer);

	nColor = _ttoi(strDesc);

	if (lpszLineType!=NULL)
		_stprintf(lpszLineType, _T("%s"), strLineType);

	if (lpszTitle!=NULL)
		_stprintf(lpszTitle, _T("%s"), strTitle);

	if (lpszDesc!=NULL)
		_stprintf(lpszDesc, _T("%s"), strDesc);

	return true;
}

//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.7.27 --// 타이틀을 구하기 위한 함수..
bool CheckLayerTitle(LPCTSTR lpszCode, LPTSTR lpszTitle, BOOL bUseCodeMap, LPTSTR lpszLayer)
{
	RegKey rKey;
	CString strCode(lpszCode);
	CString strKey = acpxProductKey() + _T("\\LayerInfo\\");

	if (bUseCodeMap)	// 매핑 데이터 사용시..
	{
		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		rKey.Open(strKey + _T("CodeMap"), HKEY_LOCAL_MACHINE, TRUE);
		if ((HKEY)rKey)
		{
			CString strTmp = rKey.GetString(lpszCode);
			if (!strTmp.IsEmpty())
				strCode = strTmp;
			rKey.Close();
		}
	}

	// 설정에 따른 레이어코드 찾기..
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	rKey.Open(strKey + _T("CodeData\\") + strCode, HKEY_LOCAL_MACHINE, TRUE);
	if (!(HKEY)rKey)		return false;

	CString strColor = rKey.GetString(_T("COLOR"));
	CString strTitle = rKey.GetString(_T("TITLE"));
	CString strLayer = rKey.GetString(_T("LAYER"));

	if (strColor.IsEmpty()||strLayer.IsEmpty())		return false;

	if (lpszTitle!=NULL)
		_stprintf(lpszTitle, _T("%s"), strTitle);

	if (lpszLayer!=NULL)		// NULL경우? 사용가능 레이어 여부 확인용??
		_stprintf(lpszLayer, _T("%s"), strLayer);

	return true;
}

//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2006.1.25 --// 색상을 구하기위한 임시추가.
bool CheckLayerColor(LPCTSTR lpszCode, int& rnClr, BOOL bUseCodeMap, LPTSTR lpszLayer)
{
	RegKey rKey;
	CString strCode(lpszCode);
	CString strKey = acpxProductKey() + _T("\\LayerInfo\\");

	if (bUseCodeMap)	// 매핑 데이터 사용시..
	{
		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		rKey.Open(strKey + _T("CodeMap"), HKEY_LOCAL_MACHINE, TRUE);
		if ((HKEY)rKey)
		{
			CString strTmp = rKey.GetString(lpszCode);
			if (!strTmp.IsEmpty())
				strCode = strTmp;
			rKey.Close();
		}
	}

	// 설정에 따른 레이어코드 찾기..
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	rKey.Open(strKey + _T("CodeData\\") + strCode, HKEY_LOCAL_MACHINE, TRUE);
	if (!(HKEY)rKey)		return false;

	CString strColor = rKey.GetString(_T("COLOR"));
	CString strLayer = rKey.GetString(_T("LAYER"));

	if (strColor.IsEmpty()||strLayer.IsEmpty())		return false;

	if (lpszLayer!=NULL)		// NULL경우? 사용가능 레이어 여부 확인용??
		_stprintf(lpszLayer, _T("%s"), strLayer);

	rnClr = _ttoi(strColor);
	return true;
}


//-- by iknow... 2006.1.25 --// 색상을 구하기위한 임시추가.
bool Check_Layer_Color(const TCHAR *s_code, int& rnClr)
{
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));
	if (!varLayerFile.Type()) {
		ads_printf(_T("\n<*ERROR*> 레이어 파일 이름이 유효하지 않습니다"));
		return false;
	}
	_stprintf(_DFT_LAYER, _T("%s\\%s.lah"), acpxDataLocation(8), (const TCHAR*)varLayerFile) ;

	FILE *fp = NULL;
	if ((fp = _tfopen(_DFT_LAYER, _T("rt"))) == NULL) {
		ads_printf(_T("\n<*ERROR*> 레이어 정보 파일을 열지 못했습니다"));
		return false;
	}

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	char BUF[80] = {0};
	char Code[4]={0}, Note[34]={0}, Name[16]={0}, Color[13]={0}, Line[11]={0};
	while (TRUE) 
	{
		if (feof(fp))	break;
		fgets(BUF, 80, fp);
		strncpy(Code, BUF, 3);    
		strncpy(Note, BUF+3, 33);
		strncpy(Name, BUF+36, 15);
		strncpy(Color, BUF+51, 12);
		strncpy(Line, BUF+63, 10);
		if (stricmp(str_trim(Code), CT2A(s_code)) == 0) 
		{
			break;
		}
	}
	fclose(fp);

	rnClr = atoi(str_trim(Color));
	return true;
}

bool CheckLayer(LPCTSTR lpszSectionCode, UINT nMode, CStringArray& rCodeArray)
{
	CString strKey = acpxProductKey() + _T("\\LayerInfo\\Section\\") + lpszSectionCode;

	if (nMode & CHK_SECTION_ALL)
		strKey += _T("\\All");
	else if(nMode & CHK_SECTION_SUB)
		strKey += _T("\\Sub");

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(strKey, HKEY_LOCAL_MACHINE, TRUE);
	if (!(HKEY)rKey)		return false;
	
	BOOL bFirst = TRUE;
	for (;;)
	{
		CString strName = rKey.GetNextName(bFirst);
		bFirst = FALSE;
		if (strName.IsEmpty())	break;
		CString strCode = rKey.GetString(strName);
		if (strCode.IsEmpty())	continue;

		if (nMode & CHK_SECTION_EXCEPT_CNTL)	// _T("-CNTL") 목록에서 중심선을 제외하기 위해...
		{
			if (strCode.GetLength()>5)
				if (strCode.Right(5).CompareNoCase(_T("-CNTL"))==0)
					continue;	
		}
		if (nMode & CHK_SECTION_EXCEPT_FINL)	// _T("-FINL") 마감선 제외.. 벽체용..
		{
			if (strCode.GetLength()>5)
				if (strCode.Right(5).CompareNoCase(_T("-FINL"))==0)
					continue;	
		}

		rCodeArray.Add(strCode);
	}

	return true;
}

bool CheckLayer(LPCTSTR lpszSectionCode, UINT nMode, CStringArray& rCodeArray, CStringArray& rLayerArray)
{
	if (!CheckLayer(lpszSectionCode, nMode, rCodeArray)) 		return false;
	int nLen = rCodeArray.GetSize();
	rLayerArray.SetSize(nLen);
	for (int i=0;i<nLen;i++)
	{
		TCHAR szBuf[_MAX_PATH] = {0};
		if (CheckLayer(rCodeArray.GetAt(i), szBuf))
			rLayerArray.SetAt(i, szBuf);
	}
	return true;
}


bool CheckLayer(LPCTSTR lpszCode, LPTSTR lpszLayer, BOOL bUseCodeMap)	// bUseCodeMap 마감선등 지정레이어의 경우..
{
	RegKey rKey;
	CString strCode(lpszCode);
	CString strKey = acpxProductKey() + _T("\\LayerInfo\\");

	if (bUseCodeMap)	// 매핑 데이터 사용시..
	{
		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		rKey.Open(strKey + _T("CodeMap"), HKEY_LOCAL_MACHINE, TRUE);
		if ((HKEY)rKey)
		{
			CString strTmp = rKey.GetString(lpszCode);
			if (!strTmp.IsEmpty())
				strCode = strTmp;
			rKey.Close();
		}
	}

	// 설정에 따른 레이어코드 찾기..
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	rKey.Open(strKey + _T("CodeData\\") + strCode, HKEY_LOCAL_MACHINE, TRUE);
	if (!(HKEY)rKey)		return false;

	CString strLayer = rKey.GetString(_T("LAYER"));
	if (strLayer.IsEmpty())		return false;

	if (lpszLayer!=NULL)		// NULL경우? 사용가능 레이어 여부 확인용??
		_stprintf(lpszLayer, _T("%s"), strLayer);

	return true;
}

bool Check_Layer(const TCHAR *s_code, TCHAR *layername)
{
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));
	if (!varLayerFile.Type()) {
		ads_printf(_T("\n<*ERROR*> 레이어 파일 이름이 유효하지 않습니다"));
		return false;
	}
	_stprintf(_DFT_LAYER, _T("%s\\%s.lah"), acpxDataLocation(8), (const TCHAR*)varLayerFile) ;	

	FILE *fp = NULL;
	if ((fp = _tfopen(_DFT_LAYER, _T("rt"))) == NULL) {
		ads_printf(_T("\n<*ERROR*> 레이어 정보 파일을 열지 못했습니다"));
		return false;
	}

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	char BUF[80] = {0};
	char Code[4]={0}, Note[34]={0}, Name[16]={0}, Color[13]={0}, Line[11]={0};
	while (TRUE) 
	{
		if (feof(fp))	break;
		fgets(BUF, 80, fp);
		strncpy(Code, BUF, 3);    
		strncpy(Note, BUF+3, 33);
		strncpy(Name, BUF+36, 15);
		strncpy(Color, BUF+51, 12);
		strncpy(Line, BUF+63, 10);
		if (stricmp(str_trim(Code), CT2A(s_code)) == 0) 
		{
			break;
		}
	}
	fclose(fp);

	if (layername != NULL)
	{
		str_trim(Name);
		_tcscpy(layername, CA2T(Name));  // 2007.1 x64 Migration
	}
	return true;

}

//////////////////////////////////////////////////////////////////////////

//char *Check_Layer(char *s_code)
//{
//    char ErrMsg[100]="\0", *Ret = NULL, BUF[80]="\0",tmpb[100];
//    char Code[4]="\0", Note[34]="\0", Name[16]="\0", Color[13]="\0", Line[11]="\0";
//    FILE *fp;
//
//    if ((fp = fopen(_DFT_LAYER, "rt")) == NULL) {
//        ads_printf("\n<*ERROR*> default.lah 파일을 열지 못했습니다.");
//        return NULL;
//    }
//    while (TRUE) {
//        if (feof(fp)) break;
//        fgets(BUF, 80, fp);
//        strncpy(Code, BUF, 3);     strncpy(Note, BUF+3, 33);
//        strncpy(Name, BUF+36, 15); strncpy(Color, BUF+51, 12);
//        strncpy(Line, BUF+63, 10);
//        if (strcmpi(str_trim(Code), s_code) == 0) {
//            break;
//        }
//    }
//    fclose(fp);
//    sprintf(tmpb, "%s", str_trim(Name));
//    Ret=&tmpb[0];
//    return Ret;
//}


///*----------------------------------------------------------------------------*/
//int Get_Layer_Color(char* s_code, int* recolor)
//{
//	char lname[20];
//	
//	strcpy(lname, Check_Layer(s_code));
//
//	if(strcmpi(lname, "") != 0)
//	{
//		*recolor = assoc(ads_tblsearch("LAYER", lname, 0), 62)->resval.rint; 
//		return RTNORM;
//	}
//
//	return RTERROR;
//}

/*----------------------------------------------------------------------------*/
/*	96.6.5  By Park Chong Suk 												  */	
/*----------------------------------------------------------------------------*/
//BOOL get_layer_plus(char *Type, char *Name, char *DCL)
BOOL get_layer_plus(TCHAR *pType, TCHAR *Name, TCHAR *DCL) // modified by lado
{
   int i, ID, Status, flag = TRUE;
   TCHAR DclType[7];
   ads_hdlg hdlg;
   struct resbuf *Table=NULL;
   struct resbuf *lName1=NULL, *lName2=NULL, *Com1=NULL, *Com2=NULL;
   TCHAR *ent_list[] = { _T("LINE"),_T("POLYLINE"), _T("ARC"), _T("CIRCLE"), _T("DIMENSION"),
                        _T("INSERT"), _T("TEXT"), _T("SOLID"), _T("POINT"), _T("3DFACE"),
                        _T("ATTDEF"), _T("ATTRIB"), _T("SEQEND"), _T("SHAPE"), _T("TRACE"),
                        _T("VERTEX"), _T("VIEWPORT") };

   TCHAR Type[8] = {0}; _tcscpy(Type, pType); // added by lado

   GetLayerLength = GetLayerPos = 0;
   _tcscpy(SingleMulti, DCL);
   if (_tcsicmp(_tcsupr(Type), _T("LAYER")) == 0) {
      _tcscpy(ListKey, _T("layer_lst")); _tcscpy(NameKey, _T("layer_name"));
      if (_tcsicmp(DCL, _T("S")) == 0) _tcscpy(DclType, _T("slayer"));
      else if (_tcsicmp(DCL, _T("M")) == 0) _tcscpy(DclType, _T("mlayer"));
   }
   else if (_tcsicmp(_tcsupr(Type), _T("ENTITY")) == 0) {
      _tcscpy(ListKey, _T("et_list")); _tcscpy(NameKey, _T("et_name")); _tcscpy(DclType, _T("mentity"));
   }
   else {
      // Linetype Process
      if (_tcsicmp(_tcsupr(Type), _T("LTYPE")) == 0) {
         _tcscpy(ListKey, _T("lt_list")); _tcscpy(NameKey, _T("lt_name"));
         if (_tcsicmp(DCL, _T("S")) == 0) _tcscpy(DclType, _T("sltype"));
         else if (_tcsicmp(DCL, _T("M")) == 0) _tcscpy(DclType, _T("mltype"));
      }
      // Style Process
      else if (_tcsicmp(_tcsupr(Type), _T("STYLE")) == 0) {
         _tcscpy(ListKey, _T("ts_list")); _tcscpy(NameKey, _T("ts_name"));
         if (_tcsicmp(DCL, _T("S")) == 0) _tcscpy(DclType, _T("sstyle"));
         else if (_tcsicmp(DCL, _T("M")) == 0) _tcscpy(DclType, _T("mstyle"));
      }
      // Block Process
      else if (_tcsicmp(_tcsupr(Type), _T("BLOCK")) == 0) {
         _tcscpy(ListKey, _T("bk_list")); _tcscpy(NameKey, _T("bk_name"));
         if (_tcsicmp(DCL, _T("S")) == 0) _tcscpy(DclType, _T("sblock"));
         else if (_tcsicmp(DCL, _T("M")) == 0) _tcscpy(DclType, _T("mblock"));
      }
   }

   // Layer Process
   if (_tcsicmp(Type, _T("LAYER")) == 0) {
      Table = ads_tblnext(Type, 1);
      lName1 = assoc(Table, 2);
      Com1 = assoc(Table, 70); Com2 = assoc(Table, 62);
      if (Com1->resval.rint == 0 || Com1->resval.rint == 64 && Com2->resval.rint > 0)
         _tcscpy(CommonTable[GetLayerLength++].List, lName1->resval.rstring);
      while ((Table = ads_tblnext(Type, 0)) != NULL) {
         lName2 = assoc(Table, 2);
         Com1 = assoc(Table, 70); Com2 = assoc(Table, 62);
         if (Com1->resval.rint == 0 || Com1->resval.rint == 64 && Com2->resval.rint > 0)
            _tcscpy(CommonTable[GetLayerLength++].List, lName2->resval.rstring);
      }
      ads_relrb(Table);
      GetLayerSort();
   }
   
   // Entity Process
   else if (_tcsicmp(Type, _T("ENTITY")) == 0) {
      for(i = 0; i < 17;i++)
         _tcscpy(CommonTable[i].List, ent_list[i]);
      GetLayerLength = 17;
      GetLayerSort();
   }
   // Other Process
   else {
      Table = ads_tblnext(Type, 1);
      lName1 = assoc(Table, 2);
      _tcscpy(CommonTable[GetLayerLength++].List, lName1->resval.rstring);
      while ((Table = ads_tblnext(Type, 0)) != NULL) {
         lName2 = assoc(Table, 2);
         _tcscpy(CommonTable[GetLayerLength++].List, lName2->resval.rstring);
      }
      ads_relrb(Table);
      GetLayerSort();
   }

   
   
   // DCL Process
	TCHAR str[_MAX_PATH];
	SearchDCLPath(_T("layer.dcl"), str);
	if (ads_load_dialog(str, &ID) == RTNORM) {
//	if (ads_load_dialog(SearchDCLPath("layer.dcl"), &ID) == RTNORM) {
      while (1) {
         if (ads_new_dialog(DclType, ID, (CLIENTFUNC)0, &hdlg) == RTNORM) {
            GetLayerInit(hdlg, Name);
            GetLayerActionTile(hdlg);
            ads_start_dialog(hdlg, &Status);
            if(Status == 1)
			{
                flag = TRUE;	
                break;
         	}
         	else
			{
				flag = FALSE;
				break;
			}
         } // if loop
      } // while loop
      ads_unload_dialog(ID);
   }

	return flag;
}
//------------------------------------------------------------------------------------------------//



///*----------------------------------------------------------------------------*/
//void Check_Layer_Name(char *s_code)
////void Check_Layer(char *s_code)
//{
//    char *Ret = NULL, BUF[_MAX_PATH]="\0";//,tmpb[100];
//    //char Code[4]="\0", Note[34]="\0", Name[16]="\0", Color[13]="\0", Line[11]="\0";
//    FILE *fp;
//
//	sprintf(BUF, "%s\\default.lah", acpxDataLocation());
//	if ((fp = fopen(BUF, "rt")) == NULL) {
//        ads_printf("\n<*ERROR*> default.lah 파일을 열지 못했습니다.");
//        return ;
//    }
//    while (TRUE) {
//        if (feof(fp)) break;
//        fgets(BUF, 80, fp);
//		pLInfo = (struct Layer_info *) malloc(sizeof(struct Layer_info));
//
//        strncpy(pLInfo->Code, BUF, 3);				
//		if ( strlen(pLInfo->Code) == 0 ) strcpy(pLInfo->Code, " ");
//		pLInfo->Code[3] = '\0';
//		
//		strncpy(pLInfo->Note, BUF+3, 33);
//        if ( strlen(pLInfo->Note) == 0 ) strcpy(pLInfo->Note, " ");
//		
//		strncpy(pLInfo->Name, BUF+36, 15); 
//		strcpy(pLInfo->Name, strtok( pLInfo->Name, " "));
//		pLInfo->Name[strlen(pLInfo->Name)-1] = '\0';
//
//		strncpy(pLInfo->Color, BUF+51, 12);
//        if ( strlen(pLInfo->Color) == 0 ) strcpy(pLInfo->Color, " ");
//		strcpy(pLInfo->Color, strtok( pLInfo->Color, " "));
//		pLInfo->Color[strlen(pLInfo->Color)-1] = '\0';
//
//		strncpy(pLInfo->Line, BUF+63, 10);
//        if ( strlen(pLInfo->Line) == 0 ) strcpy(pLInfo->Line, " ");
//		strcpy(pLInfo->Line, strtok( pLInfo->Line, " "));
//		pLInfo->Line[strlen(pLInfo->Line)-1] = '\0';
//
//		if (strcmpi(str_trim(pLInfo->Name), s_code) == 0)   // about Name
//		{
//			cur_color =  atoi(pLInfo->Color);
//			break;
//		}
//    }
//    fclose(fp);
//}



//
///*----------------------------------------------------------------------------*/
//void CmdEchoOnOff(int value)
//{
//    struct resbuf cmdEcho;
//    cmdEcho.restype = RTSHORT;
//    cmdEcho.resval.rint = (short)value;
//    ads_setvar("CMDECHO", &cmdEcho);
//}
//
///*----------------------------------------------------------------------------*/
//void BlipModeOnOff(int value)
//{
//    struct resbuf blipMode;
//    blipMode.restype = RTSHORT;
//    blipMode.resval.rint = (short)value;
//    ads_setvar("BLIPMODE", &blipMode);
//}
///*----------------------------------------------------------------------------*/
//void PickBoxSet(int value)
//{
//    struct resbuf pickBox;
//    pickBox.restype = RTSHORT;
//    pickBox.resval.rint = (short)value;
//    ads_setvar("PICKBOX", &pickBox);
//}
///*----------------------------------------------------------------------------*/
//void OsModeSet(int osModeValue)
//{
//    struct resbuf osMode;
//    osMode.restype = RTSHORT;
//    osMode.resval.rint = (short)osModeValue;
//    ads_setvar("OSMODE", &osMode);
//}


/*----------------------------------------------------------------------------*/
short _ROUND(double a)
{
   if((a-(short)a)>0.5) return (short)(a+1);
   else                 return (short)a;
}


///*----------------------------------------------------------------------------*/
//int CADP_LOCK()
//{
//	return RTNORM; //Not Use
//}
//
//void CADP__LOCK_Main()
//{
//	CADP__LOCK();
//}
//
//int CADP__LOCK()
//{
//    if (!LOCK_OK())
//	{
//		ads_printf("\n<*ERROR*> 캐드파워 권한 정보를 찾을수 없습니다.");
//        ads_retint(-1); 
//	}
//    
//	return RTNORM;
//}


 
///*----------------------------------------------------------------------------*/
//char *ad_comma_ins(ads_point pt1, ads_point pt2)
//{
//  ads_real dist;
//  char temp[100]="\0";
//  char tmp1[12] = "\0";
//  char tmp2[12] = "\0";
//  char tmp[2] = "\0";
//  int i, j, k, len;
//
//  dist = ads_distance(pt1, pt2);
//  ads_rtos(dist,2,0,tmp1);
//  len = strlen(tmp1);
//  j = 0; k = (len-1)%3;
//
//  if (len > 3)
//  {
//    for (i=0; i<len; i++)
//    {
//      tmp[0] = tmp1[i]; strcat(tmp2, tmp);
//      if (i%3 == k && i<len-3)
//      {
//        tmp[0] = ','; strcat(tmp2, tmp);
//      }
//    }
//    strcpy(temp, tmp2);
//  }
//  else strcpy(temp, tmp1);
//  CommaInsTMP=&temp[0];
//  return CommaInsTMP;
//}



///*--- Check Digit Data -------------------------------------------------------*/
//int Check_Integer(char *str)
//{
//  size_t i;
//  for(i=0; i<strlen(str); i++) {
//    if (!isdigit(*(str+i))) return 0;
//  }
//  return 1;
//}
//
//int Check_Real(char *str)
//{
//  size_t i;
//  int c = 0;
//  for(i=0; i<strlen(str); i++) {
//    if (*(str+i) == '.') {
//      c++;
//      if (c == 2) return 0;
//    }
//  }
//  for(i=0; i<strlen(str); i++) {
//    if (!isdigit(*(str+i)) && (*(str+i) != '.')) return 0;
//  }
//  return 1;
//}
//
//void str_cpy(char *str,char data[])
//{
//   size_t  i;
//   
//   for(i=0;i<14;i++) *(str+i)=data[i];
//   *(str+i)='\0'; 
//}
//


short ROUND(double a)
{
   if((a-(short)a)>0.5) return (short)(a+1);
   else                 return (short)a;
}


//
//struct SelectGroup *LastSelectGroup(struct SelectGroup *HEAD)
//{
//    struct SelectGroup *stTMP = NULL;
//
//    stTMP = HEAD;
//    while (TRUE)
//    {
//        if (stTMP->next == NULL) return stTMP;
//        stTMP = stTMP->next;
//    }
//}


/*
//------------------ R14 BY HAN
//
void layersearch(void)
{
	*//*struct resbuf *result=NULL, *list=NULL, *hpt1=NULL, *hpt2=NULL;

	list=ads_buildlist(RTSTR, _T("C:CADP_LYLIST"), RTSTR, _T("-layer"), RTNONE);
	if (list!=NULL)
	{
		ads_invoke(list, &result); 
		ads_relrb(list);
	}

	GetLayerLength = 0;

	if (result != NULL)
	{
		hpt1=result;
		_tcscpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);

		while (hpt1->rbnext != NULL)
		{
			hpt2 = hpt1->rbnext;
			hpt1 = hpt2;
			_tcscpy(CommonTable[GetLayerLength++].List, hpt1->resval.rstring);
		}
		
		ads_relrb(result);
	}*//*
	GetLayerLength = 0;
	AcDbLayerTable* pTable = NULL;
	Acad::ErrorStatus es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbLayerTableIterator* pIter = NULL;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}
	AcDbLayerTableRecord* pRecord = NULL;
	TCHAR *layername=NULL;
	for(; !pIter->done(); pIter->step()) 
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}
		pRecord->getName(layername);
		pRecord->close();
		_tcscpy(CommonTable[GetLayerLength++].List, layername);
	}
	delete pIter;
	pTable->close();
}

void StyleSearch(void)
{
    *//*struct resbuf *ret=NULL, *asso=NULL;
    struct resbuf *result=NULL, *list, *hpt1, *hpt2;
    int i=0;

    DMA_TableLen =0 ;
 
	list=ads_buildlist(RTSTR, _T("C:cadp_tblist"), RTSTR, _T("STYLE"), RTNONE);
    if (list!=NULL)
	{
       int res = ads_invoke(list, &result); 	   
       ads_relrb(list);
	}
	else if(list == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 문자 유형을 찾을 수 없습니다."));
		//ads_printf("\nbuildlist fail..");
		return;
	}

    if (result != NULL)
	{
       hpt1=result;
       _tcscpy(STYArray[DMA_TableLen++].StyleName, hpt1->resval.rstring);

       while (hpt1->rbnext != NULL)
	   {
             hpt2 = hpt1->rbnext;
             hpt1 = hpt2;
             _tcscpy(STYArray[DMA_TableLen++].StyleName, hpt1->resval.rstring);
	   }
	}
    ads_relrb(result);
    
	return;*//*
	DMA_TableLen = 0;
	AcDbTextStyleTable *pTable = NULL;
	Acad::ErrorStatus es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;
	AcDbTextStyleTableIterator *pIter = NULL;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;
	}
	TCHAR *stylename=NULL;
	AcDbTextStyleTableRecord *pRecord = NULL;
	for (; !pIter->done(); pIter->step()) {
		pIter->getRecord(pRecord, AcDb::kForRead);
		pRecord->getName(stylename);
		_tcscpy(STYArray[DMA_TableLen++].StyleName, stylename);
		pRecord->close();
	}
	delete pIter;
	pTable->close();
}
*/

int IntersPoint(ads_point p1, ads_point p2, ads_point p3, ads_point p4, int flag, ads_point pint)
{
    ads_point p_1, p_2, p_3, p_4;
    ads_point pmin, pmax;
    struct resbuf limmax, limmin;
    ads_real rdist;

    if (flag==0){
       ads_getvar(_T("LIMMIN"),  &limmin);
       Cpoint(pmin, limmin.resval.rpoint); 
       ads_getvar(_T("LIMMAX"),  &limmax);
       Cpoint(pmax, limmax.resval.rpoint); 
       rdist = ads_distance(pmin,pmax)/2.0;

       ads_polar(p1, ads_angle(p2,p1), rdist, p_1); 
       ads_polar(p2, ads_angle(p1,p2), rdist, p_2); 
       ads_polar(p3, ads_angle(p4,p3), rdist, p_3); 
       ads_polar(p4, ads_angle(p3,p4), rdist, p_4); 
       }
    else {
       Cpoint(p_1, p1); 
       Cpoint(p_2, p2); 
       Cpoint(p_3, p3); 
       Cpoint(p_4, p4); 
       }
    return (ads_inters(p_1,p_2,p_3,p_4,flag,pint));
}




//int PolyList(ads_name ENAME)
//{
//    ads_name NEXTN;
//    struct resbuf *hpt1, *hpt2;
//    struct resbuf *list= ads_entget(ENAME);
//    int    closechk;
//
//    if (strcmp((assoc(list,0))->resval.rstring, "LWPOLYLINE") == 0) {
//       closechk= (assoc(list, 70))->resval.rint;
//       while (list != NULL){
//       if (list->restype ==10){
//           resbufList = ads_buildlist(RTPOINT, list->resval.rpoint, RTNONE);
//           list = list->rbnext;
//           break;
//           }
//       list = list->rbnext;
//       }
//       hpt1 = resbufList;
//   
//       while (list != NULL){
//           ads_printf("\n");
//           if (list->restype ==10){
//               hpt2 = ads_buildlist(RTPOINT, list->resval.rpoint, RTNONE);
//               hpt1->rbnext = hpt2;
//               hpt1 = hpt2;
//               }
//           list = list->rbnext;
//           }
//       return closechk;
//       }
//    else if (strcmp((assoc(list,0))->resval.rstring, "POLYLINE") == 0) {
//       closechk= (assoc(list, 70))->resval.rint;
//       ads_entnext(ENAME, NEXTN);
//       list = ads_entget(NEXTN);
//       resbufList = ads_buildlist(RTPOINT, (assoc(list,10))->resval.rpoint, RTNONE);
//       hpt1 = resbufList;
//
//       ads_entnext(NEXTN, NEXTN);
//       list = ads_entget(NEXTN);
//       while (strcmp((assoc(list,0))->resval.rstring, "SEQEND")!=0) {
//           hpt2 = ads_buildlist(RTPOINT, (assoc(list,10))->resval.rpoint, RTNONE);
//           hpt1->rbnext = hpt2;
//           hpt1 = hpt2;
//
//           ads_entnext(NEXTN, NEXTN);
//           list = ads_entget(NEXTN);
//           }
//
//           if (closechk==8) return 0;   //--- not close
//           else return 1;               //--- close
//       }
//    else {
//       return -1;   //---  not polyline
//       }
//}

/*
void unhighGRP(ads_name GRP)
{
   long i=0, Len=0;
   ads_name ename;

   ads_sslength(GRP, &Len);
   for (i=0; i<Len; i++) {
        ads_name_clear(ename);
        ads_ssname(GRP, i, ename);
        ads_redraw(ename, 4);
        }
   return;
}

int MyCleaning(ads_point pt1, ads_point pt2, char* Lname1, char* Lname2, char* Lname3)
{	
//	char Lname1[50], Lname2[50], Lname3[50];
	int res, a;
	long i=0, sslen=0L;
	ads_name ssgrp, ssname, tmpEname;
	struct resbuf *plist=NULL, *ebuf=NULL, *rb=NULL;
	ads_name Ent[500];

	ads_ssget("W", pt1, pt2, NULL, ssgrp);
	ads_sslength(ssgrp, &sslen);

	for(i=0L; i<sslen; i++)
	{
		ads_ssname(ssgrp, i, ssname);
		

		// 선택된 엔티티가 벽선인지를 체크..
		// 벽선이 아니면 지우지 말것..
		ebuf = ads_entget(ssname);
		rb = assoc(ebuf, 8);		// selection filter is Layer name..
		if( strcmpi(rb->resval.rstring, Lname1)==0 ||
			strcmpi(rb->resval.rstring, Lname2)==0 ||
			strcmpi(rb->resval.rstring, Lname3)==0  )
		{
			ads_name_set(ssname, Ent[i]);
			if(i > 499)
			{
				//ads_printf("\nToo many entities..");
				ads_printf("\n<*ERROR*> 499개 이상의 엔티티를 처리할 수 없습니다.");
				return RTERROR;
			}
		}		
	}

	// 이제 선택된 엔티티들을 지우자..
	// 여기에는 벽체에 관련된 엔티티들만 있으니까...맘놓고 지워볼까?
	//
	for(a=0; a<i; a++)
	{
		ads_name_set(Ent[a], tmpEname);
		
		res = ads_command(RTSTR, _T("Erase"), RTENAME, tmpEname, RTSTR, _T(""), 0);
		if (res != RTNORM)	return RTERROR;
	}

	return res;
}

void CleanUP()
{
	cpads_reco();
	ads_retvoid();
}
*/
void SearchDCLPath (const TCHAR* NAME, TCHAR* str)
{
	_stprintf(str, _T("%s\\%s"), acpxLocation(6), NAME);
}

//char *SearchDCLPath(char *NAME)
//{
//    char TMP[100] = "\0";  //*path, 
//
//   strcpy(CADP_DCL_PATH, "\0");
//   //path = getenv("CADP8");
//   sprintf(CADP_DCL_PATH, "%s", acpxLocation());
//   strcpy(TMP, CADP_DCL_PATH);
//   sprintf(CADP_DCL_PATH, "%s\\LISP\\%s\0", TMP, NAME);
//   return CADP_DCL_PATH;
//}


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.4.11 --//		\\LayerInfo\\List -> \\LayerInfo\\CodeData ...
BOOL LayerMakeProcess(void)	
{
	CString strKey = acpxProductKey() + _T("\\LayerInfo\\List");	// list는 map 적용된 데이터
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(strKey, HKEY_LOCAL_MACHINE, TRUE);
	if (!(HKEY)rKey)	return FALSE;

	BOOL bFirst=TRUE;
	for(;;)
	{
		CString strName = rKey.GetNextName(bFirst);
		bFirst = FALSE;
		if (strName.IsEmpty())	break;
		CString strCode = rKey.GetString(strName);

		CString strCodeKey = acpxProductKey() + _T("\\LayerInfo\\CodeData\\") + strCode;
		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		RegKey rCodeKey(strCodeKey, HKEY_LOCAL_MACHINE, TRUE);
		if (!(HKEY)rCodeKey)		continue;

		CString strLayer = rCodeKey.GetString(_T("LAYER"));
		CString strColor = rCodeKey.GetString(_T("COLOR"));
		CString strLineType = rCodeKey.GetString(_T("LINETYPE"));

		if (strLayer.IsEmpty()||strColor.IsEmpty()||strLineType.IsEmpty())	continue;

		CreateLayer(strLayer, strLineType, _ttoi(strColor));
	}
	return TRUE;
}


int LayerProcess(void)	//-- by iknow... 2006.6.12 --//
{
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));
	if (!varLayerFile.Type()) {
		ads_printf(_T("\n<*ERROR*> 레이어 파일 이름이 유효하지 않습니다"));
		return FALSE;
	}

	CpCoVariable varLinFile(_T("StartUp\\LineTypeFile"));	//-- by iknow... 2006.6.12 --//
	if (!varLinFile.Type()) {
		ads_printf(_T("\n<*ERROR*> 라인타입 파일 이름이 유효하지 않습니다"));
		return FALSE;
	}

	TCHAR szLayerFile[_MAX_PATH]={0};
	TCHAR szLinFile[_MAX_PATH]={0};
#ifdef _KEXPRESS	//-- by iknow... 2006.6.5 --// Express 는 루트로 이동...
	_stprintf(szLayerFile, _T("%s\\%s.lah"), acpxDataLocation(0), (const TCHAR*)varLayerFile);
	_stprintf(szLinFile, _T("%s\\%s.lin"), acpxLocation(0), (const TCHAR*)varLinFile);
#else
	_stprintf(szLayerFile, _T("%s\\%s.lah"), acpxDataLocation(8), (const TCHAR*)varLayerFile);
	_stprintf(szLinFile, _T("%s\\%s.lin"), acpxLocation(4), (const TCHAR*)varLinFile);
#endif
	FILE *fp = NULL;
	if ((fp = _tfopen(szLayerFile, _T("rt"))) == NULL) {
		ads_printf(_T("\n<*ERROR*> 레이어 정보 파일을 열지 못했습니다"));
		return FALSE;
	}

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	char BUF[80] = {0};
	char Code[4]={0}, Note[34]={0}, Name[16]={0}, Color[13]={0}, Line[11]={0};
	while (TRUE)
	{
		if (feof(fp)) break;
		fgets(BUF, 80, fp);
		strncpy(Code, BUF, 3);    
		strncpy(Note, BUF+3, 33);
		strncpy(Name, BUF+36, 15);
		strncpy(Color, BUF+51, 12);
		strncpy(Line, BUF+63, 10);

		str_trim(Name);
		str_trim(Line);
		str_trim(Color);

		if (ads_tblsearch(_T("LTYPE"), CA2T(Line), 0) == NULL)	// 라인타입 미적재시 적재 시도..
			acdbLoadLineTypeFile(CA2T(Line), szLinFile, acdbCurDwg());

		Acad::ErrorStatus es = CreateLayer(CA2T(Name), CA2T(Line), atoi(Color));	// 이미 존재시 속성 갱신.
		const wchar_t * pName = CA2T(Name);
		if (es != Acad::eOk)
			ads_printf(_T("\n도면층 생성 실패 : %s - %s"), pName, acadErrorStatusText(es));
	}
	fclose(fp);

    return TRUE;
}


// DRAG start ---------------------------------------------------------------------------------------
void ident_init(ads_matrix id)
{
	int i,j;

	for(i=0;i<=3;i++)
		for(j=0;j<=3;j++)
			id[i][j] = 0.0;
	for(i=0;i<=3;i++)
		id[i][i]=1.0;
}

int ComUtilDrag(ads_name ssname,int cursor,int mode)
{
   int rc;
   Adesk::Int32 len=0;

   ads_sslength(ssname, &len);
   if(len == 0)
   {
		ads_printf(_T("\n ssname empty"));
	   return 0;
   }
   ads_initget(0,NULL);
   ident_init(__matrix);
   switch(mode){
      case DRAG_MOVE:
		  rc=DragGen(ssname,_T("\n위치: "),cursor,drag_move,__nextpt);
           break;
      case DRAG_SCALE:
		  rc=DragGen(ssname,_T("\n위치: "),cursor,drag_scale,__nextpt);
           break;
      case DRAG_ROTATEX:
		  rc=DragGen(ssname,_T("\n위치: "),cursor,drag_rotatex,__nextpt);
           break;
      case DRAG_ROTATEY:
		  rc=DragGen(ssname,_T("\n위치: "),cursor,drag_rotatey,__nextpt);
           break;
      case DRAG_ROTATEZ:
		  rc=DragGen(ssname,_T("\n위치: "),cursor,drag_rotatez,__nextpt);
           break;
   }
   if(rc==RTNORM){
      ads_xformss(ssname,__matrix);
      drag_mat_x_pt(__matrix,__basept,__basept);
      drag_mat_ident(__matrix);
   }

   return rc;
}
 
/*----------------------------------------------------------------------------*/
int drag_move(ads_point pt,ads_matrix mat)
{
   ads_point tp;

   ident_init(__matrix);
   
   drag_subvec(pt, __basept, tp);
   drag_mat_x_vec(mat, tp, tp);
   mat[X][T] = tp[X]; mat[Y][T] = tp[Y]; mat[Z][T] = tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int drag_scale(ads_point pt,ads_matrix mat)
{
   ads_real dist;
   ads_point tp;

   dist=drag_dist(pt, __basept);
   if(dist < 0.0001) dist=0.0001;
   drag_mat_scale(dist, dist, dist, mat);
   drag_mat_x_vec(mat, __basept, tp);
   drag_subvec(__basept, tp, tp);
   mat[X][T]=tp[X];
   mat[Y][T]=tp[Y];
   mat[Z][T]=tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int drag_rotatex(ads_point pt,ads_matrix mat)
{
   int axis=X;
   ads_point tp;
   ads_real ang;

   drag_subvec(pt, __basept, tp);
   ang = ads_angle(__basept, pt);
   drag_mat_rot(ang, axis, mat);
   drag_mat_x_vec(mat, __basept, tp);
   drag_subvec(__basept, tp, tp);
   mat[X][T]=tp[X];
   mat[Y][T]=tp[Y];
   mat[Z][T]=tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int drag_rotatey(ads_point pt,ads_matrix mat)
{
   int axis=Y;
   ads_point tp;
   ads_real ang;

   drag_subvec(pt, __basept, tp);
   ang = ads_angle(__basept, pt);
   drag_mat_rot(ang, axis, mat);
   drag_mat_x_vec(mat, __basept, tp);
   drag_subvec(__basept, tp, tp);
   mat[X][T]=tp[X];
   mat[Y][T]=tp[Y];
   mat[Z][T]=tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int drag_rotatez(ads_point pt,ads_matrix mat)
{
   int axis=Z;
   ads_point tp;
   ads_real ang;

   drag_subvec(pt, __basept, tp);
   ang = ads_angle(__basept, pt);
   drag_mat_rot(ang, axis, mat);
   drag_mat_x_vec(mat, __basept, tp);
   drag_subvec(__basept, tp, tp);
   mat[X][T]=tp[X];
   mat[Y][T]=tp[Y];
   mat[Z][T]=tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
void drag_mat_ident(ads_matrix matrix)
{
//    extern ads_matrix ads_identmat;
	//ads_matrix ads_identmat;
	ads_matrix ads_identmat
		= { {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1} }; // modified by lado
    memcpy(matrix, ads_identmat, sizeof(ads_matrix));
}

/*----------------------------------------------------------------------------*/
void drag_subvec(ads_point pt1,ads_point pt2,ads_point dp)
{
    dp[X] = pt1[X] - pt2[X];
    dp[Y] = pt1[Y] - pt2[Y];
    dp[Z] = pt1[Z] - pt2[Z];
}

/*----------------------------------------------------------------------------*/
ads_real drag_fabsv(ads_point pt)
{
    return sqrt(pt[X]*pt[X] + pt[Y]*pt[Y] + pt[Z]*pt[Z]);
}

/*----------------------------------------------------------------------------*/
ads_real drag_dist(ads_point p1, ads_point p2)
{
    ads_point pd;

    drag_subvec(p1, p2, pd);
    return drag_fabsv(pd);
}

/*----------------------------------------------------------------------------*/
void drag_mat_ixlate(ads_point vec, ads_matrix result)
{
    drag_mat_ident(result);
    result[X][T] = - vec[X];
    result[Y][T] = - vec[Y];
    result[Z][T] = - vec[Z];
}

/*----------------------------------------------------------------------------*/
void drag_mat_rot(ads_real angle, int axis, ads_matrix m)
{
    int axp1, axp2;

    axp1 = (axis + 1) % 3;
    axp2 = (axis + 2) % 3;
    drag_mat_ident(m);
    m[axp1][axp1] = m[axp2][axp2] = cos(angle);
    m[axp1][axp2] = -(m[axp2][axp1] = sin(angle));
}

/*----------------------------------------------------------------------------*/
void drag_mat_scale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m)
{
    drag_mat_ident(m);
    m[X][X] = xscale;
    m[Y][Y] = yscale;
    m[Z][Z] = zscale;
}

/*----------------------------------------------------------------------------*/
void drag_mat_x_pt(ads_matrix mat, ads_point pin, ads_point pout)
{
    int i;
    ads_point temp;

    for (i = X; i <= Z; i++)
        temp[i] = mat[i][X] * pin[X] +
                  mat[i][Y] * pin[Y] +
                  mat[i][Z] * pin[Z] +
                  mat[i][T];
    memcpy(pout, temp, sizeof(ads_point));
}

/*----------------------------------------------------------------------------*/
void drag_mat_x_vec(ads_matrix mat, ads_point pin, ads_point pout)
{
    int i;
    ads_point temp;

    for (i = X; i <= Z; i++)
        temp[i] = mat[i][X] * pin[X] +
                  mat[i][Y] * pin[Y] +
                  mat[i][Z] * pin[Z];
    memcpy(pout, temp, sizeof(ads_point));
}

/*----------------------------------------------------------------------------*/
void drag_mat_x_mat(ads_matrix mata, ads_matrix matb, ads_matrix matout)
{
    ads_matrix t;
    int i, j, k;
    ads_real sum;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            sum = 0.0;
            for (k=0; k<4; k++)
                sum += mata[i][k] * matb[k][j];
            t[i][j] = sum;
        }
    memcpy(matout, t, sizeof(ads_matrix));
}

/*
//////////직교점 구하기/////////////////////////////
void perpendicular(ads_point spt, ads_point ept, ads_point& rpt)
{
	ads_point tmppt;
	ads_real radian = ads_angle(spt, ept);
	radian += PI/2; //+90도
	ads_polar(rpt, radian, 1000, tmppt);
	ads_inters(spt, ept, rpt, tmppt, 0, rpt);
}
*/


void LayerOFF(TCHAR *LayerName)
{
    struct resbuf *TBL = NULL;
	int nVer =0;
//	struct resbuf CurVer;

    if ((TBL = ads_tblsearch(_T("LAYER"), LayerName, 0)) != NULL)
    {
		ads_command(RTSTR, _T("-layer"), RTSTR, _T("off"), RTSTR, LayerName, RTSTR, _T(""), RTNONE);
        ads_relrb(TBL);
    } // if loop
}

void LayerON(TCHAR *LayerName)
{
    struct resbuf *TBL = NULL;
	int nVer = 0;	
//	struct resbuf CurVer;

    if ((TBL = ads_tblsearch(_T("LAYER"), LayerName, 0)) != NULL)
    {
		ads_command(RTSTR, _T("-layer"), RTSTR, _T("on"), RTSTR, LayerName, RTSTR, _T(""), RTNONE);
        ads_relrb(TBL);
    } // if loop
}

//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2006.6.21 --// 
BOOL acprIsLT()
{
	TCHAR szBuf[32] = {0};
	VarGetString(_T("PROGRAM"), szBuf);
	//-- by iknow... 2006.6.21 --// autocad lt 2007 지원
	return (_tcsicmp(szBuf, _T("aclt"))==0 || _tcsicmp(szBuf, _T("acadlt"))==0);
}


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.6.21 --//
// 필요한 AutoCAD 모듈이 있을경우.. 다음처럼 처리...
// if (!isModuleLoaded(_T("ISM")))  acrxLoadApp(_T("ISM"));
//
bool isModuleLoaded(const TCHAR* str)
{
	AcDbVoidPtrArray* pApps = reinterpret_cast<AcDbVoidPtrArray*>(acrxLoadedApps());
	if (pApps==NULL)
		return false;
	bool bFound = false;
	for (int i=0;i<pApps->length();i++)
	{
		if (_tcsicmp(reinterpret_cast<const TCHAR*>(pApps->at(i)),str)==0)	
		{
			bFound = true;
			break;
		}
	}
	for (;pApps->length()>0;)
	{
		delete reinterpret_cast<TCHAR*>(pApps->at(0));	
		pApps->removeAt(0);
	}
	delete pApps;
	return bFound;
}

bool IsWindowNT()
{
	OSVERSIONINFO OSVersionInfo;

	OSVersionInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

	GetVersionEx(&OSVersionInfo);

	return OSVersionInfo.dwPlatformId == VER_PLATFORM_WIN32_NT;
}

#include <Iphlpapi.h>
#pragma comment(lib, "iphlpapi.lib")

CStringW getMACAddress() {
	PIP_ADAPTER_INFO AdapterInfo;
	DWORD dwBufLen = sizeof(IP_ADAPTER_INFO);
	char *mac_addr = (char*)malloc(18);
	CStringW strMacAddr = L"";

	AdapterInfo = (IP_ADAPTER_INFO *)malloc(sizeof(IP_ADAPTER_INFO));
	if (AdapterInfo == NULL) {
		printf("Error allocating memory needed to call GetAdaptersinfo\n");
		free(mac_addr);
		return L""; // it is safe to call free(NULL)
	}

	// Make an initial call to GetAdaptersInfo to get the necessary size into the dwBufLen variable
	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == ERROR_BUFFER_OVERFLOW) {
		free(AdapterInfo);
		AdapterInfo = (IP_ADAPTER_INFO *)malloc(dwBufLen);
		if (AdapterInfo == NULL) {
			printf("Error allocating memory needed to call GetAdaptersinfo\n");
			free(mac_addr);
			return L"";
		}
	}

	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == NO_ERROR) {
		// Contains pointer to current adapter info
		PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;
		do {
			// technically should look at pAdapterInfo->AddressLength
			//   and not assume it is 6.
			sprintf(mac_addr, "%02X:%02X:%02X:%02X:%02X:%02X",
				pAdapterInfo->Address[0], pAdapterInfo->Address[1],
				pAdapterInfo->Address[2], pAdapterInfo->Address[3],
				pAdapterInfo->Address[4], pAdapterInfo->Address[5]);

			strMacAddr += L"/" + CStringW(mac_addr);
			ZeroMemory(mac_addr, 18);

			// print them all, return the last one.
			// return mac_addr;

			//printf("\n");
			pAdapterInfo = pAdapterInfo->Next;
		} while (pAdapterInfo);
	}
	free(AdapterInfo);
	free(mac_addr);

	return strMacAddr;
}

CStringW getIPAddress() {
	PIP_ADAPTER_INFO AdapterInfo;
	DWORD dwBufLen = sizeof(IP_ADAPTER_INFO);
	char *ip_addr = (char*)malloc(18);
	CStringW strIPAddr = L"";

	AdapterInfo = (IP_ADAPTER_INFO *)malloc(sizeof(IP_ADAPTER_INFO));
	if (AdapterInfo == NULL) {
		printf("Error allocating memory needed to call GetAdaptersinfo\n");
		free(ip_addr);
		return L""; // it is safe to call free(NULL)
	}

	// Make an initial call to GetAdaptersInfo to get the necessary size into the dwBufLen variable
	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == ERROR_BUFFER_OVERFLOW) {
		free(AdapterInfo);
		AdapterInfo = (IP_ADAPTER_INFO *)malloc(dwBufLen);
		if (AdapterInfo == NULL) {
			printf("Error allocating memory needed to call GetAdaptersinfo\n");
			free(ip_addr);
			return L"";
		}
	}

	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == NO_ERROR) {
		// Contains pointer to current adapter info
		PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;
		do {
			// technically should look at pAdapterInfo->AddressLength
			//   and not assume it is 6.
			sprintf(ip_addr, "%s", pAdapterInfo->IpAddressList.IpAddress.String);
			strIPAddr += L"/" + CStringW(ip_addr);
			ZeroMemory(ip_addr, 18);
			// print them all, return the last one.
			// return mac_addr;

			//printf("\n");
			pAdapterInfo = pAdapterInfo->Next;
		} while (pAdapterInfo);
	}
	free(AdapterInfo);
		
	free(ip_addr);
	return strIPAddr;
}

 #include <wininet.h>
    #pragma comment(lib, "wininet.lib")

CString GetExternalIP(CString strURL)
{
    HINTERNET hInternet, hFile;
    DWORD rSize;
	char buffer[8000] = {0};
	
	hInternet = InternetOpen(NULL, INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	if( NULL == hInternet )
		return L"";

	hFile = InternetOpenUrl(hInternet, strURL, NULL, 0, INTERNET_FLAG_RELOAD, 0);
	
	CString strHTML;
	if( hFile )
	{
		InternetReadFile(hFile, &buffer, sizeof(buffer), &rSize);
		buffer[rSize] = '\0';
		strHTML = buffer;
		InternetCloseHandle(hFile);
		InternetCloseHandle(hInternet);
	}

	if(strHTML.GetLength())
	{
		int nIdx = strHTML.Find(L"IP address : ");

	}
	
	return strHTML;
}

#define EXTERNALIP_FINDER_URL L"http://www.getwanip.com/ip.php"
#define EXTERNALIP_IPPE L"https://api.ip.pe.kr/"
#define EXTERNALIP_IPINFO L"http://ipinfo.io/ip"

CString GetPublicIPAddr()
{
	//CString strIP = GetExternalIP(EXTERNALIP_FINDER_URL);
	//if(strIP.GetLength() > 7)
	//{
	//	return strIP;
	//}

	//strIP = GetExternalIP(EXTERNALIP_IPPE);
	//if(strIP.GetLength() > 7)
	//{
	//	return strIP;
	//}

	//strIP = GetExternalIP(EXTERNALIP_IPINFO);
	//if(strIP.GetLength() > 7)
	//{
	//	return strIP;
	//}

	return L"";
}


// Connect Server
CStringA CheckLicenseByServer()
{
	//	return _T("http://patch.cadpoint.co.kr/.../R11/Other/"); // test

	// 1. 정식 사용자 체크 진행 하여. 서버주소 전송.
	// 2. 간단한 사용자 현황 파악
	TCHAR szData[512] = { 0 };
	_tcscpy(szData, _T("p_ver="));
	_tcscat(szData, acpxProductName());		//-- by iknow... 2007.3.13 --//
	_tcscat(szData, _T("&p_ucode1="));
	_tcscat(szData, acpxAppCode1());
	_tcscat(szData, _T("&p_ucode2="));
	_tcscat(szData, acpxAppCode2());
	_tcscat(szData, _T("&p_authocd="));
	_tcscat(szData, acpxAuthoCode());
	_tcscat(szData, _T("&p_sn="));
	_tcscat(szData, acpxSerialNumber()); //-- by iknow... 2003.12.23 --// 새 인증에서 입력값저장 하는걸로 수정
										 //	_stprintf(buf, _T("%d"), acpxHddIdNum());	// 2007.1 x64 Migration
	_tcscat(szData, _T("&com_hardid="));
	_tcscat(szData, acpxHddID());	// 2007.1 x64 Migration buf->acpxHddID()
									//	MACADDRESS 정보
	_tcscat(szData, _T("&com_macaddr="));
	_tcscat(szData, getMACAddress());		// 2018.10 Unicode Mac by ydsong

	_tcscat(szData, _T("&com_ipaddr="));
	_tcscat(szData, getIPAddress());		// 2019.03 Unicode IP by ydsong

	_tcscat(szData, _T("&out_ipaddr="));
	_tcscat(szData, GetPublicIPAddr());		// 2019.03 Unicode IP by ydsong

								// INI 파일에서 URL 및 객체명 얻기..
	CString strURL(_T("")), strChkObj(_T(""));
	CString strIni = acpxDataLocation() + _T("\\") + _T("LiveChk.info");
	_LoadPro(_T("SERVER"), _T("URL"), strURL, strURL, strIni);
	_LoadPro(_T("SERVER"), _T("CheckUseASP"), strChkObj, strChkObj, strIni);

	CStringA strBuf;
	HttpFormSender sender(strURL, strChkObj);
	DWORD ret = sender.sendForm(szData, strBuf);

	CString temoo = szData;

	if (ret<200 || ret>299)
		strBuf.Empty();
	return strBuf;
}