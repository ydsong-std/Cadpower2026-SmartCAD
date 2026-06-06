// NsDrawReport.h : header file
#ifndef __RG_DRAWREPORT_H__
#define __RG_DRAWREPORT_H__

class RgRegion;

#include <afxtempl.h>
#include "RG_DrawLib.h"
////////////////////////////////////////////////////////////////////////////
////
class  RgDrawPage : public RgDrawLib
{
public:
	RgDrawPage(CDC* pDC, double txsz, double width, double height);
	~RgDrawPage();

public:
	BOOL		m_bEmpty;		// 초기상태
	RgPoint		m_curpt;		// 현재 포인트
	RgPoint		m_toppt;		// Top Right point
	double		m_txsz;			// Default text size
	CDC*		m_pAddDC;		// Entity를 추가할때만 사용
	void		SetDC(CDC* pDC) { m_pAddDC=pDC; }

	// Bitmap 등을 사용할때  - 종료시 일괄삭제함.
	RgArrayTemplate<CGdiObject*>  m_GdiObjList;
	void AddGdiObject(CGdiObject* pObj) { m_GdiObjList.Append(pObj); }
	void FreeGdiObjList();


	CSize	 GetTextSize(CString str, int ifont=0);
	void	 SetTextHeight(double& txsz);
	RgPoint	 GetPageCenter();
	RgPoint	 GetDividePageWidth(int div=2);
	void	 SetCurPt(RgPoint point);
	void	 SetCurPt(double x);
	RgPoint  GetCurPt();
	void	 GetMarginPoint(double left, double right, RgPoint& ptleft, RgPoint& ptright);
	void	 GetMarginRectPoint(double left, double right, double height, RgPoint& ptleft, RgPoint& ptright);

	RgPoint	 NextRow(double num, double txsz=-1);
	RgPoint	 NextRowN(double num, double txsz=-1);
	RgPoint  AddTab(double num=4, double txsz=-1);
	CEntity* AddText(LPCTSTR lpstr, double txsz=-1, int color=BLACK, 
					int just=BLWLEFT, BOOL bold=false, BOOL underline=false);
	CEntity* AddTextR(LPCTSTR lpstr, double txsz=-1, int color=BLACK, 
					int just=BLWLEFT, BOOL bold=false, BOOL underline=false);
	CEntity* AddTextN(LPCTSTR lpstr, double txsz=-1, int color=BLACK, 
					int just=BLWLEFT, BOOL bold=false, BOOL underline=false);
	CEntity* AddTextf(LPTSTR sz,...);
	void	 AddRegion(RgRegion& region);
};

typedef CList <RgDrawPage *,RgDrawPage *> RgDrawPageLIST;
////////////////////////////////////////////////////////////////////////////
////
class  RgDrawReport : public RgDrawPageLIST
{
public:
	RgDrawReport();
	~RgDrawReport();

public:
	double			m_shtx;
	double			m_shty;
	double			m_txsz;
	short			m_dmOrientation;

	CSize			m_pagesz;
	CSize			m_pixcelInch;
	RgDrawPage*		m_pCurPage;
	RgDrawPage*		CurPage() { return m_pCurPage; }

public:
	void			clear() { _CLEAR_LIST_ }
	RgDrawPage*		GetPage(int index);
	RgDrawPage*		NewPage(CDC* pDC, double txsz=-1, double width=-1, double height=-1);
	void			SetOrientation(short dmOrientation);

	void	AddText(int page, LPCTSTR lpstr, double txsize=-1, int color=BLACK, 
						int just=BLWLEFT, BOOL bold=false, BOOL underline=false);

	virtual void	OnPrint(CDC *pDC, CPrintInfo *pInfo);
};






