#include "StdAfx.h"
/*----- Header file define -----*/
//#include "header.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "aced.h"
//#include "adslib.h"
//#include "adsdlg.h"
//#include "common.h"
//#include "CVar.h" // added by lado - blocked for IndeRelease
//#include "CpMacro.h" // added by lado


//#include "82.h"
#include "wnt.h"
#include "WallModifyCFG.h"
                                       

extern CWallModifyCFG* m_pWallModifyCFG;

// KYS CAD Laboratory New Source
/*----------------------------------------------------------------------------*/
void
WallCornerTrimProc(void)
{
	if (m_pWallModifyCFG == NULL) {
		if (!InitWallModifyCFG())
			return;
	}

	// Wall modify method
	WM_Type = m_pWallModifyCFG->getMethod();

	// Cap distance
	WM_CapDist = (ads_real)m_pWallModifyCFG->getTrimWidth();

	// Different wall
	WM_diff = (int)m_pWallModifyCFG->getDiffWall();

	// Wall trim type
	wnt_Type = m_pWallModifyCFG->getTrimType();

	WNT();
}

void WNT(void)
{
	int ret;
	long collen1,finlen1,wallen1,collen2,finlen2,wallen2;
	ads_point bpt,bpt1,bpt2;
//	ads_name ssname; // blocked by lado
	struct resbuf *filter = NULL;

	set_var_int(_T("cmdecho"), 0); 
	set_var_int(_T("osmode"), 0); 
	set_var_int(_T("blipmode"), 0); 
	
	if(_tcscmp(fin_layer,_T("\0")) == 0)   
		//strcpy(fin_layer,setlayer("C12"));
		setlayer(_T("C12"), fin_layer); // modified by lado       
	if(_tcscmp(wall_layer,_T("\0")) == 0)  
		//strcpy(wall_layer,setlayer("C02"));
		setlayer(_T("C02"), wall_layer); // modified by lado    
	if(_tcscmp(free_layer,_T("\0")) == 0)  
		//strcpy(free_layer,setlayer("C05"));
		setlayer(_T("C05"), free_layer); // modified by lado    

	int nLoop = TRUE;
	while(nLoop)
	{
		//ret = ads_getpoint(NULL,"\n>> First Corner [1.P] :", WM_pt1);
		ret = GetPoint(NULL,_T("\n시작점: "), WM_pt1);  
		switch(ret) {
		case RTERROR:
		case RTCAN:
		case RTNONE:
			return;
		case RTNORM:
			//_MSGTable(575);
			//ads_printf(MsgBUF/*" >> Other Corner [2.P] :"*/);
			if(GetCorner(WM_pt1, _T("다음점: "), WM_pt2) != RTNORM)  
				continue;

		/*	collen1 = 0;
			filter = ads_buildlist(-4, "<or",
							8, fin_layer,
							8, wall_layer,
							8, free_layer,
							-4, "or>",
							NULL);
			if (filter) {
				ads_ssget("W", WM_pt1, WM_pt2, filter, ssname);
				ads_relrb(filter);
			} else ads_ssget("W", WM_pt1, WM_pt2, NULL, ssname);
			ads_sslength(ssname, &collen1);
			if (collen1 > 0) 
				ads_command(RTSTR, "erase", RTPICKS, ssname, RTSTR, "", 0);
			ads_ssfree(ssname);*/ // 왜 지우는지 몰라서 일단 막아본다.. - by lado

			ads_point_set(WM_pt1, bpt);
			bpt1[X]=WM_pt1[X]; bpt1[Y]=WM_pt2[Y];
			bpt2[X]=WM_pt2[X]; bpt2[Y]=WM_pt1[Y];

			WNT_GetColEntity1(bpt,bpt1,&collen1);
			WNT_GetFinEntity1(bpt,bpt1,&finlen1);
			WNT_GetWalEntity1(bpt,bpt1,&wallen1);
			WNT_GetColEntity2(bpt,bpt2,&collen2);
			WNT_GetFinEntity2(bpt,bpt2,&finlen2);
			WNT_GetWalEntity2(bpt,bpt2,&wallen2);

			if ((collen1 + finlen1 + wallen1 + collen2 + finlen2 + wallen2) == 0) {
				ads_printf(_T("\n<*WARNING*> 선택된 개체가 하나도 없습니다."));  
				continue;
			}
			// begin-lado
			else if ((collen1 + finlen1 + wallen1) == 0 ||
				(collen2 + finlen2 + wallen2) == 0) {
				ads_printf(_T("\n<*INFO*> 벽체선에 걸치도록 다시 선택하시기 바랍니다.."));  
				continue;
			}
			// end-lado
			
			switch(WM_diff)		// type이 다른 wall인지 
			{				
			case 0:
				WNT_NoDifferent(bpt,bpt1,bpt2,collen1,finlen1,wallen1,collen2,finlen2,wallen2);
				break;
			case 1:
				WNT_Different(bpt,bpt1,bpt2,collen1,finlen1,wallen1,collen2,finlen2,wallen2);
				break;
			}
			break;
		}
	}	
}

