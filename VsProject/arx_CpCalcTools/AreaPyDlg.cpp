// AreaPyDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "dbpl.h"
#include "dbregion.h"
#include "dbelipse.h"
#include "dbspline.h"
#include "resource.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "extdxflib.h"
//#include "Profilefunc.h"


#include "AcadList.h"
#include "AreaPyDlg.h"
//#include "colorselect.h"
#include "ImportFunc.h" // modified by lado

#include "utility.h"

const TCHAR inifile[] = _T("CPCFG.info");		//-- by iknow... 2003.11.07 --//	
const TCHAR section[] = _T("AreaPy");	


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//-- by iknow... 2003.04.21 --//
BOOL SelectPoint(double& AREA, double& PERI)
//BOOL SelectPoint(double& AREA)
{	
	ads_point pt;
	ads_point ptPrev;	//-- by iknow... 2003.04.21 --//
	int status = GetPoint(NULL, _T("\n위치: "), pt);	
	if (status != RTNORM) {
	//	delete pLine;
		return FALSE;
	}
	AcDbPolyline *pLine = new AcDbPolyline;
	pLine->addVertexAt(pLine->numVerts(), asPnt2d(pt));
	while (1) {
		ads_point_set(pt, ptPrev);	//-- by iknow... 2003.04.21 --//
		status = GetPoint(NULL, _T("\n다음 위치: "), pt);	
		if (status == RTCAN) {
			delete pLine;
			return FALSE;
		}
		if (status != RTNORM) { //Auto Closing
			pLine->setClosed(TRUE);
			break;
		} else pLine->addVertexAt(pLine->numVerts(), asPnt2d(pt));		

		ads_grdraw(ptPrev, pt, 2, 1); //-- by iknow... 2003.04.21 --//	
	}
	double endParam;
	pLine->getEndParam(endParam);
	status = pLine->getDistAtParam(endParam, PERI);
	status = pLine->getArea(AREA);
	delete pLine;

	if (status != Acad::eOk)
	{
		ads_printf(_T("\n<*ERROR*> 값을 측정하는데 실패 했습니다!"));	
		return FALSE;
	}

	return TRUE;
}

//-- by iknow... 2003.04.21 --//
BOOL SelectPolyline(double& AREA, double& PERI)
//BOOL SelectPolyline(double& AREA)
{
	ads_name ename;
	AcDbEntity *pEnt;
	AcDbObjectId objId;
	int status;
	ads_point pt;
	while (1) {
		status = EntSel(_T("\n 측정할 객체를 선택하세요 : "), ename, pt);	
		if (status == RTCAN) return FALSE;
		if (status != RTNORM) continue;
		acdbGetObjectId(objId, ename);
		status = acdbOpenObject(pEnt, objId, AcDb::kForRead);
		if (status != Acad::eOk) return FALSE;
		if (pEnt->isKindOf(AcDbCurve::desc()) || pEnt->isA() == AcDbRegion::desc() )
			break;
		ads_printf(_T("\n<*ERROR*>Invalid Entity..."));	
		pEnt->close();
	}

	if(pEnt->isA()==AcDbRegion::desc())
	{
		AcDbRegion *pRgn = AcDbRegion::cast(pEnt);
		if(pRgn)
		{
			status = pRgn->getPerimeter(PERI);
			status = pRgn->getArea(AREA);
		}
	}
	else if (pEnt->isKindOf(AcDbCurve::desc()))
	{
		AcDbCurve *pCrv = AcDbCurve::cast(pEnt);
		if(pCrv)
		{
			double endParam;
			pCrv->getEndParam(endParam);
			status = pCrv->getDistAtParam(endParam, PERI);
			status = pCrv->getArea(AREA);
		}
	}
	else
		status = Acad::eNotApplicable;
	pEnt->close();

	if (status != Acad::eOk)
	{
		ads_printf(_T("\n<*ERROR*> 값을 측정하는데 실패 했습니다!"));	
		return FALSE;
	}
	return TRUE;
}
/////////////////////////////////////////////////////////////////////////////
// CAreaPyDlg dialog


CAreaPyDlg::CAreaPyDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAreaPyDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAreaPyDlg)
	m_dTextHeight = 150;
	m_strTextLayer = _T("0");
	m_strTextStyle = _T("HGTXT");	//	modified by iknow (2002.04.18)
	m_Area = _T("0");
	m_Peri = _T("0");	//-- by iknow... 2003.04.21 --//
	m_PYCheck = TRUE;
	m_Title_Py = _T("면적(PY) : ");
	m_Py_Value = _T("0.00");
	m_Py_Precision = 2;
	m_M2Check = FALSE;
	m_Title_M2 = _T("면적(M2) : ");
	m_M2_Value = _T("0.00");
	m_M2_Precision = 2;
	m_M1Check = FALSE;
	m_Title_M1 = _T("둘레 (M) : ");	//-- by iknow... 2003.04.21 --//
	m_M1_Value = _T("0.00");
	m_M1_Precision = 2;
	m_TextColorIndex = 256;
	m_nFactor = -1;
	//}}AFX_DATA_INIT
}

