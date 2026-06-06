
#include "stdafx.h"
#include "stdarx.h"
#include "afxtempl.h"
#include "BlockFunc.h"
#include "DragEntity.h"
//#include "ImportFunc.h"
#include "TableFunc.h"
//#include "postToDb.h"


/*------------------------------------------------------------------------------*/
//범례표 그리기
struct SymbolInfo {
	CString Name;
	int count;
	double nWidth; // Name width
	CString HanName, EngName, Comment;
	double hWidth, eWidth, cWidth; // HanName width, EngName width, Comment width
};
typedef CList<SymbolInfo*, SymbolInfo*> SYMBOLINFO;

bool MakeSymbolList(const AcDbObjectIdArray& idarrBlkDef, bool bNested, SYMBOLINFO& SymbolList);
Acad::ErrorStatus CountBlockRef(const AcDbObjectId& idBlkDef, int& nCount1, int& nCount2);
double GetTextWidth(const TCHAR* pszText, double dTextHeight, const AcDbObjectId& idStyle); 
AcDbObjectId MakeText(ads_point bpt, CString text, AcDbObjectId idStyle,
					  int Align, double height, const TCHAR* LN, int LC,  
					  double cellHeight, double cellWidth);
AcDbObjectId MakeLine(ads_point spt, double dist, int mode,
					  const TCHAR* lpszLayer = NULL, 
					  int nColor = -1,
					  const TCHAR* lpszLType = NULL); //mode 1:Hor 0:Ver   
 
//1 심볼 갯수 확인.. 표현할 심볼이 없으면 그냥 리턴
//2 심볼을 일정한 크기로 스케일. - 하지 않음...
//3 해당 내용들을 기입하고 objectId를 획득해놓음.
//4 가로 길이 판정해서 가장 큰것들로만 이루어진 표를 생성
//5 해당 표에 해당 내용을 위치 시킴.
bool DrawBlockLegend(const AcDbObjectIdArray& idarrBlkDef
					, AcDbObjectId idTextStyle
					, const TCHAR* strTextLayer 
					, double dTextHeight
					, int nTextColor
					, const TCHAR* strLineLayer  
					, int nLineColor
					, bool bNested
					)
{
	SYMBOLINFO SC; //도면상에 삽입된 심볼의 이름&수&정보
	if (!MakeSymbolList(idarrBlkDef, bNested, SC)) return false;

	CString strTitle, strName, strCount;
	strTitle = _T("범례");
	strName = _T("블록명");
	strCount = _T("수량");

	double TitleHeight = dTextHeight;
	AcDbObjectId idTitleStyle = idTextStyle, objId;
	CString TitleLayer = strTextLayer;
	int TitleColor = nTextColor;

//	struct resbuf scale;
//	ads_getvar("LTSCALE", &scale);
//	TitleHeight *= scale.resval.rreal;
//	dTextHeight *= scale.resval.rreal;

	double TEXTMARGIN = dTextHeight, TITLEMARGIN = TitleHeight;
	double LineDist = dTextHeight + TEXTMARGIN; //줄간격
	ads_point bpt, pt, tpt, ipt;
	int status = GetPoint(NULL, _T("\n삽입점: "), bpt); 
	ads_point_set(bpt, ipt);
	if (status != RTNORM) return false;

	//////각 글자들의 길이를 측정하고, 각 셀의 너비를 결정한다
	double nWidth = GetTextWidth(strName, TitleHeight, idTitleStyle);
	double tWidth = GetTextWidth(strCount, TitleHeight, idTitleStyle);
	POSITION POS = SC.GetHeadPosition();
	while (POS) {
		SymbolInfo* SI = SC.GetNext(POS);

		SI->nWidth = GetTextWidth(SI->Name, TitleHeight, idTitleStyle);
		if (nWidth < SI->nWidth) nWidth = SI->nWidth;
		CString Num;
		Num.Format(_T("%d"), SI->count); 
		double width = GetTextWidth(Num, TitleHeight, idTitleStyle);
		if (tWidth < width) tWidth = width;
	}
	
	////////////
	nWidth += TITLEMARGIN;
	tWidth += TITLEMARGIN;
	////////////

	{
		struct resbuf rb;
		rb.restype = RTSHORT;
		rb.resval.rint = 0;
		ads_setvar(_T("CMDECHO"), &rb); 
	}

	ads_command(RTSTR, _T("_undo"), RTSTR, _T("begin"), 0); 

	//"범례" 쓰기
	ads_name ssname, ename;
	ads_ssadd(NULL, NULL, ssname);

	ads_polar(bpt, -PI/2, TitleHeight, bpt);
	AcDbText *pText=NULL;
	pText = new AcDbText(asPnt3d(bpt),
					strTitle,
					idTitleStyle,
					TitleHeight);
	//pText->setLayer("0"); // 이거 그냥 놔두나...?
	pText->setLayer(strTextLayer);
	pText->setColorIndex(nTextColor);
	postToDb(pText, objId);
	pText->close();
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	ads_polar(bpt, -PI/2, TITLEMARGIN/2, bpt); //표가 그려질 첫 위치
	double DOUBLELINEGAP = TITLEMARGIN/10;
//	double TableWidth = sWidth+nWidth+tWidth;
	double TableWidth = nWidth+tWidth;
//	if (Comment) TableWidth += cWidth;
	double TableHeight = TitleHeight+TITLEMARGIN+DOUBLELINEGAP;
	TableHeight += SC.GetCount() * LineDist;
	
	ads_point_set(bpt, pt);
	//make Horizental Line
	objId = MakeLine(pt, TableWidth, 1, strLineLayer, nLineColor);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	ads_polar(pt, -PI/2, TitleHeight+TITLEMARGIN, pt); 
	objId = MakeLine(pt, TableWidth, 1, strLineLayer, nLineColor);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	ads_polar(pt, -PI/2, DOUBLELINEGAP, pt); 
	objId = MakeLine(pt, TableWidth, 1, strLineLayer, nLineColor); //표제와 내용사이의 두줄
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	for (int i=0; i<SC.GetCount(); i++) {
		ads_polar(pt, -PI/2, dTextHeight+TEXTMARGIN, pt);
		objId = MakeLine(pt, TableWidth, 1, strLineLayer, nLineColor);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);
	}
	//make Vertical Line & draw Table Title
	double cellHeight = TitleHeight+TITLEMARGIN;
	ads_point_set(bpt, pt);
	ads_polar(pt, -PI/2, cellHeight, tpt);
	objId = MakeLine(pt, TableHeight, 0, strLineLayer, nLineColor);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