/*----------------------------------------------------------------------------*/
void WNT_GetColEntity1(ads_point bpt1,ads_point bpt2,long *len)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0); 

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10); 
	//sprintf(rb2.resval.rstring,"%s",setlayer("C02"));
	setlayer(_T("C02"), rb2.resval.rstring); // modified by lado   
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10); 
	_stprintf(rb1.resval.rstring,_T("LINE")); 
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*len=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WntCol1[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WntCol1[i].ipt);

		WntCol1[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WntCol1[j].dist > WntCol1[j+1].dist){
					ads_name_set(WntCol1[j].ename,tname);
					ads_point_set(WntCol1[j].ipt,tipt);
					tdist=WntCol1[j].dist;

					ads_name_set(WntCol1[j+1].ename,WntCol1[j].ename);
					ads_point_set(WntCol1[j+1].ipt,WntCol1[j].ipt);
					WntCol1[j].dist=WntCol1[j+1].dist;

					ads_name_set(tname,WntCol1[j+1].ename);
					ads_point_set(tipt,WntCol1[j+1].ipt);
					WntCol1[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
void WNT_GetColEntity2(ads_point bpt1,ads_point bpt2,long *len)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0);  

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10); 
	//sprintf(rb2.resval.rstring,"%s",setlayer("C02"));
	setlayer(_T("C02"), rb2.resval.rstring); // modified by lado   
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10);  
	_stprintf(rb1.resval.rstring,_T("LINE"));  
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*len=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WntCol2[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WntCol2[i].ipt);

		WntCol2[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WntCol2[j].dist > WntCol2[j+1].dist){
					ads_name_set(WntCol2[j].ename,tname);
					ads_point_set(WntCol2[j].ipt,tipt);
					tdist=WntCol2[j].dist;

					ads_name_set(WntCol2[j+1].ename,WntCol2[j].ename);
					ads_point_set(WntCol2[j+1].ipt,WntCol2[j].ipt);
					WntCol2[j].dist=WntCol2[j+1].dist;

					ads_name_set(tname,WntCol2[j+1].ename);
					ads_point_set(tipt,WntCol2[j+1].ipt);
					WntCol2[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
void WNT_GetFinEntity1(ads_point bpt1,ads_point bpt2,long *len)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0); 

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10);  
	//sprintf(rb2.resval.rstring,"%s",setlayer("C12"));
	setlayer(_T("C12"), rb2.resval.rstring); // modified by lado  
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10);  
	_stprintf(rb1.resval.rstring,_T("LINE"));  
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*len=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WntFin1[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WntFin1[i].ipt);

		WntFin1[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WntFin1[j].dist > WntFin1[j+1].dist){
					ads_name_set(WntFin1[j].ename,tname);
					ads_point_set(WntFin1[j].ipt,tipt);
					tdist=WntFin1[j].dist;

					ads_name_set(WntFin1[j+1].ename,WntFin1[j].ename);
					ads_point_set(WntFin1[j+1].ipt,WntFin1[j].ipt);
					WntFin1[j].dist=WntFin1[j+1].dist;

					ads_name_set(tname,WntFin1[j+1].ename);
					ads_point_set(tipt,WntFin1[j+1].ipt);
					WntFin1[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
void WNT_GetFinEntity2(ads_point bpt1,ads_point bpt2,long *len)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0);  

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10);  
	//sprintf(rb2.resval.rstring,"%s",setlayer("C12"));
	setlayer(_T("C12"), rb2.resval.rstring); // modified by lado   
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10);  
	_stprintf(rb1.resval.rstring,_T("LINE"));  
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*len=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WntFin2[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WntFin2[i].ipt);

		WntFin2[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WntFin2[j].dist > WntFin2[j+1].dist){
					ads_name_set(WntFin2[j].ename,tname);
					ads_point_set(WntFin2[j].ipt,tipt);
					tdist=WntFin2[j].dist;

					ads_name_set(WntFin2[j+1].ename,WntFin2[j].ename);
					ads_point_set(WntFin2[j+1].ipt,WntFin2[j].ipt);
					WntFin2[j].dist=WntFin2[j+1].dist;

					ads_name_set(tname,WntFin2[j+1].ename);
					ads_point_set(tipt,WntFin2[j+1].ipt);
					WntFin2[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
void WNT_GetWalEntity1(ads_point bpt1,ads_point bpt2, long *len)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0);  

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10);  
	//sprintf(rb2.resval.rstring,"%s",setlayer("C05"));
	setlayer(_T("C05"), rb2.resval.rstring); // modified by lado   
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10); 
	_stprintf(rb1.resval.rstring,_T("LINE")); 
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*len=sslen;

	for(i=0L;i<sslen;i++)
	{
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WntWal1[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint, tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint, tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WntWal1[i].ipt);

		WntWal1[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WntWal1[j].dist > WntWal1[j+1].dist){
					ads_name_set(WntWal1[j].ename,tname);
					ads_point_set(WntWal1[j].ipt,tipt);
					tdist=WntWal1[j].dist;

					ads_name_set(WntWal1[j+1].ename,WntWal1[j].ename);
					ads_point_set(WntWal1[j+1].ipt,WntWal1[j].ipt);
					WntWal1[j].dist=WntWal1[j+1].dist;

					ads_name_set(tname,WntWal1[j+1].ename);
					ads_point_set(tipt,WntWal1[j+1].ipt);
					WntWal1[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
void WNT_GetWalEntity2(ads_point bpt1,ads_point bpt2,long *len)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0);  

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10);  
	//sprintf(rb2.resval.rstring,"%s",setlayer("C05"));
	setlayer(_T("C05"), rb2.resval.rstring); // modified by lado   
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10);  
	_stprintf(rb1.resval.rstring,_T("LINE"));  
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*len=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WntWal2[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WntWal2[i].ipt);

		WntWal2[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WntWal2[j].dist > WntWal2[j+1].dist){
					ads_name_set(WntWal2[j].ename,tname);
					ads_point_set(WntWal2[j].ipt,tipt);
					tdist=WntWal2[j].dist;

					ads_name_set(WntWal2[j+1].ename,WntWal2[j].ename);
					ads_point_set(WntWal2[j+1].ipt,WntWal2[j].ipt);
					WntWal2[j].dist=WntWal2[j+1].dist;

					ads_name_set(tname,WntWal2[j+1].ename);
					ads_point_set(tipt,WntWal2[j+1].ipt);
					WntWal2[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
void WNT_NoDifferent(ads_point bpt,ads_point bpt1,ads_point bpt2,
					 long collen1,long finlen1,long wallen1,long collen2,long finlen2,long wallen2)
{	
	if (collen1 > 0) { // added by lado
		WNT_ColEntModify1(bpt,bpt1,bpt2,WntCol1[0].ename,WntCol2[0].ename);
		WNT_ColEntModify1(bpt,bpt1,bpt2,WntCol1[1].ename,WntCol2[1].ename);
		WNT_ColEntModify1(bpt,bpt1,bpt2,WntCol1[2].ename,WntCol2[2].ename);		//-- by iknow... 2003.09.19 --//
		WNT_ColEntModify1(bpt,bpt1,bpt2,WntCol1[3].ename,WntCol2[3].ename);		//-- by iknow... 2003.09.19 --//
	}
	WNT_FinEntModify(bpt,bpt1,bpt2,finlen1,finlen2);
	WNT_WalEntModify1(bpt,bpt1,bpt2,wallen1,wallen2);
}

/*----------------------------------------------------------------------------*/
void WNT_ColEntModify1(ads_point bpt,ads_point bpt1,ads_point bpt2,ads_name ename1,ads_name ename2)
{
	ads_point ipt;
	ads_point spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(ename1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);

	if(ComInsidePoly(pd,spt1)){
		ads_point_set(ipt,sp1->resval.rpoint); ads_entmod(ebuf1);
	}
	else{
		ads_point_set(ipt,ep1->resval.rpoint); ads_entmod(ebuf1);
	}

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt,ep2->resval.rpoint); ads_entmod(ebuf2);
	}

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_FinEntModify(ads_point bpt,ads_point bpt1,ads_point bpt2,long finlen1,long finlen2)
{
	ads_name ename1,ename2;

	switch(finlen1){
	// Single-None || Double-None
	case 0:
		switch(finlen2){		
		// Single-Outside || Single-Inside || Double-Outside || Double-Inside
		case 1:
			ads_name_set(WntFin2[0].ename,ename1);
			if(WntCol2[0].dist<WntFin2[0].dist)
				ads_name_set(WntCol1[1].ename,ename2);
			else
				ads_name_set(WntCol1[0].ename,ename2);			
			WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			break;
		// Single-Both || Double-Both
		case 2:
			ads_name_set(WntFin2[0].ename,ename1);
			ads_name_set(WntCol1[0].ename,ename2);
			WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);

			ads_name_set(WntFin2[1].ename,ename1);
			ads_name_set(WntCol1[1].ename,ename2);
			WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			break;
		}
		break;
	// Single-Outside || Single-Inside || Double-Outside || Double-Inside
	case 1:
		switch(finlen2){
		// Single-None || Double-None
		case 0:
			ads_name_set(WntFin1[0].ename,ename1);
			if(WntCol1[0].dist<WntFin1[0].dist)
				ads_name_set(WntCol2[1].ename,ename2);
			else
				ads_name_set(WntCol2[0].ename,ename2);
			WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			break;
		// Single-Outside || Single-Inside || Double-Outside || Double-Inside
		case 1:
			if(WntCol1[0].dist<WntFin1[0].dist && WntCol2[0].dist<WntFin2[0].dist){
				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntFin2[0].ename,ename2);
				WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);
			}			
			else if(WntCol1[0].dist<WntFin1[0].dist&& WntCol2[0].dist>WntFin2[0].dist){
				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntCol2[1].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);

				ads_name_set(WntFin2[0].ename,ename1);
				ads_name_set(WntCol1[0].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			}
			else if(WntCol1[0].dist>WntFin1[0].dist&& WntCol2[0].dist<WntFin2[0].dist){
				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntCol2[0].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);

				ads_name_set(WntFin2[0].ename,ename1);
				ads_name_set(WntCol1[1].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			}
			else if(WntCol1[0].dist>WntFin1[0].dist && WntCol2[0].dist>WntFin2[0].dist){
				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntFin2[0].ename,ename2);
				WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);
			}
			break;
		// Single-Both || Double-Both
		case 2:
			if(WntCol1[0].dist<WntFin1[0].dist){
				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntFin2[1].ename,ename2);
				WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);

				ads_name_set(WntFin2[0].ename,ename1);
				ads_name_set(WntCol1[0].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			}
			else{
				ads_name_set(WntFin2[1].ename,ename1);
				ads_name_set(WntCol1[1].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);

				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntFin2[0].ename,ename2);
				WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);
			}
			break;
		}
		break;
	// Single-Both || Double-Both
	case 2:
		switch(finlen2){
		// Single-None || Double-None
		case 0:
			ads_name_set(WntFin1[0].ename,ename1);
			ads_name_set(WntCol2[0].ename,ename2);
			WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);

			ads_name_set(WntFin1[1].ename,ename1);
			ads_name_set(WntCol2[1].ename,ename2);
			WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			break;
		// Single-Outside || Single-Inside || Double-Outside || Double-Inside
		case 1:
			if(WntCol2[0].dist<WntFin2[0].dist){
				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntCol2[0].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);

				ads_name_set(WntFin1[1].ename,ename1);
				ads_name_set(WntFin2[0].ename,ename2);
				WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);
			}
			else{
				ads_name_set(WntFin1[0].ename,ename1);
				ads_name_set(WntFin2[0].ename,ename2);
				WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);

				ads_name_set(WntFin1[1].ename,ename1);
				ads_name_set(WntCol2[1].ename,ename2);
				WNT_FinEntModifySub1(bpt,bpt1,bpt2,ename1,ename2);
			}
			break;
		// Single-Both || Double-Both
		case 2:		
			ads_name_set(WntFin1[0].ename,ename1);
			ads_name_set(WntFin2[0].ename,ename2);
			WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);
			
			ads_name_set(WntFin1[1].ename,ename1);
			ads_name_set(WntFin2[1].ename,ename2);
			WNT_FinEntModifySub2(bpt,bpt1,bpt2,ename1,ename2);
			break;
		}
		break;
	}
}

