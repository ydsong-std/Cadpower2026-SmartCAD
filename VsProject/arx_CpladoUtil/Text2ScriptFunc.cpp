// made by lado

#include "StdAfx.h"
#include "StdArx.h"
//#include "postToDb.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif

bool Text2ScriptSub(AcDbObjectId idText, bool bUpText, double dRatio);

void Text2ScriptFunc()
{
	ads_name ssname;
	struct resbuf *pRbF = ads_buildlist(
						//	-4, "<OR",
							RTDXF0, _T("TEXT"),	
						//	RTDXF0, "MTEXT",
						//	-4, "OR>", 
							RTNONE);
	int rc = ads_ssget(NULL, NULL, NULL, pRbF, ssname);
	ads_relrb(pRbF);
	if (rc != RTNORM) { ads_ssfree(ssname); return; }

	bool bUpText;
	{ // 설정값 초기화...
#ifdef	_LADO_DEBUG_
		static bool sbUpText = true;
#else
		bool sbUpText = true;

		CpCoVariable varUpText(_T("Text2Script\\UpText"), false);	
		if (varUpText.Type() != CpCoVariable::VTNONE) sbUpText = (int)varUpText;
#endif

		TCHAR prompt[64];	
		TCHAR kword[132];	
		if (sbUpText) _tcscpy(prompt, _T("\n>> 위첨자(Up)/아래첨자(Down) <위첨자>: "));	
		else _tcscpy(prompt, _T("\n>> 위첨자(Up)/아래첨자(Down) <아래첨자>: "));	

		ads_initget(0, _T("Up Down"));	
		rc = ads_getkword(prompt, kword);
		if (rc == RTNONE) _tcscpy(kword, sbUpText ? _T("Up") : _T("Down"));	
		else if (rc != RTNORM) { ads_ssfree(ssname); return; }

		if (_tcsicmp(kword, _T("Up"))==0) bUpText = true;	
		else bUpText = false;

		sbUpText = bUpText;

#ifndef	_LADO_DEBUG_
		varUpText = (int)sbUpText;
#endif
	}

	double dRatio;
	{ // 설정값 초기화...
#ifdef	_LADO_DEBUG_
		static double sdRatio = 0.5;
#else
		double sdRatio = 0.5;

		CpCoVariable varRatio(_T("Text2Script\\Ratio"), false);	
		if (varRatio.Type() != CpCoVariable::VTNONE) sdRatio = (double)varRatio;
#endif

		TCHAR prompt[64];	
		_stprintf(prompt, _T("\n>> 첨자 비율 입력 <%.0f%%>: "), sdRatio*100.0);	

		rc = ads_getreal(prompt, &dRatio);
		if (rc == RTNONE) dRatio = sdRatio;
		else if (rc != RTNORM) return;
		else dRatio /= 100.0;

		sdRatio = dRatio;

#ifndef	_LADO_DEBUG_
		varRatio = sdRatio;
#endif
	}

	Adesk::Int32 lCount = 0l;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);

	ads_name ename;
	AcDbObjectId idObj;
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		if (acdbGetObjectId(idObj, ename) != Acad::eOk) continue;

		if (!Text2ScriptSub(idObj, bUpText, dRatio)) {
			ads_printf(_T("\n>> [Error] in Text2ScriptSub.."));	
			continue;
		}
	}

	ads_ssfree(ssname);
}
/*
bool Text2ScriptSub(AcDbObjectId idText, bool bUpText, double dRatio)
{
	AcDbEntity *pEnt;
	if (acdbOpenObject(pEnt, idText, AcDb::kForWrite) != Acad::eOk) return false;

	if (pEnt->isKindOf(AcDbText::desc())) {
		AcDbText *pText1 = AcDbText::cast(pEnt);

		CString temp;
		char* buf = pText1->textString(); temp = buf; free(buf);
		int nPos = temp.Find(".");
		if (nPos < 0 || !isdigit(temp[0])) { pText1->close(); return false; }

		pText1->setTextString(temp.Left(nPos+1));
		AcGePoint3d posPt = pText1->position();
//		AcDb::TextHorzMode oldMode = pText1->horizontalMode();
		pText1->setHorizontalMode(AcDb::kTextRight);
		pText1->setAlignmentPoint(posPt);
		pText1->close();

// 이처럼 pText1을 닫았다 열어야만 그의 새로운 position을 연산하여 갱신하게 된다.
		if (acdbOpenObject(pEnt, idText, AcDb::kForWrite) != Acad::eOk) return false;

		AcDbText *pText3 = AcDbText::cast(pEnt);
	//	if (pText3==NULL) { ads_ssfree(ssname); pObj->close(); return; }
		AcGePoint3d newPt(posPt.x + (pText3->alignmentPoint()).x - (pText3->position()).x, 
							posPt.y,
							posPt.z);
		pText3->setAlignmentPoint(newPt);
		double dHeight = pText3->height();
		pText3->close();

		AcGePoint3d insPt(newPt.x + dRatio * 0.5 * dHeight, // 모양을 위해 조절할 수 있다.
							posPt.y + (bUpText ? (1.0-dRatio) * dHeight : 0.0),
							posPt.z);
		AcDbText * pText2
			= new AcDbText(insPt, temp.Mid(nPos+1), 
							AcDbObjectId::kNull, dHeight * dRatio);
		if (postToDb(pText2) != Acad::eOk) delete pText2;
	}

	return true;
}
*/
bool Text2ScriptSub(AcDbObjectId idText, bool bUpText, double dRatio)
{
	AcDbEntity *pEnt;
	if (acdbOpenObject(pEnt, idText, AcDb::kForWrite) != Acad::eOk) return false;

	if (pEnt->isKindOf(AcDbText::desc())) {
		AcDbText *pText1 = AcDbText::cast(pEnt);

		CString temp;
		TCHAR* buf = pText1->textString(); temp = buf; free(buf);	
		int nPos = temp.Find(_T("."));	
		//if (nPos < 0 || !isdigit(temp[0])) { pText1->close(); return false; }
		if (nPos < 0 || (!_istdigit(temp[0]) && temp[0] != _T('-'))) { pText1->close(); return false; } // 첫글자로 '-'허용.	

		int nUnit = 0;
		int j;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for (j=0; j<temp.GetLength(); j++)
			if (_istalpha(temp[j])) break;	

		if (nPos > j) { pText1->close(); return false; }
		nUnit = temp.GetLength() - j; // 뒤에서부터의 index로...

//-- by iknow... 2004.11.19 --//
		AcDbExtents ext0;
		pText1->getGeomExtents(ext0);
		pText1->setHorizontalMode(AcDb::kTextLeft);
		pText1->setVerticalMode(AcDb::kTextBase);
		pText1->setPosition(ext0.minPoint());
		AcDbObjectId idStyle = pText1->textStyle();
		AcDbObjectId idLayer = pText1->layerId();
		double dHeight = pText1->height();
		pText1->setTextString(temp.Left(nPos+1));
//
		AcDbExtents ext1;
		pText1->getGeomExtents(ext1);
		pText1->close();

		AcGePoint3d ptScr(ext1.maxPoint().x,
							ext1.minPoint().y + (bUpText ? (1.0-dRatio) * dHeight : 0.0),
							ext1.maxPoint().z);

	//	AcGePoint3d insPt(newPt.x + dRatio * 0.5 * dHeight, // 모양을 위해 조절할 수 있다.
	//						posPt.y + (bUpText ? (1.0-dRatio) * dHeight : 0.0),
	//						posPt.z);

		AcDbText *pText2
			= new AcDbText(ptScr, temp.Mid(nPos+1, temp.GetLength()-nPos-1-nUnit), 
							idStyle, dHeight * dRatio);
		pText2->setLayer(idLayer);	//-- by iknow... 2004.11.19 --//

		AcDbExtents ext2;
		pText2->getGeomExtents(ext2);
		if (postToDb(pText2) != Acad::eOk) delete pText2;

		if (nUnit > 0) {
			CString strUnit = temp.Right(nUnit);

			CString str1, str2;
			if (_istdigit(strUnit.GetAt(strUnit.GetLength()-1))) {	
				str1 = strUnit.Left(strUnit.GetLength()-1);
				str2 = strUnit.Right(1);
			} else str1 = strUnit;

			AcGePoint3d ptUnit(ext2.maxPoint().x + 0.2 * dHeight, // 모양을 위해 조절할 수 있다.
								ext1.minPoint().y,
								ext2.maxPoint().z);
			AcDbText *pText3 = new AcDbText(ptUnit, str1, idStyle, dHeight);
			pText3->setLayer(idLayer);	//-- by iknow... 2004.11.19 --//

			AcDbExtents ext3;
			pText3->getGeomExtents(ext3);
			if (postToDb(pText3) != Acad::eOk) delete pText3;

			if (!str2.IsEmpty()) {
				AcGePoint3d ptPow(ext3.maxPoint().x,
									ext3.minPoint().y + (1.0-dRatio) * dHeight,
									ext3.maxPoint().z);
				AcDbText *pText4 = new AcDbText(ptPow, str2, idStyle, dHeight * dRatio);
				if (postToDb(pText4) != Acad::eOk) delete pText4;
			}
		}
	}

	return true;
}
