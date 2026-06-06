// DimMainDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "aced.h"
//#include "Cvar.h"
#include "resource.h"
#include "Dlg_InputBox1.h"
#include "DimMainDlg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if		_R14_
#define ArrowNum 48
#else
//#elif	_R15_
#define ArrowNum 50
#endif


TCHAR* ArrowItem[ArrowNum] = {	
        _T("Z_NONE"),          _T("Z_NONE"),			// 캐드파워 화살촉...
        _T("Z_DOT"),           _T("Z_DOT"),				// 캐드파워 화살촉...
        _T("Z_TICK"),          _T("Z_TICK"),			// 캐드파워 화살촉...
        _T("Z_ARROW"),         _T("Z_ARROW"),			// 캐드파워 화살촉...
        _T("ClosedFilled"),    _T("닫고 채움"),			// 블록없음...
        _T("ClosedBlank"),     _T("닫고 비움"),
        _T("Closed"),          _T("닫기"),
        _T("Dot"),             _T("점"),
        _T("ArchTick"),        _T("건축 눈금"),
        _T("Oblique"),         _T("기울기"),
        _T("Open"),            _T("열기"),
        _T("Origin"),          _T("원점 지시자"),
#ifndef _ACR14				//-- by iknow... 2005.10.10 --//
        _T("Origin2"),         _T("원점 지시자2"),		// 15 이상...
#endif
        _T("Open90"),          _T("오른쪽 각도"),
        _T("Open30"),          _T("열기 30"),
        _T("DotSmall"),        _T("작은 점"),
        _T("DotBlank"),        _T("빈점"),
        _T("Small"),           _T("빈 작은 점"),
        _T("BoxBlank"),        _T("상자"),
        _T("BoxFilled"),       _T("상자 채움"),
        _T("DatumBlank"),      _T("삼각 기준"),
        _T("DatumFilled"),     _T("삼각 기준 채우기"),
        _T("Integral"),        _T("정수"),
        _T("None"),            _T("없음"),
        _T("Etc"),             _T("기타 사용자 화살")	// 사용자 블록...
};

//-- by iknow... 2003.10.01 --//
//  AutoCAD 2004 , AutoCAD LT2004 한글판에서 특정 치수블록명만 한글로 번역되어 있는 버그로
//	코드 수정해야함..
// "열기(O)", "빈상자", "상자 채움" "없음"



extern _TCHAR* BLOCKNAME[4];
extern CDimMainDlg _DimMainDlg;

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#ifdef	_R14_
extern "C" HINSTANCE _hdllInstance;
#else
//#elif	_R15_
extern HINSTANCE _hdllInstance;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDimMainDlg dialog

CDimMainDlg::CDimMainDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDimMainDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDimMainDlg)
	//}}AFX_DATA_INIT
	m_bMod = false; // 초기값.
	m_bExplode = FALSE;
	m_bBaseDraw = FALSE;
	m_bFixMode = FALSE;
//	m_bReDef = TRUE;			//-- by iknow... 2003.06.17 --// 항상 재정의 하도록 수정...
	m_bByCpScale = TRUE;
	m_bSameArrow = TRUE;
	m_nUseDec = 1;
	m_nSelTab = 0;
	m_dFixLength = 10.0;		// 고정길이.
	m_nMethod = 0;
	m_dCpScale = 50.0;
	m_dBlockHeight = 2.5;
	m_dBlockWidth = 0.5;
	m_dDimscale = 50.0;
	m_dDimgap = 0.625;
	m_dDimtxt = 2.5;
	m_dDimdli = 5.0;  // m_dDimtxt 의 2배 정도..
	m_dDimexo = 0.625;
	m_nDimdec = 0;
	m_nOptHVA = 0;
	m_nOptUpDn = 0;
	m_nOptMaAt = 0;
	m_nUpDraw = 0;
	m_nUseMiter = 0;
	m_nUseComma = 1;
	m_nTextClr = 256;		//BYBLOCK(0)     BYLAYER(256)
	m_nLineClr = 256;
	m_nAssistClr = 256;
}

void CDimMainDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDimMainDlg)
	DDX_Control(pDX, IDC_COMBO_ARROW1, m_cmbArrow1);
	DDX_Control(pDX, IDC_COMBO_ARROW2, m_cmbArrow2);
	DDX_Radio(pDX, IDC_METHOD_RADIO1, m_nMethod);
	DDX_Check(pDX, IDC_BYCPSCALE_CHECK, m_bByCpScale);
	DDX_Check(pDX, IDC_EXPLODE_CHECK, m_bExplode);
	DDX_Check(pDX, IDC_BASE_DRAW_CHECK, m_bBaseDraw);
	DDX_Check(pDX, IDC_FIX_LENGTH_CHECK, m_bFixMode);		// 세부설정
	DDX_Check(pDX, IDC_SAME_ARROW_CHECK, m_bSameArrow);
	DDX_Radio(pDX, IDC_OPTION_RADIO1, m_nOptHVA);
	DDX_Radio(pDX, IDC_OPTION_RADIO4, m_nOptUpDn);
	DDX_Radio(pDX, IDC_OPTION_RADIO6, m_nOptMaAt);
	DDX_Text(pDX, IDC_FIX_LENGTH_EDIT, m_dFixLength);
	DDX_Text(pDX, IDC_CPSCALE_EDIT, m_dCpScale);
	DDX_Text(pDX, IDC_GAB_A, m_dDimtxt);
	DDX_Text(pDX, IDC_GAB_B, m_dDimgap);
	DDX_Text(pDX, IDC_GAB_C, m_dDimdli);
	DDX_Text(pDX, IDC_GAB_D, m_dDimexo);
	DDX_Text(pDX, IDC_SCALE, m_dDimscale);
	DDX_Text(pDX, IDC_SOSU_NUM, m_nDimdec);
	DDX_Text(pDX, IDC_BLOCK_HEIGHT, m_dBlockHeight); // 화살 크기 부분.
	DDX_Text(pDX, IDC_BLOCK_WIDTH, m_dBlockWidth);
	DDX_Check(pDX, IDC_SOSU_CHECK, m_nUseDec);
	DDX_Check(pDX, IDC_UP_CHECK, m_nUpDraw);
	DDX_Check(pDX, IDC_COMMA_CHECK, m_nUseComma);
	DDX_Check(pDX, IDC_MITER_CHECK, m_nUseMiter);
	DDX_Control(pDX, IDC_DIMSTYLE_COMBO, m_cmbDimstyle);
	DDX_Control(pDX, IDC_TEXTSTYLE_COMBO, m_cmbDimTxsty); // 문자 관련.
	DDX_Control(pDX, IDC_TAB_MAIN, m_tabMain);
	DDX_Control(pDX, IDC_TEXT_COLOR, m_btnTextClr);
	DDX_Control(pDX, IDC_LINE_COLOR, m_btnLineClr);
	DDX_Control(pDX, IDC_ASSIST_COLOR, m_btnAssistClr);
	//}}AFX_DATA_MAP
}
BEGIN_MESSAGE_MAP(CDimMainDlg, CDialog)
	//{{AFX_MSG_MAP(CDimMainDlg)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_MAIN, OnSelchangeTabMain)
	ON_BN_CLICKED(IDC_COMMA_CHECK, OnCommaCheck)
	ON_BN_CLICKED(IDC_MITER_CHECK, OnMiterCheck)
	ON_BN_CLICKED(IDC_UP_CHECK, OnUpCheck)
	ON_BN_CLICKED(IDC_SOSU_CHECK, OnSosuCheck)
	ON_BN_CLICKED(IDC_TEXT_COLOR, OnTextColor)
	ON_BN_CLICKED(IDC_LINE_COLOR, OnLineColor)
	ON_BN_CLICKED(IDC_ASSIST_COLOR, OnAssistColor)
	ON_BN_CLICKED(IDC_DIMSTYLE_DDIM, OnDimstyleDdim)
	ON_BN_CLICKED(IDC_TEXTSTYLE, OnTextstyle)
	ON_BN_CLICKED(IDC_DIMSTYLE_ADD, OnDimstyleAdd)
	ON_BN_CLICKED(IDC_DIMSTYLE_DEL, OnDimstyleDel)
	ON_BN_CLICKED(IDC_DIMSTYLE_REN, OnDimstyleRen)
	ON_BN_CLICKED(IDC_SAME_ARROW_CHECK, OnSameArrowCheck)
	ON_BN_CLICKED(IDC_APPLY_BTN, OnApplyBtn)
	ON_CBN_SELCHANGE(IDC_COMBO_ARROW1, OnSelchangeComboArrow1)
	ON_CBN_SELCHANGE(IDC_COMBO_ARROW2, OnSelchangeComboArrow2)
	ON_CBN_CLOSEUP(IDC_COMBO_ARROW1, OnCloseupComboArrow1)
	ON_CBN_CLOSEUP(IDC_COMBO_ARROW2, OnCloseupComboArrow2)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_METHOD_RADIO1, OnBtnClicked)
	ON_BN_CLICKED(IDC_METHOD_RADIO2, OnBtnClicked)
	ON_BN_CLICKED(IDC_METHOD_RADIO3, OnBtnClicked)
	ON_BN_CLICKED(IDC_METHOD_RADIO4, OnBtnClicked)
	ON_BN_CLICKED(IDC_METHOD_RADIO5, OnBtnClicked)
	ON_BN_CLICKED(IDC_METHOD_RADIO6, OnBtnClicked)
	ON_BN_CLICKED(IDC_METHOD_RADIO7, OnBtnClicked)
	ON_BN_CLICKED(IDC_EXPLODE_CHECK, OnBtnClicked)
	ON_BN_CLICKED(IDC_BYCPSCALE_CHECK, OnBtnClicked)
	ON_BN_CLICKED(IDC_BASE_DRAW_CHECK, OnBtnClicked)
	ON_BN_CLICKED(IDC_FIX_LENGTH_CHECK, OnBtnClicked)
	ON_EN_CHANGE(IDC_SCALE, OnEditBoxChange)
	ON_EN_CHANGE(IDC_GAB_A, OnEditBoxChange)
	ON_EN_CHANGE(IDC_GAB_B, OnEditBoxChange)
	ON_EN_CHANGE(IDC_GAB_C, OnEditBoxChange)
	ON_EN_CHANGE(IDC_GAB_D, OnEditBoxChange)
	ON_EN_CHANGE(IDC_SOSU_NUM, OnEditBoxChange)
	ON_EN_CHANGE(IDC_BLOCK_HEIGHT, OnEditBoxChange)
	ON_EN_CHANGE(IDC_BLOCK_WIDTH, OnEditBoxChange)
	ON_MESSAGE(WM_SYMBOLTABLE_COMBO_SELCHANGE, OnSelchangeCmbo)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDimMainDlg message handlers

BOOL CDimMainDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	InitArrowCombo();		// 화살촉버튼 초기화

	TC_ITEM tcit;			// 탭버튼 초기화
	CString tabname[2] = {_T("그리기"), _T("수  정")};	
	for(int i=0; i<2; i++) {
		tcit.mask = TCIF_TEXT;
		tcit.pszText = tabname[i].GetBuffer(10);
		tcit.cchTextMax = 0;
		tcit.iImage = 0;
		tcit.lParam = NULL;
		m_tabMain.InsertItem(i, &tcit);
	}

//	Data
	m_dCpScale = getCpScale();						//-- by iknow... 2003.06.23 --//
	LoadProfile();

	LoadMethodBitmap(true); // 그림버튼 초기화.		//-- by iknow... 2003.08.11 --// 
	LoadToolTips(true);		// 툴팁 초기화.

