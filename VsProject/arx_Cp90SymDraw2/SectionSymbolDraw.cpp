#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "rxLib.h"

//#include "GetAppPath.h"
//#include "cpReg.h"	//modified by lado


#include "SectionSymbolDrawCFG.h"
#include "SectionSymbolDraw.h"

extern CSectionSymbolDrawCFG* m_pSectionSymbolDrawCFG;

/*----------------------------------------------------------------------------*/
void  SectionSymbolDrawRun(void)
{
	int ret,loop=TRUE,num,oldnum;
	TCHAR Dwg[100],tBuf[100],oldstr[10],str[10];  	
	ads_real ang,dist,height;
	ads_name ss;
	ads_point bpt1,bpt2,bpt3,npt;
	ads_point tpt1,tpt2,tpt3,tpt4,tpt5,tpt6,tpt7,tpt8;

	struct resbuf ltscale;
	ads_getvar(_T("LTSCALE"), &ltscale);  

	ssdcfg.type = (short)m_pSectionSymbolDrawCFG->getType();
	ssdcfg.scale = (short)ltscale.resval.rreal;
	ssdcfg.height = (short)m_pSectionSymbolDrawCFG->getTextHeight();
	_stprintf(ssdcfg.style, _T("%s"), (LPCTSTR)m_pSectionSymbolDrawCFG->getTextStyle());  
	ssdcfg.secnum = (short)_ttoi((LPCTSTR)m_pSectionSymbolDrawCFG->getSectionNum());
	_stprintf(ssdcfg.seccode, _T("%s"), (LPCTSTR)m_pSectionSymbolDrawCFG->getSectionCode());  
	_stprintf(ssdcfg.secno, _T("%s"), (LPCTSTR)m_pSectionSymbolDrawCFG->getSectionNo());  
	_stprintf(ssdcfg.symlay, _T("%s"), (LPCTSTR)m_pSectionSymbolDrawCFG->getSymLayer());  
	ssdcfg.symcol = (short)m_pSectionSymbolDrawCFG->getSymColor(); 
	_stprintf(ssdcfg.txtlay, _T("%s"), (LPCTSTR)m_pSectionSymbolDrawCFG->getTxtLayer());  
	ssdcfg.txtcol = (short)m_pSectionSymbolDrawCFG->getTxtColor();

	_stprintf(Dwg, _T("%s\\symb\\ssd.dwg"), acpxDataLocation(8));  //modified by iknow          
//	sprintf(Dwg, "%s\\libr\\symb\\ssd.dwg", acpxDataLocation());

	AcDbEntity *pEnt=NULL;
	while(loop){
		setSysVar(_T("OSMODE"), 0);  

		//ret = ads_getpoint(NULL,"\n>> <Base Point>: ",bpt1);
		ret = GetPoint(NULL,_T("\n기준점: "),bpt1);  
		switch(ret) {
		case RTCAN:
		case RTNONE:
		case RTERROR:
			loop=FALSE;
			break;
		case RTNORM:
			height=ssdcfg.scale*ssdcfg.height;

			if (ssdcfg.type < CSectionSymbolDrawCFG::kSectionSymbolType7) {
				ads_polar(bpt1,rxGeo::D2R(180),height*2,tpt1);
				ads_polar(bpt1,rxGeo::D2R(0),height*2,tpt2);
				ads_polar(bpt1,rxGeo::D2R(-90),height*2,tpt3);

				rxEntity::createCircle(asPnt3d(bpt1), height*2, 
					ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
				rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2), 
					ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
				
				if (ssdcfg.type < CSectionSymbolDrawCFG::kSectionSymbolType4)
					rxEntity::createLine(asPnt3d(bpt1), asPnt3d(tpt3),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
				else {
					ads_polar(bpt1,rxGeo::D2R(-90),height/3*2,tpt4);
					ads_polar(tpt4,rxGeo::D2R(180),height/3,tpt5);
					ads_polar(tpt5,rxGeo::D2R(0),height/3*2,tpt6);
					
					rxEntity::createLine(asPnt3d(tpt5), asPnt3d(tpt6),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
				}
				
				//if(ads_getpoint(bpt1,"\n>> Next Point: ",bpt2)!=RTNORM)	break;				
				if(GetPoint(bpt1,_T("\n다음점: "),bpt2)!=RTNORM)	break;	  			
				
				ang=ads_angle(bpt1,bpt2);

				setSysVar(_T("SNAPANG"), ang);  

				ads_polar(bpt1,ang,height*2,tpt4);
				dist=ads_distance(tpt4,bpt2);
				if(dist > height*3) {
					ads_polar(tpt4,ang,dist/2-height*1.5,tpt5);
					ads_polar(tpt5,ang,height,tpt6);
					ads_polar(tpt6,ang,height,tpt7);
					ads_polar(tpt7,ang,height,tpt8);

					rxEntity::createLine(asPnt3d(tpt4), asPnt3d(tpt5),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					rxEntity::createLine(asPnt3d(tpt6), asPnt3d(tpt7),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					rxEntity::createLine(asPnt3d(tpt8), asPnt3d(bpt2),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
				}
				else
					rxEntity::createLine(asPnt3d(tpt4), asPnt3d(bpt2),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
			
				if(!(ssdcfg.type==CSectionSymbolDrawCFG::kSectionSymbolType3|| 
					ssdcfg.type==CSectionSymbolDrawCFG::kSectionSymbolType6)){
					//if(ads_getpoint(bpt2,"\n>> Direction Point: ",bpt3)!=RTNORM) break;					
						if(GetPoint(bpt2,_T("\n방향: "),bpt3)!=RTNORM) break;	   				
					setSysVar(_T("SNAPANG"), 0.0);   
					if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide)
						ang=ang-rxGeo::D2R(180);
					
					ads_command(RTSTR,_T("_.insert"),  
						RTSTR,Dwg,RTPOINT,bpt1,RTREAL,height*4,RTSTR,_T(""),RTREAL,rxGeo::R2D(ang),RTNONE);  

					AcDbObjectId objId;
					ads_name ename;
					ads_entlast(ename);
					acdbGetObjectId(objId, ename);
					//rxSymTbl::changeLayer(objId, ssdcfg.symlay);
					if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
						pEnt->setLayer(ssdcfg.symlay);
						pEnt->setColorIndex(ssdcfg.symcol);
						pEnt->close();
					}
				}

				AcDbObjectId objId;
				ads_name ename;

				switch(ssdcfg.type){
				case CSectionSymbolDrawCFG::kSectionSymbolType1:
				case CSectionSymbolDrawCFG::kSectionSymbolType4:
					ang=ads_angle(bpt1,bpt2);
					if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide) {
						ang=ang-rxGeo::D2R(180);
					}
					ads_polar(bpt2,ang+rxGeo::D2R(90),height*1.5,tpt2);
					if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide) {
						ads_polar(bpt2,ang+rxGeo::D2R(0),height,tpt3);
					}
					else
						ads_polar(bpt2,ang+rxGeo::D2R(180),height,tpt3);
					
					ads_command(RTSTR,_T("_.solid"),   
								RTPOINT,bpt2,RTPOINT,tpt2,RTPOINT,tpt3,RTSTR,_T(""),RTSTR,_T(""),RTNONE);  

					ads_entlast(ename);
					acdbGetObjectId(objId, ename);
					//rxSymTbl::changeLayer(objId, ssdcfg.symlay);
					if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
						pEnt->setColorIndex(ssdcfg.symcol);
						pEnt->close();
					}
					break;
				case CSectionSymbolDrawCFG::kSectionSymbolType2:
				case CSectionSymbolDrawCFG::kSectionSymbolType5:
					ang=ads_angle(bpt1,bpt2);
					if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide) {
						ang=ang-rxGeo::D2R(180);
					}
					ads_polar(bpt2,ang+rxGeo::D2R(90),height*1.5,tpt2);
					if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide) {
						ads_polar(tpt2,ang+rxGeo::D2R(0),height/2,tpt3);
						ads_polar(bpt2,ang+rxGeo::D2R(0),height/2,tpt4);
					}
					else {
						ads_polar(tpt2,ang+rxGeo::D2R(180),height/2,tpt3);
						ads_polar(bpt2,ang+rxGeo::D2R(180),height/2,tpt4);
					}
					ads_command(RTSTR,_T("_.solid"),   
								RTPOINT,bpt2,RTPOINT,tpt2,RTPOINT,tpt4,RTPOINT,tpt3,RTSTR,_T(""),RTNONE);  

					ads_entlast(ename);
					acdbGetObjectId(objId, ename);
					//rxSymTbl::changeLayer(objId, ssdcfg.symlay);
					if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
						pEnt->setColorIndex(ssdcfg.symcol);
						pEnt->close();
					}
					break;
				case CSectionSymbolDrawCFG::kSectionSymbolType3:
				case CSectionSymbolDrawCFG::kSectionSymbolType6:
					setSysVar(_T("ORTHOMODE"), 1);  
					while(1){
						//if(ads_getpoint(bpt2,"\n>> Next Point: ",npt)!=RTNORM) break;
						if(GetPoint(bpt2,_T("\n다음점: "),npt)!=RTNORM) break;  
						dist=ads_distance(bpt2,npt);
						ang=ads_angle(bpt2,npt);
						if(dist > height*3){
							ads_polar(bpt2,ang,dist/2-height*1.5,tpt5);
							ads_polar(tpt5,ang,height,tpt6);
							ads_polar(tpt6,ang,height,tpt7);
							ads_polar(tpt7,ang,height,tpt8);

							rxEntity::createLine(asPnt3d(bpt2), asPnt3d(tpt5),
								ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
							rxEntity::createLine(asPnt3d(tpt6), asPnt3d(tpt7),
								ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
							rxEntity::createLine(asPnt3d(tpt8), asPnt3d(npt),
								ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
						}
						else {
							rxEntity::createLine(asPnt3d(npt), asPnt3d(bpt2),
								ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
							ads_point_set(tpt4,tpt8);
						}
						ads_point_set(npt,bpt2);
					}
					
					//if(ads_getpoint(bpt2,"\n>> Direction Point: ",bpt3)!=RTNORM) break;
					if(GetPoint(bpt2,_T("\n방향: "),bpt3)!=RTNORM) break;  
					ads_entlast(ss);
					ang=ads_angle(tpt8,npt);
					ads_polar(bpt2,ang-rxGeo::D2R(180),height*2,tpt5);
					ads_command(RTSTR,_T("_.break"),   
								RTLB,RTENAME,ss,RTPOINT,npt,RTLE,RTSTR,_T("_f"),RTPOINT,tpt5,RTPOINT,npt,RTNONE);  

					ads_polar(bpt2,rxGeo::D2R(180),height*2,tpt1);
					ads_polar(bpt2,rxGeo::D2R(0),height*2,tpt2);
					ads_polar(bpt2,rxGeo::D2R(-90),height*2,tpt3);

					rxEntity::createCircle(asPnt3d(bpt2), height*2,
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
							ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					
					if (ssdcfg.type < CSectionSymbolDrawCFG::kSectionSymbolType4) {
						rxEntity::createLine(asPnt3d(bpt2), asPnt3d(tpt3),
								ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					}
					else {
						ads_polar(bpt2,rxGeo::D2R(-90),height/3*2,tpt5);
						ads_polar(tpt5,rxGeo::D2R(180),height/3,tpt5);
						ads_polar(tpt5,rxGeo::D2R(0),height/3*2,tpt6);

						rxEntity::createLine(asPnt3d(tpt5), asPnt3d(tpt6),
								ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					}

					if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide)
						ang=ang-rxGeo::D2R(180);

					AcDbObjectId objId;
					ads_name ename;
					
					ads_command(RTSTR,_T("_.insert"),   
						RTSTR,Dwg,RTPOINT,bpt1,RTREAL,height*4,RTSTR,_T(""),RTREAL,rxGeo::R2D(ang),RTNONE);		  			
					ads_entlast(ename);
					acdbGetObjectId(objId, ename);
					//rxSymTbl::changeLayer(objId, ssdcfg.symlay);
					if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
						pEnt->setLayer(ssdcfg.symlay);
						pEnt->setColorIndex(ssdcfg.symcol);
						pEnt->close();
					}
					
					ads_command(RTSTR,_T("_.insert"),   
						RTSTR,Dwg,RTPOINT,bpt2,RTREAL,height*4,RTSTR,_T(""),RTREAL,rxGeo::R2D(ang),RTNONE);  
					ads_entlast(ename);
					acdbGetObjectId(objId, ename);
					//rxSymTbl::changeLayer(objId, ssdcfg.symlay);
					if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
						pEnt->setLayer(ssdcfg.symlay);
						pEnt->setColorIndex(ssdcfg.symcol);
						pEnt->close();
					}
					break;
				}

				oldnum=ssdcfg.secnum;
				//sprintf(tBuf,"\n>> Section Number <%d>: ",ssdcfg.secnum);
				_stprintf(tBuf,_T("\n단면 갯수 <%d>: "),ssdcfg.secnum);  
				ret=ads_getint(tBuf,&num);
				if(ret!=RTCAN){
					if(ret==RTNONE) num=oldnum;
					else if(ret==RTNORM) oldnum=num;
					
					_stprintf(tBuf,_T("%d"),num);  
					ads_polar(bpt1,rxGeo::D2R(90),height,tpt6);

					rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
						ssdcfg.scale * ssdcfg.height, 0, rxDefs::kMiddleCenter, ssdcfg.txtlay, ssdcfg.txtcol);
					
					if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType3 ||
						ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType6) {
						ads_polar(bpt2,rxGeo::D2R(90),height,tpt6);

						rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
							ssdcfg.scale * ssdcfg.height, 0, rxDefs::kMiddleCenter, ssdcfg.txtlay, ssdcfg.txtcol);
					}
				}
				else
					break;
	
				_stprintf(oldstr,_T("%s"),ssdcfg.seccode);  
				//sprintf(tBuf,"\n>> Drawing Code <%s>: ",ssdcfg.seccode);
				_stprintf(tBuf,_T("\n도면 코드 <%s>: "),ssdcfg.seccode);  
				ret=ads_getstring(1,tBuf,str);
				if(ret!=RTCAN){
					if(ret==RTNORM && _tcscmp(str,_T(""))==0)  
						_stprintf(str,_T("%s"),oldstr);  

					_stprintf(tBuf,_T("%s"),str);  
					ads_polar(bpt1,rxGeo::D2R(-90),height,tpt6);
					ads_polar(tpt6,rxGeo::D2R(180),height/2,tpt6);

					rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
							height/2, 0, rxDefs::kBottomRight, ssdcfg.txtlay, ssdcfg.txtcol);

					if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType3 ||
						ssdcfg.type ==  CSectionSymbolDrawCFG::kSectionSymbolType6) {
						ads_polar(bpt2,rxGeo::D2R(-90),height,tpt6);
						ads_polar(tpt6,rxGeo::D2R(180),height/2,tpt6);

						rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
							height/2, 0, rxDefs::kBottomRight, ssdcfg.txtlay, ssdcfg.txtcol);
					}
				}
				else
					break;
				
				_stprintf(oldstr,_T("%s"),ssdcfg.secno);  
				//sprintf(tBuf,"\n>> Drawing No. <%s>: ",ssdcfg.secno);
				_stprintf(tBuf,_T("\n도면 번호 <%s>: "),ssdcfg.secno);  
				ret=ads_getstring(1,tBuf,str);
				if(ret!=RTCAN){
					if(ret==RTNORM && _tcscmp(str,_T(""))==0)  
						_stprintf(str,_T("%s"),oldstr);  

					_stprintf(tBuf,_T("%s"),str);  
					ads_polar(bpt1,rxGeo::D2R(-90),height,tpt6);
					ads_polar(tpt6,rxGeo::D2R(0),height/2,tpt6);

					rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
							height/2, 0, rxDefs::kBottomLeft, ssdcfg.txtlay, ssdcfg.txtcol);
					
					if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType3 ||
						ssdcfg.type ==  CSectionSymbolDrawCFG::kSectionSymbolType6) {
						ads_polar(bpt2,rxGeo::D2R(-90),height,tpt6);
						ads_polar(tpt6,rxGeo::D2R(0),height/2,tpt6);

						rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
							height/2, 0, rxDefs::kBottomLeft, ssdcfg.txtlay, ssdcfg.txtcol);
					}
				}
				else
					break;				
			}
			else {
				//if(ads_getpoint(bpt1,"\n>> Next Point: ",bpt2)!=RTNORM) break;					
				if(GetPoint(bpt1,_T("\n다음점: "),bpt2)!=RTNORM) break;	    				
				dist=ads_distance(bpt1,bpt2);
				ang=ads_angle(bpt1,bpt2);
				if(dist > height*3){
					ads_polar(bpt1,ang,dist/2-height*1.5,tpt5);
					ads_polar(tpt5,ang,height,tpt6);
					ads_polar(tpt6,ang,height,tpt7);
					ads_polar(tpt7,ang,height,tpt8);

					rxEntity::createLine(asPnt3d(bpt1), asPnt3d(tpt5),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					rxEntity::createLine(asPnt3d(tpt6), asPnt3d(tpt7),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
					rxEntity::createLine(asPnt3d(tpt8), asPnt3d(bpt2),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
				}
				else {
					rxEntity::createLine(asPnt3d(bpt1), asPnt3d(bpt2),
						ssdcfg.symlay, (Adesk::UInt16)ssdcfg.symcol);
				}

				//if(ads_getpoint(bpt2,"\n>> Direction Point: ",bpt3)!=RTNORM) break;
				if(GetPoint(bpt2,_T("\n방향: "),bpt3)!=RTNORM) break;   
				ang=ads_angle(bpt1,bpt2);
				
				if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide)
					ang=ang-rxGeo::D2R(180);
				
				ads_polar(bpt1,ang+rxGeo::D2R(90),height*1.5,tpt2);
				
				if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide) {
					if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType7)
						ads_polar(bpt1,ang+rxGeo::D2R(180),height,tpt3);
					else
						ads_polar(bpt1,ang+rxGeo::D2R(180),height/2,tpt3);
					ads_polar(tpt3,ang+rxGeo::D2R(90),height*1.5,tpt4);
				}
				else{
					if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType7)
						ads_polar(bpt1,ang+rxGeo::D2R(0),height,tpt3);
					else
						ads_polar(bpt1,ang+rxGeo::D2R(0),height/2,tpt3);

					ads_polar(tpt3,ang+rxGeo::D2R(90),height*1.5,tpt4);
				}
				
				if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType7)
					ads_command(RTSTR,_T("_.solid"),    
								RTPOINT,bpt1,RTPOINT,tpt2,RTPOINT,tpt3,RTSTR,_T(""),RTSTR,_T(""),RTNONE);  
				else 
					ads_command(RTSTR,_T("_.solid"),    
								RTPOINT,bpt1,RTPOINT,tpt2,RTPOINT,tpt3,RTPOINT,tpt4,RTSTR,_T(""),RTNONE);  

				AcDbObjectId objId;
				ads_name ename;
				ads_entlast(ename);
				acdbGetObjectId(objId, ename);
				//rxSymTbl::changeLayer(objId, ssdcfg.symlay);
				if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
					pEnt->setColorIndex(ssdcfg.symcol);
					pEnt->close();
				}
				
				ads_polar(bpt2,ang+rxGeo::D2R(90),height*1.5,tpt2);
				
				if (rxGeo::checkSide(asPnt3d(bpt1), asPnt3d(bpt2), asPnt3d(bpt3)) != rxGeo::kLeftSide) {
					if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType7)
						ads_polar(bpt2,ang+rxGeo::D2R(0),height,tpt3);
					else
						ads_polar(bpt2,ang+rxGeo::D2R(0),height/2,tpt3);
					ads_polar(tpt3,ang+rxGeo::D2R(90),height*1.5,tpt4);
				}
				else {
					if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType7)
						ads_polar(bpt2,ang+rxGeo::D2R(180),height,tpt3);
					else
						ads_polar(bpt2,ang+rxGeo::D2R(180),height/2,tpt3);
					ads_polar(tpt3,ang+rxGeo::D2R(90),height*1.5,tpt4);
				}
				
				if (ssdcfg.type == CSectionSymbolDrawCFG::kSectionSymbolType7)
					ads_command(RTSTR,_T("_.solid"),   
								RTPOINT,bpt2,RTPOINT,tpt2,RTPOINT,tpt3,RTSTR,_T(""),RTSTR,_T(""),RTNONE);  
				else
					ads_command(RTSTR,_T("_.solid"),   
								RTPOINT,bpt2,RTPOINT,tpt2,RTPOINT,tpt3,RTPOINT,tpt4,RTSTR,_T(""),RTNONE);  
				
				ads_entlast(ename);
				acdbGetObjectId(objId, ename);
				//rxSymTbl::changeLayer(objId, ssdcfg.symlay);
				
				if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
					pEnt->setColorIndex(ssdcfg.symcol);
					pEnt->close();
				}
				
				oldnum=ssdcfg.secnum;
				//sprintf(tBuf,"\n>> Section Number <%d>: ",ssdcfg.secnum);
				_stprintf(tBuf,_T("\n단면 갯수 <%d>: "),ssdcfg.secnum);  
				ret=ads_getint(tBuf,&num);
				if(ret!=RTCAN){
					if(ret==RTNONE) num=oldnum;
					else if(ret==RTNORM) oldnum=num;
					
					_stprintf(tBuf,_T("%d"),num);   
					ang=ads_angle(tpt2,bpt2);
					ads_polar(bpt1,ang,height,tpt6);

					rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
							ssdcfg.scale * ssdcfg.height, 0, rxDefs::kMiddleCenter, ssdcfg.txtlay, ssdcfg.txtcol);
					
					ads_polar(bpt2,ang,height,tpt6);
					rxEntity::createText(ssdcfg.style, tBuf, asPnt3d(tpt6), 
							ssdcfg.scale * ssdcfg.height, 0, rxDefs::kMiddleRight, ssdcfg.txtlay, ssdcfg.txtcol);
				}
				else
					break;				
			}
			break;
		}
	}
}  