/*----------------------------------------------------------------------------*/
void WNT_FinEntModifySub1(ads_point bpt,ads_point bpt1,ads_point bpt2,ads_name ename1,ads_name ename2)
{
	ads_point ipt,spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(ename1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);
	
	if(ComInsidePoly(pd,spt1)){
		ads_point_set(ipt,sp1->resval.rpoint); ads_entmod(ebuf1);
	}
	else{
		ads_point_set(ipt,ep1->resval.rpoint); ads_entmod(ebuf1);
	}
	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_FinEntModifySub2(ads_point bpt,ads_point bpt1,ads_point bpt2,ads_name ename1,ads_name ename2)
{
	ads_point ipt,spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; 
	pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(ename1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);
	
	if(ComInsidePoly(pd,spt1)){
		ads_point_set(ipt,sp1->resval.rpoint); ads_entmod(ebuf1);
	}
	else{
		ads_point_set(ipt,ep1->resval.rpoint); ads_entmod(ebuf1);
	}
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt,ep2->resval.rpoint); ads_entmod(ebuf2);
	}
	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModify1(ads_point bpt,ads_point bpt1,ads_point bpt2,long wallen1,long wallen2)
{
	switch(wallen1)
	{
	// Single-None || Single-Outside || Single-Inside || Single-Both
	case 0:
		switch(wallen2){
		// Double-None || Double-Outside || Double-Inside || Double-Both
		case 2:
			switch(wnt_Type){
			case 1:
				WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[1].ename,WntCol1[1].ename);	
				break;
			case 2:
				WNT_WalEntModifySub2(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename);			
				break;
			case 3:
				WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[1].ename);			
				break;
			case 4:
				WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[1].ename);			
				break;
			}
			break;
		}
		break;
	// Double-None || Double-Outside || Double-Inside || Double-Both
	case 2:
		switch(wallen2)
		{
		// Single-None || Single-Outside || Single-Inside || Single-Both
		case 0:
			switch(wnt_Type)
			{
			case 1:
				WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[1].ename,WntCol2[1].ename);
				break;
			case 2:
				WNT_WalEntModifySub2(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename);
				break;
			case 3:
				WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[1].ename);
				break;
			case 4:
				WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[1].ename);
				break;
			}
			break;
		// Double-None || Double-Outside || Double-Inside || Double-Both
		case 2:		// 여기
			switch(wnt_Type)
			{
			case 1:
				WNT_WalEntModifySub1(bpt,bpt1,bpt2, WntWal1[0].ename, WntWal1[1].ename, WntWal2[0].ename, WntWal2[1].ename);
				WNT_WalEntModifySub1(bpt,bpt1,bpt2, WntWal2[0].ename, WntWal2[1].ename, WntWal1[0].ename, WntWal1[1].ename);
				break;
			case 2:
				WNT_WalEntModifySub2(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename);				
				WNT_WalEntModifySub2(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename);				
				break;
			case 3:
				WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntWal2[1].ename);
				WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntWal1[1].ename);
				break;
			case 4:
				WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntWal2[0].ename);
				WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntWal1[0].ename);
				break;
			}
			break;
		}
		break;
