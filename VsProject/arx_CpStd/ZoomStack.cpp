// ZoomStack.cpp: implementation of the CZoomStack class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ZoomStack.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CZoomStack::CZoomStack()
{
}

CZoomStack::~CZoomStack()
{
	RemoveAll();
}

BOOL CZoomStack::Pop(float &minX, float &minY, float &maxX, float &maxY)
{
	if (!m_stack.GetCount()) return FALSE;
	ZOOM_VALUE *zv = m_stack.RemoveHead();
	minX = zv->minX;
	minY = zv->minY;
	maxX = zv->maxX;
	maxY = zv->maxY;
	delete zv;
	return TRUE;
}

void CZoomStack::Push(float minX, float minY, float maxX, float maxY)
{
	ZOOM_VALUE *zv=NULL;
	if (m_stack.GetCount()) zv = m_stack.GetHead();
	if (zv &&
		zv->minX == minX &&
		zv->minY == minY &&
		zv->maxX == maxX &&
		zv->maxY == maxY) return; //최상위에 존재하는 정보와 일치하면 무시
	zv = new ZOOM_VALUE;
	zv->minX = minX;
	zv->minY = minY;
	zv->maxX = maxX;
	zv->maxY = maxY;
	m_stack.AddHead(zv);
	
	if (m_stack.GetCount() == ZOOMSTACKSIZE) { //허용치를 넘어서면 처음 데이타 삭제
		delete m_stack.RemoveTail();
	}
}

void CZoomStack::RemoveAll()
{
	while (m_stack.GetCount()) delete m_stack.RemoveHead();
}

BOOL CZoomStack::IsEmpty()
{
	return !m_stack.GetCount();
}

BOOL CZoomStack::IsFull()
{
	if (m_stack.GetCount() == ZOOMSTACKSIZE) return TRUE;
	return FALSE;
}
