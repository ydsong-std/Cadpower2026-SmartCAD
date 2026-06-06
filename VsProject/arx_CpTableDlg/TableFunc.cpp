// made by lado

#include "stdafx.h"
//#include "stdarx.h"
#include "DragEntity.h"
#include "TableFunc.h"
#include "acestext.h"


//#include "postToDb.h"	//-- by iknow... 2006.5.4 --//


/*------------------------------------------------------------------------------*/

double GetTextWidth(const TCHAR* pszText, double dTextHeight, const AcDbObjectId& idStyle); // 
AcDbObjectId MakeText(ads_point bpt, const TCHAR* text, const struct resbuf* pRbXData, 
					  AcDbObjectId idStyle, double height, int HAlign, int VAlign,
					  const TCHAR* LN, int LC, 
					  double cellHeight, double cellWidth,
					  double HMargin, double VMargin);
AcDbObjectId MakeText(struct ladoCell *pCell, int nRow, int nCol,
					  ads_point bpt, double cellHeight, double cellWidth,
					  double HMargin, double VMargin);
AcDbObjectId MakeLine(ads_point spt, double dist, int mode,
					  const TCHAR* lpszLayer = NULL, 
					  int nColor = -1,
					  const TCHAR* lpszLType = NULL); 

//-- by iknow... 2004.02.28 --//	버그 수정하여 별도 파일로 추가...
//Acad::ErrorStatus postToDb(AcDbEntity *pEnt, AcDbObjectId& idObj);


BOOL DrawTable(ladoTable& table
			   , double dHMargin, double dVMargin
			   , int nDLineIndex
			   , const TCHAR* lpszLayer // for table line  
			   , int nColor // for table line
			   , const TCHAR* lpszLType // for table line  
			   )
{
	int nRow = table.GetSize();
	if (nRow < 1) return FALSE;

	ads_point bpt, pt, tpt, ipt;
	int status = GetPoint(NULL, _T("\n삽입점: "), bpt); 
	ads_point_set(bpt, ipt);
	if (status != RTNORM) return false;

	AcDbObjectId objId;
	AcDbObjectIdArray idArr;
	int i, j;
	int nCol = table[0]->GetSize(); // 맨 상위 record의 field 개수로 처리.. 바꾸든지..
	if (nCol < 1) return FALSE;

	// arrWidth, arrHeight 초기화...
	double *arrWidth = new double[nCol];
	double *arrHeight = new double[nRow];
	for (i=0; i<nCol; i++) arrWidth[i] = 0.0;
	for (i=0; i<nRow; i++) arrHeight[i] = 0.0;

	for (j=0; j<nRow; j++) {
		ladoRecord *pRec = table[j];
		int nTemp = pRec->GetSize();

		double dWidth, dHeight;
		for (i=0; i<nTemp; i++) {
			dHeight = pRec->GetAt(i)->dHeight;
			dWidth = GetTextWidth(pRec->GetAt(i)->strData, dHeight, pRec->GetAt(i)->idStyle);
			
			if (dWidth > arrWidth[i]) arrWidth[i] = dWidth;
			if (dHeight > arrHeight[j]) arrHeight[j] = dHeight;
		}
	}

/*	//"범례" 쓰기
	ads_polar(bpt, -PI/2, TitleHeight, bpt);
	AcDbText *pText=NULL;
	pText = new AcDbText(asPnt3d(bpt),
					strTitle,
					idTitleStyle,
					TitleHeight);
	//pText->setLayer("0"); // 이거 그냥 놔두나...?
	pText->setLayer(TextLayer);
	pText->setColorIndex(TextColor);
	postToDb(pText, objId);
	pText->close();
	idArr.append(objId);
	ads_polar(bpt, -PI/2, 0.5*dVMargin, bpt); //표가 그려질 첫 위치
*/
	// 선 긋기...
	double dTableWidth = 0.0, dTableHeight = 0.0;
	for (i=0; i<nCol; i++) { arrWidth[i] += dHMargin; dTableWidth += arrWidth[i]; }
	for (i=0; i<nRow; i++) { arrHeight[i] += dVMargin; dTableHeight += arrHeight[i]; }
	double DOUBLELINEGAP = dVMargin/10;
	if (nDLineIndex >= 0 && nDLineIndex < nRow) dTableHeight += DOUBLELINEGAP;

	// 수평선..
	ads_point_set(bpt, pt);
	objId = MakeLine(pt, dTableWidth, 1, lpszLayer, nColor, lpszLType); // 맨 윗줄
	idArr.append(objId);

	for (i=0; i<nRow; i++) {
		ads_polar(pt, -PI/2, arrHeight[i], pt);
		objId = MakeLine(pt, dTableWidth, 1, lpszLayer, nColor, lpszLType);
		idArr.append(objId);

		if (i==nDLineIndex) { // 표제와 내용 사이의 두줄..
			ads_polar(pt, -PI/2, DOUBLELINEGAP, pt);
			objId = MakeLine(pt, dTableWidth, 1, lpszLayer, nColor, lpszLType);
			idArr.append(objId);
		}
	}
	// 수직선..
	ads_point_set(bpt, pt);
	objId = MakeLine(pt, dTableHeight, 0, lpszLayer, nColor, lpszLType); // 맨 왼쪽 줄
	idArr.append(objId);

	for (i=0; i<nCol; i++) {
		ads_polar(pt, 0, arrWidth[i], pt);
		objId = MakeLine(pt, dTableHeight, 0, lpszLayer, nColor, lpszLType);
		idArr.append(objId);
	}

	// 내용 쓰기...
	ads_point_set(bpt, pt);
	for (j=0; j<nRow; j++) {
		ladoRecord *pRec = table[j];
		int nTemp = pRec->GetSize();

		ads_polar(pt, -PI/2, arrHeight[j], pt);
		ads_point_set(pt, tpt);

		for (i=0; i<nTemp; i++) {
		//	objId = MakeText(tpt, pRec->GetAt(i)->strData, pRec->GetAt(i)->pRbXData,
		//					pRec->GetAt(i)->idStyle, pRec->GetAt(i)->dHeight,
		//					pRec->GetAt(i)->nAlign,
		//					pRec->GetAt(i)->strLayer, pRec->GetAt(i)->nColor,
		//					arrHeight[j], arrWidth[i]);
			objId = MakeText(pRec->GetAt(i), j, i, tpt, arrHeight[j], arrWidth[i], dHMargin, dVMargin);
			idArr.append(objId);

			ads_polar(tpt, 0, arrWidth[i], tpt);
		}
	}

	// arrWidth, arrHeight 삭제...
	if (arrWidth) delete [] arrWidth;
	if (arrHeight) delete [] arrHeight;

	// Drag 효과..
	ads_point lpt;
	DragEntitiesProc(idArr, ipt, lpt, NORMAL_CURSOR, DRAG_MOVE);

	return TRUE;
}