//-- by iknow... 2006.9.21 --// 위치 수정..
	m_cmbDimstyle.setTable(AcDbDimStyleTableRecord::desc());
	m_cmbDimTxsty.setTable(AcDbTextStyleTableRecord::desc());
	m_cmbDimstyle.Init(m_strDimSty);	// 치수유형콤보 초기화. 이전값.
	m_cmbDimTxsty.Init(m_strDimtxsty);	// 문자유형콤보 초기화.

	LoadDimstyleData(m_strDimSty);
	m_tabMain.SetCurSel(m_nSelTab);

	UpdateData(FALSE);	//-- by iknow... 2003.06.23 --//
	UpdateDialog();		// UpdateData(TRUE)
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

AcDbObjectId CDimMainDlg::GetSelDimstyleId()
{
	AcDbObjectId idStyle;
	idStyle = nameToSymbolId(AcDbDimStyleTableRecord::desc(), m_strDimSty);
	if (!idStyle)
	{
		idStyle = acdbCurDwg()->dimstyle();
		LoadDimstyleData(idStyle);
	}
	return idStyle;
}

void CDimMainDlg::InitArrowCombo()		
{
	for(int i=0;i<ArrowNum;i+=2) {	//-- by iknow... 2003.08.01 --//
		m_cmbArrow1.AddIcon(ArrowItem[i], ArrowItem[i+1]);
		m_cmbArrow2.AddIcon(ArrowItem[i], ArrowItem[i+1]);
	}
}

void CDimMainDlg::LoadMethodBitmap(bool bInit)
{
	UINT mID[8] = {IDC_METHOD_RADIO1, IDC_METHOD_RADIO2, IDC_METHOD_RADIO3, IDC_METHOD_RADIO4,
				   IDC_METHOD_RADIO5, IDC_METHOD_RADIO6, IDC_METHOD_RADIO7, IDC_METHOD_RADIO8};
	UINT nID[2][8] = {
		{IDB_MET11, IDB_MET12, IDB_MET13, IDB_MET14, IDB_MET15, IDB_MET16, IDB_MET17, IDB_MET18},
		{IDB_MET21, IDB_MET22, IDB_MET23, IDB_MET24, IDB_MET25, IDB_MET27, IDB_MET26, IDB_MET28} 
	};

	if(bInit)
	{
		for (int i=0; i<8; i++)	
			m_btnMethod[i].Attach(mID[i], this);
	}

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<8; i++)
		m_btnMethod[i].DeleteObject();	//free bitmap object

	if (m_nSelTab != 0 && m_nSelTab != 1)
		m_nSelTab = 0;

	for (i=0; i<8; i++)
		m_btnMethod[i].LoadBitmap(nID[m_nSelTab][i], false);
}

void CDimMainDlg::LoadToolTips(bool bInit)
{
	_TCHAR* MSG[2][8] = {
		{_T("점 지정 치수 그리기"), _T("창 선택 치수 그리기"),
			_T("상,하위 치수 그리기"), _T("선 지정 치수 그리기"),
			_T("엔터티 지정 치수 그리기"), _T("반지름치수 그리기"),
			_T("각도치수 그리기"), _T("호 치수 그리기")} ,
		{_T("치수선 화살촉 바꾸기"), _T("치수선 나누기"),
			_T("치수선 합치기"), _T("치수문자 내용바꾸기"),
			_T("치수문자 위치이동"), _T("치수문자 원래위치"),
			_T("현재의 치수로 설정"), _T("선택된 치수로 설정")}
	};
	if (m_nSelTab != 0 && m_nSelTab != 1)		m_nSelTab = 0;

	if (bInit)
	{
		CString str;
		for (int i=0; i<8; i++) {
			str =  MSG[m_nSelTab][i];		// x64...
			m_btnMethod[i].SetToolTip(str);
		}
	}
	else
	{
		for (int i=0; i<8; i++)
			m_btnMethod[i].UpdateToolTip((CString)MSG[m_nSelTab][i]);
	}
}


//----------------------------------------------------------------------------------

void CDimMainDlg::OnBtnClicked()
{
	UpdateData(TRUE);
	UpdateDialog();
}

void CDimMainDlg::UpdateDialog()
{
	int i;
	UINT cID[7] = {IDC_OPTION_RADIO1, IDC_OPTION_RADIO2, IDC_OPTION_RADIO3, IDC_OPTION_RADIO4,
				   IDC_OPTION_RADIO5, IDC_OPTION_RADIO6, IDC_OPTION_RADIO7};
	UINT val[4][7] = {  {1, 1, 1, 0, 0, 0, 0},   // 수평,수직,경사 활성화.
						{0, 0, 0, 1, 1, 0, 0},   // 위쪽,아래쪽 활성화.
						{0, 0, 0, 0, 0, 1, 1},	 // 수동,자동 활성화.
						{0, 0, 0, 0, 0, 0, 0} }; // 선택없음

	if (m_nSelTab!=0)
		for(i=0;i<7;i++)	GetDlgItem(cID[i])->EnableWindow(val[3][i]);
	else
	{		
		switch (m_nMethod) {
		case 0 :
		case 1 :
		case 4 :
			for(i=0;i<7;i++)	GetDlgItem(cID[i])->EnableWindow(val[0][i]);	break;
		case 2 :
			for(i=0;i<7;i++)	GetDlgItem(cID[i])->EnableWindow(val[1][i]);	break;
		case 3 :
			for(i=0;i<7;i++)	GetDlgItem(cID[i])->EnableWindow(val[2][i]);	break;
		case 5 :
		case 6 :
		case 7 :
		default :
			for(i=0;i<7;i++)	GetDlgItem(cID[i])->EnableWindow(val[3][i]);	break;
		}
	}	
	GetDlgItem(IDC_CPSCALE_EDIT)->EnableWindow(m_bByCpScale);
	GetDlgItem(IDC_FIX_LENGTH_EDIT)->EnableWindow(m_bFixMode);
	
	m_cmbDimTxsty.setCurSelName(m_strDimtxsty);

	if (m_nUseDec!=1)
		GetDlgItem(IDC_SOSU_NUM)->EnableWindow(FALSE);

	if(!m_cmbArrow1.SetCurSelIcon(m_strArrow1))
		m_cmbArrow1.SetCurSelIcon(_T("Etc"));	
	if(!m_cmbArrow2.SetCurSelIcon(m_strArrow2))
		m_cmbArrow2.SetCurSelIcon(_T("Etc"));	

	bool enable = false;
	int sel1 = m_cmbArrow1.GetCurSel();
	int sel2 = m_cmbArrow2.GetCurSel();
	if((0<=sel1 && sel1<=3) || (0<=sel2 && sel2<=3))	enable=true;
	GetDlgItem(IDC_BLOCK_WIDTH)->EnableWindow(enable);

	SetColor(m_btnTextClr, m_nTextClr);
	SetColor(m_btnLineClr, m_nLineClr);
	SetColor(m_btnAssistClr, m_nAssistClr);
}

