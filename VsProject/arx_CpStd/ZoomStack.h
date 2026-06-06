// ZoomStack.h: interface for the CZoomStack class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ZOOMSTACK_H__B196A78F_7589_4D74_BF4E_2173706B72DB__INCLUDED_)
#define AFX_ZOOMSTACK_H__B196A78F_7589_4D74_BF4E_2173706B72DB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>

#define ZOOMSTACKSIZE 50

class CZoomStack {
private:
	struct ZOOM_VALUE {
		float minX, minY;
		float maxX, maxY;
	};
	CList <ZOOM_VALUE*, ZOOM_VALUE*> m_stack;
public:
	void RemoveAll();
	CZoomStack();
	~CZoomStack();
	BOOL IsFull();
	BOOL IsEmpty();
	void Push(float minX, float minY, float maxX, float maxY);
	BOOL Pop(float &minX, float &minY, float &maxX, float &maxY);
};

#endif // !defined(AFX_ZOOMSTACK_H__B196A78F_7589_4D74_BF4E_2173706B72DB__INCLUDED_)