////////////////////////////////////////////////////////////////////////////
////
typedef struct _DBOX_
{								//                     1
	RgPoint	 min;				//                  +-----+
	RgPoint	 max;				//                0 |     | 2
	BOOL	 Border[4];			// 각변의 경계선    +-----+
								//                     3
	enum BD_INDEX { BD_LEFT, BD_TOP, BD_RIGHT, BD_BOTTOM };
	void set(RgPoint n, RgPoint x, BOOL bLeft, BOOL bTop, BOOL bRight, BOOL bBottom)
	{
		min=n; max=x;
		Border[0]=bLeft; Border[1]=bTop; Border[2]=bRight; Border[3]=bBottom;
	}

	void SetBorder(BOOL bLeft=true, BOOL bTop=true, BOOL bRight=true, BOOL bBott=true)
	{
		SetBorderVisible(BD_LEFT, bLeft);
		SetBorderVisible(BD_TOP, bTop);
		SetBorderVisible(BD_RIGHT, bRight);
		SetBorderVisible(BD_BOTTOM, bBott);
	}

	void SetBorderVisible(BD_INDEX index, BOOL bShow)
	{
		switch(index)
		{
		case BD_LEFT:   Border[0]=bShow; break;
		case BD_TOP:    Border[1]=bShow; break;
		case BD_RIGHT:  Border[2]=bShow; break;
		case BD_BOTTOM: Border[3]=bShow; break;
		}
	}
	RgPointArray GetPtArray()
	{
		RgPointArray apt;
		apt.Append(min);
		apt.Append(RgPoint(min.m_x,max.m_y));
		apt.Append(max);
		apt.Append(RgPoint(max.m_x,min.m_y));
		return apt;
	}

	void AddBorder(RgDrawLib* pDraw)
	{
		RgPointArray apt = GetPtArray();
		for (int in=1; in<5; in++)
		{
			if (Border[in-1])
				pDraw->Add_Line(apt[in-1], apt[in%4]);
		}
	}

	CEntity* AddText(RgDrawPage* pPage, LPCTSTR lpstr, double txsz=-1, int color=BLACK, 
						int just=MIDCENTER, BOOL bold=false, BOOL underline=false)
	{
		txsz = (txsz==-1 ? pPage->m_txsz : txsz);
		RgPoint pt = rg_dividePoint(min,max,2);
		if (just%3==1) pt.m_x = min.m_x + txsz/2.;
		else if (just%3==0) pt.m_x = max.m_x - txsz/2.;
		//
		if (just>6) pt.m_y = max.m_y-txsz/2.;
		else if (just<=3) pt.m_y = min.m_y+txsz/2.;
		//
		return pPage->Add_Text(pt, lpstr, txsz, color, 0.0, just, bold, underline);
	}

	CEntity* AddHatch(RgDrawPage* pPage, int color=CURRENT, int type=0)
	{
		RgPointArray apt = GetPtArray();
		apt.Append(apt[0]);
		return pPage->Add_Hatch(apt, color, type);
	}

	double GetWidth()  { return (max.m_x - min.m_x);  }
	double GetHeight()  { return (max.m_y - min.m_y);  }

} DBOX;

typedef CList <DBOX *,DBOX *> DBoxLIST;
////////////////////////////////////////////////////////////////////////////
////

class  RgRegion
{
public:
	RgRegion(RgPoint p1, RgPoint p2, BOOL bBorder=true)
	{
		RgPoint min = RgPoint(__min(p1.m_x,p2.m_x), __min(p1.m_y,p2.m_y));
		RgPoint max = RgPoint(__max(p1.m_x,p2.m_x), __max(p1.m_y,p2.m_y));
		m_BodyFrame.set(min, max, bBorder, bBorder, bBorder, bBorder);
	}
	~RgRegion()  { clearSubFrame(); }

public:
	DBOX			m_BodyFrame;
	DBoxLIST		m_SubFrame;

	void SetBodyFrameVisible(DBOX::BD_INDEX index, BOOL bShow)
	{
		m_BodyFrame.SetBorderVisible(index, bShow);
	}

	DBOX* AddSubFrame(RgPoint min, RgPoint max, BOOL bLeft, BOOL bTop, BOOL bRight, BOOL bBottom)
	{
		DBOX* pBox = new DBOX;
		pBox->set(min, max, bLeft, bTop, bRight, bBottom);
		m_SubFrame.AddTail(pBox);
		return pBox;
	}

	DBOX* AddSubFrameHor(double start, double length, BOOL bLeft=0, BOOL bTop=0, BOOL bRight=1, BOOL bBottom=0)
	{
		length = (length==-1 ? m_BodyFrame.GetWidth()-start : length);

		RgPoint min = RgPoint(m_BodyFrame.min.m_x+start, m_BodyFrame.min.m_y);
		RgPoint max = RgPoint(min.m_x + length, m_BodyFrame.max.m_y);
		return AddSubFrame(min, max, bLeft, bTop, bRight, bBottom);
	}

	DBOX* AddSubFrameHorR(DBOX* pBoxLeft, double length, BOOL bLeft=0, BOOL bTop=0, BOOL bRight=1, BOOL bBottom=0)
	{
		double start = (pBoxLeft->max.m_x - m_BodyFrame.min.m_x);
		return AddSubFrameHor(start, length, bLeft, bTop, bRight, bBottom);
	}

	// Grid 나누기
	void SetGridFrame(int mX, int mY)
	{
		RgPoint& min = m_BodyFrame.min;
		RgPoint& max = m_BodyFrame.max;
		double dX = (max.m_x-min.m_x)/(mX*1.0);
		double dY = (max.m_y-min.m_y)/(mY*1.0);

		RgPoint pt1, pt2;
		for (int y=0; y<mY; y++)
		{
			pt1.Set(min.m_x, max.m_y-dY*(y+1));
			for (int x=0; x<mX; x++)
			{
				pt2.Set(pt1.m_x+dX, pt1.m_y+dY);
				AddSubFrame(pt1,pt2,0,0,1,1);
				pt1.m_x += dX;
			}
		}
	}