//----------------------------------------------------------------------------------

void CDimMainDlg::SaveProfile()
{
	TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("DIMMAINDLG");	
	_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

	_SavePro(section, _T("TABMAIN"), m_nSelTab, inifile);	
	_SavePro(section, _T("METHOD"), m_nMethod, inifile);	
	_SavePro(section, _T("OPTION1"), m_nOptHVA, inifile);	
	_SavePro(section, _T("OPTION2"), m_nOptUpDn, inifile);	
	_SavePro(section, _T("OPTION3"), m_nOptMaAt, inifile);	
	_SavePro(section, _T("BLOCKHEIGHT"), m_dBlockHeight, inifile);	
	_SavePro(section, _T("BLOCKWIDTH"), m_dBlockWidth, inifile);	
	_SavePro(section, _T("FIXMODE"), (bool)m_bFixMode, inifile);	// 2007.1 x64 Migration
	_SavePro(section, _T("FIXLENGTH"), m_dFixLength, inifile);	
	_SavePro(section, _T("BASEDRAW"), (bool)m_bBaseDraw, inifile);	// 2007.1 x64 Migration
	_SavePro(section, _T("BYCPSCALE"), (bool)m_bByCpScale, inifile);	// 2007.1 x64 Migration
	//_SavePro(section, _T("CPSCALE"), m_dCpScale, inifile);	// ryu modify...2007/10/30
//	_SavePro(section, "REDEF", m_bReDef, inifile);			//-- by iknow... 2003.06.17 --//
	_SavePro(section, _T("LASTDIMSTY"), m_strDimSty, inifile);	
}

void CDimMainDlg::LoadProfile()
{
	TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("DIMMAINDLG");	
	_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

//-- ryu modify...2007/10/29
//-- (bool&) 이 없어서 m_bFixMode, m_bBaseDraw, m_bByCpScale 값을 올바르게 가지고 올수 없었음.
	_LoadPro(section, _T("TABMAIN"), m_nSelTab, 0, inifile);	
	_LoadPro(section, _T("METHOD"), m_nMethod, 0, inifile);	
	_LoadPro(section, _T("OPTION1"), m_nOptHVA, 0, inifile);	
	_LoadPro(section, _T("OPTION2"), m_nOptUpDn, 0, inifile);	
	_LoadPro(section, _T("OPTION3"), m_nOptMaAt, 0, inifile);	
	_LoadPro(section, _T("BLOCKHEIGHT"), m_dBlockHeight, 2.5, inifile);	
	_LoadPro(section, _T("BLOCKWIDTH"), m_dBlockWidth, 1, inifile);	
	_LoadPro(section, _T("FIXMODE"), (bool&)m_bFixMode, 0, inifile);	// 2007.1 x64 Migration
	_LoadPro(section, _T("FIXLENGTH"), m_dFixLength, 100.0, inifile);	
	_LoadPro(section, _T("BASEDRAW"), (bool&)m_bBaseDraw, 0, inifile);	// 2007.1 x64 Migration
	_LoadPro(section, _T("BYCPSCALE"), (bool&)m_bByCpScale, 1, inifile);	// 2007.1 x64 Migration
	//_LoadPro(section, _T("CPSCALE"), m_dCpScale, 50, inifile);	// ryu modify...2007/10/30
//	_LoadPro(section, "REDEF", m_bReDef, 0, inifile);			//-- by iknow... 2003.06.17 --//
	_LoadPro(section, _T("LASTDIMSTY"), m_strDimSty, _T(""), inifile);	
}

