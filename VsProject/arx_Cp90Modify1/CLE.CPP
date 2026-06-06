#include "stdafx.h"
///////////////////////////////////////////////////////////////////////////////////
//
//						CLE (Center Line Extend)
//								 Kim Y.T  96/12/30     fin.- K.E.J
///////////////////////////////////////////////////////////////////////////////////

#include "header.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "IsActiveCmd.h"


#include "cle.h"

extern "C"
void CenterLineExtend()
{
    ads_printf(_T("\n>> Center Line Extend"));  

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

	// data 선언
	struct resbuf lts,osm;	
	struct resbuf *etype,*etype1,*edgename,*extendname;	 //, *rb
	int bas,ext,i,j,count,rt;
	int kfc;
	TCHAR temp[80]; //,type  
	ads_real real1;
	ads_name edges,extend;  //,edgetext	  ,extendtext
	ads_point pt;
	ads_point spoint;	 //,ept	 dsp,dep,, rst1_pt, rst_pt  , ex_ep
	//struct resbuf *bases,*bases1;
	//struct resbuf *regs,*rege;
	//int check2;	//check1,,check3,check4,check5
	//long extendlen;	//edgelen, 
	//ads_real ex_ang; //baseangle, 

	cpads_init();
	


	// 변수 세팅
	i = 0;	j = 0;	count = 0; 
	set_var_int(_T("osmode"),0);  
	ads_getvar(_T("ltscale"),&lts);  
	ads_getvar(_T("osmode"),&osm);  


//-- by iknow... 2003.12.03 --//	CLE_EXT 가 0 일때도 값이 저장 될수 있도록 수정.
	if (CLE_EXT<0)
//	if (!CLE_EXT)
// 값이 없으면 300으로 채움
		CLE_EXT = lts.resval.rreal * 6.0;
		//CLE_EXT = lts.resval.rreal * 8.0;

	// 화면 프린트
	//sprintf(temp,"\n>> Extension length ");
	//sprintf(temp1,"<%.0f> : ",CLE_EXT);
	//strcat(temp,temp1);
	_stprintf(temp, _T("\n 연장 길이 <%.0f>: "),  CLE_EXT);  

	// User에게 값을 받음
	bas  = ads_getreal(temp,&real1);
	if(bas == RTCAN || bas == RTERROR)
	{
		ads_setvar(_T("osmode"),&osm);  
		cpads_reco();										   
		ads_retvoid();
		return;
	}
	if(bas == RTNORM)
		CLE_EXT = real1;
	else 
		real1 = CLE_EXT;

	// 받은 값이 음수이면 중단
	if(CLE_EXT < 0.0)
	{	
		//ads_printf("\n>> Incorrect input Error!!!");
		ads_printf(_T("\n<*ERROR*> 정확하게 입력하세요."));  
		ads_setvar(_T("osmode"),&osm);  
		cpads_reco();
		ads_retvoid();
		return;
	}

	AcDbObjectId baseId, targetId;

	while(1)
	{
		i = 0;
		j = 0;
		kfc = kTrue;
		
		if(count == 2)	
		{
			ads_setvar(_T("osmode"),&osm);  
			cpads_reco();
			ads_retvoid();
			return;
		}

		// 입력 base line
		set_var_int(_T("osmode"),512);	// 마우스 커서 모양 바꿈         

		//bas = ads_entsel("\nSelect base line......", edges, pt);  
		bas = EntSel(_T("\n기준선 선택: "), edges, pt);    
		if(bas == RTERROR || bas == RTCAN)
		{
			//ads_printf("\n>> Base line select failed...");
			ads_printf(_T("\n<*ERROR*> 정확하게 선택하세요."));  
			ads_setvar(_T("osmode"),&osm);  
			cpads_reco();
			ads_retvoid();
			return;
		}
		acdbGetObjectId(baseId, edges);
		if(bas == RTNORM)
		{
			edgename = ads_entget(edges);
			if(edgename == NULL)
			{
				ads_setvar(_T("osmode"),&osm);  
				cpads_reco();
				ads_retvoid();
				ads_relrb(edgename);
				return;
			}
			etype = assoc(edgename,0);				
			if(etype == NULL)
			{
				ads_setvar(_T("osmode"),&osm);  
				cpads_reco();
				ads_retvoid();
				ads_relrb(edgename);
				return;
			}
			// 선택된 것이 LINE이면
			if(_tcsicmp(etype->resval.rstring,_T("LINE")) == 0)  
			{
				ads_point spt1, ept1, spt2, ept2, ipt;
				etype = assoc(edgename, 10);
				ads_point_set(etype->resval.rpoint, spt1);
				etype = assoc(edgename, 11);
				ads_point_set(etype->resval.rpoint, ept1);
				ads_redraw(edges, 3);
				count = 0;
				//ads_sslength(edges,&extendlen);

			
				// extend line input, process
				while(1)
				{
					// 여러개의 선들을 선택할 수 있다
					set_var_int(_T("osmode"),512);  
					ext = EntSel(_T("\n연장하려는 선 선택: "), extend, spoint);    
					
					if(ext == RTERROR || ext == RTCAN)
					{
						ads_redraw(edges, 4);
						ads_setvar(_T("osmode"),&osm);  
						cpads_reco();
						ads_retvoid();
						ads_relrb(edgename);
						return;
					}
					acdbGetObjectId(targetId, extend);
					if (baseId == targetId) continue;
					ads_redraw(NULL, 1);
			 			
					// type 값을 얻음
					extendname = ads_entget(extend);	//extendtext
					if(extendname == NULL)
					{
						ads_redraw(edges, 4);
						ads_setvar(_T("osmode"),&osm);  
						cpads_reco();
						ads_retvoid();
						ads_relrb(edgename);
						return;
					}

					etype1 = assoc(extendname,0);
					if(etype1 == NULL)
					{
						//ads_printf("\n>> extended line's type get failed ...");
						ads_printf(_T("\n<*ERROR*> 선의 정보를 얻을 수 없습니다."));  
						ads_redraw(edges, 4);
						ads_setvar(_T("osmode"),&osm);  
						cpads_reco();
						ads_retvoid();
						ads_relrb(edgename);
						return;
					}


					// 선택된 것들이 LINE이면
					if(_tcsicmp(etype1->resval.rstring,_T("LINE")) == 0)  
					{
						etype1 = assoc(extendname, 10);
						ads_point_set(etype1->resval.rpoint, spt2);
						etype1 = assoc(extendname, 11);
						ads_point_set(etype1->resval.rpoint, ept2);
						if (ads_inters(spt1, ept1, spt2, ept2, 0, ipt) != RTNORM) {
							ads_printf(_T("\n<*WARNING*> 교점이 없습니다."));  
							ads_relrb(extendname);
							continue;
						}
						// 비교 검사후 알맞은 처리를 한다 (함수)
						//rt = CLE_line_process(rst_pt, rst1_pt, edgename, extendname);
						rt = CLE_line_process(spoint ,edgename, extendname);
						if(rt == 0)
						{
							//ads_printf("\n>> Extend modify failed ...");
							ads_printf(_T("\n<*ERROR*> 엔티티를 수정할 수 없습니다."));  
							ads_redraw(edges, 4);
							ads_setvar(_T("osmode"),&osm);  
							cpads_reco();
							ads_retvoid();
							return;
						}				  
						kfc = kFalse;
					}					
					ads_relrb(extendname);
				} // while end 
			} // check "LINE"	
			ads_relrb(edgename);
		} // base line loop
	}
}
//int CLE_line_process(ads_point sp ,ads_point ep, struct resbuf* edges, struct resbuf* extends)
int CLE_line_process(ads_point spoint, struct resbuf* edges, struct resbuf* extends)
{
	struct resbuf *regs,*rege;
	ads_point ex_sp, ex_ep, bs_sp, bs_ep, rst_pt, rst1_pt, tmp_pt, int_pt;//
	int rt;
	ads_real  ex_ang, bs_ang, dist1, dist2;  //, dist3, dist4 

	regs = assoc(edges,10);
	Cpoint(bs_sp, regs->resval.rpoint);						   
	rege = assoc(edges,11);
	Cpoint(bs_ep, rege->resval.rpoint);
	bs_ang = ads_angle(bs_sp, bs_ep);

	regs = assoc(extends,10);
	Cpoint(ex_sp, regs->resval.rpoint);						   
	rege = assoc(extends,11);
	Cpoint(ex_ep, rege->resval.rpoint);
	ex_ang = ads_angle(ex_sp, ex_ep);
	ads_polar(spoint, ex_ang+DTR(90), 10, rst_pt);
	ads_inters(ex_sp, ex_ep, spoint, rst_pt, 0, tmp_pt);
    Cpoint(spoint,tmp_pt);

	// base & extend line's inters
	ads_inters(bs_sp, bs_ep, ex_sp, ex_ep, 0, int_pt);
	ex_ang = ads_angle(spoint, int_pt);
	ads_polar(int_pt, ex_ang, CLE_EXT, rst_pt);	 
	ads_polar(rst_pt, bs_ang, 1000, rst1_pt);

	//--- dist1 = ads_distance(rst_pt, ex_sp);    //----- by HAN
	//--- dist2 = ads_distance(rst_pt, ex_ep);
	dist1 = ads_distance(int_pt, ex_sp);
	dist2 = ads_distance(spoint, ex_sp) + ads_distance(spoint, int_pt);

	if(dist2 - dist1 < 0.0001)      //----- by HAN
	{
		Cpoint(tmp_pt, ex_sp);
		Cpoint(ex_sp, ex_ep);
		Cpoint(ex_ep, tmp_pt);

		Cpoint(tmp_pt, regs->resval.rpoint);
		Cpoint(regs->resval.rpoint, rege->resval.rpoint);
		Cpoint(rege->resval.rpoint, tmp_pt);
	}

	rt = ads_inters(rst_pt, rst1_pt, ex_sp, ex_ep, 0, int_pt); // intersaction about extern 
 	if(rt == RTNORM)
	{
		if(Compare_Point_Empty(rst_pt) == 0)
		{
			//ads_printf("\n>> parallel line!!");
			ads_printf(_T("\n<*ERROR*> 선이 평행한 경우는 처리할 수 없습니다."));  
			return 0;
		}
		Cpoint(regs->resval.rpoint, int_pt);

		rt = ads_entmod(extends);
		if(rt != RTNORM)
		{
			//ads_printf("\n>> error entity modify!!");
			ads_printf(_T("\n<*ERROR*> 엔티티를 수정할 수 없습니다."));  
			return 0;
		}
	}
	else
	{
		//ads_printf("\n>> not found inters");
		ads_printf(_T("\n<*ERROR*> 교차점을 찾을 수 없습니다."));  
		return 0;
	}
	return 1;
}




int Compare_Point_Empty(ads_point pt)
{
	if(pt[0] <= 0.0 && pt[1] <= 0.0 && pt[2] <= 0.0 )
	{		return 0;	}
	else	{	return 1;	}
}