	/* 내부 셀나누기
                    +-------+  +---+---+  +---+---+  +-------+  +---+---+  +---+---+  +---+---+ 
	                |   1   |  |   |   |  | 2 | 3 |  |   2   |  | 1 | 2 |  |   | 2 |  | 1 |   |
                    |-------|  | 0 | 1 |  |---|---|  |---+---|  +---+---+  | 0 +---+  +---+ 2 |
                    |   0   |  |   |   |  | 0 | 1 |  | 0 | 1 |  |   0   |  |   | 1 |  | 0 |   |
                    +-------+  +---+---+  +---+---+  +---+---+  +-------+  +---+---+  +---+---+
	*/
	enum SFRM_MODE { SFRM_HOR, SFRM_VER, SFRM_CROSS, SFRM_UU,   SFRM_OO,   SFRM_AR,   SFRM_ER };
	void SetSubFrame(SFRM_MODE mode, double xRatio=0.5, double yRatio=0.5)
	{
		clearSubFrame();

		RgPoint& min = m_BodyFrame.min;
		RgPoint& max = m_BodyFrame.max;
		double dx = max.m_x - min.m_x;
		double dy = max.m_y - min.m_y;

		RgPoint p1(0,  dy/2.0);			p1 += min;
		RgPoint p2(dx, dy/2.0);			p2 += min;
		RgPoint p3(dx/2.0, 0);			p3 += min;
		RgPoint p4(dx/2.0, dy);			p4 += min;
		RgPoint p5(dx/2.0, dy/2.0);		p5 += min;

		switch(mode)
		{
		case SFRM_HOR:
			AddSubFrame(min, p2, 0, 1, 0, 0);
			AddSubFrame(p1, max, 0, 0, 0, 0);
			break;
		case SFRM_VER:
			AddSubFrame(min, p4, 0, 0, 1, 0);	
			AddSubFrame(p3, max, 0, 0, 0, 0);	
			break;
		case SFRM_CROSS:
			AddSubFrame(min, p5, 0, 1, 1, 0);	
			AddSubFrame(p3,  p2, 0, 0, 0, 0);	
			AddSubFrame(p1,  p4, 0, 0, 0, 0);	
			AddSubFrame(p5, max, 1, 0, 0, 1);	
			break;
		case SFRM_UU:
			AddSubFrame(min, p5, 0, 0, 1, 0);
			AddSubFrame(p3,  p2, 0, 0, 0, 0);	
			AddSubFrame(p1, max, 0, 0, 0, 1);	
			break;
		case SFRM_OO:
			AddSubFrame(min, p2, 0, 1, 0, 0);
			AddSubFrame(p1,  p4, 0, 0, 1, 0);
			AddSubFrame(p5, max, 0, 0, 0, 0);
			break;
		case SFRM_AR:
			AddSubFrame(min, p4, 0, 0, 1, 0);
			AddSubFrame(p3,  p2, 0, 1, 0, 0);
			AddSubFrame(p5, max, 0, 0, 0, 0);
			break;
		case SFRM_ER:
			AddSubFrame(min, p5, 0, 1, 0, 0);
			AddSubFrame(p1,  p4, 0, 0, 0, 0);
			AddSubFrame(p3, max, 1, 0, 0, 0);
			break;
		}
	}

	DBOX* GetSubFrame(int index)
	{
		POSITION pos = m_SubFrame.FindIndex(index);
		if (pos)
			return m_SubFrame.GetAt(pos);
		return NULL;
	}

	void AddBorder(RgDrawLib* pDraw)
	{
		POSITION pos = m_SubFrame.GetHeadPosition();
		while(pos)
		{
			DBOX* pBox = m_SubFrame.GetNext(pos);
			pBox->AddBorder(pDraw);
		}
		m_BodyFrame.AddBorder(pDraw);
	}

	CEntity* AddText(RgDrawPage* pPage, LPCTSTR lpstr, double txsz=-1, int color=BLACK, 
						int just=MIDCENTER, BOOL bold=false, BOOL underline=false)
	{
		return m_BodyFrame.AddText(pPage, lpstr, txsz, color, just, bold, underline);
	}

	CEntity* AddHatch(RgDrawPage* pPage, int color=CURRENT, int type=0)
	{
		return m_BodyFrame.AddHatch(pPage, color, type);
	}

	void clearSubFrame()
	{
		while(m_SubFrame.GetCount())
			delete m_SubFrame.RemoveHead();
	}
};


#endif

