// RgDrawLib.h : header file
#ifndef __RG_DRAWLIB_H__
#define __RG_DRAWLIB_H__

#include <afxtempl.h>

#include "..\\RG_Header.h"
#include "..\\RG_Units.h"	// for Units
#include "RG_Dib.h"		// for HSDIB

#define BLWLEFT			1
#define BLWCENTER		2
#define BLWRIGHT		3
#define MIDLEFT			4
#define MIDCENTER		5
#define MIDRIGHT		6
#define UPPLEFT			7
#define UPPCENTER		8
#define UPPRIGHT		9

#define GRP_START		1
#define GRP_NODE		0
#define GRP_END			2

class CEntity;
class CLine;
class CArc;
class CPline;
class CDim;
class CText;
class CHatch;
class CSpline;
class CSheet;
class CImage;

typedef struct{
	BOOL	bActive;
	CString	subj;
	CString sval;
} NsDXDATA;

// 외부에서 지정하는 이미지 작도
typedef BOOL (*NsImageDrawExtFunc)(CDC* pDC, void* pObject, int left, int top, int nWidth, int nHeight);
typedef struct __NsDrawHEADER{
	void*	pObject;
	DWORD	width;
	DWORD	height;
	NsImageDrawExtFunc	pFuc;
} NsDrawHEADER;

/////////////////////////////////////////////////////////////////////////////
// CDrawing 
/////////////////////////////////////////////////////////////////////////////

class  RgDrawLib
{
public:
	RgDrawLib();
	virtual ~RgDrawLib();

	CLine	*h_line;
	CArc	*h_arc;
	CPline	*h_pline;
	CDim	*h_dim;
	CSpline *h_spline;
	CText	*h_text;
	CHatch	*h_hatch;
	CSheet  *h_sheet;
	CImage	*h_image;

	int		 m_Color;
	int		 m_dimTextCol;	// DimText Color
	int		 m_Penthk;
	int		 m_Linetype;
	CString	 m_layer;
	bool	 m_bPrinting;
	bool	 m_bBlackMode;
	UNITS	 m_Units;		// for Dimension text
	BOOL	 m_bZoomLimit;

	CPen	 m_pen;
	static int	m_penThkScale;
	static void SetPenThkScale(int scl=1) { m_penThkScale=scl; }

	CString	 m_title;
	void  setTitle(LPCTSTR stitle) { m_title = stitle; }

	int		 m_dimStyle;
	int		 m_txtStyle;
	NsDXDATA m_Xdata;
	void  setXdata(LPCTSTR subj, LPCTSTR sval)
	{
		m_Xdata.bActive = true;
		if (!subj) m_Xdata.bActive = false;
		else { m_Xdata.subj = subj;  m_Xdata.sval = sval; }
	}

	RgArrayTemplate<COLORREF>	m_clrList;
	void AddClrTable(int index, COLORREF color)
	{
		index = (index==-1 ? m_clrList.Length() : index);
		for (int in=m_clrList.Length(); in<=index; in++)
			m_clrList.Append(BLACK);
		m_clrList[index]=color;
	}
	COLORREF getRGB(int color)
	{
		color = getColorByBack(color);
		if (m_bPrinting && m_bBlackMode)
			return m_clrList[0];
		else if (color>=0 && color<m_clrList.Length())
			return m_clrList[color];
		return m_clrList[0];
	}


	int m_BackColor;
	void SetBackColor(int color) { m_BackColor=color; }
	int  GetBackColor() { return m_BackColor; }
	int getColorByBack(int color)  // 바탕색을 고려한 색상얻기
	{
		if (m_bPrinting && (color==WHITE || color==BLACK))
			return BLACK;
		else if (m_BackColor==BLACK && color==BLACK)
			return WHITE;
		else if (m_BackColor==WHITE && color==WHITE)
			return BLACK;
		return color;
	}