//	objId = MakeText(tpt, sSymbol, idTitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, sWidth);
//	acdbGetAdsName(ename, objId);
//	ads_ssadd(ename, ssname, ssname);

//	ads_polar(pt, 0, sWidth, pt);
//	ads_polar(pt, -PI/2, cellHeight, tpt);
//	objId = MakeLine(pt, TableHeight, 0, strLineLayer, nLineColor);
//	acdbGetAdsName(ename, objId);
//	ads_ssadd(ename, ssname, ssname);
	objId = MakeText(tpt, strName, idTitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, nWidth);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);

	ads_polar(pt, 0, nWidth, pt);
	ads_polar(pt, -PI/2, cellHeight, tpt);
	objId = MakeLine(pt, TableHeight, 0, strLineLayer, nLineColor);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	objId = MakeText(tpt, strCount, idTitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, tWidth);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);

	ads_polar(pt, 0, tWidth, pt);
	ads_polar(pt, -PI/2, cellHeight, tpt);
	objId = MakeLine(pt, TableHeight, 0, strLineLayer, nLineColor);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
//	if (Comment) { //비고란을 그릴지 여부
//		ads_polar(pt, 0, cWidth, pt);
//		objId = MakeLine(pt, TableHeight, 0, strLineLayer, nLineColor);
//		acdbGetAdsName(ename, objId);
//		ads_ssadd(ename, ssname, ssname);
//		objId = MakeText(tpt, sComment, TitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, cWidth);
//		acdbGetAdsName(ename, objId);
//		ads_ssadd(ename, ssname, ssname);
//	}
	//내용 쓰기
	ads_polar(bpt, -PI/2, cellHeight+DOUBLELINEGAP, pt);
	cellHeight = dTextHeight+TEXTMARGIN;
	POS = SC.GetHeadPosition();
	while (POS) {
		SymbolInfo* SI = SC.GetNext(POS);
		ads_polar(pt, -PI/2, cellHeight, pt);
		ads_point_set(pt, tpt);
		
		//Draw Symbol....
	//	objId = InsertSymbolInCell(SI->Name, tpt, sWidth, cellHeight);//blockPt, TextHeight);
	//	acdbGetAdsName(ename, objId);
	//	ads_ssadd(ename, ssname, ssname);
		
		//Draw Symbol Name
	//	ads_polar(tpt, 0, sWidth, tpt);
	//	if (Language==0)
	//		objId = MakeText(tpt, SI->HanName, TextStyle, 0, TextHeight, TextLayer, TextColor, cellHeight, nWidth);
	//	else objId = MakeText(tpt, SI->EngName, TextStyle, 0, TextHeight, TextLayer, TextColor, cellHeight, nWidth);
		objId = MakeText(tpt, SI->Name, idTextStyle, 0, dTextHeight, strTextLayer, nTextColor, cellHeight, nWidth);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);

		//Draw Symbol Count
		ads_polar(tpt, 0, nWidth, tpt);
		CString Num;
		Num.Format(_T("%d"), SI->count); 
		objId = MakeText(tpt, Num, idTextStyle, 1, dTextHeight, strTextLayer, nTextColor, cellHeight, tWidth);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);

		//Draw Symbol Comment
	//	ads_polar(tpt, 0, tWidth, tpt);
	//	if (Comment) {
	//		objId = MakeText(tpt, SI->Comment, TextStyle, 0, TextHeight, TextLayer, TextColor, cellHeight, cWidth);
	//		acdbGetAdsName(ename, objId);
	//		ads_ssadd(ename, ssname, ssname);
	//	}
	}
	ads_point lpt;
	DragEntitiesProc(ssname, ipt, lpt, NORMAL_CURSOR, DRAG_MOVE);
	ads_ssfree(ssname);
	
	///////제거//////////////////////////////////////////////
	POS = SC.GetHeadPosition();
	while (POS) delete SC.GetNext(POS);
	SC.RemoveAll();

	ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), 0); 

	return true;
}

