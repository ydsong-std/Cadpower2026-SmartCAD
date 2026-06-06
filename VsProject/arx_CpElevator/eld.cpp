#include "stdafx.h"
#include "eld.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "layer.h"
//#include "CpVersion.h" // added by lado
//#include "Migrtion.h"
//#include "adsdlg.h" // added by lado
//#include "common.h" // added by lado
//#include "extDxfLib.h" // added by lado
//#include "cvar.h"
//#include "postToDb.h"
//#include "geassign.h"
//#include "dbents.h"

//#include "cadpowerLayer.h" // blocked by lado
#include "wmod.h" //for WOT

#include <io.h> // added by lado

void Draw(ads_point pnt1,ads_point pnt2,ads_real wid,
		  ads_point pt1,ads_point pt2,ads_real hsz,ads_real vsz, UINT Data[10]);
/*
struct resbuf *dxf(struct resbuf *rchain, int code)
{
    while((rchain != NULL) && (rchain->restype != code))
        rchain = rchain->rbnext;
    return rchain;
}

struct resbuf *dxftail(struct resbuf *rb)
{
	if (!rb) return NULL;
	while (rb->rbnext != NULL) rb = rb->rbnext;
	return rb;
}
*/
void setColor(int color)
{
	AcCmColor cm;
	cm.setColorIndex(color);
	acdbCurDwg()->setCecolor(cm);
}

int autoscale_xdata(TCHAR *asc_str)	
{
    ads_name ssGet, ssName;
    struct resbuf *rbList = NULL, *rbtail = NULL, *xdata = NULL;

    if (ads_ssget(_T("L"), NULL, NULL, NULL, ssGet) != RTNORM)	
        return FALSE;
    ads_ssname(ssGet, 0L, ssName);
    if ((rbList = ads_entget(ssName)) != NULL)
    {
        if (ads_tblsearch(_T("APPID"), asc_str, 0) == NULL)	
            ads_regapp(asc_str);

        xdata = ads_buildlist(-3,1001,asc_str,1000,_T("AUTOSCALE"),0);	
        rbtail = dxftail(rbList);
        rbtail->rbnext = xdata;

        if (ads_entmod(rbList) != RTNORM)
        {
            ads_relrb(xdata);
            ads_relrb(rbList);
            ads_ssfree(ssGet);
            return FALSE;
        }
    }
    ads_ssfree(ssGet);
    return TRUE;
}

////////////////개구부 형성///////////////////////////////////////////////
//점 위치
//    pt2   pt4
//    pt1   pt3
//
/////////////////
void makeWallHole(LINELIST& LIST, ads_point pt1, ads_point pt2, ads_point pt3, ads_point pt4)
{
	AcDbObjectId objId, lineId1, lineId2, newId;
	//함수에 이용할 기준선 생성
	AcDbLine *pLine1 = new AcDbLine(asPnt3d(pt1), asPnt3d(pt2));
	postToDb(pLine1, lineId1);
	AcDbLine *pLine2 = new AcDbLine(asPnt3d(pt3), asPnt3d(pt4));
	postToDb(pLine2, lineId2);
	POSITION POS = LIST.GetHeadPosition();
	while (POS) {
		objId = LIST.GetNext(POS);
		newId = 0;
		UnitDifferentWallProcess(objId, lineId1, lineId2, pt1, pt4, FALSE, newId);
		if (newId) LIST.AddHead(newId);
	}
		
	//Fin은 정리 대상에서 제외한다.
	TCHAR tmp[50];	
	//sprintf(tmp, "%s", _getLayerName("C12")); //FIN
	Check_Layer(_T("C12"), tmp); // modified by lado	
	LIST.removeLayer(tmp);
		
	//벽체가 분리가 된 상황 이므로 정확한 정리를 위해서 분리된 두 벽체로 나누어
	//정리를 한다.(선이 홀수개일 경우 정리상에 문제가 생기므로 분리시켜야한다.)
	LINELIST nLIST;
	_WallSection(LIST, nLIST, pt1);
	nLIST.sort(pt1);

	//기본 정리 수행
	_WallBaseCap(&LIST, pt1, pt2); 
	_WallBaseCap(&nLIST, pt1, pt2);
	//함수에 사용했던 기준선 삭제
	ads_name ename;
	acdbGetAdsName(ename, lineId1);
	ads_entdel(ename);
	acdbGetAdsName(ename, lineId2);
	ads_entdel(ename);
}