CAreaPyDlg::~CAreaPyDlg()
{

	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) delete g_LayerList.GetNext(POS);
	g_LayerList.RemoveAll();
	g_TextStyleList.RemoveAll();
}


void CAreaPyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAreaPyDlg)
	DDX_Control(pDX, IDC_COMBO_LAYER_TEXT, m_ctrlTextLayer);
	DDX_Control(pDX, IDC_COMBO_STYTLE_TEXT, m_ctrlTextStyle);
	DDX_Control(pDX, IDC_BTN_COLOR_TEXT, m_btnTextColor);
	DDX_Text(pDX, IDC_EDIT_HEIGHT_TEXT, m_dTextHeight);
	DDX_CBString(pDX, IDC_COMBO_LAYER_TEXT, m_strTextLayer);
	DDX_CBString(pDX, IDC_COMBO_STYTLE_TEXT, m_strTextStyle);
	DDX_Text(pDX, IDC_SELECTED_AREA, m_Area);
	DDX_Text(pDX, IDC_SELECTED_PERI, m_Peri);				//-- by iknow... 2003.04.21 --//
	DDX_Check(pDX, IDC_CHECK_PY, m_PYCheck);
	DDX_Text(pDX, IDC_OUTPUT_PY, m_Title_Py);
	DDX_Text(pDX, IDC_OUTPUT_PY_VALUE, m_Py_Value);
	DDX_Text(pDX, IDC_OUTPUT_PY_PRECISION, m_Py_Precision);
	DDX_Check(pDX, IDC_CHECK_M2, m_M2Check);
	DDX_Text(pDX, IDC_OUTPUT_M2, m_Title_M2);
	DDX_Text(pDX, IDC_OUTPUT_M2_VALUE, m_M2_Value);
	DDX_Text(pDX, IDC_OUTPUT_M2_PRECISION, m_M2_Precision);
	DDX_Check(pDX, IDC_CHECK_M1, m_M1Check);
	DDX_Text(pDX, IDC_OUTPUT_M1, m_Title_M1);				//-- by iknow... 2003.04.21 --//
	DDX_Text(pDX, IDC_OUTPUT_M1_VALUE, m_M1_Value);			//-- by iknow... 2003.04.21 --//
	DDX_Text(pDX, IDC_OUTPUT_M1_PRECISION, m_M1_Precision);	//-- by iknow... 2003.04.21 --//
	DDX_Radio(pDX, IDC_RADIO1, m_nFactor);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAreaPyDlg, CDialog)
	//{{AFX_MSG_MAP(CAreaPyDlg)
	ON_BN_CLICKED(IDC_SELECT_POINT, OnSelectPoint)
	ON_BN_CLICKED(IDC_SELECT_POLYLINE, OnSelectPolyline)
	ON_BN_CLICKED(IDC_BTN_COLOR_TEXT, OnBtnColorText)
	ON_CBN_SELCHANGE(IDC_COMBO_LAYER_TEXT, OnSelchangeComboLayerText)
	ON_BN_CLICKED(IDC_RESET_CONTROL, OnResetControl)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAreaPyDlg message handlers

void CAreaPyDlg::LoadProfile()	//-- by iknow... 2003.11.07 --//
{
	TCHAR fpath[256];	
	_stprintf(fpath, _T("%s\\%s"), acpxDataLocation(8), inifile);	
	
	_LoadPro(section, _T("USEPY"), (bool&)m_PYCheck, 1, fpath);   // 2007.1 x64 Migration  
	_LoadPro(section, _T("USEM2"), (bool&)m_M2Check, 0, fpath);	  // 2007.1 x64 Migration  
	_LoadPro(section, _T("USEM1"), (bool&)m_M1Check, 0, fpath);	  // 2007.1 x64 Migration  
	_LoadPro(section, _T("PYPREC"), (int&)m_Py_Precision, 2, fpath);	// 2007.1 x64 Migration		
	_LoadPro(section, _T("M2PREC"), (int&)m_M2_Precision, 2, fpath);	// 2007.1 x64 Migration		
	_LoadPro(section, _T("M1PREC"), (int&)m_M1_Precision, 2, fpath);	// 2007.1 x64 Migration		
	_LoadPro(section, _T("FACTOR"), m_nFactor, 0, fpath);	// 2007.1 x64 Migration		
	_LoadPro(section, _T("TEXTHEIGHT"), m_dTextHeight, 150, fpath);	
	_LoadPro(section, _T("TEXTLAYER"), m_strTextLayer, _T("0"), fpath);	
	_LoadPro(section, _T("TEXTSTYLE"), m_strTextStyle, _T("HGTXT"), fpath);	
	UpdateData(FALSE);
}

