#include "stdafx.h"
#include "ApRubberband.h"

bool AcMouseHook(MSG *pMsg);
ApRubberband gapRubberband;
int	getViewSize();

ApRubLine::ApRubLine()
{
}
ApRubLine::ApRubLine(AcGePoint3d spt,AcGePoint3d ept)
{
	m_spt=spt;
	m_ept=ept;
}

void ApRubLine::set(AcGePoint3d spt,AcGePoint3d ept)
{
	m_spt=spt;
	m_ept=ept;
}


ApRubberband::ApRubberband()
{	
	m_nBaseIndex=-1;
}

ApRubberband::~ApRubberband()
{
	clear();
}

void ApRubberband::clear()
{
	for(int i=0;i<m_segArr.length();i++){
		ApRubLine* pLine=(ApRubLine*)m_segArr[i];
		if(pLine!=NULL) delete pLine;
	}

	m_segArr.removeSubArray(0,m_segArr.length()-1);
	m_segArr.setPhysicalLength(0);	

	m_basePt.removeSubArray(0,m_basePt.length()-1);
	m_basePt.setPhysicalLength(0);
}

void ApRubberband::begin()
{
	init();

	acedRegisterFilterWinMsg(AcMouseHook);		
}

void ApRubberband::end()
{
	acedRemoveFilterWinMsg(AcMouseHook); 
	clear();
	
	ads_redraw(0,NULL);
	m_bFirst=FALSE;
}

void ApRubberband::init()
{
	m_nViewSize=getViewSize();
	m_bFirst=TRUE;
}

void ApRubberband::setBasePoint(AcGePoint3d bpt)
{ 
	m_basePt.append(bpt);
	m_nBaseIndex=0;
}

void ApRubberband::setBasePoint(AcGePoint3dArray ptArr)
{ 
	m_basePt.append(ptArr);
	m_nBaseIndex=0;
}	
void ApRubberband::nextBasePoint()
{
	if(m_basePt.length()==0) return;

	m_nBaseIndex++;
	if(m_nBaseIndex==m_basePt.length()) m_nBaseIndex=0;	
}

BOOL ApRubberband::getBasePoint(AcGePoint3d& bpt)
{
	if(m_nBaseIndex<0) return FALSE;

	bpt=m_basePt[m_nBaseIndex];
	return TRUE;
}

void ApRubberband::append(AcGePoint3d spt,AcGePoint3d ept)
{	
	ApRubLine* pLine=new ApRubLine(spt,ept);
	m_segArr.append(pLine);
}

void ApRubberband::append(AcGePoint3dArray pa,BOOL bClosed)
{
	for(int i=1;i<pa.length();i++) append(pa[i],pa[i-1]);
	
	if(bClosed && pa[0]!=pa.last()){
		append(pa[0],pa.last());
	}	
}

void ApRubberband::append(double width,double height)
{	
	setOrigin(AcGePoint3d(0.0,0.0,0.0));

	setBasePoint(AcGePoint3d(0.0,0.0,0.0));
	setBasePoint(AcGePoint3d(width,0.0,0.0));
	setBasePoint(AcGePoint3d(width,height,0.0));
	setBasePoint(AcGePoint3d(0.0,height,0.0));
	setBasePoint(AcGePoint3d(width/2,height/2,0.0));


	append(AcGePoint3d(0.0,0.0,0.0),     AcGePoint3d(width,0.0,0.0));
	append(AcGePoint3d(width,0.0,0.0),   AcGePoint3d(width,height,0.0));
	append(AcGePoint3d(width,height,0.0),AcGePoint3d(0.0,height,0.0));
	append(AcGePoint3d(0.0,0.0,0.0),     AcGePoint3d(0.0,height,0.0));
}

void ApRubberband::transPoint(AcGePoint3d& pt)
{
	AcGeVector3d vec=m_origin-m_basePt[m_nBaseIndex];
	pt+=vec;
}

void ApRubberband::drawRubberband(AcGePoint3d pt)
{
	AcGePoint3d bpt,basePt;
	AcGeVector3d vec1,vec2;	
	
	if(!getBasePoint(basePt)){
		basePt.set(0.0,0.0,0.0);
	}

	bpt=pt;

	for(int i=0;i<m_segArr.length();i++){
		ApRubLine* pLine=(ApRubLine*)m_segArr[i];
		if(pLine!=NULL){
			vec1=pLine->startPoint()-basePt;
			vec2=pLine->endPoint()-basePt;

			AcGePoint3d pt1=bpt+vec1;
			AcGePoint3d pt2=bpt+vec2;

			pt1.rotateBy(m_angle,AcGeVector3d(0,0,1),bpt);
			pt2.rotateBy(m_angle,AcGeVector3d(0,0,1),bpt);

			//ads_grdraw(asDblArray(bpt+vec1),asDblArray(bpt+vec2),-1,0);
			ads_grdraw(asDblArray(pt1),asDblArray(pt2),-1,0);
		}
	}
}