//----------------------------------------------------------------------------------
void CDimMainDlg::SaveDimstyleData(const TCHAR* pszStyle)	
{
	AcDbObjectId idStyle = nameToSymbolId(AcDbDimStyleTableRecord::desc(), pszStyle);
	if (!idStyle)
		idStyle = acdbCurDwg()->dimstyle();

	AcDbDimStyleTableRecord *pRec;
	if (acdbOpenObject(pRec, idStyle, AcDb::kForWrite)==Acad::eOk)
	{
		int nIndex;
		if (m_bSameArrow)	// 화살촉.	//-- by iknow... 2003.06.23 --//
		{
			nIndex = m_cmbArrow1.GetCurSel();
			if ( 0 <= nIndex && nIndex <= 3)	{
				MakeDimBlock(nIndex, false);
			}
			if (m_strArrow1==_T("ClosedFilled"))	m_strArrow1 = _T(".");	
			pRec->setDimblk(m_strArrow1);
		}
		else
		{
			nIndex = m_cmbArrow1.GetCurSel();
			if ( 0 <= nIndex && nIndex <= 3)	{
				MakeDimBlock(nIndex, false);
			}
			if (m_strArrow1==_T("ClosedFilled"))	m_strArrow1 = _T(".");	
			pRec->setDimblk1(m_strArrow1);

			nIndex = m_cmbArrow2.GetCurSel();
			if ( 0 <= nIndex && nIndex <= 3)	{
				MakeDimBlock(nIndex, false);
			}
			if (m_strArrow2==_T("ClosedFilled"))	m_strArrow2 = _T(".");	
			pRec->setDimblk2(m_strArrow2);
		}

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_
		pRec->setDimdec(m_nDimdec);

		if (m_nUseComma==1)			pRec->setDimunit(8);
		else if (m_nUseComma==0)	pRec->setDimunit(2);
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
		pRec->setDimdec(m_nDimdec);
		pRec->setDimadec(m_nDimdec);

		if (m_nUseComma==1)			pRec->setDimlunit(6);
		else if (m_nUseComma==0)	pRec->setDimlunit(2);
#endif
		if (m_nUpDraw!=2)		// Tristate 감안해서 2일경우 통과.
		{	
			pRec->setDimtih(!m_nUpDraw);
			pRec->setDimtoh(!m_nUpDraw);
			pRec->setDimtix(m_nUpDraw);	 //-- by iknow... 2005.12.14 --// dimtix 변수 추가..
		}

		if(m_nUseMiter==1)			pRec->setDimlfac(0.001);
		else if(m_nUseMiter==0)		pRec->setDimlfac(1.000);
		
		int dimzin = pRec->dimzin();
		if(m_nUseDec==1 && dimzin>4)						pRec->setDimzin(0);
		else if(m_nUseDec==0 && (dimzin<=4||dimzin==12))	pRec->setDimzin(8);

		pRec->setDimtxt(m_dDimtxt); 			// 글자 크기.
		pRec->setDimgap(m_dDimgap);				// 문자와 치수선 간격.
		pRec->setDimdli(m_dDimdli);				// 치수선과 치수선의 거리
		pRec->setDimexo(m_dDimexo);				// 문자와 치수선 간격.
		pRec->setDimscale(m_dDimscale);			// 축척
		pRec->setDimasz(m_dBlockHeight);		// 화살크기	
		pRec->setDimsah(!m_bSameArrow);		
		pRec->setDimtxsty(m_cmbDimTxsty.getCurSelId());	// 문자유형.

		AcCmColor acmclr;
		acmclr.setColorIndex(m_nTextClr);		
		pRec->setDimclrt(acmclr);
		acmclr.setColorIndex(m_nLineClr);	
		pRec->setDimclrd(acmclr);
		acmclr.setColorIndex(m_nAssistClr);
		pRec->setDimclre(acmclr);

		if(idStyle==acdbCurDwg()->dimstyle())	// 현재 스타일 일경우 재정의 현상 방지.
			acdbCurDwg()->setDimstyleData(pRec);
		pRec->close();
	}
}

//----------------------------------------------------------------------------------

void CDimMainDlg::LoadDimstyleData()	// 대화상자에 치수명. 치수값 셋팅.
{	
	LoadDimstyleData(m_strDimSty);
}

void CDimMainDlg::LoadDimstyleData(const TCHAR* pszStyle)	
{
	AcDbObjectId idStyle;
	idStyle = nameToSymbolId(AcDbDimStyleTableRecord::desc(), pszStyle);
	if (idStyle)
		m_strDimSty = pszStyle;

	LoadDimstyleData(idStyle);
}

void CDimMainDlg::LoadDimstyleData(AcDbObjectId idStyle)
{	
//-- by iknow... 2003.06.11 --// CpScale 이 동기화 안돼는 오류수정.
//-- ryu modify... 2007/10/30 이부분때문에 scale 로드를 해도 다시 초기화 된다.
//	m_dCpScale = getCpScale(); 

	if (!idStyle)
	{
		idStyle = acdbCurDwg()->dimstyle();
		symbolIdToName(idStyle, m_strDimSty);
	}

	AcDbDimStyleTableRecord *pRec;
	if (acdbOpenObject(pRec, idStyle, AcDb::kForRead)==Acad::eOk)
	{

// 화살촉 설정.....
		TCHAR *dimblk1, *dimblk2;	
		if (pRec->dimsah())   // 다른 종류의 화살일때..
		{
			m_bSameArrow = FALSE;
			pRec->getDimblk1(dimblk1);
			pRec->getDimblk2(dimblk2);
			m_strArrow1 = dimblk1;
			m_strArrow2 = dimblk2;
			if (m_strArrow1==_T(""))	m_strArrow1=_T("ClosedFilled");	
			if (m_strArrow2==_T(""))	m_strArrow2=_T("ClosedFilled");	
			free(dimblk1);
			free(dimblk2);
		}
		else	  // 동일 종류의 화살일때..
		{
			m_bSameArrow = TRUE;
			pRec->getDimblk(dimblk1);
			m_strArrow1 = dimblk1;
			m_strArrow2 = dimblk1;
			if (m_strArrow1==_T("")) {	
				m_strArrow1=_T("ClosedFilled");	
				m_strArrow2=_T("ClosedFilled");	
			}
			free(dimblk1);
		}		
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_
		if (pRec->dimunit()==8)			m_nUseComma = 1;
		else if(pRec->dimunit()==2)		m_nUseComma = 0;
		else							m_nUseComma = 2;

		if (pRec->dimzin() <= 4)		m_nUseDec = 1;
		else							m_nUseDec = 0;
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
		if (pRec->dimlunit()==6)		m_nUseComma = 1;
		else if(pRec->dimlunit()==2)	m_nUseComma = 0;
		else							m_nUseComma = 2;

		if (pRec->dimzin() <= 4)					m_nUseDec = 1;
//-- by ryu... 2008.3.10 --//       
		else if (pRec->dimdec() != pRec->dimadec())	m_nUseDec = 2;
		else										m_nUseDec = 0;
#endif		
		if (pRec->dimlfac() == 0.001)	m_nUseMiter = 1;		// 미터 단위 표시.
		else if(pRec->dimlfac() == 1)	m_nUseMiter = 0;
		else							m_nUseMiter = 2;

//-- by iknow... 2005.12.14 --//	dimtix 변수 추가..
		if(!pRec->dimtih() && !pRec->dimtoh() && pRec->dimtix())		m_nUpDraw = 1;	// 문자위치...내 외부 모두 맞을때 체크.
		else if(!pRec->dimtih() || !pRec->dimtoh() || pRec->dimtix())	m_nUpDraw = 2;
		else m_nUpDraw = 0;	
		//if(!pRec->dimtih() && !pRec->dimtoh())		m_nUpDraw = 1;	// 문자위치...내 외부 모두 맞을때 체크.
		//else if(!pRec->dimtih() || !pRec->dimtoh())	m_nUpDraw = 2;
		//else m_nUpDraw = 0;	
//
		m_dDimtxt = pRec->dimtxt();				// 글자 크기.
		m_dDimgap = pRec->dimgap();				// 문자와 치수선 간격.
		m_dDimdli = pRec->dimdli();				// 치수선과 치수선의 거리
		m_dDimexo = pRec->dimexo();				// 문자와 치수선 간격.
		m_dDimscale = pRec->dimscale();			// 축척
		m_dBlockHeight = pRec->dimasz();		// 화살크기

		symbolIdToName(pRec->dimtxsty(), m_strDimtxsty);	// 문자유형.
// 색상.....
		m_nTextClr = pRec->dimclrt().colorIndex();
		m_nLineClr = pRec->dimclrd().colorIndex();
		m_nAssistClr = pRec->dimclre().colorIndex();

		pRec->close();
	}
}