//DATA[0] : Type
//DATA[1] : Anchor
//DATA[2] : DrawType
//DATA[3] : DrawMode
//DATA[4] : Person
//DATA[5] : A
//DATA[6] : B
//DATA[7] : Ent
//DATA[8] : W
//DATA[9] : D
/*-----------   Action_Insert() --------------------*/
// draw elevator with fixed size.

int Elevator_Insert(ads_point pt1, ads_point pt2, UINT Data[10], TCHAR *ele_layer,	
					 int layer_color)
{
	ads_real ang,ang1,ang2;
	TCHAR *bl_name, *frame;	
	TCHAR l1[4];	
	TCHAR tmp[10]=_T("\0"), tmp1[10]=_T("\0");	
	TCHAR l2[8] = _T("FP_CENL");	
	TCHAR l3[4];	
	TCHAR *elastringcheck;	
	long long_ent_wid=0;
	ads_point ptf,ptx,ptins,pt3,pt4,pt5,pt6, ptres,ppt1,ppt2;
	struct resbuf *ela = NULL;
	struct resbuf *e=NULL, *ll=NULL;
	ads_name ss, temp_ename;
	ads_real ds;
	int no = -1;
	int i;
	Adesk::Int32 len=0,ls=0;
	struct resbuf *ENT=NULL, *LNAME=NULL;

   bl_name = (TCHAR *) malloc (sizeof(TCHAR[2048]));	
   frame = (TCHAR *) malloc (sizeof(TCHAR[2048]));	
   
   elastringcheck = (TCHAR *) malloc(sizeof(TCHAR[10]));	
   elastringcheck = _T('\0');	
   //strcpy(l1, _getLayerName("C01"));
   Check_Layer(_T("C01"), l1); // modified by lado	
   setLayer(l1);
   _tcscpy(l3, ele_layer);	
   
   //CString cadpowerPath = __getCadPowerPath();
   CString cadpowerPath = acpxLocation(9); // modified by lado
   _tcscpy(bl_name, cadpowerPath.GetBuffer(0));	

	// DIRECTORY DEFINITION
	//
	//if(Data[2] ==0) strcat(bl_name,"\\LIBR\\CORE\\1P-C");
	//else            strcat(bl_name,"\\LIBR\\CORE\\2P-C");
	if(Data[2] ==0) _tcscat(bl_name,_T("\\CORE\\1P-C")); // modified by lado	
	else            _tcscat(bl_name,_T("\\CORE\\2P-C")); // modified by lado	

	//FLAG
	if(Data[0] == 0) _tcscat(bl_name,_T("E"));	
	else           _tcscat(bl_name,_T("T"));	

	//PERSON(Data[4]) & Ent(Data[7]) & A(Data[5])
	if((Data[4] == 17 && Data[7] == 1000) ||
	   (Data[4] == 20 && Data[7] == 1000) ||
	   (Data[4] == 24 && Data[5] == 2090)) {
		 _stprintf(tmp, _T("%02d"), Data[4]);	
		 _tcscat(bl_name, tmp);	
		 _tcscat(bl_name,_T("1"));	
	} else
	if((Data[4] == 17 && Data[7] == 1100) ||
			(Data[4] == 20 && Data[7] == 1100) ||
			(Data[4] == 24 && Data[5] == 2240)) {
         _stprintf(tmp, _T("%02d"), Data[4]);	
		 _tcscat(bl_name, tmp);	
         _tcscat(bl_name,_T("2"));	
	} else {
		_stprintf(tmp, _T("%02d"), Data[4]);	
		_tcscat(bl_name, tmp);	
	}

	{ // begin-lado
		TCHAR temp[_MAX_PATH];	
		_stprintf(temp, _T("%s.dwg"), bl_name);	
		if (_taccess(temp, 0) == -1) {	
			ads_alert(_T("해당 블럭을 찾을 수 없습니다."));	
			return 0;
		}
	} // end-lado

	long_ent_wid = Data[7];
	ds = (ads_real)long_ent_wid/2.0 + 100;

	ang  = ads_angle(pt1,pt2);
	ang1 = ang + DTR(90);
	ang2 = ang1 + DTR(180);
	ads_polar(pt1,ang1,ds,pt3);
	ads_polar(pt2,ang1,ds,pt4);
	ads_polar(pt1,ang2,ds,pt5);
	ads_polar(pt2,ang2,ds,pt6);
	ads_polar(pt1,ang1,(ds/1.1),ptx);
	ads_polar(pt2,ang1,(ds-500),ptf);
	ads_polar(pt5,ads_angle(pt5,pt6),25,ppt1);
	ads_polar(pt6,ads_angle(pt6,pt5),25,ppt2);

	_tcscpy(frame, cadpowerPath);	
	//strcat(frame,"\\LIBR\\CORE\\FRAME");
	_tcscat(frame,_T("\\CORE\\FRAME.dwg")); // modified by lado	
	ads_polar(ptf,ads_angle(pt2,pt1),25,ptins);

	ads_ssget(_T("c"),pt6,ptx,NULL,ss);	

	if(ss) 
	{
		ads_sslength(ss,&len);
		for(i=0;i<len;i++)
		{
			ads_ssname(ss,i,temp_ename);
			e=ads_entget(temp_ename);
			ll = dxf(e,8);
			
			if (_tcsicmp(ll->resval.rstring,l1) == 0)	
			{
				ads_ssdel(temp_ename,ss); 
				if (i!=0) i--;
				len--;
				continue;
			}
         
			if (_tcsicmp(ll->resval.rstring,l2) == 0)	
			{
				ela = dxf(e,8);
				_tcscpy(elastringcheck, ela->resval.rstring);	
			}
			
			if ( _tcsicmp(ll->resval.rstring,l3) == 0)	
			{
				ela = dxf(e,8);
				_tcscpy(elastringcheck,ela->resval.rstring);	
			}
		} // for loop

		{ //Trim 대용으로 만들어진 벽체 오픈 기능
			LINELIST WALL;
			ads_sslength(ss, &len);
			for (i=0; i<len; i++) {
				ads_ssname(ss, i, temp_ename);
				WALL.append(temp_ename);
			}
			WALL.sort(pt3);
			makeWallHole(WALL, pt3, pt4, pt5, pt6);
		}
   }
  
    setLayer(ele_layer);
    setColor(layer_color);
	ads_polar(pt2,ang,50,ptres);
	ads_command(RTSTR,_T("insert"),RTSTR, bl_name,RTPOINT,ptres,	
			  RTSTR,_T(""),RTSTR,_T(""),RTANG,(RTD(ang2)),NULL);	
	ads_command(RTSTR,_T("insert"),RTSTR, frame,RTPOINT,ptins,	
			  RTSTR,_T(""),RTSTR,_T(""),RTANG,(RTD(ang2)),NULL);	
	ads_command(RTSTR,_T("mirror"),RTSTR,_T("l"),RTSTR,_T(""),RTPOINT,pt1,	
			  RTPOINT,pt2,RTSTR,_T("n"),NULL);	

	ads_relrb(e);
	ads_ssfree(ss);
	ads_ssfree(temp_ename);
	free(frame);
	free(bl_name);
	free(elastringcheck);

	return 1; // added by lado
}

