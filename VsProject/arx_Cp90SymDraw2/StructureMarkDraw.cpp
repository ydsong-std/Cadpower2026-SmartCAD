#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"

#include "StructureMarkDrawCFG.h"
#include "StructureMarkDraw.h"

extern CStructureMarkDrawCFG* m_pStructureMarkDrawCFG;

/*----------------------------------------------------------------------------*/
void  StructureMarkDrawRun(void)
{
	int ret,loop=TRUE,gnum=1,cnum=1;
	TCHAR tMsg1[100],tMsg2[100],tBuf[100];   
	ads_real hgt;
	ads_point bpt,tpt1,tpt2,tpt3,tpt4;
	AcDbEntity *pEnt=NULL;

	struct resbuf ltscale;
	ads_getvar(_T("LTSCALE"), &ltscale); 

	smscfg.image = (short)m_pStructureMarkDrawCFG->getType();
	smscfg.scale = (short)ltscale.resval.rreal;
	smscfg.height = (short)m_pStructureMarkDrawCFG->getTextHeight();
	_stprintf(smscfg.style, _T("%s"), (LPCTSTR)m_pStructureMarkDrawCFG->getTextStyle());   
	smscfg.group = m_pStructureMarkDrawCFG->getGroup();
	_stprintf(smscfg.symlay , _T("%s"), (LPCTSTR)m_pStructureMarkDrawCFG->getSymLayer());   
	smscfg.symcol = (short)m_pStructureMarkDrawCFG->getSymColor();
	_stprintf(smscfg.txtlay , _T("%s"), (LPCTSTR)m_pStructureMarkDrawCFG->getTxtLayer());   
	smscfg.txtcol = (short)m_pStructureMarkDrawCFG->getTxtColor();
	smscfg.type = (short)m_pStructureMarkDrawCFG->getSubType();

	hgt = smscfg.scale*smscfg.height;

	while(loop){
		setSysVar(_T("OSMODE"), 0);   

		ret=ads_getpoint(NULL,_T("\n½ÃÀÛÁ¡: "),bpt);   
		switch(ret){
		case RTCAN:
		case RTNONE:
		case RTERROR:
			loop=FALSE;
			break;
		case RTNORM:
			switch(smscfg.type){
			case CStructureMarkDrawCFG::kStructureMarkSubType1:
				ads_polar(bpt,rxGeo::D2R(180),hgt,tpt1);
				ads_polar(tpt1,rxGeo::D2R(-90),hgt,tpt1);
				ads_polar(tpt1,rxGeo::D2R(0),hgt*2,tpt2);
				ads_polar(tpt2,rxGeo::D2R(90),hgt*2,tpt3);
				ads_polar(tpt1,rxGeo::D2R(90),hgt*2,tpt4);
				ads_command(RTSTR,_T("_.pline"),   
							RTPOINT,tpt1,RTSTR,_T("_w"),RTREAL,0.0,RTSTR,_T(""),RTPOINT,tpt2,RTSTR,_T("_a"),   
							RTPOINT,tpt3,RTSTR,_T("_l"),RTPOINT,tpt4,RTSTR,_T("_a"),RTPOINT,tpt1,RTSTR,_T(""),RTNONE);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkSubType2:
				ads_polar(bpt,rxGeo::D2R(0),hgt*2,tpt1);
				ads_polar(bpt,rxGeo::D2R(90),hgt,tpt2);
				ads_command(RTSTR,_T("_.ellipse"),   
							RTSTR,_T("_c"),RTPOINT,bpt,RTPOINT,tpt1,RTPOINT,tpt2,RTNONE);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkSubType3:
				ads_polar(bpt,rxGeo::D2R(90),hgt*1.5,tpt1);
				ads_command(RTSTR,_T("_.polygon"),   
							RTSHORT,5,RTPOINT,bpt,RTSTR,_T("i"),RTPOINT,tpt1,RTNONE);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkSubType4:
				ads_polar(bpt,rxGeo::D2R(0),hgt*1.5,tpt1);
				ads_command(RTSTR,_T("_.polygon"),   
							RTSHORT,6,RTPOINT,bpt,RTSTR,_T("i"),RTPOINT,tpt1,RTNONE);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkSubType5:
				ads_polar(bpt,rxGeo::D2R(180),hgt*2,tpt1);
				ads_polar(tpt1,rxGeo::D2R(0),hgt*4,tpt2);
				ads_polar(bpt,rxGeo::D2R(90),hgt,tpt3);
				ads_polar(bpt,rxGeo::D2R(-90),hgt,tpt4);
				ads_command(RTSTR,_T("_.pline"),   
							RTPOINT,tpt1,RTSTR,_T("_w"),RTREAL,0.0,RTSTR,_T(""),RTPOINT,tpt4,   
							RTPOINT,tpt2,RTPOINT,tpt3,RTSTR,_T("_c"),RTNONE);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkSubType6:
				ads_polar(bpt,rxGeo::D2R(180),hgt*2,tpt1);
				ads_polar(tpt1,rxGeo::D2R(-90),hgt,tpt1);
				ads_polar(tpt1,rxGeo::D2R(0),hgt*4,tpt2);
				ads_polar(tpt2,rxGeo::D2R(90),hgt*2,tpt3);
				ads_polar(tpt1,rxGeo::D2R(90),hgt*2,tpt4);
				ads_command(RTSTR,_T("_.pline"),   
							RTPOINT,tpt1,RTSTR,_T("_w"),RTREAL,0.0,RTSTR,_T(""),RTPOINT,tpt2,   
							RTPOINT,tpt3,RTPOINT,tpt4,RTSTR,_T("_c"),RTNONE);   
				break; 
			}
			
			{
				AcDbObjectId objId;
				ads_name ename;
				ads_entlast(ename);
				acdbGetObjectId(objId, ename);
				rxSymTbl::changeLayer(objId, smscfg.symlay);
				if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)==Acad::eOk) {
					pEnt->setColorIndex(smscfg.symcol);
					pEnt->close();
				}
			}

			switch(smscfg.image){
			case CStructureMarkDrawCFG::kStructureMarkType1:
				rxEntity::createText(smscfg.style, _T("B"), asPnt3d(bpt),    
						hgt, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
				_stprintf(tMsg1,_T("\nBeam group number <%d>: "),gnum);   
				_stprintf(tMsg2,_T("\nBeam count number <%d>: "),cnum);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkType2: 
				rxEntity::createText(smscfg.style, _T("C"), asPnt3d(bpt),    
						hgt, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
				_stprintf(tMsg1,_T("\nColumn group number <%d>: "),gnum);   
				_stprintf(tMsg2,_T("\nColumn count number <%d>: "),cnum);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkType3:
				rxEntity::createText(smscfg.style, _T("F"), asPnt3d(bpt),    
						hgt, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
				_stprintf(tMsg1,_T("\nFooting group number <%d>: "),gnum);   
				_stprintf(tMsg2,_T("\nFooting count number <%d>: "),cnum);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkType4:
				rxEntity::createText(smscfg.style, _T("G"), asPnt3d(bpt),    
						hgt, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
				_stprintf(tMsg1,_T("\nGirder group number <%d>: "),gnum);   
				_stprintf(tMsg2,_T("\nGirder count number <%d>: "),cnum);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkType5:
				rxEntity::createText(smscfg.style, _T("S"), asPnt3d(bpt),    
						hgt, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
				_stprintf(tMsg1,_T("\nSlab group number <%d>: "),gnum);   
				_stprintf(tMsg2,_T("\nSlab count number <%d>: "),cnum);   
				break;
			case CStructureMarkDrawCFG::kStructureMarkType6:
				rxEntity::createText(smscfg.style, _T("W"), asPnt3d(bpt),    
						hgt, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
				_stprintf(tMsg1,_T("\nWall group number <%d>: "),gnum);   
				_stprintf(tMsg2,_T("\nWall count number <%d>: "),cnum);   
				break;
			}

			ads_polar(bpt,rxGeo::D2R(-90),hgt/2,bpt);

			if(smscfg.group){
				ret = ads_getint(tMsg1,&gnum);
				if(ret==RTNORM || ret==RTNONE){
					ads_polar(bpt,rxGeo::D2R(180),hgt/3*2,tpt1);
					_stprintf(tBuf,_T("%d"),gnum);   
					rxEntity::createText(smscfg.style, tBuf, asPnt3d(tpt1), 
						hgt / 2, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
				}
				else{
					ads_retvoid();
					return;
				}
				
				ret = ads_getint(tMsg2,&cnum);
				if(ret==RTNORM || ret==RTNONE){
					ads_polar(bpt,rxGeo::D2R(0),hgt/3*2,tpt1);
					_stprintf(tBuf,_T("%d"),cnum);   
					rxEntity::createText(smscfg.style, tBuf, asPnt3d(tpt1), 
						hgt / 2, 0, rxDefs::kMiddleCenter, smscfg.txtlay, smscfg.txtcol);
					cnum++;
				}
				else{
					ads_retvoid();
					return;
				}
			}
			break;
		}
	}
}  