//-- by iknow... 2003.09.18 --//
//	모든 벽체구성의 경우가능하면 좋겠지만, 현재 구조가 벽체선이 최대 4개인것을 가정으로 구성되어 있다.
//	4개의 범위안에서는 실행되도록 한다.
	default :
		WNT_WalEntModifySub1(bpt,bpt1,bpt2, WntWal1[0].ename, WntWal1[1].ename, WntWal2[0].ename, WntWal2[1].ename);
		WNT_WalEntModifySub1(bpt,bpt1,bpt2, WntWal2[0].ename, WntWal2[1].ename, WntWal1[0].ename, WntWal1[1].ename);
		WNT_WalEntModifySub1(bpt,bpt1,bpt2, WntWal1[2].ename, WntWal1[3].ename, WntWal2[2].ename, WntWal2[3].ename);
		WNT_WalEntModifySub1(bpt,bpt1,bpt2, WntWal2[2].ename, WntWal2[3].ename, WntWal1[2].ename, WntWal1[3].ename);		
	}
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub1(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt,spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt,ep2->resval.rpoint); ads_entmod(ebuf2);
	}

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt,ep2->resval.rpoint); ads_entmod(ebuf2);
	}

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub2(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name ename)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(ename);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);
	}
	
	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);
	}

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub3(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2,tpt1,tpt2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ads_point_set(spt1,tpt1); ads_point_set(ept1,tpt2);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);		
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);		
	}

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);

	if(ComInsidePoly(pd,spt2)){		
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);		
	}
	ads_inters(tpt1,tpt2,spt2,ept2,0,ipt2);

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub4(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2,tpt1,tpt2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ads_point_set(spt1,tpt1); ads_point_set(ept1,tpt2);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);				
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);				
	}	

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);
	}
	ads_inters(tpt1,tpt2,spt2,ept2,0,ipt2);

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub5(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name ename)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(ename);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	ads_polar(ipt1,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,ipt1);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);
	}
	
	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);

	ads_polar(ipt2,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,ipt2);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);
	}

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub6(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2,tpt1,tpt2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ads_point_set(spt1,tpt1); ads_point_set(ept1,tpt2);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	ads_polar(ipt1,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,ipt1);
	ads_polar(tpt1,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,tpt1);
	ads_polar(tpt2,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,tpt2);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);		
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);		
	}

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);

	if(ComInsidePoly(pd,spt2)){		
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);		
	}
	ads_inters(tpt1,tpt2,spt2,ept2,0,ipt2);

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub7(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2,tpt1,tpt2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ads_point_set(spt1,tpt1); ads_point_set(ept1,tpt2);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	ads_polar(ipt1,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,ipt1);
	ads_polar(tpt1,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,tpt1);
	ads_polar(tpt2,ads_angle(bpt,bpt1)+DTR(180),(int)WM_CapDist,tpt2);

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);				
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);				
	}	

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);
	}
	ads_inters(tpt1,tpt2,spt2,ept2,0,ipt2);

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub8(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name ename)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(ename);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	ads_polar(ipt1,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,ipt1);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);
	}
	
	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);

	ads_polar(ipt2,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,ipt2);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);
	}

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub9(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2,tpt1,tpt2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ads_point_set(spt1,tpt1); ads_point_set(ept1,tpt2);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	ads_polar(ipt1,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,ipt1);
	ads_polar(tpt1,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,tpt1);
	ads_polar(tpt2,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,tpt2);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);		
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);		
	}

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);

	if(ComInsidePoly(pd,spt2)){		
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);		
	}
	ads_inters(tpt1,tpt2,spt2,ept2,0,ipt2);

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModifySub10(ads_point bpt,ads_point bpt1,ads_point bpt2,
						   ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt1,ipt2,spt1,ept1,spt2,ept2,tpt1,tpt2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ads_point_set(spt1,tpt1); ads_point_set(ept1,tpt2);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt1);

	ads_polar(ipt1,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,ipt1);
	ads_polar(tpt1,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,tpt1);
	ads_polar(tpt2,ads_angle(bpt,bpt2)+DTR(180),(int)WM_CapDist,tpt2);

	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt1,sp2->resval.rpoint); ads_entmod(ebuf2);				
	}
	else{
		ads_point_set(ipt1,ep2->resval.rpoint); ads_entmod(ebuf2);				
	}	

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt2);
	
	if(ComInsidePoly(pd,spt2)){
		ads_point_set(ipt2,sp2->resval.rpoint); ads_entmod(ebuf2);
	}
	else{
		ads_point_set(ipt2,ep2->resval.rpoint); ads_entmod(ebuf2);
	}
	ads_inters(tpt1,tpt2,spt2,ept2,0,ipt2);

	setlayer(_T("C05")); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,_T(""),RTNONE); 

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_Different(ads_point bpt,ads_point bpt1,ads_point bpt2,
				   long collen1,long finlen1,long wallen1,long collen2,long finlen2,long wallen2)
{
	ads_name ename;
	ads_point pt;

	//_MSGTable(932);
	//ads_printf(MsgBUF/*">> Pick unbreak wall :"*/);
	//if(ads_entsel(NULL,ename,pt)!=RTNORM)
	if(EntSel(_T("\n절단하지 않을 벽체 선택: "),ename,pt)!=RTNORM) 
		return;

	WNT_UnBreakSide=WNT_SideCheck(ename,finlen1,finlen2);
	switch(WNT_UnBreakSide){
	case FIRST_WALL:		
		WNT_ColEntModify2(bpt,bpt1,bpt2,WntCol1[0].ename,WntCol1[1].ename,WntCol2[0].ename,WntCol2[1].ename);		
		break;
	case SECOND_WALL:				
		WNT_ColEntModify2(bpt,bpt1,bpt2,WntCol2[0].ename,WntCol2[1].ename,WntCol1[0].ename,WntCol1[1].ename);		
		break;
	}

	WNT_FinEntModify(bpt,bpt1,bpt2,finlen1,finlen2);

	WNT_WalEntModify2(WNT_UnBreakSide,bpt,bpt1,bpt2,wallen1,wallen2);
}

