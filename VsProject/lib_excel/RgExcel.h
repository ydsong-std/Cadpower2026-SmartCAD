#if !defined(__NS_EXCEL_H__)
#define __RG_EXCEL_H__

// Cell Text Align
#define	DA_LEFT		-4131
#define	DA_CENTER	-4108
#define	DA_RIGHT	-4152
#define DA_TOP		-4160
#define DA_BOTTOM	-4107

// Border type
#define BD_DIAGD        0x0001		// Diagonal Down
#define BD_DIAGU        0x0002		// Diagonal Up
#define BD_LEFT         0x0004		// Edge Left
#define BD_RIGHT        0x0008		// Edge Top
#define BD_TOP          0x0010		// Edge Bottmp
#define BD_BOTTOM       0x0020		// Edge Right
#define BD_INSVERT      0x0040		// Inside Vertical
#define BD_INSHOR       0x0080		// Inside Horizontal

// Line Style
#define LS_CON			1		// Continuous
#define LS_DASHDOT		4		// DashDot	
#define LS_DASHDOTDOT	5		// DashDotDot	
#define LS_SLANTDOTDOT	6		// SlantDashDot	
#define LS_DASH			-4115	// Dash	
#define LS_DOT			-4118	// Dot
#define LS_DOUBLE		-4119	// Double	
#define LS_NONE			-4142	// None

// Line Weight
#define LW_HL			1		// HairLine
#define LW_THIN			2		// Thin
#define LW_THICK		4		// Thick
#define LW_MEDIUM		-4138	// Medium

// Color
#define XL_BLACK			1
#define XL_RED				3
#define XL_GRAY				15
#define XL_YELLOW			6
#define XL_GREEN			10
#define XL_CYAN				30
#define XL_BLUE				5
#define XL_MAGENTA			25
#define XL_WHITE			40

// Font
#define FN_GL				0		// 굴림체
#define FN_GS				1		// 궁서체
#define FN_DU				2		// 돋움체
#define FN_BT				3		// 바탕체

// Underline Style
#define UL_SINGLE			2		// Single line
#define UL_DOUBLE			-4119	// Double line
#define UL_DOUBLEACC		5		// Double Accounting line
#define UL_NONE				-4142	// None
#define UL_SINGLEACC		4		// Single Accounting line

#define TYP_COL  0
#define TYP_ROW  1

// 종이방향
#define XL_PORTRAIT		1
#define XL_LANDSCAPE	2

// 공급 용지
#define XL_PAPERA3		8
#define XL_PAPERA4		9
#define XL_PAPERA5		11
#define XL_PAPERB4		12
#define XL_PAPERB5		13

// Cell Data Format
#define NF_NONE			0			// 일반
#define NF_NUMBER		1			// 숫자
#define NF_CURRENCY		2			// 통화
#define NF_ACCOUNTS		3			// 회계
#define NF_DATE			4			// 날짜
#define NF_TIME			5			// 시간
#define NF_PERCENT		6			// 백분율
#define NF_FRACTION		7			// 분수
#define NF_EXPONENT		8			// 지수
#define NF_TEXT			9			// Text
#define NF_ETC			10			// 기타
#define NF_USER			11			// 사용자지정

//////////////////////////////////////////////////////////////////////////
///
///  LIB
///
//////////////////////////////////////////////////////////////////////////

#include <afxtempl.h>
#define _CLEAR_LIST_ while(GetCount()) { delete RemoveHead(); }
#define ENTS(array) (sizeof(array)/sizeof(array[0]))

//////////////////////////////////////////////////////////
///
typedef struct _RG_XREANGE_
{
	int col1;
	int row1;
	int col2;
	int row2;

	void set(int c1, int r1, int c2, int r2)
	{
		col1=c1; row1=r1; col2=c2; row2=r2;
	}
	void set(int c, int r)
	{
		col1=c; row1=r; col2=c; row2=r;
	}
	void operator = (struct _RG_XREANGE_& r)
	{
		set(r.col1, r.row1, r.col2, r.row2);
	}
	BOOL operator == (struct _RG_XREANGE_& r)
	{
		return ((col1==r.col1 && row1==r.row1) && (col2==r.col2 && row2==r.row2));
	}
	void NextRow(int row=1)
	{
		row1+=row; row2+=row;
	}
	void NextCol(int col=1)
	{
		col1+=col; col2+=col;
	}

	CString GetCellName(int index)
	{
		int col = (index==0 ? col1 : col2);
		int row = (index==0 ? row1 : row2);

		TCHAR szColumn[3];
		szColumn[0] = _T('\0');	

		int nFirstLetter	= (col - 1) / 26;
		int nSecondLetter	= (col - 1) % 26;
		if(nFirstLetter > 0)
		{
			szColumn[0] = (TCHAR)((int)'A' + nFirstLetter);
			szColumn[1] = (TCHAR)((int)'A' + nSecondLetter);
			szColumn[2] = _T('\0');
		}
		else
		{
			szColumn[0] = (TCHAR)((int)'A' + nSecondLetter);
			szColumn[1] = _T('\0');
		}

		CString strCellName;
		strCellName.Format(_T("%s%d"), szColumn, row);
		return strCellName;
	}

} RgXRange;



