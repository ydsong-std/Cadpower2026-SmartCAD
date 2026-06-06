#include "stdafx.h"
//#include "RgEhObject.h"
//#include "RgEventHandler.h"

RgEhObject::RgEhObject(void)
{
	m_pCmdFunction = NULL;
	m_pCaller = NULL;
	m_nRubColor = 7;
}

RgEhObject::~RgEhObject(void)
{
	OnEnd();
}

void RgEhObject::Initialize()
{	
	DrawCurrentPosition();	
}

void RgEhObject::SetRubColor(int nColorIndex)
{
	m_nRubColor = nColorIndex;
}

void RgEhObject::DrawCurrentPosition()
{
	CPoint pos;
	::GetCursorPos(&pos);

	CView* pView=acedGetAcadDwgView();
	pView->ScreenToClient(&pos);

	acedDwgPoint wcsPt;		
	acedCoordFromPixelToWorld(2, pos, wcsPt);		

	AcGePoint3d NewPt(wcsPt[0],wcsPt[1],0.0);

	Draw(NewPt);		
}


bool RgEhObject::IsOrthoMode()
{
	int mode;

	rg_VarGetShort(_T("ORTHOMODE"),mode);

	return mode==1? true:false;
}


bool RgEhObject::CalcOrthoPoint(const AcGePoint3d& pt,const AcGePoint3d& ptPrev,AcGePoint3d& ptNew)
{
	if(pt == ptPrev) return false;

	AcGeVector3d vec = pt - ptPrev;

	ptNew = pt;

	if(fabs(vec.x) >= fabs(vec.y))
	{
		ptNew.y = ptPrev.y;

		/*
		if(ptNew.x>ptPrev.x)
			ptNew.x = pt.x
		else
			ptNew.x = ptPrev.x - vec.length();
			*/
	}
	else
	{
		ptNew.x = ptPrev.x;

		/*
		if(ptNew.y>ptPrev.y)
			ptNew.y = ptPrev.y + vec.length();
		else
			ptNew.y = ptPrev.y - vec.length();	
			*/
	}

	return true;
}


void RgEhObject::Erase(bool bInitialize)
{	
	acedRedraw(0,NULL);

	if(bInitialize) Initialize();
}

bool RgEhObject::IsPressedShiftKey()
{
	int nVirtKey = GetKeyState(VK_SHIFT); 
	if(nVirtKey & 0x8000)  return true;

	return false;
}

bool RgEhObject::IsPressedControlKey()
{
	int nVirtKey = GetKeyState(VK_CONTROL); 
	if(nVirtKey & 0x8000)  return true;

	return false;
}

void RgEhObject::OnKeyDown(UINT nChar)
{	
}


double RgEhObject::ModAngle(double angle)
{	
	if(RTD(angle)>=360)
	{
		int nn = (int)(angle / DTR(360));
		angle = angle - nn*DTR(360);
	}

	return angle;
}


void RgEhObject::Draw(const AcGePoint3d& pt)
{	
		
}

void RgEhObject::OnMouseMove(UINT nFlag, const AcGePoint3d& pt)
{	
	Erase();		
	Draw(pt);	
}


void RgEhObject::OnMouseWheel(UINT nFlag, const AcGePoint3d& pt)
{
	Erase();		
}


void RgEhObject::OnEnd()
{
	Erase();
}

bool RgEhObject::Execute()
{
	RgEventHandler evh;

	evh.Start(this);

	if(m_pCmdFunction==NULL)
	{
		evh.End();
		return false;
	}

	bool bRet = m_pCmdFunction(this,m_pCaller);

	evh.End();

	return bRet;
}