/*----------------------------------------------------------------------------*/
short WNT_SideCheck(ads_name ename,long finlen1,long finlen2)
{
	short ret;
	struct resbuf *ebuf,*rb;

	ebuf=ads_entget(ename);
	rb=assoc(ebuf,8);
	if(_tcscmp(rb->resval.rstring,wall_layer)==0){  
		if(ads_name_equal(ename,WntCol1[0].ename) || ads_name_equal(ename,WntCol1[1].ename))
			ret=FIRST_WALL;
		else if(ads_name_equal(ename,WntCol2[0].ename) || ads_name_equal(ename,WntCol2[1].ename))
			ret=SECOND_WALL;
	}
	else if(_tcscmp(rb->resval.rstring,fin_layer)==0){  
		switch(finlen1){
		case 0:
			switch(finlen2){
			case 1:
				if(ads_name_equal(ename,WntFin2[0].ename))
					ret=SECOND_WALL;
				break;
			case 2:
				if(ads_name_equal(ename,WntFin2[0].ename) || ads_name_equal(ename,WntFin2[1].ename))
					ret=SECOND_WALL;
				break;
			}
			break;
		case 1:
			switch(finlen2){
			case 0:
				if(ads_name_equal(ename,WntFin1[0].ename))
					ret=FIRST_WALL;
				break;
			case 1:
				if(ads_name_equal(ename,WntFin1[0].ename))
					ret=FIRST_WALL;
				else if(ads_name_equal(ename,WntFin2[0].ename))
					ret=SECOND_WALL;
				break;
			case 2:
				if(ads_name_equal(ename,WntFin1[0].ename))
					ret=FIRST_WALL;
				else if(ads_name_equal(ename,WntFin2[0].ename) || ads_name_equal(ename,WntFin2[1].ename))
					ret=SECOND_WALL;
				break;
			}
			break;
		case 2:
			switch(finlen2){
			case 0:
				if(ads_name_equal(ename,WntFin1[0].ename) || ads_name_equal(ename,WntFin1[1].ename))
					ret=FIRST_WALL;
				break;
			case 1:
				if(ads_name_equal(ename,WntFin1[0].ename) || ads_name_equal(ename,WntFin1[1].ename))
					ret=FIRST_WALL;
				else if(ads_name_equal(ename,WntFin2[0].ename))
					ret=SECOND_WALL;
				break;
			case 2:
				if(ads_name_equal(ename,WntFin1[0].ename) || ads_name_equal(ename,WntFin1[1].ename))
					ret=FIRST_WALL;
				else if(ads_name_equal(ename,WntFin2[0].ename) || ads_name_equal(ename,WntFin2[1].ename))
					ret=SECOND_WALL;
				break;
			}
			break;
		}
	}
	else if(_tcscmp(rb->resval.rstring,free_layer)==0){  
		if(ads_name_equal(ename,WntWal1[0].ename) || ads_name_equal(ename,WntWal1[1].ename))
			ret=FIRST_WALL;
		else if(ads_name_equal(ename,WntWal2[0].ename) || ads_name_equal(ename,WntWal2[1].ename))
			ret=SECOND_WALL;
	}
	ads_relrb(ebuf);

	return ret;
}