//////////////////////////////////////////////////////////
///
typedef struct _RG_BORDER_
{
	UINT	nType;
	int		color;
	int		lnStyle;
	int		Weight;

	void setType(UINT type) { nType=type; }
	void set(UINT type=BD_LEFT|BD_RIGHT|BD_TOP|BD_BOTTOM, int clr=XL_BLACK, int style=LS_CON, int wt=LW_THIN)
	{
		nType=type; color=clr; lnStyle=style; Weight=wt;
	}

	void SetValue(Range& range)
	{
		if (nType==0)
			return;
		range.Select();
		if (range.m_lpDispatch)
		{
			Borders borders = range.GetBorders();
			UINT typeArr[] = { BD_DIAGD, BD_DIAGU, BD_LEFT, BD_TOP, BD_BOTTOM, BD_RIGHT, BD_INSVERT, BD_INSHOR };
			UINT postArr[] = { 5, 6, 7, 8, 9, 10, 11, 12 };
			for (int ip=0; ip<ENTS(typeArr); ip++)
			{
				if (nType & typeArr[ip])
				{
					Border bor = borders.GetItem((long)postArr[ip]);
					bor.SetLineStyle(COleVariant((long)lnStyle));
					bor.SetWeight(COleVariant((long)Weight));
					bor.SetColorIndex(COleVariant((long)color));
				}
			}
		}
	}
} RgXBorder;


//////////////////////////////////////////////////////////
///
typedef struct _RG_XFONT_
{
	CString		sName;
	int			bold;
	int			color;
	int			italic;
	double		size;
	int			underline;

	void set(LPCTSTR sfN, double sz, int clr=XL_BLACK, int under=false, int bB=false, int ital=false)
	{
		bold=bB; color=clr; italic=ital; size=sz; underline=under; sName=sfN;
	}

	CString		GetFontName(int index)
	{
		CString sName;
		switch(index)
		{
		case FN_GL:	sName = _T("굴림");	break;
		case FN_GS:	sName = _T("궁서");	break;
		case FN_DU:	sName = _T("돋움");	break;
		case FN_BT:	sName = _T("바탕");	break;
		}
		return sName;
	}

	void SetValue(Range& range)
	{
		if (sName.IsEmpty() && bold+color+italic+size+underline==-5)
			return;

		range.Select();
		Font font = range.GetFont();
		if (font.m_lpDispatch)
		{
			if (!sName.IsEmpty()) font.SetName(COleVariant((LPCTSTR)sName));
			if (size!=-1) font.SetSize(COleVariant((double)size));
			if (bold!=-1) font.SetBold(COleVariant((long)bold));
			if (color!=-1) font.SetColorIndex(COleVariant((long)color));
			if (italic!=-1) font.SetItalic(COleVariant((long)italic));
			if (underline!=-1) font.SetUnderline(COleVariant((long)underline));
		}
	}

} RgXFont;



//////////////////////////////////////////////////////////
///
class RgXData
{
public:
	RgXData()
	{
		pBorder=NULL;
		AlignHor=DA_CENTER;
		AlignVer=DA_CENTER;
		format=NF_NONE;
		font.set(_T(""), -1, -1, -1, -1, -1);
	}
	~RgXData() 
	{
		if (!pBorder) delete pBorder;
	};

public:
	CString		string;
	int			format;
	int			AlignHor;
	int			AlignVer;
	RgXFont		font;
	RgXBorder*	pBorder;

	void set(LPCTSTR str, int sz, int horA=DA_CENTER, int verA=DA_CENTER, int f=NF_NONE)
	{
		string=str;	AlignHor=horA; AlignVer=verA; format=f;
		font.size=sz;
	}
	void setBorder(UINT type=BD_LEFT|BD_RIGHT|BD_TOP|BD_BOTTOM, int clr=XL_BLACK, int style=LS_CON, int wt=LW_THIN)
	{
		if (pBorder==NULL)
			pBorder = new RgXBorder;
		pBorder->set(type, clr, style, wt);
	}
	void setFont(LPCTSTR sfName, double size, int color=XL_BLACK, int under=false, int bBold=false, int italic=false)
	{
		font.set(sfName, size, color, under, bBold, italic);
	}
	void setColor(int clr)  { font.color = clr;	}
	void setSize(double sz) { font.size = sz; }
	void setBold(bool bBold) { font.bold = bBold; }
	void setUnderline(bool under) { font.underline = under; }
};



