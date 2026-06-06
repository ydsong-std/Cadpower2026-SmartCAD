// CpDbMatchDimension.cpp: implementation of the CpDbMatchDimension class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpDbMatch.h"

#include "CpMetaData.h"
#include "math.h" // fabs();

//-- by iknow... 2007.5.2 --// CpMacro.h 사용..
//#define PI      ((double)3.14159265358979323846)

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

const double CpDbMatchDimension::m_dDimTol = input.m_dDimTol;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbMatchDimension::CpDbMatchDimension()
{
	m_bIsUnnec = false;
}

CpDbMatchDimension::~CpDbMatchDimension()
{

}

int CpDbMatchDimension::RunMatch(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt)
{
	int ret = 0;
	
	if (pTarEnt->isKindOf( pSrcEnt->isA() ) == Adesk::kTrue) {
		if (!MatchProperty(pSrcEnt, pTarEnt)) ret |= 1;
		if (!MatchLayer(pSrcEnt, pTarEnt)) ret |= 2;
		if (!MatchColor(pSrcEnt, pTarEnt)) ret |= 4;
		if (!MatchLinetype(pSrcEnt, pTarEnt)) ret |= 8;
	}/*
	else if (pTarEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
		pTarEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) {
		if (!MatchProperty(pSrcEnt, pTarEnt)) ret |= 1;
		if (!MatchLayer(pSrcEnt, pTarEnt)) ret |= 2;
		if (!MatchColor(pSrcEnt, pTarEnt)) ret |= 4;
		if (!MatchLinetype(pSrcEnt, pTarEnt)) ret |= 8;

		if (ret & 1 && ret & 2) ret = -1; // 무척 중요한 가정이다...
		else ret |= 16; // explode dim에 대한 임시 check...
	}*/ // for CP
	else ret = -1;

	return ret;
}