	double	m_dscale;		// drawing scale
	double	m_vscale;		// display scale
	double	m_orgx;			//
	double	m_orgy;
	int		m_zoomBorder;	// Zoom할때 끝에 띄우는 간격 
	RgPoint	m_min;			// MBox
	RgPoint	m_max;
	void	SetMinMax(RgPoint& pt)
	{
		m_min.Set(__min(m_min.m_x,pt.m_x), __min(m_min.m_y,pt.m_y));
		m_max.Set(__max(m_max.m_x,pt.m_x), __max(m_max.m_y,pt.m_y));
	}


	BOOL	m_bDrawingMode;          //--- true 이면 폰트를 display 때마다 만든다.
	CList <RFONTS *,RFONTS *> m_fonts; //--- 폰트 리스트

	void	free_fonts()
	{
		while(!m_fonts.IsEmpty()){
			RFONTS *pfont=m_fonts.RemoveHead();
			delete pfont->font;
			delete pfont;
			}
	}

public:
	void			Empty(void);
	void			Free(void);
	CEntity*		getLastEntity(int type);

	void			SetColor(int color)  {	m_Color = color; }
	void			SetThickNess(int penthk)  { m_Penthk = penthk; }
	void			SetLineType(int linetype) { m_Linetype = linetype; }
	void			SetTextFont(int Index, double txAngle, double txSize, int txUndr);

	void			ZoomAll(CRect ClientRect, int szBorder=-1);
	void			ZoomAll(CRect& ClientRect, double width, double height, int szBorder=-1);
	void			ZoomScale(CRect& ClientRect, double _left, double _top, double _right, double _bottom, int _zoomBorder);
	double			CalcZoomScale(CRect& ClientRect, double _left, double _top, double _right, double _bottom, int _zoomBorder);
	void			ZoomRatio(CRect& ClientRect, CPoint ptcen, double ratio);
	void			ZoomWindow(CRect& ClientRect, CPoint point1, CPoint point2);
	void			ZoomPan(CRect& ClientRect, CPoint pFrom, CPoint pTo);

	void			setOption(double dscale, double vscale, double orgx, double orgy);
	void			calcPoint(RgPoint pold, int *x, int *y);
	void			calcPoint(RgPoint pOld, CPoint& pNew);
	static void		Setlogfont(long ltxsz, double angle, BOOL underline, BOOL bold, LOGFONT *logFont);

	void			GetScreenPoint(CRect rect, RgPoint& min, RgPoint& max);
	CPoint			realToScreen(RgPoint pt);
	RgPoint			screenToReal(CPoint pt);
	int				realToScreen(double rval);
	double			screenToReal(int ival);

	CEntity*		Add_Line(RgPoint& ps, RgPoint& pe, int group=-1);
	CEntity*		Add_LineDash(RgPoint& ps, RgPoint& pe, double ltscale=1.0, int group=-1);
	CEntity*		_Add_Arc(RgPoint& pc, RgPoint& ps, RgPoint& pe, BOOL bFill=false);
	CEntity*		Add_Arc(RgPoint& pc, RgPoint& ps, RgPoint& pe);
	CEntity*		Add_Circle(RgPoint& pc, RgPoint& ps, BOOL bFill=false);
	CEntity*		Add_Circle(RgPoint& pc, double rad, BOOL bFill=false);
	CEntity*		__Add_Pline(RgPointArray& apt, RgDoubleArray& bulge, BOOL bClose=false);
	CEntity*		Add_Pline(int icnt, RgPoint p_pt[], BOOL bClose=false);
	CEntity*		Add_Pline(int icnt, RgPoint p_pt[], double bulge[]);
	CEntity*		Add_Pline(RgPointArray& apt, RgDoubleArray& bulge);
	CEntity*		Add_Pline(RgPointArray& apt, BOOL bClose);
	CEntity*		Add_Spline(RgPointArray& apt);
	CEntity*		Add_Rectang(RgPoint& pt1, RgPoint& pt2);
	CEntity*		Add_Text(RgPoint& pt, LPCTSTR lpstr, double txsize=2.6, int color=CURRENT, double angle=0.0, int txjust=MIDCENTER, BOOL bold=false, BOOL underline=false);
	CEntity*		Add_CText(RgPoint& pt, LPCTSTR lpstr, double txsize=2.6, double angle=0.0, double scale=1.0, int color=CURRENT);
	CEntity*		Add_CText(RgPoint& pt, LPCTSTR str1, LPCTSTR str2, double txsize=2.6, double angle=0.0, double scale=1.0, int color=CURRENT);
	CEntity*		Add_Dim(RgPoint pt1, RgPoint pt2, RgPoint pt3, LPCTSTR lpsDim, double rTxSz=2.6, int txjust=8, BOOL bAuto=true);
	CEntity*		Add_Dim(RgPoint pt1, RgPoint pt2, RgPoint pt3, RgPoint& p_1, RgPoint& p_2, LPCTSTR lpsDim, double rTxSz, int txjust=8, BOOL bAuto=true);
	CEntity*		Add_aDim(RgPoint& pcen, RgPoint& pt1, RgPoint& pt2, double offset, double dimLine, LPCTSTR lpsDim, double rTxSz=2.6, int txjust=8);
	CEntity*		Add_DimOffset(RgPoint pt1, RgPoint pt2, double doff, double dline, LPCTSTR lpsDim, double rTxSz, int txjust=8, BOOL bAuto=true);
	CEntity*		Add_Hatch(RgPointArray& apt, int color=CURRENT, int type=0);
	CEntity*		Add_Sheet(RgPoint& p1, RgPoint& p2, int color=WHITE, int type=0);
	CEntity*		Add_Image(RgPoint& pt, HBITMAP hBitmap, int just=UPPLEFT, int width=-1, int height=-1);
	CEntity*		Add_Image(RgPoint& pt, RgDIB* pDib, int just, int width=-1, int height=-1);
	CEntity*		Add_Image(RgPoint& pt, NsDrawHEADER hDraw, int just, int width=-1, int height=-1);