//----------------------------------------------------------------------------------
//-- by iknow... 2003.06.23 --//
Acad::ErrorStatus CDimMainDlg::SaveDimstyle2DWT(const TCHAR* pszStyle)	
{
	return Acad::eOk;

	Acad::ErrorStatus es = Acad::eNotApplicable;
	CpCoVariable dimFile(_T("StartUp\\DimStyleFile"));	
	if (!dimFile.Type()) {
		ads_printf(_T("\n<*ERROR*> 치수 파일 이름이 유효하지 않습니다"));	
		return es;
	}
	CString strFile =  acpxDataLocation(0) + _T("\\") + (const TCHAR*)dimFile + _T(".dwt");	
	TCHAR szdwg[256];	
	VarGetString(_T("DWGNAME"), szdwg);	
	CString strDwg =  acpxDataLocation(0) + _T("\\") + szdwg;	
	if (strFile == szdwg)	return es;

	AcDbObjectId idStyle = nameToSymbolId(AcDbDimStyleTableRecord::desc(), pszStyle);
	if (!idStyle)
		idStyle = acdbCurDwg()->dimstyle();

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_
	AcDbDatabase Db(false), *pDb;
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
	AcDbDatabase Db(false, true), *pDb;
#endif
	pDb = &Db;
	if ((es=pDb->readDwgFile(strFile))!=Acad::eOk)	return es;

	AcDbDimStyleTableRecord *pRecFrom;
	if ((es=acdbOpenObject(pRecFrom, idStyle, AcDb::kForRead))!=Acad::eOk)	return es;
	es=dealDimStyleStuff(acdbCurDwg(), pRecFrom, pDb, true); // 블록및 문자유형 복사.
	pRecFrom->close();
	if (es!=Acad::eOk)	return es;

	AcDbDimStyleTable *pTable;
	AcDbDimStyleTableRecord *pRecTo;
	if ((es=pDb->getDimStyleTable(pTable, AcDb::kForWrite))!=Acad::eOk)		return es;
	if (!pTable->has(pszStyle))	{	// 해당 유형이 없을때 추가.
		pRecTo = new AcDbDimStyleTableRecord;
		pRecTo->setName(pszStyle);
		if ((es=pTable->add(pRecTo))!=Acad::eOk) {
			delete pRecTo;
			pTable->close();
			return es;
		}
	} else {						// 유형이 있으면 열기.
		if((es=pTable->getAt(pszStyle, *&pRecTo, AcDb::kForWrite))!=Acad::eOk) {
			pTable->close();
			return es;
		}
	}
	pTable->close();

	if ((es=acdbOpenObject(pRecFrom, idStyle, AcDb::kForRead))==Acad::eOk) { // 유형 복사.
		es=copySymbolTableRecord(pRecTo, pRecFrom);
	}
	pRecFrom->close();
	pRecTo->close();

	if (es==Acad::eOk)
		pDb->saveAs(strFile);
	return es;
}

//----------------------------------------------------------------------------------

void CDimMainDlg::OnApplyBtn() 
{
	// TODO: Add your control notification handler code here
//-- ryu modify... 2007-10-29	
//	UpdateData(TRUE);

	SaveDimstyleData(m_strDimSty);
	SaveDimstyle2DWT(m_strDimSty); //-- by iknow... 2003.06.11 --//
	SaveProfile();

//-- by iknow... 2003.07.01 --//
//	setCpScale(m_dCpScale);	  // 직접 저장 안함.
//-- by iknow... 2003.06.30 --//
//	UpdateDimension();        // 속도저하 원인으로 판단되어...
	m_bMod = false;
}

void CDimMainDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
//-- by iknow... 2003.07.01 --// 
	if(m_bMod&&m_nSelTab==0)  // 수정에서는 적용안함, 그리기에서만 내용적용.
	{
		UINT ret = AfxMessageBox(_T("변경된 값을 스타일에 적용하시겠습니까?"), MB_OKCANCEL);	
		if (ret==IDOK)
			SaveDimstyleData(m_strDimSty);	// 설정값을 유형에 저장.
		else
			LoadDimstyleData(m_strDimSty);	// 바뀐 대화상자의 내용을 복구.

//-- by iknow... 2003.07.01 --// 유형에 저장할때만  DWT에도 저장.
		SaveDimstyle2DWT(m_strDimSty);	
	}
	SaveProfile();