// 문자의 폭을 계산해서 return한다.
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

Acad::ErrorStatus RegAppID(const TCHAR* pszAppID)  
{
	if (!pszAppID) return Acad::eInvalidInput;

	Acad::ErrorStatus es = Acad::eOk;

	AcDbRegAppTable* pTable;
	acdbCurDwg()->getRegAppTable(pTable, AcDb::kForRead);
	if (!pTable->has(pszAppID)) {
		AcDbRegAppTableRecord* pRecord = new AcDbRegAppTableRecord;
		es = pRecord->setName(pszAppID);
		if (es != Acad::eOk) { pTable->close(); return es; }
		es = pTable->upgradeOpen();
		es = pTable->add(pRecord);
		if (es == Acad::eOk) pRecord->close();
		else delete pRecord;
	}

	pTable->close();
	return es;
}

AcDbObjectId MakeText(struct ladoCell *pCell, int nRow, int nCol,
					  ads_point bpt, double cellHeight, double cellWidth,
					  double HMargin, double VMargin)
{
	if (RegAppID(CP_TABLE_APPID) != Acad::eOk) return AcDbObjectId::kNull;

	struct resbuf *pTemp = NULL;
	if (pCell->pRbXData) {
		pTemp = pCell->pRbXData;
		while (pTemp->rbnext) pTemp = pTemp->rbnext;
	}
	else {
		pCell->pRbXData = ads_newrb(AcDb::kDxfRegAppName);
		pCell->pRbXData->resval.rstring = _tcsdup(CP_TABLE_APPID);  
		pTemp = pCell->pRbXData;
	}

	pTemp->rbnext = ads_newrb(kDxfXdCpTable);
	pTemp->rbnext->resval.rlname[0] = nRow;
	pTemp->rbnext->resval.rlname[1] = nCol;
	pTemp->rbnext->rbnext = NULL; // 안해도 되겠지...만...

	return MakeText(bpt, pCell->strData, pCell->pRbXData,
					pCell->idStyle, pCell->dHeight, pCell->nHAlign, pCell->nVAlign,
					pCell->strLayer, pCell->nColor,
					cellHeight, cellWidth,
					HMargin, VMargin);
}