bool CpDbMatchDimension::MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
//	acutPrintf("\n[PROPERTY] CpDbMatchDimension::MatchProperty()");

	if( pSourceEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue &&
		pTargetEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue )
	{
		AcDbDimension *pDim1 = (AcDbDimension *)pSourceEnt;
		AcDbDimension *pDim2 = (AcDbDimension *)pTargetEnt;

		// Dim text와 Dim 객체 클래스를 비교하는 것으로 property 비교를 마무리 한다.
		double measure1, measure2;
		pDim1->measurement(measure1);
		pDim2->measurement(measure2);

		// Dim text를 precision을 고려하여 비교한다.
		if (pSourceEnt->isKindOf(AcDb2LineAngularDimension::desc()) == Adesk::kTrue ||
			pSourceEnt->isKindOf(AcDb3PointAngularDimension::desc()) == Adesk::kTrue) {
			measure1 = measure1*180.0/PI; // radian to degree...
			measure2 = measure2*180.0/PI; // radian to degree...
			double div = 1.0;

			int prec;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
			for (prec = pDim1->dimadec(); prec>0; prec--) div *= 0.1;
			measure1 = long((measure1 + 0.5*div) / div) * div;
			div = 1.0;
			for (prec = pDim2->dimadec(); prec>0; prec--) div *= 0.1;
			measure2 = long((measure2 + 0.5*div) / div) * div;
		}
		else {
			double div = 1.0;

			int prec;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
			for (prec = pDim1->dimdec(); prec>0; prec--) div *= 0.1;
			measure1 = long((measure1 + 0.5*div) / div) * div;
			div = 1.0;
			for (prec = pDim2->dimdec(); prec>0; prec--) div *= 0.1;
			measure2 = long((measure2 + 0.5*div) / div) * div;
		}

		if (pDim1->isA() == pDim2->isA()) {
			if (fabs(measure1 - measure2) <= AcGeContext::gTol.equalPoint())
				return true;
			// CheckFurther()에서 불필요한 객체를 가려내기 위한 filtering 장치..
			else if (fabs(measure1 - measure2) > m_dDimTol) m_bIsUnnec = true;
			// 이 비교값은 바뀔 수 있다. 변수로 빼는 것도...
		}

		// Dimaso, Dimcen은 시스템 변수 차원에서 체크하는 것으로 한다.
	}
	else if (pTargetEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
			pTargetEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
	{
		AcDbDimension *pDim = (AcDbDimension *)pSourceEnt;
		double measure;
		CString buf1, buf2;
		int prec;
		double div = 1.0;
		pDim->measurement(measure);
		if (pSourceEnt->isKindOf(AcDb2LineAngularDimension::desc()) == Adesk::kTrue ||
			pSourceEnt->isKindOf(AcDb3PointAngularDimension::desc()) == Adesk::kTrue) {
			measure = measure*180.0/PI; // radian to degree...
			prec = pDim->dimadec();
		}
		else prec = pDim->dimdec();
			
		for (;prec>0; prec--) div *= 0.1;
		measure = long((measure + 0.5*div) / div) * div;

		TCHAR *content = NULL;	
		if (pTargetEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue) 
			content = AcDbText::cast(pTargetEnt)->textString();
		else if (pTargetEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
			content = AcDbMText::cast(pTargetEnt)->contents();

		if (content) {
			buf2 = content;		// x64...
			delete content;
		}
		else return false;

		// MText에서 숫자 정보만 걸러냄...
		buf2.Remove(_T('{')); buf2.Remove(_T('}'));	
		while (!_istdigit(buf2[buf2.GetLength()-1])) {	
			buf2.Delete(buf2.GetLength()-1);
			if (buf2.GetLength() == 0) break;
		}
		if (buf2.Right(2) == _T("°")) buf2.Delete(buf2.GetLength()-2, 2);	

		int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for (i=buf2.GetLength()-1; i>=0; i--) 
			if (!_istdigit(buf2[i]) && buf2[i] != _T('.') && buf2[i] != _T(',')) break;	
		buf2.Delete(0, i+1);
		buf2.Remove(_T(','));	
		double textmeasure = _tstof(buf2);

		if (fabs(textmeasure - measure) <= AcGeContext::gTol.equalPoint())
			return true;
		else if (fabs(textmeasure - measure) > m_dDimTol) m_bIsUnnec = true;
	/*	
		// prec에 맞게 써준다.
		CString format;
		if (pSourceEnt->isKindOf(AcDbDiametricDimension::desc()) == Adesk::kTrue) 
			format.Format("\\U+2205%%.%df", prec);
		else if (pSourceEnt->isKindOf(AcDbRadialDimension::desc()) == Adesk::kTrue) 
			format.Format("R%%.%df", prec);
		else if (pSourceEnt->isKindOf(AcDb2LineAngularDimension::desc()) == Adesk::kTrue ||
			pSourceEnt->isKindOf(AcDb3PointAngularDimension::desc()) == Adesk::kTrue)
			format.Format(_T("%%.%df°"), prec); // 이게 되나..?
		else format.Format("%%.%df", prec);
		buf1.Format(format, measure);

		// 뒤에 달린 '0'들을 지워준다.
		while (buf1.Right(1) == "0") buf1.Delete(buf1.GetLength()-1);
		if (buf1.Right(1) == ".") buf1.Delete(buf1.GetLength()-1);

		char *content = NULL;
		if (pTargetEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue) 
			content = AcDbText::cast(pTargetEnt)->textString();
		else if (pTargetEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
			content = AcDbMText::cast(pTargetEnt)->contents();

		if (content) {
			buf2.Format("%s", content);
			delete content;
		}
		else return false;

		if (buf1.Find(buf2) >= 0 || buf2.Find(buf1) >= 0) return true;
	*/
	}

	return false;
}

// return value	==> -1:ERROR 0:NONMATCHED 1:MATCHED 2:UNNEC
// 사실상 return value '2'는 그 상황이 모호하다.
// 즉, 이전에 MATCHED 처리된 dim의 경우, 그와 같은 또다른 기준 dim은 UNNEC 처리되지만,
// 이전에 NM_PROPERTY 이외의 이유로 NONMATCHED 처리된 dim의 경우, 또다른 기준 dim은
// UNNEC로 처리되지 않고 NONMATCHED로 처리된다. 
// 아래에서 무시한 부분을 발전시킬 경우 이 문제는 해결된다. 하지만 왜 무시했겠는가..
int CpDbMatchDimension::CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList)
{
	int count = 0;
	CpDbObject *pObj;
	POSITION pos = pPtrList->GetHeadPosition();
	if (!pos) return -1;
	while (pos) {
		pObj = pPtrList->GetNext(pos);
		if (pObj->GetCheckFlag() == MATCHED) count++;
	}

	int result = 1;
	pos = pPtrList->GetHeadPosition();
	if (!pos) return -1;
	if (count > 0) {
		while (pos) {
			pObj = pPtrList->GetNext(pos);
			if (pObj->GetCheckFlag() == NONMATCHED) {
			//	pObj->SetCheckFlag(UNCHECKED);
			//	pObj->SetMatchFlag(0);
				pObj->RestoreFlag();
			}
		}
		result = 1;
	}
	else if (count == 0) {
	//	result = 2; // 전부다 m_bIsUnnec일 경우 이 값이 return됨
		result = 0; // 위 기능 포기...
		AcDbEntity *pTempEnt = NULL;
		while (pos) {
			pObj = pPtrList->GetNext(pos);

			if (!pObj->GetMatchFlag() & NM_PROPERTY) {
				// 이전에 이미 비교되었던 엔터티의 경우 그게 어떤 결과를 받았었는지
				// 확인해봐야 그 엔터티가 해당 엔터티에 부합하는지 아닌지 판단할 수 있다.
				// 허나, 처음에 체크한 기준 엔터티에 부합되는 것이었는지의 판단이
				// 사실상 모호하므로 이 부분은 그냥 무시하는 것으로 한다.
			//	if (oldCheck != NONMATCHED || oldMark & NM_PROPERTY) 
					result = 0;
				continue;
			}

			if (pObj->GetEntityPtr(pTempEnt) != Acad::eOk) return -1;

			m_bIsUnnec = false;
			MatchProperty(pOpenedSourceEnt, pTempEnt);
			if (m_bIsUnnec) pObj->RestoreFlag();
			else result = 0;

			pTempEnt->close();
		}
	}

	return result;
}