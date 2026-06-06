#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpGridElevDlg.h"
//#include "Cptokenizer.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif

#define CP_DSE_GRID_EXT 750
#define CP_DSE_SYM_OFFSET 1850

extern "C" // added by lado
void GridElevDraw()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride thisResource;	//-- by iknow... 2003.10.09 --//

	CpGridElevDlg dlg;
	AcGePoint3d bpt,tbpt;

	if(dlg.DoModal()!=IDOK) return;
	
	CpGridElevData gridData;
	dlg.GetGridInfo(gridData);	

	gridData.Draw();		
}


void CpGridElevData::Draw()
{
	AcGePoint3d bpt;

	m_dScale=xacGetVirScale();
	
	xacInit();
	
	xacSetVarInt(_T("OSMODE"),XAC_OS_END+XAC_OS_INT); // end+int	
	if(xacGetPoint(_T("\n>> 기준점을 입력하세요:"),bpt)==RTNORM){			
		xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
		CalDistance();
		DrawMain(bpt);		
	}
	xacReset();
}

void CpGridElevData::DrawMain(AcGePoint3d bpt)
{	
	//수평그리드
	m_nRows=m_vDistArr.length();
	DrawOneGrid(bpt,0.0,XDTR(90),m_vDistArr,m_hDistSum,m_leftArr,m_rightArr);

	//수직그리드
	m_nCols=m_hDistArr.length();
	DrawOneGrid(bpt,XDTR(90),0.0,m_hDistArr,m_vDistSum1+m_vDistSum2,m_bottomArr,m_topArr);

	AcGePoint3dArray pa;
	AcGePoint3d ipt;


	if(m_nSymPos==0){
		for(int i=0;i<m_leftArr.length();i++){		
			if(m_bDimLeft) xacPolar(m_leftArr.at(i),XDTR(180),CP_DSE_SYM_OFFSET+1400,ipt);
			else xacPolar(m_leftArr.at(i),XDTR(180),CP_DSE_SYM_OFFSET,ipt);
			pa.append(ipt);
		}
		DrawSymLevel(m_leftArr,pa,XDTR(180));
	}
	else{
		for(int i=0;i<m_rightArr.length();i++){		
			if(m_bDimRight) xacPolar(m_rightArr.at(i),XDTR(0),CP_DSE_SYM_OFFSET*2+1400,ipt);
			else xacPolar(m_rightArr.at(i),XDTR(0),CP_DSE_SYM_OFFSET*2,ipt);
			pa.append(ipt);
		}
		DrawSymLevel(m_rightArr,pa,XDTR(0));
	}
	DrawDim();	
	if(m_bBubbleDraw) DrawBubble();
}



void CpGridElevData::DrawOneGrid(AcGePoint3d bpt,double gang,double ddang,AcGeDoubleArray& disArr,double dSum,
	 AcGePoint3dArray& spa,AcGePoint3dArray& epa)
{
	AcGePoint3d spt,ept;
	
	xacSetEntProp(m_strCenLayer,m_nCenColor);

	xacPolar(bpt,gang+XDTR(180),CP_DSE_GRID_EXT,spt);
	xacPolar(bpt,gang,dSum+CP_DSE_GRID_EXT,ept);
	xacCreateLine(spt,ept,TRUE);
	spa.append(spt);
	epa.append(ept);

	for(int i=0;i<disArr.length();i++){
		xacPolar(spt,ddang,disArr.at(i),spt);
		xacPolar(ept,ddang,disArr.at(i),ept);
		xacCreateLine(spt,ept,TRUE);
		spa.append(spt);
		epa.append(ept);
	}	
}

void CpGridElevData::DrawSymLevel(AcGePoint3dArray bpa,AcGePoint3dArray pa,double dang)
{
	AcGePoint3d ipt,tpt,gpt;		
	
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<pa.length();i++){		
		InsertSymbol(pa[i]);
		
	}
	
	double sum=0;
	for(i=1;i<=m_nBottoms;i++){
		ipt=pa.at(m_nBottoms-i);
		xacPolar(ipt,XDTR(180),1200,tpt);
		sum+=m_vDistArr.at(m_nBottoms-i);

		if(i==m_nBottoms) CreateLevelText(tpt,-i,sum-m_dGlPos,TRUE);
		else CreateLevelText(tpt,-i,sum-m_dGlPos,FALSE);
	}
	ipt=pa.at(m_nBottoms);	
	xacPolar(ipt,XDTR(180),1200,tpt);
	CreateLevelText(tpt,1,m_dGlPos,FALSE);


	xacPolar(bpa.at(m_nBottoms),dang+XDTR(180.0),CP_DSE_GRID_EXT,gpt);
	xacPolar(gpt,XDTR(270),m_dGlPos,gpt);
	DrawGLLine(gpt,dang,m_nSymPos+1,m_hDistSum);
	
	
	sum=0;
	for(i=1;i<=m_nUppers;i++){		
		ipt=pa.at(m_nBottoms+i);
		xacPolar(ipt,XDTR(180),1200,tpt);
		sum+=m_vDistArr.at(m_nBottoms+i-1);

		if(i==m_nUppers) CreateLevelText(tpt,i+1,sum+m_dGlPos,TRUE);
		else CreateLevelText(tpt,i+1,sum+m_dGlPos,FALSE);
	}
}