double GetTextWidth(const TCHAR* pszText, double dTextHeight, const AcDbObjectId& idStyle) 
{
	if (_tcslen(pszText)<1) return 0; 
	AcDbMText *pText = new AcDbMText;
	pText->setContents(pszText);
	pText->setTextHeight(dTextHeight);
	pText->setTextStyle(idStyle);
	double width = pText->actualWidth();
	delete pText;
	return width;
}

bool MakeSymbolList(const AcDbObjectIdArray& idarrBlkDef, bool bNested, SYMBOLINFO& SymbolList)
{
	if (idarrBlkDef.isEmpty()) return false;

	int nCount = idarrBlkDef.length();
	for (int i=0; i<nCount; i++) {
		int nCnt1=0, nCnt2=0;
		if (CountBlockRef(idarrBlkDef[i], nCnt1, nCnt2) != Acad::eOk) return false;

		TCHAR* temp; 
		AcDbBlockTableRecord* pRecord;
		if (acdbOpenObject(pRecord, idarrBlkDef[i], AcDb::kForRead) != Acad::eOk) return false;
		pRecord->getName(temp);
		CString strName(temp);
		pRecord->close();
		free(temp);

		SymbolInfo *SI = new SymbolInfo;
		SI->Name = strName;
		SI->count = bNested ? nCnt1+nCnt2 : nCnt1 ;

		SymbolList.AddTail(SI);
	}

	return true;
}