//-- by iknow... 2003.07.01 --//
//	setCpScale(m_dCpScale);	  // 직접 저장 안함.
//-- by iknow... 2003.06.30 --//
//	UpdateDimension();		  // 속도저하 원인으로 판단되어...
	m_bMod = false;
	CDialog::OnOK();
}

void CDimMainDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	m_bMod = false;
	CDialog::OnCancel();
}
//----------------------------------------------------------------------------------
void CDimMainDlg::OnDimstyleAdd() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	Dlg_InputBox1 dlg;
	dlg.setTitle(_T("새로운 치수 유형"));	
	dlg.setStatic(_T("치수 유형 이름"));	
	CTemporaryResourceOverride thisResource;
	if(dlg.DoModal()==IDOK)
	{
		CString strRef = m_cmbDimstyle.getCurSelName();
		CString strNew = dlg.getName();
		
		Acad::ErrorStatus es;
		if((es=addDimstyle(strRef, strNew))!=Acad::eOk)
		{		
			CString msg;
			if(es==Acad::eInvalidInput)
				msg.Format(_T("치수 유형 이름 \"%s\" 은 적합하지 않습니다!       "), strNew);	
			else if(es==Acad::eKeyNotFound)
				msg.Format(_T("참조할 치수 유형 \"%s\" 을 찾지 못했습니다!       "), strRef);	
			else if(es==Acad::eDuplicateRecordName)
				msg.Format(_T("\"%s\" 은 사용중인 치수 유형 이름 입니다!       "), strNew);	
			else
				msg.Format(_T("치수 유형 \"%s\" 을 추가하지 못했습니다!       "), strNew);	
			AfxMessageBox(msg);
			return; // es 별...  msg
		}		
		ads_printf(_T("\n 추가된 치수 유형 : \"%s\""), strNew);
		acedPostCommandPrompt();
		m_cmbDimstyle.Init(strNew);
		m_strDimSty = m_cmbDimstyle.getCurSelName();
	}
}

void CDimMainDlg::OnDimstyleDel() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CString strSel = m_cmbDimstyle.getCurSelName();
	Acad::ErrorStatus es;
	if((es=removeSymbol(AcDbDimStyleTableRecord::desc(), strSel))!=Acad::eOk)
	{
		CString msg;
		if(es==Acad::eKeyNotFound)
			msg.Format(_T("삭제할 치수 유형 \"%s\" 을 찾지 못했습니다!       "), strSel);	
		else if(es==Acad::eHandleInUse)	 //  사용중 의미로.. 
			msg.Format(_T("치수 유형 \"%s\" 은 사용중이어서 삭제될수 없습니다!       "), strSel);	
		else
			msg.Format(_T("치수 유형 \"%s\" 을 삭제하지 못했습니다!       "), strSel);	
		AfxMessageBox(msg);
		return;
	}
	ads_printf(_T("\n 삭제된 치수 유형 : \"%s\""), strSel);
	acedPostCommandPrompt();
	m_cmbDimstyle.Init();
	m_strDimSty = m_cmbDimstyle.getCurSelName();
}

void CDimMainDlg::OnDimstyleRen() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	Dlg_InputBox1 dlg;
	dlg.setTitle(_T("치수 유형 개명"));	
	dlg.setStatic(_T("새로운 치수유형 이름"));	
	CTemporaryResourceOverride thisResource;
	if(dlg.DoModal()==IDOK)
	{
		CString strSel = m_cmbDimstyle.getCurSelName();
		CString strNew = dlg.getName();

		Acad::ErrorStatus es;
		if((es=renameSymbol(AcDbDimStyleTableRecord::desc(), strSel, strNew))!=Acad::eOk)
		{
			CString msg;
			if(es==Acad::eInvalidInput)
				msg.Format(_T("치수 유형 이름 \"%s\" 은 적합하지 않습니다!       "), strNew);	
			else if(es==Acad::eKeyNotFound)
				msg.Format(_T("바꾸려는 치수 유형 \"%s\" 을 찾지 못했습니다!       "), strSel);	
			else if(es==Acad::eDuplicateRecordName)
				msg.Format(_T("\"%s\" 은 사용중인 치수 유형 이름 입니다!       "), strNew);	
			else
				msg.Format(_T("\"%s\" 에서 \"%s\" 로 개명하지 못했습니다!       "), strSel, strNew);	
			AfxMessageBox(msg);
			return;
		}
		ads_printf(_T("\n 개명된 치수 유형 : \"%s\" -> \"%s\" "), strSel, strNew);
		acedPostCommandPrompt();
		m_cmbDimstyle.Init(strNew);
		m_strDimSty = m_cmbDimstyle.getCurSelName();
	}
}

void CDimMainDlg::OnDimstyleDdim() 
{
	// TODO: Add your control notification handler code here
#ifndef _ACR14				//-- by iknow... 2005.10.10 --//
	runByFunctionAddr(_T("ddim"));	// "dimstyle"로 하면 2009에서 "-dimstyle" 명령이 실행됨
//-- by iknow... 2003.06.30 --//
//	UpdateDimension();	// 속도저하 원인으로 판단되어...
#endif
}