void CpGridElevData::DrawGLLine(AcGePoint3d spt,double dang,int mode,double dsum)
{
	CString strBlockName;
	CString szText;
	AcGePoint3d tpt;

	strBlockName.Format(_T("%s\\dsegl%d.dwg"),acpxDataLocation(8)+_T("\\Symb"),mode);	
	xacSetEntProp(m_strSymLayer,m_nSymColor);
	xacInsertBlock(strBlockName,spt,1,1,0.0,FALSE,TRUE);
	
	if(mode==1)	strBlockName.Format(_T("%s\\dsegl4.dwg"),acpxDataLocation(8)+_T("\\Symb"));	
	else strBlockName.Format(_T("%s\\dsegl3.dwg"),acpxDataLocation(8)+_T("\\Symb"));	

	xacSetEntProp(m_strSymLayer,m_nSymColor);
	xacPolar(spt,dang+XDTR(180),dsum,tpt);
	xacInsertBlock(strBlockName,tpt,1,1,0.0,FALSE,TRUE);

	xacPolar(spt,dang,1000,tpt);
	xacPolar(tpt,XDTR(90),100,tpt);

	szText.Format(_T("GL. %%%%p0.0"));	
	
	xacSetEntProp(m_strTxtLayer,m_nTxtColor);
	xacCreateText(tpt,(LPCTSTR)szText,m_dSymTextHeight*m_dScale,0.0,TRUE,AcDb::kTextCenter,AcDb::kTextBase);
	

}

void CpGridElevData::CreateLevelText(AcGePoint3d tpt,int index,double dist,BOOL bLast)
{
	AcGePoint3d tpt1,tpt2;
	CString szText1,szText2;

	xacPolar(tpt,XDTR(90),100,tpt1);
	xacPolar(tpt,XDTR(270),100,tpt2);

	GetLevelText1(index,szText1,bLast);
	GetLevelText2(index,szText2,dist);
		
	xacSetEntProp(m_strTxtLayer,m_nTxtColor);
	xacSetTextStyle(m_strSymTextStyle);

	xacCreateText(tpt1,(LPCTSTR)szText1,m_dSymTextHeight*m_dScale,0.0,TRUE,AcDb::kTextLeft,AcDb::kTextBottom);
	xacCreateText(tpt2,(LPCTSTR)szText2,m_dSymTextHeight*m_dScale,0.0,TRUE,AcDb::kTextLeft,AcDb::kTextTop);	
	

}

void CpGridElevData::GetLevelText1(int index,CString& szTemp1,BOOL bLast)
{
	CString szText;

	GetFloorText(index,szText);
	if(index>0){
		if(bLast) szTemp1=_T("ROOF");	
		else{			
			szTemp1.Format(_T("%s FL."),szText);	
		}
	}
	else{		
		szTemp1.Format(_T("B%s FL."),szText);	
	}
		
}

void CpGridElevData::GetFloorText(int index,CString& szText)
{
	switch(abs(index)){
	case 1: szText=_T("1ST"); break;		
	case 2: szText=_T("2ND"); break;		
	case 3:	szText=_T("3RD"); break;	
	default: szText.Format(_T("%dTH"),abs(index)); break;	
	}
}

void CpGridElevData::GetLevelText2(int index,CString& szTemp2,double dist)
{
	if(index<0)	szTemp2.Format(_T("EL.-%d"),(int)dist);	
	else szTemp2.Format(_T("EL.+%d"),(int)dist);		
}


void CpGridElevData::InsertSymbol(AcGePoint3d ipt)
{
	CString strBlockName;
	
	strBlockName.Format(_T("%s\\dsesym%d.dwg"),acpxDataLocation(8)+_T("\\Symb"),m_nSymType+1);	
	xacSetEntProp(m_strSymLayer,m_nSymColor);
	xacInsertBlock(strBlockName,ipt,1,1,0.0,FALSE,TRUE);

}

void CpGridElevData::CalDistance()
{
	m_vDistSum1=CalSum(m_strBottomLevel,m_vDistArr);
	m_nBottoms=m_vDistArr.length();

	m_vDistSum2=CalSum(m_strUpperLevel,m_vDistArr);
	m_nUppers=m_vDistArr.length()-m_nBottoms;

	m_hDistSum =CalSum(m_strBubble,m_hDistArr);

}

