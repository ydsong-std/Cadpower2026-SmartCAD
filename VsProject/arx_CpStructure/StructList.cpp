// StructList.cpp: implementation of the CStructList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "StructList.h"
#include <math.h>

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CVar.h"
//#include "CpVersion.h"
//#include "postToDb.h"			//-- by iknow... 2004.03.02 --//


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CStructList::CStructList()
{
	m_nCount = 0;
	m_nRow = 0;
	m_nCol = 0;
	m_strFontStyle.Empty();
//	m_dFontSize = 0.0;
	m_strDimStyle.Empty();
	m_strLayer.Empty();

	m_Item.SetSize(0, 8); // for B-type
	m_Type.SetSize(0, 8);

	m_strDwgPath = acpxDataLocation(8) + _T("\\Struct"); 
	m_strINIFile = acpxDataLocation(8) + _T("\\StructList.info"); 
	//m_strINIFile = m_strDwgPath + "List.info";
}

CStructList::~CStructList()
{

}

void CStructList::Run()
{
	ads_point fp,lp;

	while (1) {
		ads_printf(_T("\nlist를 그릴 영역 설정.")); 
		if (GetPoint(NULL, _T("\n영역 시작점 : "), fp)!=RTNORM) return; 
		if (GetCorner(fp, _T("\n영역 끝점 : "), lp)!=RTNORM) return; 

		ads_real temp;
		if (fp[X]>lp[X]) {temp = fp[X]; fp[X] = lp[X]; lp[X] = temp;}
		if (fp[Y]<lp[Y]) {temp = fp[Y]; fp[Y] = lp[Y]; lp[Y] = temp;}

		double width = lp[X] - fp[X]; 
		double height = fp[Y] - lp[Y];

		//ads_printf("\n>> %lf, %lf", width, height);
		if (CalcRatio(width, height)) {
			AfxMessageBox(_T("높이에 대한 폭의 비가 너무 작습니다."), MB_ICONSTOP | MB_OK); 
		}
		else break;
	}

	int oldvalue;
	VarGetShort(_T("osmode"), oldvalue); 
	VarSetShort(_T("osmode"), 0); 

	Draw(fp, lp);

	VarSetShort(_T("osmode"), oldvalue); 
}
/*
void CStructList::Parse(LPCTSTR data)
{
	char seps[] = "_";
	int count = 0;

	char* temp = strdup(data);
	char* token = strtok(temp, seps);
	while (token) {
		if (strcmp(token, " ") == 0) m_Item[count].Empty();
		else m_Item[count] = token;

		if (count==1) WatchType(m_Item[count]);

		token = strtok(NULL, seps);
		count++;
	}
	free(temp);
} // for A-type
*/
void CStructList::Parse(LPCTSTR data)
{
	m_Item.RemoveAll();

	TCHAR seps[] = _T("_"); 
	int count = 0;

	TCHAR* temp = _tcsdup(data); 
	TCHAR* token = _tcstok(temp, seps); 
	while (token) {
		if (_tcscmp(token, _T(" ")) == 0) m_Item.Add(_T("")); 
		else m_Item.Add(token);

		count = m_Item.GetUpperBound();
		if (count==1) WatchType(m_Item.GetAt(count));

		token = _tcstok(NULL, seps); 
	}
	free(temp);

	m_Item.FreeExtra();
} // for B-type

void CStructList::DrawBox(ads_point fp, ads_point lp, short color)
{
	ads_point pt1,pt2,pt3,pt4;
	pt1[X] = pt2[X] = fp[X]; pt1[Y] = pt4[Y] = fp[Y]; pt1[Z] = pt2[Z] = fp[Z];
	pt3[X] = pt4[X] = lp[X]; pt3[Y] = pt2[Y] = lp[Y]; pt3[Z] = pt4[Z] = lp[Z];
	AcGePoint3d point1 = asPnt3d(pt1);
	AcGePoint3d point2 = asPnt3d(pt2);
	AcGePoint3d point3 = asPnt3d(pt3);
	AcGePoint3d point4 = asPnt3d(pt4);
	AcDbLine *pLine1 = new AcDbLine(point1, point2);
	AcDbLine *pLine2 = new AcDbLine(point2, point3);
	AcDbLine *pLine3 = new AcDbLine(point3, point4);
	AcDbLine *pLine4 = new AcDbLine(point4, point1);
	PostToDb(pLine1, color);
	PostToDb(pLine2, color);
	PostToDb(pLine3, color);
	PostToDb(pLine4, color);
	pLine1->close();
	pLine2->close();
	pLine3->close();
	pLine4->close();
}

