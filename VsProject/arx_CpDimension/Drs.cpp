#include "stdafx.h"
#include "adslib.h"
#include "adsdlg.h"
#include "dbpl.h"
#include "geassign.h"
#include "DimMainDlg.h"



/*	- blocked by iknow
#include "cvar.h"
#include "drssetupdlg.h"
#include "drslayerdlg.h"
#include "extDxfLib.h"
#include "layer.h"
#include "math.h"
#include "cp8layer.h"
#include "default.h"
#include "dimsetdlg.h"
#include "dimblk.h"
#include "dimcolorsetdlg.h"
#include "postToDb.h"
#include "dimmake.h"
#include "AcExtensionModule.h"
#include "isActiveCmd.h"
#include "swlock.h"
*/



unsigned short ad_dimOn;
unsigned short ad_Udim, ad_Ldim, ad_Rdim, ad_Bdim;
TCHAR ad_Udist[121], ad_Ldist[121], ad_Rdist[121], ad_Bdist[121];	
unsigned short ad_Ubub, ad_Lbub, ad_Rbub, ad_Bbub;
unsigned short ad_Utext, ad_Ltext, ad_Rtext, ad_Btext;
unsigned short drs_adgtype;
ads_real ad_bDia;
ads_real ad_btextH;
unsigned short ad_btextC;

int ad_dimNum[4];
typedef struct {
    ads_real   dt;
    ads_point  pt, ept, fpt;
} ad_list;
ad_list ad_PO[4][121];

void _datasetting(int index, CList<_NumBuf *, _NumBuf *> &DL);
void ad_auto_draw(CDrsDlg& _DrsDlg);
void ad_Ocen_draw(void);
void ad_Hcen_draw(void);
void ad_dim_draw(ads_real ang, int j);
void ad_bub_draw(ads_real ang, int j);
int ad_point_cmp(int j,int i);
int ad_fpoint_cmp(int j,int i);
void ad_dim_bas(ads_point bpt, ads_real ang);
void sline_draw(ads_point spt, ads_point ept);
//	added Func by iknow.......
void sline_draw(ads_point spt, ads_point ept, int clr, CString lay);


//-- by iknow... 2007.4.4 --// CommonArx 사용...
//int point_cmp(ads_point pt1, ads_point pt2);

/////////////////////////DRAG//////////////////////////////
#define NORMAL_CURSOR  0
#define NO_CROSSHAIR   1
#define SELECT_CURSOR  2

#define DRAG_MOVE     1
#define DRAG_SCALE    2
#define DRAG_ROTATEX  3
#define DRAG_ROTATEY  4
#define DRAG_ROTATEZ  5

//ads_point __basept;
//ads_point __nextpt;
//ads_matrix __matrix;
ads_name __drsName;

int ComUtilDrag(ads_name ssname,int cursor,int mode);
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

////////////////////////////////////////////////////////////
//CDrsSetupDlg
double __cenext, __assist, __gab;
BOOL __commachk;
double __symdia, __symlen, __symtxtheight;
CString __symstyle;
//CDrsLayerDlg
CString __cenlayer, __dimlayer, __txtlayer, __symlayer;
int __cencolor, __txtcolor, __symcolor;
//CDrsDlg
double __topsymang, __ltsymang, __rtsymang, __btmsymang;
double __topsum, __ltsum, __rtsum, __btmsum;

CString __dimstyle;
extern CDimMainDlg _DimMainDlg;	//-- by iknow... 2003.06.02 --//

////////////////////////////////////////////////////////////