int CpGridElevData::CalSum(CString strTemp,AcGeDoubleArray& distArr)
{
	CTokenizer tok(strTemp, _T(","));
	CString cs;
	int sum=0;

	while(tok.Next(cs)){
		sum+=CalOneSum(cs,distArr);
	}

	return sum;
}

int CpGridElevData::CalOneSum(CString strTemp,AcGeDoubleArray& distArr)
{
	int  sum=0;
	CTokenizer tok(strTemp, _T("*"));
	CString cs1,cs2;

	tok.Next(cs1);
	tok.Next(cs2);
	
	if(cs2.GetLength()>0){
		for(int i=0;i<_ttoi((LPCTSTR)cs2);i++){		
			distArr.append(_tstof((LPCTSTR)cs1));
		}		
		sum=_ttoi((LPCTSTR)cs1)*_ttoi((LPCTSTR)cs2);		
	}
	else{	
		sum=_ttoi((LPCTSTR)cs1);	
		distArr.append(_tstof((LPCTSTR)cs1));
	}

	return sum;
}


void CpGridElevData::DrawDim()
{
	double ltscale,dimscale;
	
	ltscale=acdbCurDwg()->ltscale();	
	dimscale=acdbCurDwg()->dimscale();

	ads_command(RTSTR,_T("-DIMSTYLE"),RTSTR,_T("R"),RTSTR,(LPCTSTR)m_strDimStyle,RTNONE);	

	acdbCurDwg()->setDimscale(ltscale);

	if(m_bDimLeft)   DrawOneSideDim(m_leftArr,  1200,XDTR(180),_T("ver"));	
	if(m_bDimRight)  DrawOneSideDim(m_rightArr, 1200,XDTR(0),  _T("ver"));	
	if(m_bDimTop)    DrawOneSideDim(m_topArr,   0,XDTR(90), _T("hor"));		
	if(m_bDimBottom) DrawOneSideDim(m_bottomArr,0,XDTR(270),_T("hor"));		

	acdbCurDwg()->setDimscale(dimscale);

}

Acad::ErrorStatus addToCurrentSpace(AcDbEntity* newEnt, AcDbDatabase* db);

void getUcsToWcsMatrix(AcGeMatrix3d& m, AcDbDatabase* db)
{
	ASSERT(db != NULL);

	if (!acdbUcsMatrix(m, db)) {
		m.setToIdentity();
		ASSERT(0);
	}
}

void transformToWcs(AcDbEntity* ent, AcDbDatabase* db)
{
	ASSERT(ent->isWriteEnabled());
	ASSERT(db != NULL);

	AcGeMatrix3d m;
	getUcsToWcsMatrix(m, db);
	Acad::ErrorStatus es = ent->transformBy(m);

	ASSERT(es == Acad::eOk);
}

Acad::ErrorStatus addToCurrentSpaceAndClose(AcDbEntity* newEnt, AcDbDatabase* db)
{
	Acad::ErrorStatus es;

	es = addToCurrentSpace(newEnt, db);
	if (es == Acad::eOk)
		newEnt->close();
	else
		delete newEnt;

	return es;
}

AcDbBlockTableRecord* openCurrentSpaceBlock(AcDb::OpenMode mode, AcDbDatabase* db)
{
	ASSERT(db != NULL);

	AcDbBlockTableRecord* blkRec;

	Acad::ErrorStatus es = acdbOpenObject(blkRec, db->currentSpaceId(), mode);
	if (es != Acad::eOk)
		return NULL;
	else
		return blkRec;
}

Acad::ErrorStatus addToCurrentSpace(AcDbEntity* newEnt, AcDbDatabase* db)
{
	ASSERT(newEnt != NULL);
	ASSERT(db != NULL);

	AcDbBlockTableRecord* blkRec = openCurrentSpaceBlock(AcDb::kForWrite, db);

	ASSERT(blkRec != NULL);

	if (blkRec == NULL)
		return Acad::eInvalidInput;

	// append new entity to current space block
	Acad::ErrorStatus es = blkRec->appendAcDbEntity(newEnt);
	if (es != Acad::eOk) {
		//acutPrintf(_T("\nERROR: could not add entity to current space (%s)"), ArxDbgUtils::rxErrorStr(es));
	}

	blkRec->close();
	return es;
}

