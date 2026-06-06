// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "Coord2TextDlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "postToDb.h"
//
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif
#include "TextStyleFunc.h"


bool DrawPoint(AcGePoint3d ptCenter, short nMode, double dSize);

void Coord2TextFunc()
{
	TCHAR szFormat[256], szLayer[64];	
	double dSize, dGap;
	int nPrec, nColor;
	BOOL bDetail;	//-- by iknow... 2005.11.25 --// 대화상자 상태 저장..
	bool bPosMark;
	AcDbObjectId idStyle;
	enum AcDb::TextHorzMode eHorzMode;
	enum AcDb::TextVertMode eVertMode;

	{// 설정값 초기화... - 추후에 이 값들을 미리 저장된 값으로 setting해주자.
		//strcpy(szFormat, "X좌표 : |x|\r\nY좌표 : |y|");
		_tcscpy(szFormat, _T("X=|x|, Y=|y|, Z=|z|"));	
		struct resbuf rbSize, rbPrec;
		ads_getvar(_T("TEXTSIZE"), &rbSize);	
		dSize = rbSize.resval.rreal;
		ads_getvar(_T("LUPREC"), &rbPrec);	
		nPrec = rbPrec.resval.rint;
		dGap = 1.0;
		bPosMark = false;

		idStyle = AcDbObjectId::kNull; // 이렇게 하면 dlg에서 알아서 현재 도면층을 찾는다.
		eHorzMode = AcDb::kTextLeft;
		eVertMode = AcDb::kTextBase;
		szLayer[0] = _T('\0'); // 이렇게 하면 dlg에서 알아서 현재 도면층을 찾는다.	
		nColor = 256; // by layer

#ifndef	_LADO_DEBUG_
		CpCoVariable varFormat(_T("Coord2Text\\Format"), false);	
		if (varFormat.Type() != CpCoVariable::VTNONE) _tcscpy(szFormat, varFormat);	
		CpCoVariable varSize(_T("Coord2Text\\Size"), false);	
		if (varSize.Type() != CpCoVariable::VTNONE) dSize = (double)varSize;
		CpCoVariable varGap(_T("Coord2Text\\Gap"), false);	
		if (varGap.Type() != CpCoVariable::VTNONE) dGap = (double)varGap;
		CpCoVariable varPrec(_T("Coord2Text\\Prec"), false);	
		if (varPrec.Type() != CpCoVariable::VTNONE) nPrec = (int)varPrec;
		CpCoVariable varPosMark(_T("Coord2Text\\PosMark"), false);	
		if (varPosMark.Type() != CpCoVariable::VTNONE) bPosMark = (int)varPosMark;

		CpCoVariable varStyle(_T("Coord2Text\\Style"), false);	
		if (varStyle.Type() != CpCoVariable::VTNONE) TS_String2Id(varStyle, idStyle);
		CpCoVariable varHorzMode(_T("Coord2Text\\HorzMode"), false);	
		if (varHorzMode.Type() != CpCoVariable::VTNONE) eHorzMode = (enum AcDb::TextHorzMode)(int)varHorzMode;
		CpCoVariable varVertMode(_T("Coord2Text\\VertMode"), false);	
		if (varVertMode.Type() != CpCoVariable::VTNONE) eVertMode = (enum AcDb::TextVertMode)(int)varVertMode;
		CpCoVariable varLayer(_T("Coord2Text\\Layer"), false);	
		if (varLayer.Type() != CpCoVariable::VTNONE) _tcscpy(szLayer, varLayer);	
		CpCoVariable varColor(_T("Coord2Text\\Color"), false);	
		if (varColor.Type() != CpCoVariable::VTNONE) nColor = (int)varColor;
//-- by iknow... 2005.11.25 --//	대화상자 상태 저장..
		CpCoVariable varDetail(_T("Coord2Text\\Detail"), false);	
		if (varDetail.Type() != CpCoVariable::VTNONE) bDetail = (int)varDetail;
#endif
	}

	TCHAR buf[64];	
	ads_rtos(dSize, -1, -1, buf);
	ads_printf(_T("\n>> 현재 설정: 문자크기 = %s, 정밀도 = %d, 줄간격 = %.0f%%, 십자표시 = %s, 입력내용 = \"%s\""),	
				buf, nPrec, dGap*100, (bPosMark?_T("On"):_T("Off")), szFormat);	

	int rc;
	ads_point pt_in;
	while (1) {

//-- by iknow... 2005.11.25 --//   엔터 입력시 대화상자 실행.
		ads_initget(0, _T("Dialog"));	
		rc = GetPoint(NULL, _T("\n>> 점 지정 또는 [대화상자(D)]: "), pt_in);	
		if (rc==RTKWORD || rc==RTNONE) {
//ads_initget(1, "Dialog");
//rc = ads_getpoint(NULL, "\n>> 점 지정 또는 [대화상자(D)]: ", pt_in);
//if (rc == RTKWORD) {
//
			//CTemporaryResourceOverride useThisDllResource; // for R14...
			CAcModuleResourceOverride useThisDllResource; // for R15...

			CCoord2TextDlg dlg;
			dlg.m_strTextFormat = szFormat;
			dlg.m_dTextSize = dSize;
			dlg.m_dLineGap = dGap*100;
			dlg.m_nTextPrec = nPrec;
			dlg.m_bPosMark = bPosMark;
			dlg.m_idStyle = idStyle;
			TCHAR buf[16];	
			if (GenJustify(eHorzMode, eVertMode, buf))
				dlg.m_strTextAlign = buf;
			dlg.m_strLayer = szLayer;
			dlg.m_nColor = nColor;
			dlg.m_bDetail = bDetail;	//-- by iknow... 2005.11.25 --// 대화상자 상태 저장..

			if (dlg.DoModal() != IDOK) continue;

			_tcscpy(szFormat, dlg.m_strTextFormat);	
			dSize = dlg.m_dTextSize;
			dGap = dlg.m_dLineGap*0.01;
			nPrec = dlg.m_nTextPrec;
			bPosMark = dlg.m_bPosMark;
			idStyle = dlg.m_idStyle;
			ExtractJustify(dlg.m_strTextAlign, eHorzMode, eVertMode);
			_tcscpy(szLayer, dlg.m_strLayer);	
			nColor = dlg.m_nColor;
			bDetail = dlg.m_bDetail;	//-- by iknow... 2005.11.25 --// 대화상자 상태 저장..

#ifndef	_LADO_DEBUG_
			CpCoVariable varFormat(_T("Coord2Text\\Format"), false);	
			if (szFormat[0]) varFormat = szFormat;
			CpCoVariable varSize(_T("Coord2Text\\Size"), false);	
			varSize = dSize;
			CpCoVariable varGap(_T("Coord2Text\\Gap"), false);	
			varGap = dGap;
			CpCoVariable varPrec(_T("Coord2Text\\Prec"), false);	
			varPrec = nPrec;
			CpCoVariable varPosMark(_T("Coord2Text\\PosMark"), false);	
			varPosMark = (int)bPosMark;

			CpCoVariable varStyle(_T("Coord2Text\\Style"), false);	
			TS_Id2String(idStyle, buf); varStyle = buf;
			CpCoVariable varHorzMode(_T("Coord2Text\\HorzMode"), false);	
			varHorzMode = (int)eHorzMode;
			CpCoVariable varVertMode(_T("Coord2Text\\VertMode"), false);	
			varVertMode = (int)eVertMode;
			CpCoVariable varLayer(_T("Coord2Text\\Layer"), false);	
			if (szLayer[0]) varLayer = szLayer;
			CpCoVariable varColor(_T("Coord2Text\\Color"), false);	
			varColor = nColor;
//-- by iknow... 2005.11.25 --//	대화상자 상태 저장..
			CpCoVariable varDetail(_T("Coord2Text\\Detail"), false);	
			varDetail = bDetail;
#endif
		}
		else if (rc != RTNORM) return;
		//else break;
		else {
			// 십자표시 그리기...
			if (bPosMark) DrawPoint(asPnt3d(pt_in), 2, dSize);

 //-- by iknow... 2005.11.25 --//	숫자반복 수정
			CString strText(szFormat);
			ads_rtos(pt_in[0], -1, nPrec, buf);
			strText.Replace(_T("|x|"), buf);	
			ads_rtos(pt_in[1], -1, nPrec, buf);
			strText.Replace(_T("|y|"), buf);	
			ads_rtos(pt_in[2], -1, nPrec, buf);
			strText.Replace(_T("|z|"), buf);	

			AcGePoint3d ptPos = asPnt3d(pt_in);
			AcDbText *pText = new AcDbText(ptPos, strText, idStyle, dSize);
			pText->setHorizontalMode(eHorzMode);
			pText->setVerticalMode(eVertMode);
			pText->setAlignmentPoint(ptPos);
			pText->setLayer(szLayer);
			pText->setColorIndex(nColor);
			if (postToDb(pText) != Acad::eOk) delete pText;
//
		}
	}

//	ads_point pt_out;
//	rc = ads_getpoint(pt_in, "\n>> 좌표값 문자 입력 지점 지정: ", pt_out);
//	if (rc != RTNORM) return;
/*
	// 십자표시 그리기...
	if (bPosMark)
		DrawPoint(asPnt3d(pt_in), 2, dSize);

	{
		char szTemp[256];
		strcpy(szTemp, szFormat);
		szFormat[0] = '\0';
		char *pos = strtok(szTemp, "|");
		while (pos) {
			if (strcmp(pos, "x")==0)
				ads_rtos(pt_in[0], -1, nPrec, buf);
			else if (strcmp(pos, "y")==0)
				ads_rtos(pt_in[1], -1, nPrec, buf);
			else if (strcmp(pos, "z")==0)
				ads_rtos(pt_in[2], -1, nPrec, buf);
			else strcpy(buf, pos);

			strcat(szFormat, buf);

			pos = strtok(NULL, "|");
		}
	}
*/
/*
	char *pos = strtok(szFormat, "\r\n");
	//AcGePoint3d ptPos = asPnt3d(pt_out);
	AcGePoint3d ptPos = asPnt3d(pt_in);
	while (pos) {
		AcDbText *pText = new AcDbText(ptPos, pos, idStyle, dSize);
		pText->setHorizontalMode(eHorzMode);
		pText->setVerticalMode(eVertMode);
		pText->setAlignmentPoint(ptPos);
		pText->setLayer(szLayer);
		pText->setColorIndex(nColor);
		if (postToDb(pText) != Acad::eOk) delete pText;

		ptPos -= AcGeVector3d(0, dGap*dSize, 0);
		pos = strtok(NULL, "\r\n");
	}
*/
/*
	{
		//AcGePoint3d ptPos = asPnt3d(pt_out);
		AcGePoint3d ptPos = asPnt3d(pt_in);

		AcDbText *pText = new AcDbText(ptPos, szFormat, idStyle, dSize);
		pText->setHorizontalMode(eHorzMode);
		pText->setVerticalMode(eVertMode);
		pText->setAlignmentPoint(ptPos);
		pText->setLayer(szLayer);
		pText->setColorIndex(nColor);
		if (postToDb(pText) != Acad::eOk) delete pText;
	}
*/
}