Acad::ErrorStatus CountBlockRef(const AcDbObjectId& idBlkDef, int& nCount1, int& nCount2)
{
	Acad::ErrorStatus es;

	AcDbObjectIdArray idarrBlkRef;
	if (!GetBlkRefIdArray(idBlkDef, idarrBlkRef)) return Acad::eInvalidInput;

	AcDbBlockReference* pRef;
	for (int i=0; i<idarrBlkRef.length(); i++) {
		es = acdbOpenObject(pRef, idarrBlkRef[i], AcDb::kForRead);
		if (es != Acad::eOk) return es;

		AcDbObjectId idTable = pRef->blockId();
		if (idTable == idBlkDef) {
			nCount1++;
			pRef->close();
			continue;
		}

		AcDbBlockTableRecord *pTable;
		es = acdbOpenObject(pTable, idTable, AcDb::kForRead);
		if (es == Acad::eNotThatKindOfClass) {
			nCount2++;
			pRef->close();
			continue;
		}
		else if (es != Acad::eOk) {
			pRef->close();
			return es;
		}

		TCHAR *buf; 
		es = pTable->getName(buf);
		if (es != Acad::eOk) {
			pTable->close();
			pRef->close();
			return es;
		}
		if (buf[0] == _T('*')) nCount1++;   
		else nCount2++;
		free(buf);
		pTable->close();

		pRef->close();
	}

//	int nCnt3=0, nCnt4=0;
//	if (countOpen4Block(idBlkDef, nCnt3, nCnt4)) {
//		nCount1 += nCnt3;
//		nCount2 += nCnt4;
//	}

	return Acad::eOk;
}

//문자를 주어진 높이와 정렬을 이용해서 Cell 안에 위치시켜준다
//bpt는 좌하단점임.
AcDbObjectId MakeText(ads_point bpt, CString text, AcDbObjectId idStyle,
					  int Align, double height, const TCHAR* LN, int LC,    
					  double cellHeight, double cellWidth)
{
	ads_point ipt;
	ads_point_set(bpt, ipt);
	ads_polar(ipt, PI/2, cellHeight/2, ipt); //Vertical Middle Point
	double width = GetTextWidth(text, height, idStyle);
	switch (Align) {
	case 0 : //left
		ads_polar(ipt, 0, height*0.4, ipt);	break;
	case 1 : //center
		ads_polar(ipt, 0, cellWidth/2, ipt);	break;
	case 2 : //right
		ads_polar(ipt, 0, cellWidth-height*0.4, ipt);	break;
	}
	AcDbText *pText=NULL;
	AcDbObjectId objId;
	pText = new AcDbText(asPnt3d(ipt),
					text,
					idStyle,
					height);
	switch (Align) {
	case 0 : pText->setHorizontalMode(AcDb::kTextLeft); break;
	case 1 : pText->setHorizontalMode(AcDb::kTextCenter); break;
	case 2 : pText->setHorizontalMode(AcDb::kTextRight); break;
	}
	pText->setVerticalMode(AcDb::kTextVertMid); 
	pText->setAlignmentPoint(asPnt3d(ipt));
	pText->setLayer(LN);
	pText->setColorIndex(LC);
	
	postToDb(pText, objId);
	pText->close();
	return objId;
}

//주어진 점을 기준으로 거리만큼 띄어진 선을 생성해서 추가한다. 
//mode : 1-수평선 생성  0-수직선 생성
AcDbObjectId MakeLine(ads_point spt, double dist, int mode,
					  const TCHAR* lpszLayer, 
					  int nColor,
					  const TCHAR* lpszLType) 
{
	ads_point ept;
	if (mode) ads_polar(spt, 0, dist, ept);
	else ads_polar(spt, -PI/2, dist, ept);
	AcDbLine *pLine = new AcDbLine(asPnt3d(spt), asPnt3d(ept));
	//pLine->setLayer("0");
	if (lpszLayer) pLine->setLayer(lpszLayer);
	if (nColor >= 0) pLine->setColorIndex(nColor);
	if (lpszLType) pLine->setLinetype(lpszLType);
	AcDbObjectId objId;
	postToDb(pLine, objId);
	pLine->close();
	return objId;
}

/*------------------------------------------------------------------------------*/