/*----------------------------------------------------------------------------*/
void WNT_ColEntModify2(ads_point bpt,ads_point bpt1,ads_point bpt2,
					   ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2)
{
	ads_point ipt;
	ads_point spt1,ept1,spt2,ept2;
	struct resbuf *ebuf1,*ebuf2,*sp1,*ep1,*sp2,*ep2;
	PointData pd[4];

	ads_point_set(bpt,pd[0].pt);
	ads_point_set(bpt1,pd[1].pt);
	pd[2].pt[X]=bpt2[X]; pd[2].pt[Y]=bpt1[Y];
	ads_point_set(bpt2,pd[3].pt);

	ebuf1=ads_entget(ename1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);
	
	ebuf2=ads_entget(bname2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);

	if(ComInsidePoly(pd,spt1)){
		ads_point_set(ipt,sp1->resval.rpoint); ads_entmod(ebuf1);
	}
	else{
		ads_point_set(ipt,ep1->resval.rpoint); ads_entmod(ebuf1);
	}

	ebuf1=ads_entget(ename2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);	

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);


	if(ComInsidePoly(pd,spt1)){
		ads_point_set(ipt,sp1->resval.rpoint); ads_entmod(ebuf1);
	}
	else{
		ads_point_set(ipt,ep1->resval.rpoint); ads_entmod(ebuf1);
	}

	ebuf1=ads_entget(bname1);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename1);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);

	if(ComInsidePoly(pd,spt1)){
		ads_point_set(ipt,sp1->resval.rpoint); ads_entmod(ebuf1);
	}
	else{
		ads_point_set(ipt,ep1->resval.rpoint); ads_entmod(ebuf1);
	}

	ebuf1=ads_entget(bname2);
	if(ebuf1==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp1=assoc(ebuf1,10); ads_point_set(sp1->resval.rpoint,spt1);
	ep1=assoc(ebuf1,11); ads_point_set(ep1->resval.rpoint,ept1);

	ebuf2=ads_entget(ename2);
	if(ebuf2==NULL)		return;		//-- by iknow... 2003.09.18 --//

	sp2=assoc(ebuf2,10); ads_point_set(sp2->resval.rpoint,spt2);
	ep2=assoc(ebuf2,11); ads_point_set(ep2->resval.rpoint,ept2);

	ads_inters(spt1,ept1,spt2,ept2,0,ipt);

	if(ComInsidePoly(pd,spt1)){
		ads_point_set(ipt,sp1->resval.rpoint); ads_entmod(ebuf1);
	}
	else{
		ads_point_set(ipt,ep1->resval.rpoint); ads_entmod(ebuf1);
	}

	ads_relrb(ebuf1);
	ads_relrb(ebuf2);
}