	void			Draw_All(CDC*& pDC);
	void			Draw_Line(CLine *line, CDC*& pDC);
	void			Draw_PLine(CPline* pline, CDC*& pDC);
	void			Draw_Arc(CArc *arc, CDC*& pDC);
	void			Draw_Text(CText *text, CDC*& pDC);
	void			Draw_Hatch(CHatch *hatch, CDC*& pDC);
	void			Draw_Spline(CSpline *spl, CDC*& pDC);
	void			Draw_Sheet(CSheet *sheet, CDC*& pDC);
	void			Draw_Image(CImage *image, CDC*& pDC);

	void			DrawSoild(CDC*& pDC, RgPointArray& apt, int color);
	void			DrawSolidLine(CDC* pDC, RgPoint p1, RgPoint p2, COLORREF color, double penthk);

	static void		DrawFillR(CDC* pDC, CPoint topLeft, CPoint bottomRight, COLORREF color);
	void			DrawFill(CDC* pDC, CPoint topLeft, CPoint bottomRight, int color);
	static void		DrawPixcel(CDC* pDC, CPoint pt, COLORREF color);
	static void		DrawLineR(CDC* pDC, CPoint p1, CPoint p2, COLORREF color, int ltype=PS_SOLID, int penthk=1);
	void			DrawLine(CDC* pDC, CPoint p1, CPoint p2, int color=BLACK, int ltype=PS_SOLID, int penthk=1);
	void			DrawText(CDC* pDC, CPoint pt, LPCTSTR string, int color, int just, CFont *font);
	static CFont*	NewFont(long ltxsz, double angle=0.0, BOOL underline=false, BOOL bold=false, LPCTSTR sfont=_T("돋움"), BOOL bKorean=true);

	double			GetTextWidth(double txHg, LPCTSTR lpstr);
	int				GetFontIndex(double rtxsz, double angle, BOOL underline, BOOL bold, double vscale=1);
	int				GetFontIndex(double rtxsz);
	double			GetFontSize(long height, CRect ClientRect, double maxWidth, double maxheight, int szBorder=-1);
	CFont*			GetFont(int index);
	CFont*			GetFont(CText *text);
	int				GetFontWidth(CFont* pFont);
	CPen*			SetPen(CDC*& pDC, int ltype, int penthk, COLORREF color);

	void			dxfout(LPCTSTR lpsFile);
};