void CDimMainDlg::OnTextstyle() 
{
#ifndef _ACR14				//-- by iknow... 2005.10.10 --//
	//extern HINSTANCE m_hInstanceOld;
	//extern void invokeTextStyleDialog(AcDbDatabase*, CString*);

	//m_bMod = true;
	//AcDbObjectId txtStyId = acdbCurDwg()->textstyle();	// db 설정 백업.
 //   AfxSetResourceHandle(m_hInstanceOld);
	//invokeTextStyleDialog(acdbCurDwg(), &m_strDimtxsty);
 //   AfxSetResourceHandle(_hdllInstance);

	//if(txtStyId.isValid())	// db 설정 복구.
	//	acdbCurDwg()->setTextstyle(txtStyId);

	//m_cmbDimTxsty.Init(m_strDimtxsty);

	//invokeTextStyleDialog()가 존재하면 AutoCAD 2011에 로드 안됨
#endif
}

//----------------------------------------------------------------------------------

void CDimMainDlg::OnSelchangeTabMain(NMHDR* pNMHDR, LRESULT* pResult) 
{
	m_nSelTab = m_tabMain.GetCurSel();
	LoadMethodBitmap(false);
	LoadToolTips(false);
	*pResult = 0;

	UpdateDialog();
}

//----------------------------------------------------------------------------------

LRESULT CDimMainDlg::OnSelchangeCmbo(WPARAM wParam, LPARAM lParam)
{
	int	ret;
	switch(WPARAM(wParam)) {
	case IDC_DIMSTYLE_COMBO:
		if ((ret=m_cmbDimstyle.GetCurSel())!=LB_ERR)
		{
			m_cmbDimstyle.GetLBText(ret, m_strDimSty);	// 변경 직후값을  m_strDimSty 로 설정.
			LoadDimstyleData(m_strDimSty);	// 선택직후 유형을 대화상자로..
			UpdateDialog();
			m_bMod = false;
		}
		break;
	case IDC_TEXTSTYLE_COMBO:
		if ((ret=m_cmbDimTxsty.GetCurSel())!=LB_ERR)
		{
			m_cmbDimTxsty.GetLBText(ret, m_strDimtxsty);	// 변경직후값 설정.
			m_bMod = true;
		}
		break;
	}
	return 1L;
}

//----------------------------------------------------------------------------------

void CDimMainDlg::OnSameArrowCheck()
{
	m_bMod = true;
	UpdateData(TRUE);
	if (m_bSameArrow) {
		m_cmbArrow2.SetCurSelIcon(m_cmbArrow1.GetCurSelIcon());
	}
	UpdateData(FALSE);
}

void CDimMainDlg::OnCommaCheck()
{
// 사용자가 변경한 기타의 경우는 회색으로 표현하기 위해 3가지 상태 체크 버튼으로 구성		
// 사용자 변경시 2가지 상태값만 가지도록
	m_bMod = true;
	UpdateData(TRUE);
	if (m_nUseComma == 2)		m_nUseComma = 0;
	UpdateData(FALSE);
}
void CDimMainDlg::OnMiterCheck()
{
	m_bMod = true;
	UpdateData(TRUE);
	if (m_nUseMiter == 2)		m_nUseMiter = 0;
	UpdateData(FALSE);
}
void CDimMainDlg::OnUpCheck()
{
	m_bMod = true;
	UpdateData(TRUE);
	if (m_nUpDraw == 2)			m_nUpDraw = 0;
	UpdateData(FALSE);
}
void CDimMainDlg::OnSosuCheck()
{
	m_bMod = true;
	UpdateData(TRUE);
	if (m_nUseDec == 2)			m_nUseDec = 0;
	GetDlgItem(IDC_SOSU_NUM)->EnableWindow(m_nUseDec);		// 편집창 활성화 토글.
	UpdateData(FALSE);
}

void CDimMainDlg::OnEditBoxChange() 
{
	m_bMod = true;
	UpdateData(TRUE);
}

//----------------------------------------------------------------------------------

void CDimMainDlg::OnLineColor() 
{
	if (!acedSetColorDialog(m_nLineClr, Adesk::kTrue, 0))	return;
	SetColor(m_btnLineClr, m_nLineClr);
	m_bMod = true;
}

void CDimMainDlg::OnAssistColor()
{
	if (!acedSetColorDialog(m_nAssistClr, Adesk::kTrue, 0))	return;
	SetColor(m_btnAssistClr, m_nAssistClr);
	m_bMod = true;
}

void CDimMainDlg::OnTextColor()
{
	if (!acedSetColorDialog(m_nTextClr, Adesk::kTrue, 0))	return;
	SetColor(m_btnTextClr, m_nTextClr);
	m_bMod = true;
}

void CDimMainDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
	UpdateData(FALSE);
}

void CDimMainDlg::OnSelchangeComboArrow1() 
{
	m_bMod = true;
	if (m_cmbArrow1.GetCurSel()==CB_ERR) {
		m_cmbArrow1.SetCurSel(0);
	}
	m_strArrow1 = m_cmbArrow1.GetCurSelIcon();

	if(m_bSameArrow) {
		m_cmbArrow2.SetCurSelIcon(m_strArrow1);
		m_strArrow2 = m_strArrow1;
	}

	UpdateDialog();
}

void CDimMainDlg::OnSelchangeComboArrow2() 
{
	m_bMod = true;
	if (m_cmbArrow2.GetCurSel()==CB_ERR) {
		m_cmbArrow2.SetCurSel(0);
	}
	m_strArrow2 = m_cmbArrow2.GetCurSelIcon();

	if(m_bSameArrow) {
		m_cmbArrow1.SetCurSelIcon(m_strArrow2);
		m_strArrow1 = m_strArrow2;
	}
}

void CDimMainDlg::OnCloseupComboArrow1() 
{
	// TODO: Add your control notification handler code here
	if (m_cmbArrow1.GetCurSel()==CB_ERR) {
		m_cmbArrow1.SetCurSelIcon(m_strArrow1);
	}
}

void CDimMainDlg::OnCloseupComboArrow2() 
{
	// TODO: Add your control notification handler code here
	if (m_cmbArrow2.GetCurSel()==CB_ERR) {
		m_cmbArrow2.SetCurSelIcon(m_strArrow2);
	}
}