/*----------------------------------------------------------------------------*/
void WNT_WalEntModify2(int side,ads_point bpt,ads_point bpt1,ads_point bpt2,long wallen1,long wallen2)
{
	switch(wallen1){
	// Single-None || Single-Outside || Single-Inside || Single-Both
	case 0:
		switch(wallen2){
		// Double-None || Double-Outside || Double-Inside || Double-Both
		case 2:
			switch(wnt_Type){
			case 1:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[0].ename);	
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[1].ename,WntCol1[1].ename);	
					break;
				}
				break;
			case 2:
				switch(side){
				case FIRST_WALL:				
					WNT_WalEntModifySub5(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename);
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub2(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename);			
					break;
				}
				break;
			case 3:
				switch(side){
				case FIRST_WALL:					
					WNT_WalEntModifySub6(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[0].ename);			
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[1].ename);			
					break;
				}
				break;
			case 4:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub7(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[0].ename);			
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[1].ename);			
					break;
				}
				break;
			}
			break;
		}
		break;
	// Double-None || Double-Outside || Double-Inside || Double-Both
	case 2:
		switch(wallen2){
		// Single-None || Single-Outside || Single-Inside || Single-Both
		case 0:
			switch(wnt_Type){
			case 1:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[1].ename,WntCol2[1].ename);
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[0].ename);
					break;
				}					
				break;
			case 2:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub2(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename);
					break;
				case SECOND_WALL:							
					WNT_WalEntModifySub8(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename);
					break;
				}
				break;
			case 3:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[1].ename);
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub9(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[0].ename);
					break;
				}
				break;
			case 4:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[1].ename);
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub10(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[0].ename);
					break;
				}
				break;
			}
			break;
		// Double-None || Double-Outside || Double-Inside || Double-Both
		case 2:
			switch(wnt_Type){
			case 1:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[1].ename,WntCol2[1].ename);
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[0].ename);
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[0].ename);
					WNT_WalEntModifySub1(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[1].ename,WntCol1[1].ename);
					break;
				}
				break;
			case 2:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub8(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[1].ename);				
					WNT_WalEntModifySub5(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename);				
					break;
				case SECOND_WALL:					
					WNT_WalEntModifySub8(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename);				
					WNT_WalEntModifySub5(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[1].ename);				
					break;
				}
				break;
			case 3:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[1].ename);
					WNT_WalEntModifySub6(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[0].ename);
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub9(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[0].ename);
					WNT_WalEntModifySub3(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[1].ename);
					break;
				}
				break;
			case 4:
				switch(side){
				case FIRST_WALL:
					WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[1].ename);
					WNT_WalEntModifySub7(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[0].ename);
					break;
				case SECOND_WALL:
					WNT_WalEntModifySub10(bpt,bpt1,bpt2,WntWal1[0].ename,WntWal1[1].ename,WntCol2[0].ename,WntCol2[0].ename);
					WNT_WalEntModifySub4(bpt,bpt1,bpt2,WntWal2[0].ename,WntWal2[1].ename,WntCol1[0].ename,WntCol1[1].ename);
					break;
				}
				break;
			}
			break;
		}
		break;
	}
}