/////////////////////////////////////////////////////////////////////////////
// CEntity
/////////////////////////////////////////////////////////////////////////////
class CEntity
{
public:
	CEntity();
	~CEntity();

	int			color;
	int			penthk;
	int         ltype;
	CString		layer;

	NsDXDATA	Xdata;
	void  setXdata(NsDXDATA& data)
	{
		Xdata.bActive = data.bActive;
		if (Xdata.bActive)
		{
			Xdata.subj = data.subj;
			Xdata.sval = data.sval;
		}
	}

};

/////////////////////////////////////////////////////////////////////////////
// CLine
/////////////////////////////////////////////////////////////////////////////
class CLine   : public CEntity
{
public:
	CLine();
	~CLine();
    CLine *GetTail();

	RgPoint	p1;
	RgPoint	p2;
	int	 group;

	CLine		*next;
};

/////////////////////////////////////////////////////////////////////////////
// CArc Class
/////////////////////////////////////////////////////////////////////////////
class CArc   : public CEntity
{
public:
	CArc();
	~CArc();
    CArc *GetTail();

	RgPoint	pc;
	RgPoint	p1;
	RgPoint	p2;
	BOOL		bFill;

	CArc        *next;
};

/////////////////////////////////////////////////////////////////////////////
// CPline Class
/////////////////////////////////////////////////////////////////////////////
class CPline   : public CEntity
{
public:
	CPline();
	~CPline();
    CPline *GetTail();

	RgPointArray apt;
	RgDoubleArray  bulge;
	BOOL  bClose;

	CPline     *next;
};

/////////////////////////////////////////////////////////////////////////////
// CSpline Class
/////////////////////////////////////////////////////////////////////////////
class CSpline   : public CEntity
{
public:
	CSpline();
	~CSpline();
    CSpline *GetTail();

	RgPointArray apt;
	BOOL		bFill;

	CSpline     *next;
};

/////////////////////////////////////////////////////////////////////////////
// CText Class
/////////////////////////////////////////////////////////////////////////////
class CText   : public CEntity
{
public:
	CText();
	~CText();
    CText *GetTail();

	RgPoint	pt;
	CString		string;

	int			ifont;
	int         just;
	double      size;
	double      angle;
	BOOL		underline;
	BOOL		bold;
	int			istyle;	// 등록된 스타일 코드

	CText		*next;
};

/////////////////////////////////////////////////////////////////////////////
// CDim Class
/////////////////////////////////////////////////////////////////////////////
class CDim   : public CEntity
{
public:
	CDim();
	~CDim();
    CDim *GetTail();

	RgPoint	p1;
	RgPoint	p2;
	RgPoint	p3;
	RgPoint	_p1;
	RgPoint	_p2;
	CString		sdim;

	int         just;
	int			ifont;
	double      size;
	int			istyle;		// 등록된 스타일 코드
	BOOL		bAuto;		// false 이면 문자

	CDim		*next;
};

/////////////////////////////////////////////////////////////////////////////
// CHatch Class
/////////////////////////////////////////////////////////////////////////////
class CHatch   : public CEntity
{
public:
	CHatch();
	~CHatch();
    CHatch *GetTail();

	int				type;
	RgPointArray	apt;  // 외곽영역

	CHatch		*next;
};

/////////////////////////////////////////////////////////////////////////////
// CSheet Class
/////////////////////////////////////////////////////////////////////////////
class CSheet   : public CEntity
{
public:
	CSheet();
	~CSheet();
    CSheet *GetTail();

	int     type;
	RgPoint	p1;
	RgPoint	p2;

	CSheet		*next;
};

/////////////////////////////////////////////////////////////////////////////
// CImage Class
/////////////////////////////////////////////////////////////////////////////
class CImage : public CEntity
{
public:
	CImage();
	~CImage();
    CImage *GetTail();

	RgPoint			pt;
	HBITMAP			hBitmap;	// 256 Bitmap
	HSDIB			hDib;		// DrawDib 사용
	NsDrawHEADER	hDrawExt;	// 외부 Draw

	int				just;
	DWORD			width;		// -1이면 원래크기
	DWORD			height;

	CImage			*next;
};

#endif