/*-------------------  Action_Draw()  ------------------*/
int Elevator_Draw(ads_point pnt1, ads_point pnt2, UINT Data[10], TCHAR *ele_layer, int layer_color)	
{
	ads_real ang, hsz, vsz, d_spc, wid, dist;
	TCHAR l1[4];	
	TCHAR l2[8] = _T("FP_CENL");	
	TCHAR l3[4];	
	TCHAR tmp[10]=_T("\0"), tmp1[10]=_T("\0");	
	TCHAR *elastringcheck;	
	ads_point pt1, pt2, pt3, pt4, pt5, pt6, ppt1, ppt2;
	struct resbuf *ela = NULL;
	struct resbuf *e, *ll;
	ads_name ss, temp_ename;
	int no = -1;
	int i;
	Adesk::Int32 len = 0, ls = 0;
	struct resbuf *ENT=NULL, *LNAME=NULL;
	
	int nVer =0;
	struct resbuf CurVer;
	ads_getvar(_T("acadver"), &CurVer);	
	if (ads_wcmatch(CurVer.resval.rstring, _T("14*")) == RTNORM)	nVer = 14;	

	elastringcheck = (TCHAR *) malloc (sizeof(TCHAR[10]));	
	_tcscpy(elastringcheck,_T(""));	
	//strcpy(l1, _getLayerName("C01"));
	Check_Layer(_T("C01"), l1); // modified by lado	
	setLayer(l1);
	_tcscpy(l3, ele_layer);	
	hsz = Data[5]; //A
	vsz = Data[6]; //B
	d_spc = Data[7]; //Ent
	dist = ads_distance(pnt1,pnt2);
	wid = dist + 60.;
	d_spc = d_spc + 160.;

	VarSetShort(_T("OSMODE"),0);	

	ang  = ads_angle(pnt1,pnt2);
	ads_polar(pnt1,(ang+(PI/2)),(d_spc/2),pt1);
	ads_polar(pt1,ang,dist,pt2);
	ads_polar(pt2,(ang-(PI/2)),(d_spc/9.9),pt3);
	ads_polar(pt1,(ang-(PI/2)),(d_spc/1.1),pt4);
	ads_polar(pt1,(ang-(PI/2)),d_spc,pt5);
	ads_polar(pt2,(ang-(PI/2)),d_spc,pt6);
	ads_polar(pt1,ads_angle(pt1,pt2),25,ppt1);
	ads_polar(pt2,ads_angle(pt2,pt1),25,ppt2);

	ads_ssget(_T("C"),pt3,pt4,NULL,ss);	

	if(ss) 
	{
		ads_sslength(ss, &len);
		for(i=0;i<len;i++)
		{
			ads_ssname(ss,i,temp_ename);
			e=ads_entget(temp_ename);
			ll = dxf(e,8);
			
			// 중심선 체크..
			if(_tcsicmp(ll->resval.rstring, l1) == 0)	// l1 = CEN	
			{
				ads_ssdel(temp_ename, ss);
				if (i!=0) i--;
				len--;
				continue;
			}
			
			if(_tcsicmp(ll->resval.rstring, l2) == 0)	// l2 = FN_CENL	
			{ 
				ela = dxf(e,8);
				_tcscpy(elastringcheck, ela->resval.rstring);	
	        }
			
			if(_tcsicmp(ll->resval.rstring,l3) == 0)		// FIN	
			{  
				ela = dxf(e,8);
				_tcscpy(elastringcheck, ela->resval.rstring);	
			}
			
		}
      
		{ //Trim 대용으로 만들어진 벽체 오픈 기능
			LINELIST WALL;
			ads_sslength(ss, &len);
			for (i=0; i<len; i++) {
				ads_ssname(ss, i, temp_ename);
				WALL.append(temp_ename);
			}
			WALL.sort(pt3);
			makeWallHole(WALL, pt1, pt2, pt5, pt6);
		}
	}
   
	setLayer(ele_layer);
	setColor(layer_color);
	Draw(pnt1,pnt2,wid,pt1,pt2,hsz,vsz, Data);
	
	// beta 3 eun code --------- 98. 1. 14
	if(len)	ads_relrb(e);	// 벽이 없을 경우는 e값이 없다.
	
	ads_ssfree(ss);
	free(elastringcheck);

	return 1; // added by lado
}