void CStructList::ArrayLine(ads_point pt, int dir, ads_real length, int count, ads_real gap)
{
	AcGePoint3d pt1, pt2;
	AcDbLine *pLine[30];
	if(dir==0){// horizontal array
		pt1.x = pt2.x = pt[X];
		pt1.y = pt[Y];
		pt2.y = pt[Y] - length;
		for(int i=0; i<count; i++){
			pLine[i] = new AcDbLine(pt1, pt2);
			PostToDb(pLine[i], 5);
			pLine[i]->close();
			pt1.x = pt2.x = pt2.x + gap;
		}
	}
	else {// vertical array
		pt1.y = pt2.y = pt[Y];
		pt1.x = pt[X];
		pt2.x = pt[X] + length;
		for(int i=0; i<count; i++){
			pLine[i] = new AcDbLine(pt1, pt2);
			PostToDb(pLine[i], 5);
			pLine[i]->close();
			pt1.y = pt2.y = pt2.y - gap;
		}
	}
}

AcDbLine* CStructList::OffsetLine(AcDbLine *pLine, int hor, int ver, ads_real gap)
{
	if(hor*ver!=0) return NULL;
	AcDbLine *pLine1 = AcDbLine::cast(pLine->clone());//'(AcDbLine*)pLine->clone();'도 됨.
	
	AcGeVector3d vector(hor*gap, ver*gap, 0.0);
	AcGeMatrix3d matrix;
	matrix.setToTranslation(vector);
	pLine1->transformBy(matrix);
	
/*	AcGePoint3d pt1 = pLine->startPoint();
	AcGePoint3d pt2 = pLine->endPoint();
	pt1.x = pt2.x = pt1.x + hor*gap;
	pt1.y = pt2.y = pt1.y + ver*gap;
	pLine1->setStartPoint(pt1);
	pLine1->setEndPoint(pt2);
*/	return pLine1;
}

void CStructList::DrawTrace(ads_point pt1, ads_point pt2, ads_real width)
{
	ads_point point[4];
	
	if(pt2[X] == pt1[X]) {
		if(pt2[Y] == pt1[Y]) return;
		point[0][X] = pt1[X] - width/2; point[0][Y] = pt1[Y]; point[0][Z] = pt1[Z];
		point[1][X] = pt1[X] + width/2; point[1][Y] = pt1[Y]; point[1][Z] = pt1[Z];
		point[2][X] = pt2[X] - width/2; point[2][Y] = pt2[Y]; point[2][Z] = pt2[Z];
		point[3][X] = pt2[X] + width/2; point[3][Y] = pt2[Y]; point[3][Z] = pt2[Z];
	}
	else {
		ads_real angle = atan((pt2[Y] - pt1[Y])/(pt2[X] - pt1[X]));
		ads_polar(pt1, angle + PI/2, width/2, point[0]);
		ads_polar(pt1, angle - PI/2, width/2, point[1]);
		ads_polar(pt2, angle + PI/2, width/2, point[2]);
		ads_polar(pt2, angle - PI/2, width/2, point[3]);
	}
	AcDbTrace *pTrace = new AcDbTrace(asPnt3d(point[0]), asPnt3d(point[1]), asPnt3d(point[2]), asPnt3d(point[3]));
	PostToDb(pTrace);
	pTrace->close();
}

void CStructList::SetDimstyle(ads_point fp, ads_point lp)
{
	Acad::ErrorStatus es;

	AcDbDimStyleTable *pTable;
	if (acdbCurDwg()->getDimStyleTable(pTable, AcDb::kForRead) != Acad::eOk) return;

	AcDbDimStyleTableRecord *pRecord;
	es = pTable->getAt(m_strDimStyle, pRecord, AcDb::kForWrite);
	if (es == Acad::eKeyNotFound) {
		pRecord = new AcDbDimStyleTableRecord;
		pRecord->setName(m_strDimStyle);
		acdbCurDwg()->getDimstyleData(pRecord);
	} else if (es != Acad::eOk) {
		pTable->close();
		return;
	}

//	AcDbDimStyleTable *pTable;
//	acdbCurDwg()->getDimStyleTable(pTable, AcDb::kForWrite);
//	AcDbDimStyleTableRecord *pRecord = new AcDbDimStyleTableRecord;
//	acdbCurDwg()->getDimstyleData(pRecord);

	ads_real height = (fp[Y] - lp[Y])/m_nRow;
	pRecord->setDimscale(height/10.0);
	pRecord->setDimsd1(Adesk::kFalse);
	pRecord->setDimsd2(Adesk::kFalse);
	pRecord->setDimse1(Adesk::kFalse);
	pRecord->setDimse2(Adesk::kFalse);
	//pRecord->setDimdec(1);
	pRecord->setDimupt(Adesk::kFalse);
//	pRecord->setDimtad(1);
	pRecord->setDimtih(Adesk::kFalse);
	pRecord->setDimexo(0.15);
	pRecord->setDimexe(0.15);

	pRecord->setDimgap(0.0);
	pRecord->setDimtad(Adesk::kFalse);
	pRecord->setDimtvp(1.2);
//	pRecord->setDimtix(Adesk::kTrue);
//	pRecord->setDimsoxd(Adesk::kTrue);

	pRecord->setDimasz(0.1);
	pRecord->setDimtxt(0.3);
	AcDbObjectId idStyle;
	GetTextStyleId(idStyle);
	pRecord->setDimtxsty(idStyle);

	if (es == Acad::eKeyNotFound) {
		AcDbObjectId recordId;
		pTable->upgradeOpen();
		pTable->add(recordId, pRecord);
	//	acdbCurDwg()->setDimstyleData(pRecord);
	}
	pTable->close();
	pRecord->close();
}