void CAreaPyDlg::SaveProfile()
{
	UpdateData(TRUE);
	TCHAR fpath[256];	
	_stprintf(fpath, _T("%s\\%s"), acpxDataLocation(8), inifile);	

	_SavePro(section, _T("USEPY"), (bool)m_PYCheck, fpath);		// 2007.1 x64 Migration		
	_SavePro(section, _T("USEM2"), (bool)m_M2Check, fpath);		// 2007.1 x64 Migration		
	_SavePro(section, _T("USEM1"), (bool)m_M1Check, fpath);		// 2007.1 x64 Migration		
	_SavePro(section, _T("PYPREC"), (int)m_Py_Precision, fpath);	// 2007.1 x64 Migration		
	_SavePro(section, _T("M2PREC"), (int)m_M2_Precision, fpath);	// 2007.1 x64 Migration		
	_SavePro(section, _T("M1PREC"), (int)m_M1_Precision, fpath);	// 2007.1 x64 Migration		
	_SavePro(section, _T("FACTOR"), m_nFactor, fpath);			
	_SavePro(section, _T("TEXTHEIGHT"), m_dTextHeight, fpath);	
	_SavePro(section, _T("TEXTLAYER"), m_strTextLayer, fpath);	
	_SavePro(section, _T("TEXTSTYLE"), m_strTextStyle, fpath);	
}

void CAreaPyDlg::OnSelectPoint() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	CWnd *pWnd = CWnd::FromHandle(adsw_acadMainWnd());
	pWnd->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);
	///////////////////////////////////////////////////////////////////////////
//-- by iknow... 2003.04.21 --//	둘레 기능 추가..
	double AREA, PERI;
	if (SelectPoint(AREA, PERI)) 
		SetValue(AREA, PERI);
//	double AREA;
//	if (SelectPoint(AREA)) 
//		SetArea(AREA);
	///////////////////////////////////////////////////////////////////////////
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
}

void CAreaPyDlg::OnSelectPolyline() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	CWnd *pWnd = CWnd::FromHandle(adsw_acadMainWnd());
	pWnd->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);
	///////////////////////////////////////////////////////////////////////////
//-- by iknow... 2003.04.21 --//	둘레 기능 추가..
	double AREA, PERI;
	if (SelectPolyline(AREA, PERI))
		SetValue(AREA, PERI);
//	double AREA;
//	if (SelectPolyline(AREA)) 
//		SetArea(AREA);
	///////////////////////////////////////////////////////////////////////////
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
	
}

//-- by iknow... 2003.04.21 --//
void CAreaPyDlg::SetValue(double AREA, double PERI)
//void CAreaPyDlg::SetArea(double VALUE)
{
	UpdateData();
//-- by iknow... 2003.04.21 --//
	CString format;	
	format.Format(_T("%%.%df"), m_Precision);	
	m_Area.Format(format, AREA);
	m_Peri.Format(format, PERI);
//	CString Format;	
//	Format.Format("%%.%df", m_Precision);
//	m_Area.Format(Format, VALUE);	
	CalcArea();
	UpdateData(false);
}

void CAreaPyDlg::SetPrecision(UINT Precision)
{
	m_Precision = Precision;
//-- by iknow... 2003.04.21 --//
	CString format;
	format.Format(_T("%%.%df"), m_Precision);	
	double VAL1 = _tstof(m_Area);
	double VAL2 = _tstof(m_Peri);
	m_Area.Format(format, VAL1);
	m_Peri.Format(format, VAL2);

//	double VALUE = atof(m_Area);
//	CString Format;
//	Format.Format("%%.%df", m_Precision);
//	m_Area.Format(Format, VALUE);
}

void CAreaPyDlg::OnOK() 
{
	UpdateData();

	// ryu code : 단축키를 눌렀을때 반응하지 않음
	//if (GetFocus() != GetDlgItem(IDOK)) {
	//	CalcArea();
	//	UpdateData(false);
	//	return;
	//}
	{

		POSITION POS = g_LayerList.GetHeadPosition();
		while (POS) delete g_LayerList.GetNext(POS);
		g_LayerList.RemoveAll();
		g_TextStyleList.RemoveAll();

	}

	SaveProfile();	//-- by iknow... 2003.11.12 --//

	CDialog::OnOK();
}

