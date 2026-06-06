//----------------------------------------------------------------
//
//  ParkingDrawProc.cpp
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.12
//  Description : 
//
//----------------------------------------------------------------

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "ParkingDrawProc.h"
#include "ParkingDrawDlg.h"

extern CpParking* m_pParkingCFG;

//----------------------------------------------------------------
// CpParking Class member functions
//----------------------------------------------------------------
// 주차장 리스트 위치를 리턴한다.
int
CpParking::getListPos() const
{
	return m_nListPos;
}
// 주차장 리스트 위치를 설정한다.
void					
CpParking::setListPos(const int nListPos)
{
	m_nListPos = nListPos;
}

// 주차장 유형을 리턴한다.
CpParking::parkingType
CpParking::getType() const
{
	return m_nType;
}
// 주차장 유형을 설정한다.
void					
CpParking::setType(const CpParking::parkingType nType)
{
	m_nType = nType;
}

// 주차장 형태를 리턴한다.
CpParking::parkingPattern
CpParking::getPattern() const
{
	return m_nPattern;
}
// 주차장 형태를 설정한다.
void					
CpParking::setPattern(const CpParking::parkingPattern nPattern)
{
	m_nPattern = nPattern;
}

// 주차장 폭을 리턴한다.
Adesk::UInt16			
CpParking::getWidth() const
{
	return m_nWidth;
}
// 주차장 폭을 설정한다.
void					
CpParking::setWidth(const Adesk::UInt16 nWidth)
{
	m_nWidth = nWidth;
}

// 주차장 너비를 리턴한다.
Adesk::UInt16			
CpParking::getHeight() const
{
	return m_nHeight;
}
// 주차장 너비를 설정한다.
void					
CpParking::setHeight(const Adesk::UInt16 nHeight)
{
	m_nHeight = nHeight;
}

// Car stopper line length를 리턴한다.
Adesk::UInt16
CpParking::getStopperLength() const
{
	return m_nStopperLength;
}
// Car stopper line length를 설정한다.
void					
CpParking::setStopperLength(const Adesk::UInt16 nStopperLength)
{
	m_nStopperLength = nStopperLength;
}

// Car stopper line width를 리턴한다.
Adesk::UInt16			
CpParking::getStopperWidth() const
{
	return m_nStopperWidth;
}
// Car stopper line width를 설정한다.
void					
CpParking::setStopperWidth(const Adesk::UInt16 nStopperWidth)
{
	m_nStopperWidth = nStopperWidth;
}

// Car Stopper offset을 리턴한다.
Adesk::UInt16 
CpParking::getStopperOffset() const
{
	return m_nStopperOffset;
}
// Car Stopper offset을 설정한다.
void
CpParking::setStopperOffset(const Adesk::UInt16 nStopperOffset)
{
	m_nStopperOffset = nStopperOffset;
}

// 주차선 두께를 리턴한다.
Adesk::UInt16			
CpParking::getThick() const
{
	return m_nThick;
}
// 주차선 두께를 설정한다.
void					
CpParking::setThick(const Adesk::UInt16 nThick)
{
	m_nThick = nThick;
}

// 회전 각도를 리턴한다.
CpParking::parkingAngle
CpParking::getAngle() const
{
	return m_nAngle;
}
// 회전 각도를 설정한다.
void					
CpParking::setAngle(const CpParking::parkingAngle nAngle)
{
	m_nAngle = nAngle;
}

// 그려지는 방향을 리턴한다.
CpParking::parkingDirection
CpParking::getDirection() const
{
	return m_nDirection;
}
// 그려지는 방향을 설정한다.
void					
CpParking::setDirection(const CpParking::parkingDirection nDirection)
{
	m_nDirection = nDirection;
}

// 정렬기준을 리턴한다.
CpParking::parkingJustify
CpParking::getJustify() const
{
	return m_nJustify;
}
// 정렬기준을 설정한다.
void					
CpParking::setJustify(const CpParking::parkingJustify nJustify)
{
	m_nJustify = nJustify;
}

// 시작번호를 리턴한다.
Adesk::UInt16			
CpParking::getStart() const
{
	return m_nStart;
}
// 시작번호를 설정한다.
void					
CpParking::setStart(const Adesk::UInt16 nStart)
{
	m_nStart = nStart;
}

