#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "adsdef.h"
//#include "rxLib.h"


#include "ElevationSymbolDraw.h"
#include "ElevationSymbolDrawCFG.h"


extern CElevationSymbolDrawCFG* m_pElevationSymbolDrawCFG;

/*----------------------------------------------------------------------------*/
void  ElevationSymbolDrawRun(void)
{
	int ret,loop=TRUE,value=0,oldvalue=0;
	TCHAR tBuf[100];  
	ads_real height;
	ads_point bpt,tpt1,tpt2,tpt3,tpt4,tpt5,tpt6,tpt7,tpt8,tpt9,tpt10,tpt11,tpt12,tpt13,rpt1,rpt2;

	struct resbuf ltscale;
	ads_getvar(_T("LTSCALE"), &ltscale);  

	esdcfg.type = (short)m_pElevationSymbolDrawCFG->getType();
	esdcfg.scale = (short)ltscale.resval.rreal;
	esdcfg.height = (short)m_pElevationSymbolDrawCFG->getTextHeight();
	_stprintf(esdcfg.style, _T("%s"), (LPCTSTR)m_pElevationSymbolDrawCFG->getTextStyle());  
	esdcfg.fill = m_pElevationSymbolDrawCFG->getFill();
	esdcfg.diameter = (short)m_pElevationSymbolDrawCFG->getDiameter();
	_stprintf(esdcfg.symlay, _T("%s"), (LPCTSTR)m_pElevationSymbolDrawCFG->getSymLayer());  
	esdcfg.symcol = (short)m_pElevationSymbolDrawCFG->getSymColor();
	_stprintf(esdcfg.txtlay, _T("%s"), (LPCTSTR)m_pElevationSymbolDrawCFG->getTxtLayer());  
	esdcfg.txtcol = (short)m_pElevationSymbolDrawCFG->getTxtColor();

	AcDbEntity *pEnt=NULL;
	while(loop){
		setSysVar(_T("OSMODE"), 0);  

		//ret=ads_getpoint(NULL,"\n>> Pick Point: ",bpt);
		ret=GetPoint(NULL,_T("\n기준점: "),bpt);  
		switch(ret){
		case RTCAN:
		case RTNONE:
		case RTERROR:
			loop=FALSE;
			break;
		case RTNORM:
			switch(esdcfg.type){
			case CElevationSymbolDrawCFG::kElevationSymbolType1:
			case CElevationSymbolDrawCFG::kElevationSymbolType2:
			case CElevationSymbolDrawCFG::kElevationSymbolType3:				
				height=esdcfg.scale*esdcfg.diameter;

				if (esdcfg.type == CElevationSymbolDrawCFG::kElevationSymbolType3) {
					setSysVar(_T("ORTHOMODE"), 1);  

					ads_polar(bpt,rxGeo::D2R(90),esdcfg.height*esdcfg.scale,tpt13);
					ads_polar(tpt13,rxGeo::D2R(180),esdcfg.height*esdcfg.scale/2,tpt2);
					ads_polar(tpt13,rxGeo::D2R(0),esdcfg.height*esdcfg.scale/2,tpt3);
					//if(ads_getpoint(bpt,"\n>> Distance: ",tpt12)!=RTNORM) 
					if(GetPoint(bpt,_T("\n거리: "),tpt12)!=RTNORM)   
						break;;
					if(ads_distance(bpt,tpt12) < height*4){
						ads_printf(_T("\n<*ERROR*> 거리가 너무 작습니다."));  
						break;;
					}
					
					if(esdcfg.fill){
						ads_command(RTSTR,_T("_.pline"),   
							RTPOINT,bpt,RTSTR,_T("_w"),RTSTR,_T("0.0"),RTREAL,rxGeo::ROUNDN(esdcfg.height*esdcfg.scale,4),  
									RTPOINT,tpt13,RTSTR,_T("_w"),RTSTR,_T("0.0"),RTSTR,_T("0.0"),RTPOINT,tpt12,RTSTR,_T(""),RTNONE);  
					}
					else{						
						ads_polar(tpt13,rxGeo::D2R(180),rxGeo::ROUNDN(esdcfg.height*esdcfg.scale/2,4),rpt1);
						ads_polar(tpt13,rxGeo::D2R(0),rxGeo::ROUNDN(esdcfg.height*esdcfg.scale/2,4),rpt2);
						ads_command(RTSTR,_T("_.pline"),  
									RTPOINT,tpt13,RTSTR,_T("_w"),RTSTR,_T("0.0"),RTSTR,_T("0.0"),  
									RTPOINT,rpt1,RTPOINT,bpt,RTPOINT,rpt2,RTPOINT,tpt13,
									RTPOINT,tpt12,RTSTR,_T("_c"),RTNONE);  

					}
					{
						AcDbObjectId objId;
						ads_name ename;
						ads_entlast(ename);
						acdbGetObjectId(objId, ename);
						rxSymTbl::changeLayer(objId, esdcfg.symlay);
						if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
							pEnt->setColorIndex(esdcfg.symcol);
							pEnt->close();
						}
					}
					ads_point_set(tpt12,bpt);
				}
				
				ads_polar(bpt,rxGeo::D2R(180),height/2,tpt1);
				ads_polar(bpt,rxGeo::D2R(-90),height/2,tpt2);
				ads_polar(bpt,rxGeo::D2R(0),height/2,tpt3);
				ads_polar(bpt,rxGeo::D2R(90),height/2,tpt4);
				ads_polar(bpt,rxGeo::D2R(180),height*2/2,tpt5);
				ads_polar(bpt,rxGeo::D2R(-90),height*2/2,tpt6);
				ads_polar(bpt,rxGeo::D2R(0),height*2/2,tpt7);
				ads_polar(bpt,rxGeo::D2R(90),height*2/2,tpt8);
				ads_polar(bpt,rxGeo::D2R(180),height*4/2,tpt9);
				ads_polar(bpt,rxGeo::D2R(-90),height*4/2,tpt10);

				if (esdcfg.type == CElevationSymbolDrawCFG::kElevationSymbolType4) 
					ads_point_set(tpt13,tpt10);

				ads_polar(bpt,rxGeo::D2R(0),height*4/2,tpt11);
				ads_polar(bpt,rxGeo::D2R(90),height*4/2,tpt12);
				
				if(esdcfg.fill){
					ads_command(RTSTR, _T("_.pline"),    
								RTPOINT,tpt9,RTSTR,_T("_w"),RTSTR,_T("0.0"),RTSTR,_T(""),  
								RTPOINT,tpt5,RTSTR,_T("_a"),RTSTR,_T("_ce"),RTPOINT,bpt,RTPOINT,tpt6,  
								RTSTR,_T("_l"),RTPOINT,tpt10,RTPOINT,tpt2,  
								RTSTR,_T("_w"),RTREAL,height*2,RTSTR,_T(""),RTSTR,_T("_a"),RTSTR,_T("_ce"),  
								RTPOINT,bpt,RTPOINT,tpt3,RTSTR,_T("_w"),RTSTR,_T("0.0"),RTSTR,_T(""),RTSTR,_T("_l"),  
								RTPOINT,tpt11,RTPOINT,tpt7,
								RTSTR,_T("_a"),RTSTR,_T("_ce"),RTPOINT,bpt,RTPOINT,tpt8,  
								RTSTR,_T("_l"),RTPOINT,tpt12,RTPOINT,tpt4,  
								RTSTR,_T("_w"),RTREAL,height*2,RTSTR,_T(""),RTSTR,_T("_a"),RTSTR,_T("_ce"),  
								RTPOINT,bpt,RTPOINT,tpt5,RTSTR,_T(""),RTNONE);  

					{
						AcDbObjectId objId;
						ads_name ename;
						ads_entlast(ename);
						acdbGetObjectId(objId, ename);
						rxSymTbl::changeLayer(objId, esdcfg.symlay);
						if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
							pEnt->setColorIndex(esdcfg.symcol);
							pEnt->close();
						}
					}
				}
				else {
					rxEntity::createLine(asPnt3d(tpt9), asPnt3d(tpt11),
						esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);
					rxEntity::createLine(asPnt3d(tpt10), asPnt3d(tpt12),
						esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);
					rxEntity::createCircle(asPnt3d(bpt), esdcfg.diameter*esdcfg.scale,
						esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);
				}

				//sprintf(tBuf,"\n>> Elevation: EL. <%d>: ",value);
				_stprintf(tBuf,_T("\n층고 : EL. <%d>: "),value);  
				ret=ads_getint(tBuf,&value);
				if(ret!=RTCAN){
					if(ret==RTNONE) value=oldvalue;
					else if(ret==RTNORM) oldvalue=value;

					_stprintf(tBuf,_T("EL. %d"),value);  
					if (esdcfg.type == CElevationSymbolDrawCFG::kElevationSymbolType1) {
						ads_polar(tpt11,rxGeo::D2R(0),esdcfg.height*esdcfg.scale/2,tpt1);

						rxEntity::createText(esdcfg.style, tBuf, asPnt3d(tpt1), 
							esdcfg.scale * esdcfg.height, 0, rxDefs::kMiddleLeft, esdcfg.txtlay, esdcfg.txtcol);
					}
					else{
						ads_polar(tpt11,rxGeo::D2R(0),esdcfg.height*esdcfg.scale*(_tcslen(tBuf)+2),tpt1);  
						ads_polar(tpt11,rxGeo::D2R(0),esdcfg.height*esdcfg.scale*(_tcslen(tBuf)+2)/2,tpt2);  
						ads_polar(tpt2,rxGeo::D2R(90),esdcfg.height*esdcfg.scale,tpt2);

						rxEntity::createLine(asPnt3d(tpt11), asPnt3d(tpt1),
							esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);

						rxEntity::createText(esdcfg.style, tBuf, asPnt3d(tpt2), 
							esdcfg.scale * esdcfg.height, 0, rxDefs::kMiddleCenter, esdcfg.txtlay, esdcfg.txtcol);
					}
				}
				break;
			case CElevationSymbolDrawCFG::kElevationSymbolType4:
				ads_polar(bpt,rxGeo::D2R(60),esdcfg.height*esdcfg.scale,tpt1);
				ads_polar(bpt,rxGeo::D2R(120),esdcfg.height*esdcfg.scale,tpt2);
				ads_polar(bpt,rxGeo::D2R(180),esdcfg.height*esdcfg.scale,tpt3);

				rxEntity::createLine(asPnt3d(bpt), asPnt3d(tpt1),
					esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);

				rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
					esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);

				rxEntity::createLine(asPnt3d(tpt2), asPnt3d(bpt),
					esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);

				//sprintf(tBuf,"\n>> Ground Level: GL. <%d>: ",value);
				_stprintf(tBuf,_T("\n지반선 : GL. <%d>: "),value);  
				ret=ads_getint(tBuf,&value);
				if(ret!=RTCAN){
					if(ret==RTNONE) value=oldvalue;
					else if(ret==RTNORM) oldvalue=value;

					_stprintf(tBuf,_T("GL. %d"),value);  
					ads_polar(bpt,rxGeo::D2R(0),esdcfg.height*esdcfg.scale*(_tcslen(tBuf)+1),tpt5);  
					ads_polar(bpt,rxGeo::D2R(0),esdcfg.height*esdcfg.scale*(_tcslen(tBuf)+1)/2,tpt4);  
					ads_polar(tpt4,rxGeo::D2R(90),esdcfg.height*esdcfg.scale,tpt4);
					
					rxEntity::createLine(asPnt3d(tpt3), asPnt3d(tpt5),
						esdcfg.symlay, (Adesk::UInt16)esdcfg.symcol);
					
					rxEntity::createText(esdcfg.style, tBuf, asPnt3d(tpt4), 
							esdcfg.scale * esdcfg.height, 0, rxDefs::kMiddleCenter, esdcfg.txtlay, esdcfg.txtcol);
				}
				break;
			}			
			break;
		}
	}
}  