//-- by iknow... 2003.11.12 --//	
//	평 환산시 사용자의 요청으로 둘중 선택 해서 쓸수 있도록 수정.
void CAreaPyDlg::CalcArea()
{
	CString strTag;
	strTag.Format(_T("%%.%df"), m_M2_Precision);	
	m_M2_Value.Format(strTag, RoundUp(_tstof(m_Area) / 1000000, m_M2_Precision));	
	strTag.Format(_T("%%.%df"), m_Py_Precision);	

	if(m_nFactor==0)
		m_Py_Value.Format(strTag, RoundUp(RoundUp(_tstof(m_Area) / 1000000, m_M2_Precision) * 0.3025, m_Py_Precision));	
	else
		m_Py_Value.Format(strTag, RoundUp(RoundUp(_tstof(m_Area) / 1000000, m_M2_Precision) / 3.3058, m_Py_Precision));		

	strTag.Format(_T("%%.%df"), m_M1_Precision);	
	m_M1_Value.Format(strTag, RoundUp(_tstof(m_Peri) / 1000, m_M1_Precision));	
}

BOOL CAreaPyDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	LoadProfile();	//-- by iknow... 2003.11.12 --//
	
	GetLayerList(g_LayerList);
	GetTextStyleList(g_TextStyleList);

	///////레이어 초기화///////////////////////////
	m_ctrlTextLayer.ResetContent();
	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) {
		LayerRecord *LR = g_LayerList.GetNext(POS);
		m_ctrlTextLayer.AddString(LR->Name);
	}
	///////문자 스타일 초기화////////////////////////////
	m_ctrlTextStyle.ResetContent();
	POS = g_TextStyleList.GetHeadPosition();
	while (POS) {
		CString style = g_TextStyleList.GetNext(POS);
		m_ctrlTextStyle.AddString(style);
	}
	UpdateData(false);

	////예외 처리/////////////////////////////////////////

//-- by iknow... 2003.11.13 --// 둘다 문자 유형으로 되어 있어 수정.
	int index = m_ctrlTextLayer.FindString(-1, m_strTextLayer);
	if (index == CB_ERR && m_ctrlTextLayer.GetCount())
		m_ctrlTextLayer.SetCurSel(0);
	else
		m_ctrlTextStyle.SetCurSel(index);
	index = m_ctrlTextStyle.FindString(-1, m_strTextStyle);
	if (index == CB_ERR && m_ctrlTextStyle.GetCount())
		m_ctrlTextStyle.SetCurSel(0);
	else
		m_ctrlTextStyle.SetCurSel(index);

	SetColor();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CAreaPyDlg::OnSelchangeComboLayerText() 
{
	int byLayer, byBlock;
	GetLayerColor(byLayer, byBlock);
	m_btnTextColor.SetBkColor(AcadRgb(byLayer));
	m_btnTextColor.SetWindowText(_T("ByLayer"));
	m_TextColorIndex = 256;
}

void CAreaPyDlg::SetColor()
{
	int byLayer, byBlock;
	GetLayerColor(byLayer, byBlock);
	m_btnTextColor.SetWindowText(AcadColorText(m_TextColorIndex, TRUE));
	if (m_TextColorIndex == 256) m_btnTextColor.SetBkColor(AcadRgb(byLayer));
	else m_btnTextColor.SetBkColor(AcadRgb(m_TextColorIndex));
}

void CAreaPyDlg::GetLayerColor(int & byLayer, int & byBlock)
{
	UpdateData(true);
	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) {
		LayerRecord *LR = g_LayerList.GetNext(POS);
		if (!m_strTextLayer.CompareNoCase(LR->Name)) {
			byLayer = LR->ByLayer;
			byBlock = LR->ByBlock;
			break;
		}
	}
}

void CAreaPyDlg::OnBtnColorText() 
{
	int byLayer, byBlock;
	GetLayerColor(byLayer, byBlock);

	if (!ColorSelect(m_TextColorIndex, TRUE, byLayer, byBlock)) return;
	
	SetColor();
}

void CAreaPyDlg::OnResetControl() 
{
	// TODO: Add your control notification handler code here
//-- by iknow... 2003.11.13 --// 지우기 에서. 재계산으로 수정.
	UpdateData();
	if (GetFocus() != GetDlgItem(IDOK)) {
		CalcArea();
		UpdateData(false);
		return;
	}
//	m_Py_Value = _T("0.00");
//	m_M2_Value = _T("0.00");
//	m_M1_Value = _T("0.00");
//	m_Area = _T("0");
//	m_Peri = _T("0");
//	UpdateData(FALSE);
}
