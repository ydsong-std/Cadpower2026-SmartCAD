#include "stdafx.h"

void ButtonBG(CDialog *dialog, int nID, COLORREF color, int x, int y)
{
	CWnd *pWnd = dialog->GetDlgItem(nID);
	CPaintDC pDC(pWnd);
	CRect rect;

	pWnd->GetClientRect(rect);
	rect.DeflateRect(x, y, x, y);
	CBrush Brush(color);
	CPen Pen(PS_SOLID, 1, color), *oldpen;
	CBrush* OldBrush = pDC.SelectObject(&Brush);

	oldpen = pDC.SelectObject(&Pen);
	pDC.SetBkMode(OPAQUE);
	pDC.Rectangle(rect);
	pDC.SelectObject(OldBrush);
	pDC.SelectObject(oldpen);
	Pen.DeleteObject();
	Brush.DeleteObject();
}
