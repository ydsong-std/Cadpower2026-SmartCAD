#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"

#include "LineSymbolDrawCFG.h"
#include "LineSymbolDraw.h"

extern CLineSymbolDrawCFG* m_pLineSymbolDrawCFG;

/*----------------------------------------------------------------------------*/
void  LineSymbolDrawRun(void)
{
	int i,ret,loop=TRUE,dist,cnt;
	ads_real ang;
	ads_point bpt1,bpt2,tpt1,tpt2,tpt3,rpt1,rpt2,rpt3,rpt4,apt1,apt2;	
	ads_point ppt1, ppt2, ppt3, ppt4, ppt6, ppt7, ppt8, ppt9, tmppt1, tmppt2;

	struct resbuf ltscale;
	ads_getvar(_T("LTSCALE"), &ltscale);  

	lsdcfg.type = (short)m_pLineSymbolDrawCFG->getType();
	lsdcfg.scale = ltscale.resval.rreal;
	lsdcfg.dist_a = (short)m_pLineSymbolDrawCFG->getDistA();
	lsdcfg.dist_b = (short)m_pLineSymbolDrawCFG->getDistB();
	lsdcfg.dist_c = (short)m_pLineSymbolDrawCFG->getDistC();
	lsdcfg.dist_d = (short)m_pLineSymbolDrawCFG->getDistD();
	_stprintf(lsdcfg.symlay, _T("%s"), (LPCTSTR)m_pLineSymbolDrawCFG->getSymLayer());   
	lsdcfg.symcol = (short)m_pLineSymbolDrawCFG->getSymColor();

	while(loop){
		setSysVar(_T("OSMODE"), 0);  

	    //ret = ads_getpoint(NULL,"\n>> Start Point: ", bpt1);
		ret = GetPoint(NULL,_T("\n시작점: "), bpt1);   
		switch(ret){
		case RTCAN:
		case RTNONE:
		case RTERROR:
			loop=FALSE;
			break;
		case RTNORM:
			if (lsdcfg.type == CLineSymbolDrawCFG::kLineSymbolType4) 
			{
				VarSetString(_T("CLAYER"), lsdcfg.symlay);	//-- by iknow... 2007.5.4 --//  폴리선 작성을 위한 설정.
				VarSetShort(_T("CECOLOR"), lsdcfg.symcol);
				
				setSysVar(_T("OSMODE"), 33);   
				  
				//if (ads_getpoint(bpt1,"\n>> RIB Start point: ",tpt1) != RTNORM) 
				if (GetPoint(bpt1,_T("\nRIB 시작점: "),tpt1) != RTNORM)    
					break;
   				
				ang = ads_angle(bpt1,tpt1);
				
				setSysVar(_T("ORTHOMODE"), 1);  
				ads_command(RTSTR,_T("snapang"),RTREAL,rxGeo::R2D(ang),0);  
				//if(ads_getpoint(tpt1,"\n>> RIB End point: ",tpt2)!=RTNORM)
				if(GetPoint(tpt1,_T("\nRIB 끝점: "),tpt2)!=RTNORM)  
					break;
				
				ang=ads_angle(tpt1,tpt2);
				setSysVar(_T("OSMODE"), 0);  
				dist=(int)ads_distance(tpt1,tpt2);
				if(dist < lsdcfg.dist_a) 
					break;
   				
				//if(ads_getpoint(tpt2,"\n>> End point: ",tpt3)!=RTNORM)   				
				if(GetPoint(tpt2,_T("\n끝점: "),tpt3)!=RTNORM)     				
					break;
				ads_command(RTSTR,_T("_.pline"),   
							RTPOINT,bpt1,RTSTR,_T("_w"),RTREAL,0.0,RTSTR,_T(""),RTPOINT,tpt1,RTNONE);	  			
				ads_point_set(tpt1,bpt1);
				cnt = (short)(dist/(lsdcfg.scale*(lsdcfg.dist_a+lsdcfg.dist_b)));
				for(i=0;i<cnt;i++){
					ads_polar(bpt1,ang,(lsdcfg.scale*(lsdcfg.dist_a-lsdcfg.dist_c))/2,rpt1);
					ads_polar(rpt1,ang+rxGeo::D2R(90),lsdcfg.scale*lsdcfg.dist_d,rpt1);
					ads_polar(rpt1,ang,lsdcfg.scale*lsdcfg.dist_c,rpt2);
					ads_polar(rpt2,ang,(lsdcfg.scale*(lsdcfg.dist_a-lsdcfg.dist_c))/2,rpt3);
					ads_polar(rpt3,ang-rxGeo::D2R(90),lsdcfg.scale*lsdcfg.dist_d,rpt3);
					if(ads_distance(rpt1,tpt2) < lsdcfg.dist_a)
						break;					
					if(ads_distance(rpt3,tpt2) >= lsdcfg.dist_b){
						ads_polar(rpt3,ang,lsdcfg.scale*lsdcfg.dist_b,rpt4);
						ads_command(RTPOINT,rpt1,RTPOINT,rpt2,RTPOINT,rpt3,RTPOINT,rpt4,RTNONE);
					}
					else {
						ads_point_set(rpt3,rpt4);
						ads_command(RTPOINT,rpt1,RTPOINT,rpt2,RTPOINT,rpt3,RTNONE);
					}
					ads_point_set(rpt4,bpt1);
				}
				ads_command(RTPOINT,tpt3,RTSTR,_T(""),RTNONE);  
				ads_command(RTSTR,_T("_.snapang"),RTREAL,0.0,RTNONE);  
			}
			else{
				setSysVar(_T("OSMODE"), 33);  

				//if(ads_getpoint(bpt1,"\n>> Next Point: ",bpt2)!=RTNORM) 
				if(GetPoint(bpt1,_T("\n다음점: "),bpt2)!=RTNORM)	break;

				ang=ads_angle(bpt1,bpt2);
				dist=(int)ads_distance(bpt1,bpt2);
				
				if((lsdcfg.type==CLineSymbolDrawCFG::kLineSymbolType1) &&  (dist < lsdcfg.dist_a+lsdcfg.dist_b))  
					ads_printf(_T("\n<*ERROR*> 거리가 너무 짧습니다."));
				else if((lsdcfg.type==CLineSymbolDrawCFG::kLineSymbolType2) && (dist < lsdcfg.dist_a+lsdcfg.dist_b))  
					ads_printf(_T("\n<*ERROR*> 거리가 너무 짧습니다."));
				else if((lsdcfg.type==CLineSymbolDrawCFG::kLineSymbolType3) && (dist < lsdcfg.dist_a+lsdcfg.dist_b))  
					ads_printf(_T("\n<*ERROR*> 거리가 너무 짧습니다."));
				else if((lsdcfg.type==CLineSymbolDrawCFG::kLineSymbolType4) && dist < (lsdcfg.dist_a))  
					ads_printf(_T("\n<*ERROR*> 거리가 너무 짧습니다."));
				else if((lsdcfg.type==CLineSymbolDrawCFG::kLineSymbolType5) && dist < (lsdcfg.dist_a))  
					ads_printf(_T("\n<*ERROR*> 거리가 너무 짧습니다."));
				
				ads_point_set(bpt1,tpt1);

				setSysVar(_T("OSMODE"), 0);  
				switch(lsdcfg.type){
				case CLineSymbolDrawCFG::kLineSymbolType1:
					cnt = (short)(dist/(lsdcfg.scale*(lsdcfg.dist_a+lsdcfg.dist_b)));					
					for(i=0;i<cnt;i++){
						ads_polar(tpt1,ang,lsdcfg.scale*lsdcfg.dist_a,tpt2);

						rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						ads_polar(tpt2,ang,lsdcfg.scale*lsdcfg.dist_b,tpt1);				
						ads_polar(tpt1,ang+rxGeo::D2R(135),lsdcfg.scale*lsdcfg.dist_b,apt1);
						ads_polar(tpt1,ang-rxGeo::D2R(135),lsdcfg.scale*lsdcfg.dist_b,apt2);

						rxEntity::createLine(asPnt3d(tpt1), asPnt3d(apt1),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(tpt1), asPnt3d(apt2),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);
					}
					break;
				case CLineSymbolDrawCFG::kLineSymbolType2:
					cnt = (short)(dist/(lsdcfg.scale*(lsdcfg.dist_a+lsdcfg.dist_b)));										
					for(i=0;i<cnt;i++){
						ads_polar(tpt1,ang,lsdcfg.scale*lsdcfg.dist_a,tpt2);

						rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						ads_polar(tpt2,ang,lsdcfg.scale*lsdcfg.dist_b,tpt1);				
						ads_polar(tpt1,ang+rxGeo::D2R(135),lsdcfg.scale*lsdcfg.dist_b,apt1);
						ads_polar(tpt1,ang-rxGeo::D2R(135),lsdcfg.scale*lsdcfg.dist_b,apt2);
				
						rxEntity::createArc(asPnt3d(apt1), asPnt3d(tpt1), asPnt3d(apt2),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);
					}
					break;
				case CLineSymbolDrawCFG::kLineSymbolType3:
					cnt = (short)(dist/(lsdcfg.scale*(lsdcfg.dist_a+lsdcfg.dist_b)));
					for(i=0;i<cnt;i++){
						ads_polar(tpt1,ang,lsdcfg.scale*lsdcfg.dist_a,tpt2);

						ads_polar(tpt1,ang-rxGeo::D2R(90),(lsdcfg.scale*lsdcfg.dist_b)/4,ppt1);
						ads_polar(tpt2,ang-rxGeo::D2R(90),(lsdcfg.scale*lsdcfg.dist_b)/4,tmppt1);
						ads_polar(tpt2,ang-rxGeo::D2R(135),(lsdcfg.scale*lsdcfg.dist_b)*2,ppt4);
						ads_polar(ppt4,ang-rxGeo::D2R(-135),(lsdcfg.scale*lsdcfg.dist_b)/4,ppt3);
						ads_polar(tpt2,ang-rxGeo::D2R(-135),(lsdcfg.scale*lsdcfg.dist_b)/4,tmppt2);
						ads_inters(ppt1,tmppt1,ppt3,tmppt2,0,ppt2);

						ads_polar(tpt1,ang+rxGeo::D2R(90),(lsdcfg.scale*lsdcfg.dist_b)/4,ppt9);
						ads_polar(tpt2,ang+rxGeo::D2R(90),(lsdcfg.scale*lsdcfg.dist_b)/4,tmppt1);
						ads_polar(tpt2,ang+rxGeo::D2R(135),(lsdcfg.scale*lsdcfg.dist_b)*2,ppt6);
						ads_polar(ppt6,ang+rxGeo::D2R(-135),(lsdcfg.scale*lsdcfg.dist_b)/4,ppt7);
						ads_polar(tpt2,ang+rxGeo::D2R(-135),(lsdcfg.scale*lsdcfg.dist_b)/4,tmppt2);
						ads_inters(ppt9,tmppt1,ppt7,tmppt2,0,ppt8);

						rxEntity::createLine(asPnt3d(tpt1), asPnt3d(ppt1),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt1), asPnt3d(ppt2),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt2), asPnt3d(ppt3),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt3), asPnt3d(ppt4),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt4), asPnt3d(tpt2),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(tpt2), asPnt3d(ppt6),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt6), asPnt3d(ppt7),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt7), asPnt3d(ppt8),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt8), asPnt3d(ppt9),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(ppt9), asPnt3d(ppt1),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);
						
						ads_polar(tpt2,ang,lsdcfg.scale*lsdcfg.dist_b,tpt1);						
					}
					break;
				case CLineSymbolDrawCFG::kLineSymbolType5:
					cnt = (short)(dist/(lsdcfg.scale*lsdcfg.dist_a));					
					for(i=0;i<cnt;i++){
						ads_polar(tpt1,ang,lsdcfg.scale*lsdcfg.dist_a,tpt2);

						rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						ads_polar(tpt2,ang+rxGeo::D2R(90),(lsdcfg.scale*lsdcfg.dist_b)/2,apt1);
						ads_polar(tpt2,ang-rxGeo::D2R(90),(lsdcfg.scale*lsdcfg.dist_b)/2,apt2);
						ads_polar(apt1,ang+rxGeo::D2R(0),(lsdcfg.scale*lsdcfg.dist_b)/2,rpt1);
						ads_polar(apt1,ang+rxGeo::D2R(180),(lsdcfg.scale*lsdcfg.dist_b)/2,rpt2);
						ads_polar(apt2,ang+rxGeo::D2R(0),(lsdcfg.scale*lsdcfg.dist_b)/2,rpt3);
						ads_polar(apt2,ang+rxGeo::D2R(180),(lsdcfg.scale*lsdcfg.dist_b)/2,rpt4);

						rxEntity::createLine(asPnt3d(rpt1), asPnt3d(rpt4),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						rxEntity::createLine(asPnt3d(rpt2), asPnt3d(rpt3),
							lsdcfg.symlay, (Adesk::UInt16)lsdcfg.symcol);

						ads_point_set(tpt2,tpt1);
					}					
					break;
				}
			}
			break;
		}
	}
}  