/*
AcGePoint3d ApRubberband::rotateBy(AcGePoint3d bpt,double angle,AcGePoint3d pt)
{
	AcGePoint3d rpt;
	AcGeVector3d vec;

	vec=pt-bpt;
	rpt=pt+vec;

	rpt.rotateBy(angle,AcGe
}
*/
/*
int ApRubberband::getPoint(const char* szMsg,AcGePoint3d& rpt)	
{    
	BOOL bFirst=TRUE;
	int type,rc,oldViewSize,viewSize,key;
	struct resbuf result;
	AcGePoint3d ptOld,ptNew;

	oldViewSize=getViewSize();
	ads_printf(szMsg);
	for(;;){	
		type=0;
		rc=acedGrRead(15, &type, &result);		
		if(rc==RTNORM){			
			switch (type) {
			case 2:	// keybord input				
				key=result.resval.rint;
				if(key==27 || key==32 || key==13){  // ESC,Space,Return				   
					drawRubberband(ptOld);
					return RTNONE;
				}
				break;				
			case 3: // select point				
				rpt.set(result.resval.rpoint[0],result.resval.rpoint[1],0.0);
				drawRubberband(ptOld);
				return RTNORM;
	        case 5: // moving mouse
				viewSize=getViewSize();
				
				// Mouse Wheel로 인하여 View상태가 바뀌었는지 체크
				if(viewSize!=oldViewSize) bFirst=TRUE;
			
				oldViewSize=viewSize;				
				
				ptNew.set(result.resval.rpoint[0],result.resval.rpoint[1],0.0);
				if(bFirst){
					drawRubberband(ptNew);					
					bFirst=FALSE;
				}
				else{
					if(ptNew==ptOld) break;

					drawRubberband(ptOld);
					drawRubberband(ptNew);					
				}
				ptOld=ptNew;
				
				break;
			case 25: // right mouse button
				ptNew.set(result.resval.rpoint[0],result.resval.rpoint[1],0.0);

				drawRubberband(ptOld);
				nextBasePoint();
				drawRubberband(ptNew);
				break;
				
			}
		}
		else{
			drawRubberband(ptOld);
			return rc;
		}
	}

	return RTNORM;
}
*/

AcGePoint3d ApRubberband::getDwgPoint(CPoint winPt)
{	
	acedDwgPoint wcsPt;		

	acedCoordFromPixelToWorld(2, winPt, wcsPt);		
	AcGePoint3d rpt(wcsPt[0],wcsPt[1],0.0);

	return rpt;
}

int getViewSize()
{
	struct resbuf rb;
	ads_getvar(_T("VIEWSIZE"), &rb);	

	return rb.resval.rint;
}


bool AcMouseHook(MSG *pMsg)
{
	ASSERT(pMsg);
	
	CView* pView=acedGetAcadDwgView();		

	if(pMsg->hwnd != pView->m_hWnd) return false;	
	
	CPoint tempPt(LOWORD(pMsg->lParam),HIWORD(pMsg->lParam));
	if(tempPt.x<0 || tempPt.y<0) return false;

	AcGePoint3d newPt=gapRubberband.getDwgPoint(tempPt);
	AcGePoint3d oldPt=gapRubberband.getOldPoint();
	
	if (pMsg->message == WM_CHAR && (pMsg->wParam == 9)){ // tab
		gapRubberband.drawRubberband(oldPt);
		gapRubberband.nextBasePoint();
		gapRubberband.init();
		//gapRubberband.drawRubberband(oldPt);
	}
	else if (pMsg->message == WM_CHAR && (pMsg->wParam == 27)){ // Escape
		gapRubberband.drawRubberband(oldPt);		
	}
	else if (pMsg->message == WM_CHAR && (pMsg->wParam == 32)){ // space
		gapRubberband.drawRubberband(oldPt);				
	}
	else if(pMsg->message == WM_MOUSEMOVE){			
		if(gapRubberband.isFirst()){
			gapRubberband.drawRubberband(newPt);					
			gapRubberband.setFirstMode(FALSE);			
		}
		else{			
			gapRubberband.drawRubberband(oldPt);
			gapRubberband.drawRubberband(newPt);					
		}
		gapRubberband.setOldPoint(newPt);		
	}	
	else if(pMsg->message == WM_MOUSEWHEEL){
		gapRubberband.drawRubberband(oldPt);		
		gapRubberband.init();
		ads_redraw(0,NULL);
	}
	else if(pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN){			
		gapRubberband.drawRubberband(oldPt);		
	}
	
	return false; // continue
}

