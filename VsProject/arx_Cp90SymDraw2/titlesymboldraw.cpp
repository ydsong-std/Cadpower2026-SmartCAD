#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"

#include "titlesymboldrawcfg.h"
#include "titlesymboldraw.h"

extern CTitleSymbolDrawCFG* m_pTitleSymbolDrawCFG;

/*----------------------------------------------------------------------------*/
void  TitleSymbolDrawRun(void)
{
	int ret,loop=TRUE,oldvalue,value;  
	TCHAR oldstr[100],str[100],tBuf[256];
	ads_real height,radius;
	ads_point bpt;
	ads_point tpt1,tpt2,tpt3,tpt4,tpt5,tpt6, tpt7;

	struct resbuf ltscale;
	ads_getvar(_T("LTSCALE"), &ltscale);  

	// 입력한 값을 설정한다.
	titcfg.type = (short)m_pTitleSymbolDrawCFG->getType();
	titcfg.scale = (short)ltscale.resval.rreal;
	titcfg.height = (short)m_pTitleSymbolDrawCFG->getTextHeight();
	_stprintf(titcfg.style, _T("%s\0"), (LPCTSTR)m_pTitleSymbolDrawCFG->getTextStyle());  
	titcfg.diameter = (short)m_pTitleSymbolDrawCFG->getDiameter();  
	_stprintf(titcfg.code, _T("%s\0"), (LPCTSTR)m_pTitleSymbolDrawCFG->getDrawingCode());  
	titcfg.no = (short)_ttoi((LPCTSTR)m_pTitleSymbolDrawCFG->getDrawingNum());  
	_stprintf(titcfg.title, _T("%s\0"), (LPCTSTR)m_pTitleSymbolDrawCFG->getDrawingName());  
	_stprintf(titcfg.symlay, _T("%s\0"), (LPCTSTR)m_pTitleSymbolDrawCFG->getSymLayer());  
	titcfg.symcol = (short)m_pTitleSymbolDrawCFG->getSymColor();  
	_stprintf(titcfg.txtlay, _T("%s\0"), (LPCTSTR)m_pTitleSymbolDrawCFG->getTxtLayer());  
	titcfg.txtcol = (short)m_pTitleSymbolDrawCFG->getTxtColor();

	while(loop){
		setSysVar(_T("OSMODE"), 0);  

		//ret = ads_getpoint(NULL,"\n>> Start Point: ", bpt);
		ret = GetPoint(NULL,_T("\n시작점: "), bpt);  
		switch(ret){
		case RTCAN:
		case RTNONE:
		case RTERROR:
			loop=FALSE;
			break;
		case RTNORM:
			height=titcfg.scale*titcfg.height;
			radius=titcfg.scale*titcfg.diameter/2;

			rxEntity::createCircle(asPnt3d(bpt), radius, titcfg.symlay, titcfg.symcol);	

			ads_polar(bpt,rxGeo::D2R(180),radius,tpt1);
			ads_polar(bpt,rxGeo::D2R(0),radius,tpt2);
			ads_polar(bpt,rxGeo::D2R(-90),radius,tpt3);
			ads_polar(bpt,rxGeo::D2R(-90),radius*3/2,tpt7);
			ads_polar(bpt,rxGeo::D2R(-90),radius/3,tpt4);
			ads_polar(tpt4,rxGeo::D2R(180),radius/5,tpt5);
			ads_polar(tpt5,rxGeo::D2R(0),radius*2/5,tpt6);

			if (titcfg.type == CTitleSymbolDrawCFG::kTitleSymbolType1) {
				rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2), titcfg.symlay, titcfg.symcol);
				rxEntity::createLine(asPnt3d(bpt), asPnt3d(tpt7), titcfg.symlay, titcfg.symcol);
			}
			else if(titcfg.type == CTitleSymbolDrawCFG::kTitleSymbolType2) {
				rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2), titcfg.symlay, titcfg.symcol);
				rxEntity::createLine(asPnt3d(tpt5), asPnt3d(tpt6), titcfg.symlay, titcfg.symcol);
			}

			if (titcfg.type == CTitleSymbolDrawCFG::kTitleSymbolType1 ||
				titcfg.type == CTitleSymbolDrawCFG::kTitleSymbolType2) {
				_tcscpy(oldstr,titcfg.code);  
				//sprintf(tBuf,"\n>> Drawing Code <%s>: ",titcfg.code);
				_stprintf(tBuf,_T("\n도면 코드 <%s>: "),titcfg.code);   
				ret=ads_getstring(1,tBuf,str);
				if(ret!=RTCAN){
					if(ret==RTNORM && _tcscmp(str,_T(""))==0)  
						_tcscpy(str,oldstr);  

					ads_polar(tpt5,rxGeo::D2R(180),radius/8,tpt5);

					rxEntity::createText(titcfg.style, str, asPnt3d(tpt5), 
						titcfg.scale * titcfg.height * 0.43, 0, rxDefs::kMiddleCenter, titcfg.txtlay, titcfg.txtcol);
				}
				else
					break;

				oldvalue=titcfg.no;
				//sprintf(tBuf,"\n>> Drawing No <%d>: ",titcfg.no);
				_stprintf(tBuf,_T("\n도면 번호 <%d>: "),titcfg.no);  
				ret=ads_getint(tBuf,&value);
				if(ret!=RTCAN){
					if(ret==RTNONE) value=oldvalue;
					else if(ret==RTNORM) oldvalue=value;

					_stprintf(tBuf,_T("%d"),value);  
					ads_polar(tpt6,rxGeo::D2R(0),radius/8,tpt6);
					
					rxEntity::createText(titcfg.style, tBuf, asPnt3d(tpt6), 
						titcfg.scale * titcfg.height * 0.43, 0, rxDefs::kMiddleCenter, titcfg.txtlay, titcfg.txtcol);
				}
				else
					break;

			}
			
			_tcscpy(oldstr,titcfg.title);  
			//sprintf(tBuf,"\n>> Drawint Title <%s>: ",titcfg.title);
			_stprintf(tBuf,_T("\n도면 타이틀 <%s>: "),titcfg.title);  
			ret=ads_getstring(1,tBuf,str);
			if(ret!=RTCAN){
				if(ret==RTNORM && _tcscmp(str,_T(""))==0)  
					_tcscpy(str,oldstr);  

				ads_polar(tpt2,rxGeo::D2R(0),height*(_tcslen(str)+1),tpt5);  
				ads_polar(tpt2,rxGeo::D2R(0),height*(_tcslen(str)+1)/2,tpt4);  
				ads_polar(tpt4,rxGeo::D2R(90),height/3,tpt4);
		
				rxEntity::createLine(asPnt3d(tpt2), asPnt3d(tpt5), titcfg.symlay, titcfg.symcol);

				rxEntity::createText(titcfg.style, str, asPnt3d(tpt4), 
						titcfg.scale * titcfg.height, 0, rxDefs::kCenter, titcfg.txtlay, titcfg.txtcol);
			}
			else
				break;
			//만들어진 글자의 시작 위치를 가져와서 Scale 글자도 같은 위치가 되게 한다.
			ads_name ename;
			ads_entlast(ename);
			AcDbObjectId objId;
			AcDbEntity *pEnt=NULL;
			AcDbText *pText=NULL;
			if (acdbGetObjectId(objId, ename) != Acad::eOk) {
				ads_printf(_T("\n<*ERROR*> get object ID"));  
				break;
			}
			if (acdbOpenObject(pEnt, objId, AcDb::kForWrite) != Acad::eOk) { 
				ads_printf(_T("\n<*ERROR*> open object"));  
				break;
			}
			if (!pEnt->isKindOf(AcDbText::desc())) {
				ads_printf(_T("\n<*ERROR*> Text not created"));  
				pEnt->close();
				break;
			}
			pText = (AcDbText *)AcDbEntity::cast(pEnt);
			if (!pText) {
				ads_printf(_T("\n<*ERROR*> Cast.."));  
				pEnt->close();
				break;
			}
			ads_point_set(asDblArray(pText->alignmentPoint()), tpt4);
			pEnt->close();
			//////////////////////////////////////////////////////

			oldvalue=titcfg.scale;
			//sprintf(tBuf,"\n>> Drawing Scale <1/%d>: ",titcfg.scale);
			_stprintf(tBuf,_T("\n도면 축척 1/<%d>: "),titcfg.scale);  
			TCHAR StrVal[256];  
			StrVal[0] = _T('\0');  
			ret=ads_getstring(1,tBuf,StrVal);
			if(ret==RTCAN) break;
			if(!StrVal[0]) 
				_stprintf(StrVal, _T("%d"), titcfg.scale);  
			_stprintf(tBuf, _T("SCALE : 1 / %s"), StrVal);  
			tpt4[Y] = tpt6[Y]; 
			rxEntity::createText(titcfg.style, tBuf, asPnt3d(tpt4), 
					titcfg.scale * titcfg.height * 0.43, 0, rxDefs::kMiddleLeft, titcfg.txtlay, titcfg.txtcol);
			break;
		}
	}
}  