// 시작번호를 증가한다.
void
CpParking::setIncStart(const Adesk::UInt16 nInc)
{
	m_nStart += nInc;
}

// 증가치를 리턴한다.
Adesk::UInt16
CpParking::getIncrease() const
{
	return m_nIncrease;
}

// 증가치를 설정한다.
void
CpParking::setIncrease(const Adesk::UInt16 nIncrease)
{
	m_nIncrease = nIncrease;
}

// 원의 지름을 리턴한다.
Adesk::UInt16			
CpParking::getDiameter() const
{
	return m_nDiameter;
}
// 원의 지름을 설정한다.
void					
CpParking::setDiameter(const Adesk::UInt16 nDiameter)
{
	m_nDiameter = nDiameter;
}

// 사선그리기 여부를 리턴한다.
Adesk::Boolean			
CpParking::isGetSlash() const
{
	return m_bSlash;
}
// 사선그리기 여부를 설정한다.
void					
CpParking::isSetSlash(const Adesk::Boolean bSlash)
{
	m_bSlash = bSlash;
}

// 문자 기입하기 여부를 리턴한다.
Adesk::Boolean			
CpParking::isGetText() const
{
	return m_bText;
}
// 문자 기입히가 여부를 설정한다.
void					
CpParking::isSetText(const Adesk::Boolean bText)
{
	m_bText = bText;
}

// 문자 기입 유형을 리턴한다.
CpParking::parkingText
CpParking::getText() const
{
	return m_nText;
}
// 문자 기입 유형을 설정한다.
void					
CpParking::setText(const CpParking::parkingText nText)
{
	m_nText = nText;
}

// 주차장 문자 유형을 리턴한다.
CString					
CpParking::getTextStyle() const
{
	return parTextStyle.getStyle();
}
// 주차장 문자 유형을 설정한다.
void					
CpParking::setTextStyle(const CString strStyle)
{
	parTextStyle.setStyle(strStyle);
}

// 주차장 문자 높이를 리턴한다.
Adesk::UInt16			
CpParking::getTextHeight() const
{
	return parTextStyle.getHeight();
}
// 주차장 문자 높이를 설정한다.
void					
CpParking::setTextHeight(const Adesk::UInt16 nHeight)
{
	parTextStyle.setHeight(nHeight);
}

// 주차장 레이어를 리턴한다.
CString					
CpParking::getParLayer() const
{
	return parLayerColor.getLayer();
}
// 주차장 레이어를 설정한다.	
void					
CpParking::setParLayer(const CString strLayer)
{
	parLayerColor.setLayer(strLayer);
}
// 주차장 색상을 리턴한다.
Adesk::UInt16			
CpParking::getParColor() const
{
	return parLayerColor.getColor();
}
// 주자장 색상을 설정한다.
void					
CpParking::setParColor(const Adesk::UInt16 nColor)
{
	parLayerColor.setColor(nColor);
}

// 문자 레이어를 리턴한다.
CString					
CpParking::getTxtLayer() const
{
	return txtLayerColor.getLayer();
}
// 문자 레이어를 설정한다.
void					
CpParking::setTxtLayer(const CString strLayer)
{
	txtLayerColor.setLayer(strLayer);
}
// 문자 색상을 리턴한다.
Adesk::UInt16			
CpParking::getTxtColor() const
{
	return txtLayerColor.getColor();
}
// 문자 색상을 설정한다.
void					
CpParking::setTxtColor(const Adesk::UInt16 nColor)
{
	txtLayerColor.setColor(nColor);
}

// 심볼 레이어를 리턴한다.
CString
CpParking::getSymLayer() const
{
	return symLayerColor.getLayer();
}
// 심볼 레이어를 설정한다.
void					
CpParking::setSymLayer(const CString strLayer)
{
	symLayerColor.setLayer(strLayer);
}
// 심볼 색상을 리턴한다.
Adesk::UInt16			
CpParking::getSymColor() const
{
	return symLayerColor.getColor();
}
// 심볼 색상을 설정한다.
void					
CpParking::setSymColor(const Adesk::UInt16 nColor)
{
	symLayerColor.setColor(nColor);
}

// 마지막 주차장 번호를 리턴한다.
Adesk::UInt16
CpParking::getLastNum() const
{
	return m_nLastNum;
}
// 마지막 주차장 번호를 설정한다.
void
CpParking::setLastNum(const Adesk::UInt16 nNum)
{
	m_nLastNum = nNum;
}