void DrawCenterLine()	
{
	ads_printf(_T("\n>> 중심선 그리기..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	AcDbObjectId oldlayerid;
	int osmode, ortho;

//	blocked by iknow
//	oldlayerid = getcurrentlayer();		//레이어 생성루틴 바로 앞으로 이동.
//	VarGetShort("OSMODE", osmode);		//
//	VarGetShort("ORTHOMODE", ortho);

	CTemporaryResourceOverride thisResource;
	CDrsDlg _DrsDlg(CWnd::FromHandle(adsw_acadMainWnd()));


	if (_DrsDlg.DoModal() != IDOK) {
//		setlayer(oldlayerid); //이전 레이어 복원... //blocked by iknow...	out of use
//		VarSetShort("OSMODE", osmode);					
//		VarSetShort("ORTHOMODE", ortho);
		return;
	}

//	AcadCmdView(FALSE);
	VarSetShort(_T("cmdecho"), 0);	
	
	ad_dimOn = _DrsDlg.m_dimdrawchk;
	ad_Udim = _DrsDlg.m_topchk;
	ad_Ldim = _DrsDlg.m_ltchk;
	ad_Rdim = _DrsDlg.m_rtchk;
	ad_Bdim = _DrsDlg.m_btmchk;
	__topsum = _DrsDlg.m_topsum;
	__ltsum = _DrsDlg.m_ltsum;
	__rtsum = _DrsDlg.m_rtsum;
	__btmsum = _DrsDlg.m_btmsum;
	ad_Ubub = _DrsDlg.m_topsymchk;
	ad_Lbub = _DrsDlg.m_ltsymchk;
	ad_Rbub = _DrsDlg.m_rtsymchk;
	ad_Bbub = _DrsDlg.m_btmsymchk;
	ad_Utext = _DrsDlg.m_topindex;
	ad_Ltext = _DrsDlg.m_ltindex;
	ad_Rtext = _DrsDlg.m_rtindex;
	ad_Btext = _DrsDlg.m_btmindex;
	drs_adgtype = _DrsDlg.m_type;
	__topsymang = _DrsDlg.m_topang;
	__ltsymang = _DrsDlg.m_ltang;
	__rtsymang = _DrsDlg.m_rtang;
	__btmsymang = _DrsDlg.m_btmang;

//	Modified by iknow	
	__dimstyle = _DrsDlg.m_dimstyle;	// added by iknow
	__symdia = _DrsDlg.m_symdia;
	__symlen = _DrsDlg.m_symlen;
	__symtxtheight = _DrsDlg.m_symtxtheight;
	__symstyle = _DrsDlg.m_txtstyle;
	__cenext = _DrsDlg.m_cenext;
	__assist = _DrsDlg.m_assist;
	__gab = _DrsDlg.m_gab;
//	__commachk = _DrsDlg.m_commachk;
//	_DimColorSetDlg.LoadProfile();
//	_DimColorSetDlg.DimColorSet();
	__cenlayer = _DrsDlg.m_cenlayer;
//	__dimlayer = _getLayerName("C21");
	TCHAR strbuf[50];	
	Check_Layer(_T("C21"), strbuf);	
	__dimlayer = strbuf;
	__txtlayer = _DrsDlg.m_txtlayer;
	__symlayer = _DrsDlg.m_symlayer;
	__cencolor = _DrsDlg.m_cencolor;
	__txtcolor = _DrsDlg.m_txtcolor;
	__symcolor = _DrsDlg.m_symcolor;

//-- by iknow... 2003.05.20 --//
	if (!isLayerExist(__symlayer)) {
		Check_Layer(_T("C01"), strbuf);	
		__symlayer = strbuf;
	}
	if (!isLayerExist(__txtlayer)) {
		Check_Layer(_T("C22"), strbuf);	
		__txtlayer = strbuf;
	}
	if (!isLayerExist(__symlayer)) {
		Check_Layer(_T("C21"), strbuf);	
		__symlayer = strbuf;
	}


	//데이타 셋팅
	_datasetting(0, _DrsDlg.m_top_list);
	_datasetting(1, _DrsDlg.m_lt_list);
	_datasetting(2, _DrsDlg.m_rt_list);
	_datasetting(3, _DrsDlg.m_btm_list);

	//struct resbuf dli;
	//ads_getvar("DIMDLI",  &dli);


	VarGetShort(_T("OSMODE"), osmode);	
	VarGetShort(_T("ORTHOMODE"), ortho);	

//	oldlayerid = getcurrentlayer(); //현재 레이어 기억.... 레이어 생성 루틴 만을 위해.
	oldlayerid = acdbCurDwg()->clayer();

//	_setLayer("C01");				//작성에 필요한 레이어 생성
//	_setLayer("C21");
//	_setLayer("C22");

//	setLayer("C01");	//-- by iknow... 2003.06.03 --//
//	setLayer("C21");
//	setLayer("C22");

//	setlayer(oldlayerid);			//이전 레이어 복원...
	acdbCurDwg()->setClayer(oldlayerid);

//	그리기 메인루틴...???
	ad_auto_draw(_DrsDlg);	

	//ads_setvar("DIMDLI", &dli);

	VarSetShort(_T("OSMODE"), osmode);	
	VarSetShort(_T("ORTHOMODE"), ortho);	

//	AcadCmdView(TRUE);
	VarSetShort(_T("cmdecho"), 1);	
}


//정보를 배열에 등록하고 갯수를 셋팅한다.
//index: top(0) left(1) right(2) bottom(3)
void _datasetting(int index, CList<_NumBuf *, _NumBuf *> &DL)
{
	POSITION pos = DL.GetTailPosition();
	double data = -1;
	int count = 1;
	int i, di=0;
	_NumBuf *B = NULL;
	while (pos) {
		B = DL.GetPrev(pos);
		if (!B->type) {
			data = B->data;
			ad_PO[index][di++].dt = data;
		} else {
			if (pos) B = DL.GetPrev(pos);
			else return;
			count = (int)B->data;
			for (i=0; i<count-1; i++) {
				ad_PO[index][di++].dt = data;
			}
			count = 1; //에러 산술식인 경우 오동작을 막기 위해 재초기화
		}
	}
	ad_dimNum[index] = di;
}

void ad_auto_draw(CDrsDlg& _DrsDlg)
{
  ads_real ang;
  int j, pstd, pstb, success;  //, rt
  //ads_name drs_ename;
  struct resbuf *list=NULL;

  ads_ssadd(NULL,NULL,__drsName);

	VarSetShort(_T("OSMODE"), 0);	// modified by iknow	
	VarSetShort(_T("ORTHOMODE"), 1);	
//	ads_command(RTSTR, "-osnap", RTSTR, "none", 0);
//	ads_command(RTSTR, "ortho", RTSTR, "on", 0);

	if (GetPoint(NULL, _T("\n기준점: "), __basept) != RTNORM) return;	

	success = GetAngle(__basept, _T("\n각도: "), &ang);	
  if (success == RTCAN) return;
  else if (success != RTNORM) ang = 0;
  ad_dim_bas(__basept, ang);

//  _makeCurLayer(__cenlayer);		// blocked by iknow...  for direct setting
//  _setColor(__cencolor);

  if (drs_adgtype == 1)
      ad_Ocen_draw();
  else
      ad_Hcen_draw();
  if(ad_dimOn == 1)  {
   for(j=0;j<4;j++) {
      switch(j) {
        case 0: pstd = ad_Udim; pstb = ad_Udim & ad_Ubub;  break;
        case 1: pstd = ad_Ldim; pstb = ad_Ldim & ad_Lbub;  break;
        case 2: pstd = ad_Rdim; pstb = ad_Rdim & ad_Rbub;  break;
        case 3: pstd = ad_Bdim; pstb = ad_Bdim & ad_Bbub;  break;
      }
      if (pstd == 1) ad_dim_draw(ang, j); //dimension draw...
      if (pstb == 1) ad_bub_draw(ang, j); //bubble draw...
   }
  }
	VarSetShort(_T("ORTHOMODE"), 0);	

//-- by iknow... 2003.07.04 --//
//	드래그때 취소할경우 만 그려진 중심선을 지우기 위해..
	if((success=ComUtilDrag(__drsName,NORMAL_CURSOR,DRAG_MOVE))==RTCAN) {
		long count;
		if (ads_sslength(__drsName, (Adesk::Int32*)&count)!=RTNORM) {
			if (!ads_name_nil(__drsName)) ads_ssfree(__drsName);
			return;
		}		
		ads_name ename;
		AcDbObjectId objId;
		AcDbEntity *pObj;
		for (int i=0; i<count; i++) {
			ads_ssname(__drsName, i, ename);
			if (acdbGetObjectId(objId, ename) != Acad::eOk) {
				if (!ads_name_nil(__drsName)) ads_ssfree(__drsName);
				return;
			}
			if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
				if (!ads_name_nil(__drsName)) ads_ssfree(__drsName);
				return;
			}
			pObj->erase();
			pObj->close();
		}
	}
	if (!ads_name_nil(__drsName)) ads_ssfree(__drsName);
//	ComUtilDrag(__drsName,NORMAL_CURSOR,DRAG_MOVE);


}

/*
void ident_init(ads_matrix id)
{
	int i,j;

	for(i=0;i<=3;i++)
		for(j=0;j<=3;j++)
			id[i][j] = 0.0;
	for(i=0;i<=3;i++)
		id[i][i]=1.0;
}

// DRAG start ---------------------------------------------------------------------------------------
int ComUtilDrag(ads_name ssname,int cursor,int mode)
{
   int rc;
   long len=0;

   ads_sslength(ssname, &len);
   if(len == 0)
   {
		ads_printf("\n ssname empty");
	   return 0;
   }
   ads_initget(0,NULL);
   ident_init(__matrix);
   switch(mode){
      case DRAG_MOVE:
           rc=ads_draggen(ssname,"\n위치: ",cursor,drag_move,__nextpt);
           break;
      case DRAG_SCALE:
           rc=ads_draggen(ssname,"\n위치: ",cursor,drag_scale,__nextpt);
           break;
      case DRAG_ROTATEX:
           rc=ads_draggen(ssname,"\n위치: ",cursor,drag_rotatex,__nextpt);
           break;
      case DRAG_ROTATEY:
           rc=ads_draggen(ssname,"\n위치: ",cursor,drag_rotatey,__nextpt);
           break;
      case DRAG_ROTATEZ:
           rc=ads_draggen(ssname,"\n위치: ",cursor,drag_rotatez,__nextpt);
           break;
   }
   if(rc==RTNORM){
      ads_xformss(ssname,__matrix);
      drag_mat_x_pt(__matrix,__basept,__basept);
      drag_mat_ident(__matrix);
   }

   return rc;
}
 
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

void drag_mat_ident(ads_matrix matrix)
{
//    extern ads_matrix ads_identmat;
	ads_matrix ads_identmat;
    memcpy(matrix, ads_identmat, sizeof(ads_matrix));
}

void drag_subvec(ads_point pt1,ads_point pt2,ads_point dp)
{
    dp[X] = pt1[X] - pt2[X];
    dp[Y] = pt1[Y] - pt2[Y];
    dp[Z] = pt1[Z] - pt2[Z];
}

ads_real drag_fabsv(ads_point pt)
{
    return sqrt(pt[X]*pt[X] + pt[Y]*pt[Y] + pt[Z]*pt[Z]);
}

ads_real drag_dist(ads_point p1, ads_point p2)
{
    ads_point pd;

    drag_subvec(p1, p2, pd);
    return drag_fabsv(pd);
}

void drag_mat_ixlate(ads_point vec, ads_matrix result)
{
    drag_mat_ident(result);
    result[X][T] = - vec[X];
    result[Y][T] = - vec[Y];
    result[Z][T] = - vec[Z];
}

void drag_mat_rot(ads_real angle, int axis, ads_matrix m)
{
    int axp1, axp2;

    axp1 = (axis + 1) % 3;
    axp2 = (axis + 2) % 3;
    drag_mat_ident(m);
    m[axp1][axp1] = m[axp2][axp2] = cos(angle);
    m[axp1][axp2] = -(m[axp2][axp1] = sin(angle));
}

void drag_mat_scale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m)
{
    drag_mat_ident(m);
    m[X][X] = xscale;
    m[Y][Y] = yscale;
    m[Z][Z] = zscale;
}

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
// DRAG end ---------------------------------------------------------------------------------------
*/ // blocked by lado

/*------ Office type center line draw ----------------------------------------*/
void ad_Ocen_draw(void)
{
  int i,j;
  ads_name ename;
  
  for(j=0; j<4; j++) {
    for(i=0;i<=ad_dimNum[j];i++) {
      switch(j) {
        case 0: 
			if (ad_Udim == 1){
				if (ad_Bdim == 1 && ad_point_cmp(j,i) == 0) 
					break;
                else{
//					modified by iknow
//					sline_draw(ad_PO[0][i].pt, ad_PO[0][i].ept);
					sline_draw(ad_PO[0][i].pt, ad_PO[0][i].ept, __cencolor, __cenlayer);

					ads_entlast(ename);			// Why???
					ads_ssadd(ename,__drsName,__drsName);
				}
			}
            break;
        case 1: 
			if (ad_Ldim == 1){
//					modified by iknow
//					sline_draw(ad_PO[1][i].pt, ad_PO[1][i].ept);
					sline_draw(ad_PO[1][i].pt, ad_PO[1][i].ept, __cencolor, __cenlayer);

				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            break;
        case 2: 
			if (ad_Rdim == 1){
				if (ad_Ldim == 1 && ad_point_cmp(j,i) == 0) 
					break;
                else{					
//					modified by iknow
//					sline_draw(ad_PO[2][i].pt, ad_PO[2][i].ept);
					sline_draw(ad_PO[2][i].pt, ad_PO[2][i].ept, __cencolor, __cenlayer);

					ads_entlast(ename);
					ads_ssadd(ename,__drsName,__drsName);
				}
			}
            break;
        case 3: 
			if (ad_Bdim == 1){				
//					modified by iknow
//					sline_draw(ad_PO[3][i].pt, ad_PO[3][i].ept);
					sline_draw(ad_PO[3][i].pt, ad_PO[3][i].ept, __cencolor, __cenlayer);

				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            break;
      }
    }
  }
}
/*------ House type center line draw -----------------------------------------*/
void ad_Hcen_draw(void)
{
  int i, j;
  ads_name ename;

 // Make_Clayer(ad_Clayer);
  for(j=0; j<4; j++) {
    for(i=0;i<=ad_dimNum[j];i++) {
      switch(j) {
        case 0: 
			if (ad_Udim == 0) break;
            if ((i==0) || (i == ad_dimNum[0])) {
				if (ad_Bdim == 1 && ad_point_cmp(j,i) == 0) 
					break;
                else{
//					modified by iknow
//					sline_draw(ad_PO[0][i].pt, ad_PO[0][i].ept);
					sline_draw(ad_PO[0][i].pt, ad_PO[0][i].ept, __cencolor, __cenlayer);
					  
					ads_entlast(ename);
					ads_ssadd(ename,__drsName,__drsName);					
				}
            }
            else{
//					modified by iknow
//					sline_draw(ad_PO[0][i].pt, ad_PO[0][i].fpt);
					sline_draw(ad_PO[0][i].pt, ad_PO[0][i].fpt, __cencolor, __cenlayer);
				
				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            break;
        case 1:
			if (ad_Ldim == 0) break;
            if ((i==0) || (i == ad_dimNum[1])){

//				modified by iknow
//				sline_draw(ad_PO[1][i].pt, ad_PO[1][i].ept);
				sline_draw(ad_PO[1][i].pt, ad_PO[1][i].ept, __cencolor, __cenlayer);
					
				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            else{
//				modified by iknow
//				sline_draw(ad_PO[1][i].pt, ad_PO[1][i].fpt);
				sline_draw(ad_PO[1][i].pt, ad_PO[1][i].fpt, __cencolor, __cenlayer);
					
				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            break;
        case 2: 
			if (ad_Rdim == 0) break;
            if ((i==0) || (i == ad_dimNum[2])) {
				if (ad_Ldim == 1 && ad_point_cmp(j,i) == 0) 
					break;
                else{
//				modified by iknow
//				sline_draw(ad_PO[2][i].pt, ad_PO[2][i].ept);
				sline_draw(ad_PO[2][i].pt, ad_PO[2][i].ept, __cencolor, __cenlayer);
					  
					ads_entlast(ename);
					ads_ssadd(ename,__drsName,__drsName);
				}
            }
            else{
//				modified by iknow
//				sline_draw(ad_PO[2][i].pt, ad_PO[2][i].fpt);
				sline_draw(ad_PO[2][i].pt, ad_PO[2][i].fpt, __cencolor, __cenlayer);
									
				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            break;
        case 3: 
			if (ad_Bdim == 0) break;
            if ((i==0) || (i == ad_dimNum[3])){
//				modified by iknow
//				sline_draw(ad_PO[3][i].pt, ad_PO[3][i].ept);
				sline_draw(ad_PO[3][i].pt, ad_PO[3][i].ept, __cencolor, __cenlayer);
					
				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            else{
//				modified by iknow
//				sline_draw(ad_PO[3][i].pt, ad_PO[3][i].fpt);
				sline_draw(ad_PO[3][i].pt, ad_PO[3][i].fpt, __cencolor, __cenlayer);
									
				ads_entlast(ename);
				ads_ssadd(ename,__drsName,__drsName);
			}
            break;
      }
    }
  }
}
/*------ dimension draw -----------------------------------------------------*/
void ad_dim_draw(ads_real ang, int j)
{
	int i, pst;
	ads_name ename;
	ads_real dimdist1, dimdist2, add;
	ads_point dlpt1, dlpt2;
	TCHAR str[12] = _T("\0");
	
//-- by iknow... 2003.06.02 --//
	AcDbObjectId idDimStyle, idTmp;
	idDimStyle = nameToSymbolId(AcDbDimStyleTableRecord::desc(), __dimstyle);	
	_DimMainDlg.LoadDimstyleData(idDimStyle);

	double scale, dimdli, dimexo;
//	VarGetReal("LTSCALE", scale);
//	VarGetReal("DIMSCALE", scale);	// modified by lado
	scale = getCpScale();			//-- by iknow... 2003.06.02 --//

	dimdli = _DimMainDlg.m_dDimdli;	//-- by iknow... 2003.06.02 --//
	dimexo = _DimMainDlg.m_dDimexo;
//	VarGetReal("DIMDLI", dimdli);
//	VarGetReal("DIMEXO", dimexo);

	dimdist1 = (__assist + dimexo) * scale;
	dimdist2 = dimdli * scale;
	add = DTR(90);
	
	switch(j) {
    case 0: pst = ad_Udim; break;
    case 1: pst = ad_Ldim; ang = ang + add; break;
    case 2: pst = ad_Rdim; ang = ang + 3*add; break;
    case 3: pst = ad_Bdim; ang = ang + 2*add; break;
	}
	
	if (pst == 1) {
		ads_polar(ad_PO[j][0].pt, ang+add, dimdist1, dlpt1);
		//	_makeCurLayer(__dimlayer);	// blocked by iknow...  for direct setting
				
		VarSetString(_T("CELTYPE"), _T("CONTINUOUS"));
		
		double oblique;
		oblique = ads_angle(ad_PO[j][0].pt, ad_PO[j][1].pt);
//-- by iknow... 2003.05.20 --//
		idTmp = DimensionMake(asPnt3d(ad_PO[j][0].pt), asPnt3d(ad_PO[j][1].pt), asPnt3d(dlpt1), oblique);
		setDimensionVar(idTmp, idDimStyle, getCpScale());
//		DimensionMake(asPnt3d(ad_PO[j][0].pt), asPnt3d(ad_PO[j][1].pt), asPnt3d(dlpt1), oblique);
		//ads_command(RTSTR,"dim", RTSTR, "ro", RTREAL, RTD(oblique), 
		//			RTPOINT, ad_PO[j][0].pt,
		//            RTPOINT, ad_PO[j][1].pt, RTPOINT, dlpt1, RTSTR, str, 0);
		
		ads_entlast(ename);
		ads_ssadd(ename,__drsName,__drsName);
		
		for (i=2;i<=ad_dimNum[j];i++)
		{
//-- by iknow... 2003.05.20 --//
			idTmp = DimensionMake(asPnt3d(ad_PO[j][i-1].pt), asPnt3d(ad_PO[j][i].pt), asPnt3d(dlpt1), oblique);
			setDimensionVar(idTmp, idDimStyle, getCpScale());
//			DimensionMake(asPnt3d(ad_PO[j][i-1].pt), asPnt3d(ad_PO[j][i].pt), asPnt3d(dlpt1), oblique);
			//ads_command(RTSTR,"con",RTPOINT,ad_PO[j][i].pt,RTSTR,str,0);
			
			ads_entlast(ename);
			ads_ssadd(ename,__drsName,__drsName);
		}
		//ads_command(RTSTR,"e",0);
		ads_polar(ad_PO[j][i-1].pt, ang+add, dimdist1+dimdist2, dlpt2);
		
		oblique = ads_angle(ad_PO[j][0].pt, ad_PO[j][i-1].pt);
//-- by iknow... 2003.05.20 --//
		idTmp = DimensionMake(asPnt3d(ad_PO[j][0].pt), asPnt3d(ad_PO[j][i-1].pt), asPnt3d(dlpt2), oblique);
		setDimensionVar(idTmp, idDimStyle, getCpScale());			
//		DimensionMake(asPnt3d(ad_PO[j][0].pt), asPnt3d(ad_PO[j][i-1].pt), asPnt3d(dlpt2), oblique);
		//ads_command(RTSTR,"dim", RTSTR, "ro", RTREAL, RTD(oblique),
		//			RTPOINT, ad_PO[j][0].pt,
		//           RTPOINT, ad_PO[j][i-1].pt, RTPOINT, dlpt2,
		//            RTSTR, str, RTSTR, "e", 0);
		
		ads_entlast(ename);
		ads_ssadd(ename,__drsName,__drsName);
	}
}

/*------ bubble draw ---------------------------------------------------------*/
//ARX로 변경 생성..
void ad_bub_draw(ads_real ang, int j)
{
	int i, pst, c;
	ads_point ept, ipt, cpt, mpt1, mpt2, cpt1;
	ads_real dist, ddist, bubdist, bubdist1, brad, btxth, add, pang, tang;
	TCHAR ch1[8], ch2[6], bstr[8];
	ads_name ename;
	AcDbPolyline *pPoly=NULL;
	AcDbCircle *pCircle=NULL;

	double scale, dimdli, dimexo;
//	VarGetReal("LTSCALE", scale);
//	VarGetReal("DIMSCALE", scale);	// modified by lado
	scale = getCpScale();			//-- by iknow... 2003.06.02 --//

	_DimMainDlg.LoadDimstyleData(__dimstyle);
	dimdli = _DimMainDlg.m_dDimdli;	//-- by iknow... 2003.06.02 --//
	dimexo = _DimMainDlg.m_dDimexo;
//	VarGetReal("DIMDLI", dimdli);
//	VarGetReal("DIMEXO", dimexo);

	bubdist = (dimexo + __assist + dimdli + __gab) * scale;
	bubdist1 = __symlen * scale;
	ad_bDia = __symdia;
	ad_btextH = __symtxtheight;
	brad = ad_bDia / 2 * scale;
	btxth = ad_btextH * scale;
	add = DTR(90);

	switch(j) {		// 위치에 따른 문자 회전..???
	case 0: pst = ad_Utext; pang = ang; break;
	case 1: pst = ad_Ltext; pang = ang + add; break;
	case 2: pst = ad_Rtext; pang = ang + 3*add; break;
	case 3: pst = ad_Btext; pang = ang + 2*add; break;
	}
	switch(j) {
	 case 0: tang = RTD(ang)+__topsymang; break;
	 case 1: tang = RTD(ang)+__ltsymang; break;
	 case 2: tang = RTD(ang)+__rtsymang; break;
	 case 3: tang = RTD(ang)+__btmsymang; break;
	}

	ads_polar(ad_PO[j][0].pt, pang+add, bubdist, ept);
	ads_polar(ept, pang+add, bubdist1, ipt);
	ads_polar(ipt, pang+add, brad, cpt);


//	그리기 루틴 시작.
//	_makeCurLayer(__symlayer);		// blocked by iknow...  for direct setting
//	_setColor(__symcolor);
	sline_draw(ept, ipt, __symcolor, __symlayer);	//modified by iknow
//	sline_draw(ept, ipt);		
	ads_entlast(ename);
	ads_ssadd(ename,__drsName,__drsName);

	pCircle = new AcDbCircle;
	pCircle->setLayer(__symlayer);	// added by iknow...  for direct setting
	pCircle->setColorIndex((Adesk::UInt16)__symcolor);
	pCircle->setCenter(asPnt3d(cpt));
	pCircle->setRadius(brad);
	pCircle->setThickness(0);
	postToDb(pCircle);
	//ads_command(RTSTR, "circle", RTPOINT, cpt, RTREAL, brad, 0);
	ads_entlast(ename);
	ads_ssadd(ename,__drsName,__drsName);

	int flag;
	switch(pst) {
		case   0: _tcscpy(ch1, _T("X")); 
				_stprintf(ch2, _T("1"));
				  flag = 1; break;
		case   1: _tcscpy(ch1, _T("X")); 
				_stprintf(ch2, _T("%d"), ad_dimNum[j]+1);
				flag = -1; break;
		case   2: _tcscpy(ch1, _T("Y")); 
				_stprintf(ch2, _T("1")); flag = 1;break;
		case   3: _tcscpy(ch1, _T("Y")); 
				_stprintf(ch2, _T("%d"), ad_dimNum[j]+1);
				flag = -1;break;
		case   4: _tcscpy(ch1, _T("\0")); 
			_stprintf(ch2, _T("1")); 
			flag = 1;break;
		case   5: _tcscpy(ch1, _T("\0")); 
			_stprintf(ch2, _T("%d"), ad_dimNum[j]+1); flag = -1;break;
		case   6: _tcscpy(ch1, _T("A")); _tcscpy(ch2, _T("")); flag = 1;break;
		case   7: _stprintf(ch1, _T("%c"), _T('A')+ad_dimNum[j]); 
			_tcscpy(ch2, _T("")); flag = -1;break;
		default : _tcscpy(ch1, _T("X")); flag = 1;break;
	}
	_tcscpy(bstr, ch1);
	if (pst != 6 && pst != 7) _tcscat(bstr, ch2);

//	_makeCurLayer(__txtlayer);	// blocked by iknow...  for direct setting
//	_setColor(__txtcolor);
	AcDbObjectId objId;
	objId = getTextStyleId(__symstyle);
	AcDbText *pText = new AcDbText(asPnt3d(cpt),
					bstr,
					objId,
					btxth,
					DTR(tang));
	pText->setLayer(__txtlayer);	// added by iknow...  for direct setting
	pText->setColorIndex((Adesk::UInt16)__txtcolor);
	pText->setVerticalMode(AcDb::kTextVertMid);
	pText->setHorizontalMode(AcDb::kTextCenter);
	pText->setAlignmentPoint(asPnt3d(cpt));
	postToDb(pText, objId);// 등록시 close된다.	
	//ads_command(RTSTR,"text", RTSTR, "s", RTSTR, __symstyle,
	//		RTSTR, "j", RTSTR, "m", RTPOINT, cpt,
      //        RTREAL, btxth, RTREAL, tang, RTSTR, bstr, 0);
	ads_entlast(ename);
	ads_ssadd(ename,__drsName,__drsName);

	c = 5; ddist = 2.5*brad;
	for (i=1;i<=ad_dimNum[j];i++) {
//		_makeCurLayer(__symlayer);		// blocked by iknow...  for direct setting
//		_setColor(__symcolor);
		ads_polar(ad_PO[j][i].pt, pang+add, bubdist, ept);
		ads_polar(ept, pang+add, bubdist1, ipt);
		ads_polar(ipt, pang+add, brad, cpt1);
		dist = ads_distance(cpt, cpt1);
		if (((j == 0 || j == 1) && (int)ads_angle(cpt, cpt1) != (int)pang) ||
			((j == 2 || j == 3) && (int)ads_angle(cpt, cpt1) == (int)pang) ||
			dist < ddist) {	// 풍선그리기 경우 1
			c = c - 1;
			ads_polar(ad_PO[j][i].pt, pang+add, bubdist, ept);
			ads_polar(ept, pang+add, c*bubdist1/5, mpt1);

			if ((int)ads_angle(cpt, cpt1) == (int)pang)
			  if (j == 0 || j == 1) ads_polar(mpt1, pang, ddist-dist, mpt2);
			  else ads_polar(mpt1, pang+2*add, ddist+dist, mpt2);
			else
			  if (j == 0 || j == 1) ads_polar(mpt1, pang, ddist+dist, mpt2);
			  else ads_polar(mpt1, pang+2*add, ddist-dist, mpt2);

			ads_polar(mpt2, pang+add, (5-c)*bubdist1/5, ipt);
			ads_polar(ipt, pang+add, brad, cpt);
			pPoly = new AcDbPolyline;
			pPoly->setLayer(__symlayer);	// added by iknow...  for direct setting
			pPoly->setColorIndex((Adesk::UInt16)__symcolor);
			pPoly->addVertexAt(0, asPnt2d(ept));
			pPoly->addVertexAt(1, asPnt2d(mpt1));
			pPoly->addVertexAt(2, asPnt2d(mpt2));
			pPoly->addVertexAt(3, asPnt2d(ipt));
			pPoly->setClosed(Adesk::kFalse);
			pPoly->setThickness(0);
			postToDb(pPoly);
			//ads_command(RTSTR,"pline",RTPOINT,ept,
			//							RTPOINT,mpt1,
			//							RTPOINT,mpt2,
			//							RTPOINT,ipt,
			//							RTSTR,"",0);

			  ads_entlast(ename);
			  ads_ssadd(ename,__drsName,__drsName);
		} else {		// 풍선그리기 경우 2
			sline_draw(ept, ipt, __symcolor, __symlayer);	//modified by iknow
//			sline_draw(ept, ipt);
			ads_entlast(ename);
			ads_ssadd(ename,__drsName,__drsName);

			ads_point_set(cpt1, cpt);
			c = 5;
		}
		//sprintf(ch2, "%c", ch2[0] + flag);
		_stprintf(ch2, _T("%d"), _ttoi(ch2) + flag); // modified by lado - 2002/03/21
		if (pst == 6 || pst == 7) _stprintf(ch1, _T("%c"), ch1[0] + flag);
		_tcscpy(bstr, ch1);
		if (pst != 6 && pst != 7) _tcscat(bstr, ch2);

		pCircle = new AcDbCircle;
		pCircle->setLayer(__symlayer);	// added by iknow...  for direct setting
		pCircle->setColorIndex((Adesk::UInt16)__symcolor);
		pCircle->setCenter(asPnt3d(cpt));
		pCircle->setRadius(brad);
		pCircle->setThickness(0);
		postToDb(pCircle);
		//ads_command(RTSTR,"circle", RTPOINT,cpt, RTREAL, brad, 0);
		ads_entlast(ename);
		ads_ssadd(ename,__drsName,__drsName);

//		_makeCurLayer(__txtlayer);		// blocked by iknow...  for direct setting
//		_setColor(__txtcolor);
		//////////////////////////TEXT CREATE////////////////////////
		objId = getTextStyleId(__symstyle);
		pText = new AcDbText(asPnt3d(cpt),
						bstr,
						objId,
						btxth,
						DTR(tang));
		pText->setLayer(__txtlayer);	// added by iknow...  for direct setting
		pText->setColorIndex((Adesk::UInt16)__txtcolor);
		pText->setVerticalMode(AcDb::kTextVertMid);
		pText->setHorizontalMode(AcDb::kTextCenter);
		/*switch (halign) {
		case 0 : pText->setHorizontalMode(AcDb::kTextLeft); break;
		case 1 : pText->setHorizontalMode(AcDb::kTextCenter); break;
		case 2 : pText->setHorizontalMode(AcDb::kTextRight); break;
		}
		switch (valign) {
		case 0 : pText->setVerticalMode(AcDb::kTextBase); break;
		case 1 :  break;
		case 2 : pText->setVerticalMode(AcDb::kTextTop); break;
		}*/
		pText->setAlignmentPoint(asPnt3d(cpt));
		//	AcDb::kTextBase
		postToDb(pText, objId);
		/////////////////////속도가 느려서 ARX로 변경/////////////////////////
		//ads_command(RTSTR, "text", RTSTR, "s", RTSTR, __symstyle,
		//			RTSTR, "j",  RTSTR,"m",  RTPOINT, cpt,
		//          RTREAL,btxth, RTREAL, tang, RTSTR, bstr, 0);
		ads_entlast(ename);
		ads_ssadd(ename,__drsName,__drsName);
	}
  
}
/*------ Base Point Compare --------------------------------------------------*/
int ad_point_cmp(int j,int i)
{
  int k;
  switch(j) {
    case 0:
      for (k=0;k<=ad_dimNum[3];k++)
        if (point_cmp(ad_PO[0][i].pt, ad_PO[3][k].ept) == 1) return 0;
      break;
    case 2:
      for (k=0;k<=ad_dimNum[1];k++)
        if (point_cmp(ad_PO[2][i].pt, ad_PO[1][k].ept) == 1) return 0;
      break;
  }
  return 1;
}
/*------ Fixed Point Compare -------------------------------------------------*/
int ad_fpoint_cmp(int j,int i)
{
  int k;
  switch(j) {
    case 0:
      for (k=0;k<=ad_dimNum[3];k++)
        if (point_cmp(ad_PO[0][i].pt, ad_PO[3][k].ept) == 1) return 0;
      break;
    case 2:
      for (k=0;k<=ad_dimNum[1];k++)
        if (point_cmp(ad_PO[2][i].pt, ad_PO[1][k].ept) == 1) return 0;
      break;
  }
  return 1;
}
/*------ Set dimension basepoint --------------------------------------------*/
void ad_dim_bas(ads_point bpt, ads_real ang)
{
  ads_real dist, disth, distv, tail, add;
  int i, j;

  double scale;
//	VarGetReal("LTSCALE", scale);
//	VarGetReal("DIMSCALE", scale);	// modified by lado
	scale = getCpScale();			//-- by iknow... 2003.06.02 --//

  tail = __cenext * scale;
  if (ad_Ldim == 1 && ad_Rdim == 1)  {
    if (__ltsum >= __rtsum) distv = __ltsum;
    else distv = __rtsum;
  }  else  {
    if (ad_Ldim == 1) distv = __ltsum;
    else distv = __rtsum;
  }
  if (ad_Udim == 1 && ad_Bdim == 1)  {
    if (__topsum >= __btmsum) disth = __topsum;
    else disth = __btmsum;
  }  else  {
    if (ad_Udim == 1) disth = __topsum;
    else disth = __btmsum;
  }
  add = DTR(90);
  for(j=0;j<4;j++) {
    switch(j) {
      case 0: ads_polar(bpt, ang+add, distv+tail, ad_PO[0][0].pt);
              ads_polar(bpt, ang+3*add, tail, ad_PO[0][0].ept);
              ads_polar(ad_PO[0][0].pt, ang+3*add, distv/4+tail, ad_PO[0][0].fpt);
              break;
      case 1: ads_polar(bpt, ang+2*add, tail, ad_PO[1][0].pt);
              ads_polar(bpt, ang, disth+tail, ad_PO[1][0].ept);
              ads_polar(ad_PO[1][0].pt, ang, disth/4+tail, ad_PO[1][0].fpt);
              break;
      case 2: ads_polar(bpt, ang, disth+tail, ad_PO[2][0].pt);
              ads_polar(bpt, ang+2*add, tail, ad_PO[2][0].ept);
              ads_polar(ad_PO[2][0].pt, ang+2*add, disth/4+tail, ad_PO[2][0].fpt);
              break;
      case 3: ads_polar(bpt, ang+3*add, tail, ad_PO[3][0].pt);
              ads_polar(bpt, ang+add, distv+tail, ad_PO[3][0].ept);
              ads_polar(ad_PO[3][0].pt, ang+add, distv/4+tail, ad_PO[3][0].fpt);
              break;
    }
    dist = 0;
    for(i=0;i<ad_dimNum[j];i++) {
      switch(j) {
        case 0: dist = dist + ad_PO[0][i].dt;
                ads_polar(ad_PO[0][0].pt, ang, dist, ad_PO[0][i+1].pt);
                ads_polar(ad_PO[0][i+1].pt, ang+3*add, distv+2*tail,
                          ad_PO[0][i+1].ept);
                ads_polar(ad_PO[0][i+1].pt, ang+3*add, distv/4+tail,
                          ad_PO[0][i+1].fpt);
                break;
        case 1: dist = dist + ad_PO[1][i].dt;
                ads_polar(ad_PO[1][0].pt, ang+add, dist, ad_PO[1][i+1].pt);
                ads_polar(ad_PO[1][i+1].pt, ang, disth+2*tail,
                          ad_PO[1][i+1].ept);
                ads_polar(ad_PO[1][i+1].pt, ang, disth/4+tail, ad_PO[1][i+1].fpt);
                break;
        case 2: dist = dist + ad_PO[2][i].dt;
                ads_polar(ad_PO[2][0].pt, ang+add, dist, ad_PO[2][i+1].pt);
                ads_polar(ad_PO[2][i+1].pt, ang+2*add, disth+2*tail,
                          ad_PO[2][i+1].ept);
                ads_polar(ad_PO[2][i+1].pt, ang+2*add, disth/4+tail,
                          ad_PO[2][i+1].fpt); break;
        case 3: dist = dist + ad_PO[3][i].dt;
                ads_polar(ad_PO[3][0].pt, ang, dist, ad_PO[3][i+1].pt);
                ads_polar(ad_PO[3][i+1].pt, ang+add, distv+2*tail,
                          ad_PO[3][i+1].ept);
                ads_polar(ad_PO[3][i+1].pt, ang+add, distv/4+tail,
                          ad_PO[3][i+1].fpt); break;
      }
    }
  }
}


//	added Func by iknow.......
void sline_draw(ads_point spt, ads_point ept, int clr, CString lay)
{
	AcDbLine *pLine = new AcDbLine(asPnt3d(spt), asPnt3d(ept));
	pLine->setColorIndex((Adesk::UInt16)clr);
	pLine->setLayer((LPCTSTR)lay);
	postToDb(pLine);
}


void sline_draw(ads_point spt, ads_point ept)
{
	//1차 ads_command(RTSTR, "line", RTPOINT, spt, RTPOINT, ept, RTSTR, "", 0);
	//2차 struct resbuf *ent;
	/*ads_point p210 = {0.0, 0.0, 1.0};

	ent = ads_buildlist(RTDXF0, "LINE",
						10, spt,
						11, ept,
						210, p210,
						RTNONE);
	if (ent == NULL) {
		ads_fail(" Unable to create line list.\n");
		return;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(" Unable to create line entity.\n");
		return;
	}
	ads_relrb(ent);*/
	//3차 ARX로 변경
	AcDbLine *pLine = new AcDbLine(asPnt3d(spt), asPnt3d(ept));
	postToDb(pLine);
}


//-- by iknow... 2007.4.4 --// CommonArx 사용...
//int point_cmp(ads_point pt1, ads_point pt2)
//{
//  if ((long)pt1[0] == (long)pt2[0] && (long)pt1[1] == (long)pt2[1]
//      && (long)pt1[2] == (long)pt2[2])
//    return 1;
//  else
//    return 0;
//}