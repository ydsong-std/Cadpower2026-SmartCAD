#include "stdafx.h"
//#include "RgEventHandler.h"


bool MsgHookEventHandler(MSG* pMsg);
RgEventHandler* gpEventHandler=NULL;


bool gbMouseWheel=false;
CPoint gvOldPoint;

RgEventHandler::RgEventHandler(void)
{
	m_pEhObj = NULL;
}

RgEventHandler::~RgEventHandler(void)
{
}


void RgEventHandler::Start(RgEhObject* pEhObj)
{
	if(pEhObj==NULL) return;
//	if(pEhObj->GetRubObject()==NULL) return;

	m_pEhObj = pEhObj;
	gpEventHandler = this;	
	
	m_pEhObj->Initialize();
	
	gvOldPoint.SetPoint(0,0);

	acedRegisterFilterWinMsg(MsgHookEventHandler);
}


void RgEventHandler::End()
{
	if(m_pEhObj) 
	{
		m_pEhObj->OnEnd();	
	}

	m_pEhObj = NULL;

	acedRemoveFilterWinMsg(MsgHookEventHandler);
	gpEventHandler = NULL;
	gvOldPoint.SetPoint(0,0);
}

bool MsgHookEventHandler(MSG *pMsg)
{
	ASSERT(pMsg);
	if(gpEventHandler==NULL) return false;	

	CView* pView=acedGetAcadDwgView();		
	
	if(pMsg->hwnd != pView->m_hWnd) return false;

	UINT nFlag = (UINT)pMsg->wParam;

	CPoint winPt(LOWORD(pMsg->lParam), HIWORD(pMsg->lParam));
	if(winPt.x<=0 || winPt.y<=0) return false;

	if(pMsg->message==WM_MOUSEMOVE)
	{
		if(abs(winPt.x-gvOldPoint.x)<6 && abs(winPt.y-gvOldPoint.y)<6) return false;
		gvOldPoint = winPt;
	}

	

	acedDwgPoint wcsPt;		
	acedCoordFromPixelToWorld(2, winPt, wcsPt);		

	AcGePoint3d NewPt(wcsPt[0],wcsPt[1],0.0);
	
	RgEhObject* pEhObj = gpEventHandler->GetEhObject();

	//acutPrintf(_T("\n\nWM_MOUSEWHEEL[%X][%.2f, %.2f]\n\n"),pMsg->message,NewPt.x,NewPt.y);
	switch(pMsg->message)
	{
	case WM_KEYDOWN:	   pEhObj->OnKeyDown((UINT)pMsg->wParam);	break;
	case WM_MOUSEMOVE:	   pEhObj->OnMouseMove(nFlag,NewPt);		  break;
	case WM_MOUSEWHEEL:	   pEhObj->OnMouseWheel(nFlag,NewPt);		 gbMouseWheel = true; break;
	case WM_TIMER:
				if(gbMouseWheel)
				{
					pEhObj->Initialize();
					gbMouseWheel = false;
				}
				break;
	default: break;

/*
	case WM_LBUTTONDBLCLK: pEhObj->OnLButtonDblClk(nFlag,NewPt);	  break;
	case WM_LBUTTONDOWN:   pEhObj->OnLButtonDown(nFlag,NewPt);		  break;	
	case WM_LBUTTONUP:	   pEhObj->OnLButtonUp(nFlag,NewPt);		  break;
	case WM_RBUTTONDOWN:   pEhObj->OnRButtonDown(nFlag,NewPt);		  break;
	case WM_RBUTTONUP:     pEhObj->OnRButtonUp(nFlag,NewPt);		  break;
	case WM_MBUTTONDOWN:   pEhObj->OnMButtonDown(nFlag,NewPt);		  break;		
	case WM_MBUTTONUP:     pEhObj->OnMButtonUp(nFlag,NewPt);		  break;	
	case WM_DESTROY:
	case WM_CLOSE:
		{
			pEhObj->OnEnd(); 
		}

		break;
		*/
	}

	return false;
}