////////////////////////////////////////////////////////
////
class RgXlsCell
{
public:
	RgXlsCell(RgXRange& range)
	{
		m_range = range;
		m_color = -1;
		m_colSize = -1;
		m_rowSize = -1;
		m_bMerge = false;
		m_pData = NULL;
		m_pFont = NULL;
		m_pBorder = NULL;
	}
	~RgXlsCell()
	{
		clear();
	}

public:
	RgXRange		m_range;

	COLORREF		m_color;		// -1:default,  XL_WHITE
	double			m_colSize;		// TYP_COL
	double			m_rowSize;		// TYP_ROW

	BOOL			m_bMerge;
	RgXData*		m_pData;
	RgXFont*		m_pFont;
	RgXBorder*		m_pBorder;

public:
	void	SetSize(int type, double size=-1) { if (type==TYP_COL) m_colSize=size; else m_rowSize=size; }
	void	SetColor(COLORREF color=-1) { m_color=color; }
	void	SetMerge(BOOL mode=true) { m_bMerge=mode; }
	void	SetData(LPCTSTR str, int size=-1, int Ahor=DA_CENTER, int Aver=DA_CENTER, int format=NF_NONE)
	{
		if (m_pData==NULL)
			m_pData = new RgXData;
		m_pData->set(str, size, Ahor, Aver, format);
	}
	void	SetBorder(UINT type=BD_LEFT|BD_RIGHT|BD_TOP|BD_BOTTOM, int clr=XL_BLACK, int style=LS_CON, int wt=LW_THIN)
	{
		if (m_pBorder==NULL)
			m_pBorder = new RgXBorder;
		m_pBorder->set(type, clr, style, wt);
	}

	void clear()
	{
		if (m_pData) delete m_pData;
		if (m_pFont) delete m_pFont;
		if (m_pBorder) delete m_pBorder;
	}
};




////////////////////////////////////////////////////////
////
typedef struct _RgXPAGE_
{
	long		orientation;
	long		paper;
	double		leftMargin;
	double		rightMargin;
	double		topMargin;
	double		bottomMargin;
	double		headerMargin;
	double		footerMargin;

	CString		leftHeader;			// Header
	CString		centerHeader;
	CString		rightHeader;
	CString		leftFooter;			// Footer
	CString		centerFooter;
	CString		rightFooter;
	CString		printTitleRows;		// Print시 Rows의 값을 Page마다 출력

	void init(int Orient, int Pager, LPCTSTR title)
	{
		orientation		= Orient;   // XL_LANDSCAPE;
		paper			= Pager;    // XL_PAPERA4;
		leftMargin		= 1;
		rightMargin		= 1;
		topMargin		= 1;
		bottomMargin	= 1;
		headerMargin	= 0.5;
		footerMargin	= 0.5;
		printTitleRows	= _T("$6:$6");
		centerFooter	= _T("- &P/&N -");
		rightFooter		= title;
	}

	void set(struct _RgXPAGE_* pData)
	{
		orientation		= pData->orientation;
		paper			= pData->paper;
		leftMargin		= pData->leftMargin;
		rightMargin		= pData->rightMargin;
		topMargin		= pData->topMargin;
		bottomMargin	= pData->bottomMargin;
		headerMargin	= pData->headerMargin;
		footerMargin	= pData->footerMargin;
		printTitleRows	= pData->printTitleRows;
		centerFooter	= pData->centerFooter;
		rightFooter		= pData->rightFooter;	
	}

	void PageSetup(_Application& app, PageSetup page)
	{
		page.SetOrientation(orientation);
		page.SetPaperSize(paper);
		page.SetLeftMargin(app.InchesToPoints(leftMargin/2.54));
		page.SetRightMargin(app.InchesToPoints(rightMargin/2.54));
		page.SetTopMargin(app.InchesToPoints(topMargin/2.54));
		page.SetBottomMargin(app.InchesToPoints(bottomMargin/2.54));
		page.SetHeaderMargin(app.InchesToPoints(headerMargin/2.54));
		page.SetFooterMargin(app.InchesToPoints(footerMargin/2.54));

		page.SetLeftHeader(leftHeader);
		page.SetLeftFooter(leftFooter);
		page.SetCenterHeader(centerHeader);
		page.SetCenterFooter(centerFooter);
		page.SetRightHeader(rightHeader);
		page.SetRightFooter(rightFooter);
		page.SetPrintTitleRows(printTitleRows);
	}




} RgXPAGE;

#endif