//----------------------------------------------------------------
// 주차장 그리기
//----------------------------------------------------------------
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

void 
ParkingDrawStart(void)
{
	rxCmdPrompt::Status stat;
	rxCmdPromptPoint keyDef1(_T(""), _T(""));
	rxCmdPromptPoint keyDef2(_T(""), _T(""));
	AcGePoint3d spt, ept;
	CpParking::parkingDirection oldDirection;

	keyDef1.setAllowNone(TRUE); // added by lado - 2002/02/19
	keyDef1.setFlag(RSG_OTHER); // added by lado - 2002/02/19
	keyDef2.setAllowNone(TRUE); // added by lado - 2002/02/19
	keyDef2.setFlag(RSG_OTHER); // added by lado - 2002/02/19

	setSysVar(_T("osmode"), 33);

	while(Adesk::kTrue) {
		// 시작점을 입력받는다.
		keyDef1.setKeyWords(_T("D U")); // added by lado - 2002/02/19         
		//keyDef1.setMessage(_T("시작점"));
		keyDef1.setMessage(_T("대화상자(D)/나가기(U)/<시작점>")); // modified by lado
		stat = keyDef1.getPoint();
		switch(stat) {
		case rxCmdPrompt::kOk:
			spt = keyDef1.value();
			break;
		case rxCmdPrompt::kNone:
		//	continue; // blocked by lado
		case rxCmdPrompt::kCancel:
		//	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
			return;
		// keyword 받기 
		// begin
		case rxCmdPrompt::kKeyWord:
			if (keyDef1.isKeyWordPicked(_T("D"))) {
				CAcModuleResourceOverride thisResource;
				CParkingDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
				dlg.DoModal();
				continue;
			}
			else if (keyDef1.isKeyWordPicked(_T("U"))) {
			//	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			}
			break;
		// end
		// added by lado - 2002/02/19
		}

		// 끝점을 입력받는다.
		keyDef2.setKeyWords(_T("U")); // added by lado         
		//keyDef2.setMessage(_T("끝점"));
		keyDef2.setMessage(_T("나가기(U)/<끝점>")); // modified by lado
		keyDef2.setBasePt(spt);
		stat = keyDef2.getPoint();
		switch(stat) {
		case rxCmdPrompt::kOk:
			ept = keyDef2.value();
			break;
		case rxCmdPrompt::kNone:
		//	continue; // blocked by lado
		case rxCmdPrompt::kCancel:
		//	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
			return;
		// keyword 받기 
		// begin
		case rxCmdPrompt::kKeyWord:
			if (keyDef2.isKeyWordPicked(_T("U"))) {
			//	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			}
			break;
		// end
		// added by lado - 2002/02/19
		}

		oldDirection = m_pParkingCFG->getDirection();

		// 사용자가 입력한 좌표를 재설정한다.		
		setUserPoint(m_pParkingCFG, spt, ept);

		// 주차장을 그려준다.
		ParkingDraw(m_pParkingCFG, spt, ept);

		m_pParkingCFG->setDirection(oldDirection);
	}
}

// 첫번째 주차장 유형을 그려준다.
void
ParkingDraw(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept)
{
	switch(gvParking->getPattern()) {
	// A 유형 
	case CpParking::kParkingPatternA:
		ParkingDrawPatternA(gvParking, spt, ept);
		break;
	// B 유형
	case CpParking::kParkingPatternB:
		ParkingDrawPatternB(gvParking, spt, ept);
		break;
	}
}

// 사용자가 입력한 좌표를 재설정한다.		
void
setUserPoint(CpParking*& gvParking, AcGePoint3d& spt, AcGePoint3d& ept)
{
	if ((spt.x  > ept.x && spt.y < ept.y) || (spt.x > ept.x && spt.y == ept.y) ||
		(spt.x > ept.x && spt.y > ept.y) || (spt.x == ept.x && spt.y > ept.y)) {
		if (gvParking->getDirection() == CpParking::kParkingUp)
			gvParking->setDirection(CpParking::kParkingDown);
		else if (gvParking->getDirection() == CpParking::kParkingDown)
			gvParking->setDirection(CpParking::kParkingUp);
	}
}