void CpGridElevData::DrawOneDim(AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d rpt,TCHAR* type)	
{
	TCHAR szDist[100],szDim[100];	
	ads_name last;

	_stprintf(szDist,_T("%d"),(int)xacDistance(spt,ept));	
	StrComma(szDist,_T(','),szDim);	

	//::OutputDebugString(L"DrawOneDim 1");
	//CString strFormat;
	//strFormat.Format(L"DrawOneDim  %s, %s", type, szDim);
	//::OutputDebugString(strFormat);

	AcDbAlignedDimension * pDim = new AcDbAlignedDimension(spt, ept, rpt, szDim);
	//pDim->useSetTextPosition();
	pDim->setDatabaseDefaults();
	//pDim->setDimensionText(szDim);

	transformToWcs(pDim, acdbHostApplicationServices()->workingDatabase());
	addToCurrentSpaceAndClose(pDim, acdbHostApplicationServices()->workingDatabase());

	/*ads_command(RTSTR,_T("_.dim"),RTSTR,type,	
				RTPOINT,asDblArray(spt),RTPOINT,asDblArray(ept),
                RTPOINT,asDblArray(rpt),RTSTR,szDim,RTNONE);*/

	//ads_command(RTSTR, _T("_.dim"), RTSTR, type,
	//	RTPOINT, asDblArray(spt), RTPOINT, asDblArray(ept),
	//	RTPOINT, asDblArray(rpt), RTSTR, szDim, 0);
	//::OutputDebugString(L"DrawOneDim 2");
	//ads_command(RTSTR,_T("_e"),RTNONE);	
	//::OutputDebugString(L"DrawOneDim 3");

	AcDbObjectId newId;

	ads_entlast(last);
	acdbGetObjectId(newId, last);			

	xacChangeEntProp(newId,m_strDimLayer,m_nDimColor);	
}

void CpGridElevData::StrComma(TCHAR *str,TCHAR ch,TCHAR *rstr)	
{
   int i,pos=0,index=0;
   int len,nam;
   TCHAR temp[100];	

   len=_tcslen(str);	
   if(len>3){
      nam=len%3;
      if(nam){
         for(i=0;i<nam;i++) temp[pos++]=*(str+i);
         temp[pos++]=ch;
      }

      for(i=nam;i<len;i++){
         if(index && (index%3==0)){
            temp[pos++]=ch;
            temp[pos++]=*(str+i);
         }
         else  temp[pos++]=*(str+i);
         index++;
      }
      temp[pos]=_T('\0');	
      _stprintf(rstr,_T("%s"),temp);	
   }
   else{
      _stprintf(rstr,_T("%s"),str);	
   }
}


void CpGridElevData::DrawOneSideDim(AcGePoint3dArray pa,double offset,double dang,TCHAR* type)	
{
	AcGePoint3d rpt,spt,ept;

	for(int i=1;i<pa.length();i++){
		xacPolar(pa[i-1],dang,offset,spt);
		xacPolar(pa[i],  dang,offset,ept);
		xacPolar(spt,dang,1250,rpt);		
		DrawOneDim(spt,ept,rpt,type);
	}

	xacPolar(pa.first(),dang,offset,spt);
	xacPolar(pa.last(), dang,offset,ept);
	xacPolar(spt,dang,1250+500,rpt);		
	DrawOneDim(spt,ept,rpt,type);

}

void CpGridElevData::DrawBubble()
{
	AcGePoint3d spt;

	for(int i=0;i<m_topArr.length();i++){
		if(m_bDimTop) xacPolar(m_topArr[i],XDTR(90),2200,spt);
		else          xacPolar(m_topArr[i],XDTR(90),700,spt);
		DrawOneBubble(spt,XDTR(90),i+1);
	}
}

void CpGridElevData::DrawOneBubble(AcGePoint3d spt,double ang,int n)
{
	CString szText;
	AcGePoint3d ept,cpt;

	GetBubbleText(n,szText);

	xacPolar(spt,ang,m_dBubLen*m_dScale,ept);

	xacSetEntProp(m_strSymLayer,m_nSymColor);
	xacCreateLine(spt,ept,TRUE);

	double rr=m_dScale*m_dBubDia/2;

	xacPolar(ept,ang,rr,cpt);
	xacCreateCircle(cpt,rr,TRUE);

	xacSetEntProp(m_strTxtLayer,m_nTxtColor);
	xacCreateText(cpt,(LPCTSTR)szText,m_dScale*m_dBubTextHeight,0.0,TRUE,AcDb::kTextMid,AcDb::kTextVertMid);

}

void CpGridElevData::GetBubbleText(int n,CString& text)
{
   switch(m_nBubType){
      case 0: text.Format(_T("%c"),_T('A')+n-1); break;	
      case 1: text.Format(_T("%d"),n);       break;	
      case 2: text.Format(_T("X%d"),n);      break;	
      case 3: text.Format(_T("Y%d"),n);      break;	
   }
}