//문자를 주어진 높이와 정렬을 이용해서 Cell 안에 위치시켜준다
//bpt는 좌하단점임.
AcDbObjectId MakeText(ads_point bpt, const TCHAR* text, const struct resbuf* pRbXData, 
					  AcDbObjectId idStyle, double height, int HAlign, int VAlign,
					  const TCHAR* LN, int LC, 
					  double cellHeight, double cellWidth,
					  double HMargin, double VMargin)
{
	ads_point ipt;
	ads_point_set(bpt, ipt);
//	double width = GetTextWidth(text, height, idStyle);

	switch (HAlign) { // Horizontal Align..
	case 0 : // left
		ads_polar(ipt, 0, 0.5*HMargin, ipt); break;
	case 1 : // center
		ads_polar(ipt, 0, 0.5*cellWidth, ipt); break;
	case 2 : // right
		ads_polar(ipt, 0, cellWidth-0.5*HMargin, ipt); break;
	}

	switch (VAlign) { // Vertical Align..
	case 0: // base
		ads_polar(ipt, PI/2, 0.5*VMargin, ipt); break;
	case 1: // bottom
		ads_polar(ipt, PI/2, 0.5*VMargin, ipt); break;
	case 2: // vertmid
		ads_polar(ipt, PI/2, 0.5*cellHeight, ipt); break;
	case 3: // top
		ads_polar(ipt, PI/2, cellHeight-0.5*VMargin, ipt); break;
	}

	AcDbText *pText=NULL;
	AcDbObjectId objId;
	pText = new AcDbText(asPnt3d(ipt), text, idStyle, height);

	switch (HAlign) {
	case 0 : pText->setHorizontalMode(AcDb::kTextLeft); break;
	case 1 : pText->setHorizontalMode(AcDb::kTextCenter); break;
	case 2 : pText->setHorizontalMode(AcDb::kTextRight); break;
	}
	switch (VAlign) {
	case 0 : pText->setVerticalMode(AcDb::kTextBase); break;
	case 1 : pText->setVerticalMode(AcDb::kTextBottom); break;
	case 2 : pText->setVerticalMode(AcDb::kTextVertMid); break;
	case 3 : pText->setVerticalMode(AcDb::kTextTop); break;
	}
	pText->setAlignmentPoint(asPnt3d(ipt));
	pText->setLayer(LN);
	pText->setColorIndex(LC);

	if (pRbXData)
		pText->setXData(pRbXData);
		//ads_printf("\n%s", acadErrorStatusText(pText->setXData(pRbXData))); // for debug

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

//-- by iknow... 2004.02.28 --//	버그 수정하여 별도 파일로 추가...
//Acad::ErrorStatus postToDb(AcDbEntity *pEnt, AcDbObjectId& idObj)
//{
//	Acad::ErrorStatus es;
//	AcDbBlockTable *pBlockTable;
//	es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	if (es != Acad::eOk) return es;
//
//	AcDbBlockTableRecord *pBlockTableRecord;
//	es = pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
//	pBlockTable->close();
//	if (es != Acad::eOk) return es;
//
//	es = pBlockTableRecord->appendAcDbEntity(idObj, pEnt);
//	pBlockTableRecord->close();
//	return es;
//}


/*------------------------------------------------------------------------------*/

BOOL ExtractTable(const AcDbObjectIdArray& idArr, ladoTable& table)
{
	int nCount = idArr.length();
	if (nCount < 1) return FALSE;

	table.SetSize(0, 8);

	ladoCell* pCell;
	ladoRecord* pRec;
	AcDbEntity* pEnt;
	struct resbuf* pRb;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<nCount; i++) {
		if (acdbOpenObject(pEnt, idArr[i], AcDb::kForRead) != Acad::eOk) continue;

		pRb = pEnt->xData(CP_TABLE_APPID);
		if (!pRb) { pEnt->close(); continue; }

		struct resbuf* pRbTemp = pRb;
		while (pRbTemp->rbnext)
			pRbTemp = pRbTemp->rbnext;
		if (pRbTemp->restype != kDxfXdCpTable) { ads_relrb(pRb); pEnt->close(); continue; }

		int nRow = pRbTemp->resval.rlname[0], nCol = pRbTemp->resval.rlname[1];
	//	ads_relrb(pRb);

		if (nRow > table.GetUpperBound() || !table.GetAt(nRow)) {
			pRec = new ladoRecord;
			pRec->SetSize(0, 8);
			table.SetAtGrow(nRow, pRec);
		} else pRec = table.GetAt(nRow);

		if (nCol > pRec->GetUpperBound() || !pRec->GetAt(nCol)) {
			pCell = new ladoCell;
			pRec->SetAtGrow(nCol, pCell);
		} else pCell = pRec->GetAt(nCol);

		if (pEnt->isKindOf(AcDbText::desc())) {
			AcDbText* pText = AcDbText::cast(pEnt);
			TCHAR* string = pText->textString(); pCell->strData = string; free(string); 
			if (pRb->rbnext != pRbTemp) { 
				ads_relrb(pRbTemp);
				pRb->rbnext = NULL;
				pCell->pRbXData = pRb;
			} else {
				ads_relrb(pRb);
				pCell->pRbXData = NULL;
			}
			pCell->idStyle = pText->textStyle();
			pCell->dHeight = pText->height();
			pCell->nHAlign = (int)pText->horizontalMode();
			pCell->nVAlign = (int)pText->verticalMode();
			TCHAR* layer = pText->layer(); pCell->strLayer = layer; free(layer); 
			pCell->nColor = pText->colorIndex();
		}
//		else if (pEnt->isKindOf(AcDbMText::desc())) {
//			;
//		}

		pEnt->close();
	}

	nCount = table.GetSize();
	for (i=0; i<nCount; i++) table.GetAt(i)->FreeExtra();
	table.FreeExtra();

	return TRUE;
}