/*----------------------------------------------------------------------------*/
short ComInsidePoly(PointData p[4],ads_point pt)
{
	short c=0;
	int i;//,j;

	double minX, minY, maxX, maxY;
	maxX = minX = p[0].pt[X];
	maxY = minY = p[0].pt[Y];
	for (i=1; i<4; i++) {
		if (minX > p[i].pt[X])
			minX = p[i].pt[X];
		if (maxX < p[i].pt[X])
			maxX = p[i].pt[X];
		if (minY > p[i].pt[Y])
			minY = p[i].pt[Y];
		if (maxY < p[i].pt[Y])
			maxY = p[i].pt[Y];
	}

	if (pt[X] > minX && pt[X] < maxX && pt[Y] > minY && pt[Y] < maxY) c = 1;
	/*for(i=0,j=3;i<4;j=i++){
		if((((p[i].pt[Y] <= pt[Y]) && (pt[Y] < p[j].pt[Y])) ||
			((p[j].pt[Y] <= pt[Y]) && (pt[Y] < p[i].pt[Y]))) &&
			(pt[X] < (p[j].pt[X]-p[i].pt[X]) * (pt[Y]-p[i].pt[Y]) / (p[j].pt[Y]-p[i].pt[Y]) + p[i].pt[X]))
			c = 1;
	}*/

	return c;
}