/*--------------------- Draw() ---------------------------*/
void Draw(ads_point pnt1,ads_point pnt2,ads_real wid,
		  ads_point pt1,ads_point pt2,ads_real hsz,ads_real vsz, UINT Data[10])
{
	ads_real angh, angv, dst, dsz, d_wid, d_d, pend_dst, pend_len, pend_wid;
	ads_real t_wid, t_dep, i_hsz, i_vsz, i_dst, h_f, v_f, dsz_f;
	ads_real hsz_i, cdist, TrunkDefFloat;
	ads_point j1, j2, j3, j4, j5, j6, j7, d1, d2, d3, d4, d5, d6, TempPolarResult;
	ads_point stp1,stp2,stp3,stp4,bp1,bp2,bp3,bp4,mp,tp1,tp2,tp3,tp4;
	ads_point ip1,ip2,ip3,ip4,ip5,ip6,ip7,ip8,ip9,ip10,ip11,ip12, ResultInt;
	ads_point fp,pb1,pb2,pb3,pb4,pb5,pb6,op,r_p1,r_p2,r_p3,r_p4,sp;
	ads_point pend_p1, pend_p2, pend_p3, pend_p4, l1, l2;
	ads_name jss, temp_ename, bpss, css, vss;


	angh = ads_angle(pnt2,pnt1);
	angh += (PI/2);
	angv = ads_angle(pnt1, pnt2);

	// FRAME DRAW START
	//
	if(Data[1] == 0) 
	{ 
		ads_polar(pt1,(angv+PI),30,j1);
		ads_polar(j1,angh,30.0,j2);
		ads_polar(j2,angv,(wid-50), j3);
		ads_polar(j3,angh,60.0,j3);
		ads_polar(j3,angh,10,j4);
		ads_polar(j4,angv,50,j5);
		ads_polar(j5,(angh+PI),50,j6);
		ads_polar(j4,(angh+PI),50,j7);
		ads_command(RTSTR,_T("pline"),RTPOINT,pt1,RTSTR,_T("W"),RTSTR,_T("0.0"),RTSTR,_T(""),	
					RTPOINT,j1,RTPOINT,j2,RTPOINT,j3,RTSTR,_T(""),RTNONE);	
		ads_ssget(_T("L"),NULL,NULL,NULL,jss);	
		ads_command(RTSTR,_T("pline"),RTPOINT,pt2,RTPOINT,j6,RTSTR,_T(""),RTNONE);	
		ads_entlast(temp_ename);
		ads_ssadd(temp_ename,jss,jss);

		ads_command(RTSTR,_T("pline"),RTPOINT,j7,RTSTR,_T("W"),RTSTR,_T("5.0"),	
					RTSTR,_T(""),RTPOINT,j4,RTPOINT,j5,RTPOINT,j6,	
					RTSTR,_T(""),RTNONE);	

		ads_entlast(temp_ename);
		ads_ssadd(temp_ename,jss,jss);

		ads_command(RTSTR,_T("ortho"),RTSTR,_T("on"),RTNONE);	
		ads_command(RTSTR,_T("mirror"),RTPICKS,jss,RTSTR,_T(""),	
					RTPOINT,pnt2,RTPOINT,pnt1, RTSTR,_T("n"),RTNONE);	
	}
	else
	{
		ads_polar(pt1,(angv+PI),30,j1);
		ads_polar(j1,angh,30.0,j2);
		ads_polar(pt2,angv,30.0,j3);
		ads_polar(j3,angh,80.0,j3);
		ads_polar(j3,(angv+PI),30.0,d6);
		ads_point_set(j3, d5);
		ads_polar(d5,angh,70.0,d4);
		ads_polar(j2,angv,20.0,d1);
		ads_polar(d1,(angv+PI),30.0,d2);
		ads_polar(d2,angh,30.0,d3);
		ads_command(RTSTR,_T("pline"),RTPOINT,pt2,RTSTR,_T("W"),RTSTR,_T("0.0"),	
					RTSTR,_T(""),RTPOINT,j3,RTSTR,_T(""),RTNONE);	
		ads_ssget(_T("L"),NULL,NULL,NULL,jss);	
		ads_command(RTSTR,_T("pline"),RTPOINT,pt1,RTPOINT,j1,RTPOINT,j2,	
					RTSTR,_T(""),RTNONE);	
		ads_entlast(temp_ename);
		ads_ssadd(temp_ename,jss,jss);

		ads_command(RTSTR,_T("pline"),RTPOINT,d1,RTSTR,_T("W"),RTSTR,_T("5.0"),	
					RTSTR,_T(""),RTPOINT,d2,RTPOINT,d3,RTPOINT,d4,RTPOINT,d5,	
					RTPOINT,d6,RTSTR,_T(""),RTNONE);	
		ads_entlast(temp_ename);
		ads_ssadd(temp_ename,jss,jss);

		ads_command(RTSTR,_T("mirror"),RTPICKS,jss,RTSTR,_T(""),RTPOINT,pnt2,RTPOINT,pnt1,	
					RTSTR,_T("n"),RTNONE);	
	}//FRAME DRAW END

	//ELEVATOR DRAW START
	//
	dst = 103;
	ads_polar(pnt2,angv,dst,TempPolarResult);
	ads_polar(TempPolarResult,(angh+PI),(hsz/2),stp1);   
	ads_polar(stp1,angh,hsz,stp2);
	ads_polar(stp2,angv,vsz,stp3);
	ads_polar(stp3,(angh+PI),hsz,stp4);
	ads_command(RTSTR,_T("pline"),RTPOINT,stp1,RTSTR,_T("W"),RTSTR,_T("0.0"),	
				RTSTR,_T(""),RTPOINT,stp2,RTPOINT,stp3,RTPOINT,stp4,	
				RTSTR,_T("C"),RTNONE);	

	//ENTRANCE DRAW START
	//
	dsz = 1020; d_wid = 40; d_d = 44;
	ads_polar(pnt2,angv,40,TempPolarResult);
	ads_polar(TempPolarResult,(angh+PI),(dsz/2),bp1);
	ads_polar(bp1,angh,dsz,bp2);
	ads_polar(bp2,angv,d_wid,bp3);
	ads_polar(bp3,(angh+PI),dsz,bp4);
	ads_command(RTSTR,_T("pline"),RTPOINT,bp1,RTPOINT,bp2,	
				RTPOINT,bp3,RTPOINT,bp4,RTSTR,_T("C"),RTNONE);	
	ads_entlast(bpss);

	//STANDARD TYPE DRAW START
	//
	if (Data[0] == 0) 
	{
		pend_dst = dst+vsz+80;
		pend_len = 1000; pend_wid = 150;
		ads_polar(pnt2,angv,pend_dst,TempPolarResult);
		ads_polar(TempPolarResult,(angh+PI),(pend_len/2),pend_p1);
		ads_polar(pend_p1,angh,pend_len,pend_p2);
		ads_polar(pend_p2,angv,pend_wid,pend_p3);
		ads_polar(pend_p3,(angh+PI),pend_len,pend_p4);
		ads_command(RTSTR,_T("pline"),RTPOINT,pend_p1,RTPOINT,pend_p2,	
					RTPOINT,pend_p3,RTPOINT,pend_p4,RTSTR,_T("C"),RTNONE);	
		ads_polar(pend_p1,angv,(pend_wid/2),TempPolarResult);
		ads_polar(TempPolarResult,(angh+PI),200.0,l1);
		ads_polar(l1,angh,(pend_len+400),l2);
		ads_command(RTSTR,_T("line"),RTPOINT,l1,RTPOINT,l2,RTSTR,_T(""),RTNONE);	
	}

	//TRUNK TYPE DRAW START
	else 
	{
		t_wid = Data[8]; //Width
		t_dep = Data[9]; //Depth
		ads_polar(stp3,(ads_angle(stp3,stp4)),(ads_distance(stp3,stp4)/2),mp);
		ads_polar(mp,(ads_angle(stp3,stp4)),(t_wid/2),tp1);
		ads_polar(tp1,angv,t_dep,tp2);
		ads_polar(tp2,angh,t_wid,tp3);
		ads_polar(tp1,angh,t_wid,tp4);
		ads_command(RTSTR,_T("pline"),RTPOINT,tp1,RTPOINT,tp2,	
					RTPOINT,tp3,RTPOINT,tp4,RTSTR,_T(""),RTNONE);	
	}

   
	ads_command(RTSTR,_T("line"),RTPOINT,stp1,RTPOINT,stp3,RTSTR,_T(""),	
				RTSTR,_T("line"),RTPOINT,stp2,RTPOINT,stp4,RTSTR,_T(""),	
				RTNONE);
	ads_inters(stp1,stp3,stp2,stp4,1,ResultInt);
	ads_polar(ResultInt,angh,((hsz/2) + 200.0) , TempPolarResult);
	ads_command(RTSTR,_T("line"),RTPOINT,ResultInt,RTPOINT,TempPolarResult,	
				RTSTR,_T(""),RTNONE);	
	ads_ssget(_T("L"),NULL,NULL,NULL,css);	
	ads_command(RTSTR,_T("mirror"),RTPICKS,css,RTSTR,_T(""),RTPOINT,pnt1,RTPOINT,pnt2,	
				RTSTR,_T("n"),RTNONE);	
	ads_polar(ResultInt,(angv+PI),((vsz/2) +200.0),sp);
   
	if(Data[0] == 0) cdist = vsz + 630.0;
	else 
	{
		TrunkDefFloat = Data[9]; //Depth
		cdist = vsz + 400.0 + TrunkDefFloat;
	}
	ads_polar(sp,angv,cdist,TempPolarResult);
	ads_command(RTSTR,_T("line"),RTPOINT,sp,RTPOINT,TempPolarResult,RTSTR,_T(""),RTNONE);	

	if(Data[2] == 1)
	{
		i_hsz = hsz-60; i_vsz = vsz - 230; i_dst = dst + 200;
		h_f = 60; v_f = 120; dsz_f = 920;
		hsz_i = (i_hsz - dsz_f)/2;
		ads_polar(pnt2,angv,i_dst,TempPolarResult);
		ads_polar(TempPolarResult,(angh+PI),(h_f+(dsz_f/2)),ip1);
		ads_polar(ip1,(angv+PI),v_f,ip2);
		ads_polar(ip2,angh,h_f,ip3);
		ads_polar(ip3,angv,v_f,ip4);
		ads_polar(ip4,(angh+PI),hsz_i,ip5);
		ads_polar(ip5,angv,i_vsz,ip6);
		ads_polar(ip6,angh,i_hsz,ip7);
		ads_polar(ip7,(angv+PI),i_vsz,ip8);
		ads_polar(ip8,(angh+PI),hsz_i,ip9);
		ads_polar(ip9,(angv+PI),v_f,ip10);
		ads_polar(ip10,angh,h_f,ip11);
		ads_polar(ip11,angv,v_f,ip12);

		ads_command(RTSTR,_T("pline"),RTPOINT,ip1,RTPOINT,ip2,RTPOINT,ip3,RTPOINT,ip4,	
					RTPOINT,ip5,RTPOINT,ip6,RTPOINT,ip7,RTPOINT,ip8,RTPOINT,ip9,
					RTPOINT,ip10,RTPOINT,ip11,RTPOINT,ip12,RTSTR,_T(""),RTNONE);	
		autoscale_xdata(_T("ASC_ELEV"));	

		ads_command(RTSTR,_T("mirror"),RTENAME,bpss,RTSTR,_T(""),RTPOINT,stp1,RTPOINT,	
					stp2,RTSTR,_T("n"),RTNONE);	
		autoscale_xdata(_T("ASC_ELEV"));	

		//STANDARD TYPE DETAIL DRAW
		if(Data[0] == 0) 
		{
			ads_polar(pend_p1,angv,((pend_wid - 50)/2),fp);
			ads_polar(fp,(angh+PI),25,pb1);
			ads_polar(pb1,angh,50,pb2);
			ads_polar(pb2,angv,50,pb3);
			ads_polar(pb3,(angh+PI),50,pb4);
			ads_command(RTSTR,_T("pline"),RTPOINT,pb1,RTPOINT,pb2,RTPOINT,pb3,	
						RTPOINT,pb4,RTSTR,_T("C"),RTNONE);	

			autoscale_xdata(_T("ASC_ELEV"));	
			ads_command(RTSTR,_T("mirror"),RTSTR,_T("L"),RTSTR,_T(""),RTPOINT, pnt2,	
						RTPOINT,pnt1,RTSTR,_T(""),RTNONE);	
			ads_polar(fp,(angh+PI),50,pb5);
			ads_polar(pb5,angv,50,pb6);
			ads_command(RTSTR,_T("line"),RTPOINT,pb5,RTPOINT,pb6,RTSTR,_T(""),RTNONE);	

			autoscale_xdata(_T("ASC_ELEV"));	

			ads_command(RTSTR,_T("mirror"),RTSTR,_T("L"),RTSTR,_T(""),RTPOINT,pnt2,	
						RTPOINT,pnt1,RTSTR,_T(""),RTNONE);	
		}//STANDARD TYPE DETAIL DRAW
      
		//TRUNK TYPE DETAIL DRAW START
		else
		{
			ads_polar(mp,ads_angle(tp2,tp1),(t_dep/2),op);
			ads_command(RTSTR,_T("offset"),RTSTR,_T("25"),RTPOINT,tp2,	
						RTPOINT,mp,RTSTR,_T(""),RTNONE);	

			autoscale_xdata(_T("ASC_ELEV"));	

		}//TRUNK TYPE DETAIL DRAW END
		ads_polar(pnt2,angv,((dst+(vsz/2))-50),TempPolarResult);
		ads_polar(TempPolarResult,(angh+PI),((hsz/2) + 155),r_p1);
		ads_polar(r_p1,angv,100,r_p2);
		ads_command(RTSTR,_T("line"),RTPOINT,r_p1,RTPOINT,r_p2,RTSTR,_T(""),RTNONE);	

		autoscale_xdata(_T("ASC_ELEV"));	

		ads_ssget(_T("L"),NULL,NULL,NULL,vss);	
		ads_polar(r_p1,angh,100,r_p3);
		ads_polar(r_p3,angv,100,r_p4);
		ads_command(RTSTR,_T("line"),RTPOINT,r_p3,RTPOINT,r_p4,RTSTR,_T(""),RTNONE);	

		autoscale_xdata(_T("ASC_ELEV"));	
		ads_entlast(temp_ename);
		ads_ssadd(temp_ename,vss,vss);
		ads_command(RTSTR,_T("mirror"),RTPICKS,vss,RTSTR,_T(""),RTPOINT,pnt2,	
					RTPOINT,pnt1,RTSTR,_T(""),RTNONE);	
	}//END DETAIL DRAW

	ads_ssfree(jss);
	ads_ssfree(temp_ename);
	ads_ssfree(bpss);
	ads_ssfree(css);
	ads_ssfree(vss);
}