Acad::ErrorStatus CStructList::GetDimStyleId(AcDbObjectId& oId)
{
	Acad::ErrorStatus es;
	AcDbDimStyleTable *pTable;

	es = acdbCurDwg()->getDimStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return es;

	es = pTable->getAt(m_strDimStyle, oId);
	pTable->close();
	if (es != Acad::eOk) return es;

	return Acad::eOk;
}

Acad::ErrorStatus CStructList::GetTextStyleId(AcDbObjectId& oId)
{
	Acad::ErrorStatus es;
	AcDbTextStyleTable *pTable;
	
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return es;

	es = pTable->getAt(m_strFontStyle, oId);
	pTable->close();
	if (es != Acad::eOk) return es;

	return Acad::eOk;
}

void CStructList::DrawText(ads_point pt, const TCHAR *text , double height, short color) 
{
	DrawText(asPnt3d(pt), text, height, color);
}

void CStructList::DrawText(AcGePoint3d insPt, const TCHAR *text , double height, short color) 
{
	AcDbObjectId styleId;
	Acad::ErrorStatus es = GetTextStyleId(styleId);

	AcDbText *pText = new AcDbText(insPt, text, 
		es == Acad::eOk ? styleId : AcDbObjectId::kNull, height);
	pText->setHorizontalMode(AcDb::kTextMid);
	pText->setVerticalMode(AcDb::kTextTop);
	pText->setAlignmentPoint(insPt);
	PostToDb(pText, color);
	pText->close();
}

void CStructList::DrawMText(AcGePoint3d insPt, const TCHAR *text, double height, double width) 
{
	AcDbObjectId styleId;
	Acad::ErrorStatus es = GetTextStyleId(styleId);

	AcDbMText *pMText = new AcDbMText();
	if (es == Acad::eOk) pMText->setTextStyle(styleId);
	pMText->setAttachment(AcDbMText::kMiddleCenter);
	pMText->setLocation(insPt);
	pMText->setContents(text);
	pMText->setTextHeight(height);
	PostToDb(pMText);
	//pMText->close();
	//pMText->setWidth(width);
	double actwidth = 1.1*(pMText->actualWidth());//이걸 PostToDb전에 하면 잘못된 값이 온다.
	while(actwidth-width>(0.05)*width) {
		height *= 0.9;
		pMText->setTextHeight(height);
		actwidth = 1.1*(pMText->actualWidth());
	}
	
	//PostToDb(pMText);
	pMText->close();
	//return pMText->actualWidth();
}


//-- by iknow... 2004.03.02 --//	버그 수정된 외부 함수로 수정.
Acad::ErrorStatus CStructList::PostToDb(AcDbEntity *pEnt)
{
	if (!m_strLayer.IsEmpty()) pEnt->setLayer(m_strLayer);

	postToDb(pEnt);

	return Acad::eOk;
}
Acad::ErrorStatus CStructList::PostToDb(AcDbEntity *pEnt, short color)
{
	pEnt->setColorIndex(color);

	return postToDb(pEnt);
}

//
//Acad::ErrorStatus CStructList::PostToDb(AcDbEntity *pEnt)
//{
//	if (!m_strLayer.IsEmpty()) pEnt->setLayer(m_strLayer);
//	AcDbBlockTable *pBlockTable;
//	acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	AcDbBlockTableRecord *pBlockTableRecord;
//	pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
//	pBlockTable->close();
//	AcDbObjectId eId;
//	pBlockTableRecord->appendAcDbEntity(eId, pEnt);
//	pBlockTableRecord->close();
//	return Acad::eOk;
//}
//
//Acad::ErrorStatus CStructList::PostToDb(AcDbEntity *pEnt, short color)
//{
//	pEnt->setColorIndex(color);
//	return PostToDb(pEnt);
//}

////////////////////////////////////////////////////////////////////////////
