#pragma once

#include "SignsMan.h"

class SignDraw
{
public:
	PsedData* m_pPD;
	DwgNameData* m_pDND;
	RoomNameData* m_pRND;
	WindowSignData* m_pWSD;

public:
	SignDraw(void);
	
	void DrawPsedMain();
	void DrawTempPsed(AcGePoint3d pt1, AcGePoint3d pt2);
	void DrawPsed(AcGePoint3d pt1, AcGePoint3d pt2);

	void DrawDwgNameMain();
	void DrawTempDwgName(AcGePoint3d pt);
	void DrawDwgName(AcGePoint3d pt);

	void DrawRoomNameMain();
	void DrawTempRoomName(AcGePoint3d pt);
	void DrawRoomName(AcGePoint3d pt);

	void DrawWinSignMain();
	void DrawTempWinSign(AcGePoint3d pt);
	void DrawWinSign(AcGePoint3d pt);

	double GetTextBoxWidth(LPCTSTR lpText, double Height, int adjust=5, double angle=0.0, LPCTSTR lpStyle=_T("Standard"), LPCTSTR lpLayer=_T(""),int color=-1, double wFactor=1.0);

};
