// ApplyFuncDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ApplyFuncDlg.h"
#include "dbapplyfunc.h"




// ApplyFuncDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(ApplyFuncDlg, CDialog)
ApplyFuncDlg::ApplyFuncDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ApplyFuncDlg::IDD, pParent)
	, m_bDelFilter(FALSE)
	, m_bDelGhost(FALSE)
	, m_bDelEmptyGroup(FALSE)
	, m_bPurge(FALSE)
	, m_bUpdateLimits(FALSE)
	, m_bZoomExtents(FALSE)
	, m_bMakePreview(FALSE)
	, m_bInitUcs(FALSE)
{
}

ApplyFuncDlg::~ApplyFuncDlg()
{
}

void ApplyFuncDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ApplyFuncDlg)
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CHECK_DELFILTER, m_bDelFilter);
	DDX_Check(pDX, IDC_CHECK_DELGHOST, m_bDelGhost);
	DDX_Check(pDX, IDC_CHECK_DELGROUP, m_bDelEmptyGroup);
	DDX_Check(pDX, IDC_CHECK_PURGE, m_bPurge);
	DDX_Check(pDX, IDC_CHECK_UPDATE_LIMITS, m_bUpdateLimits);
	DDX_Check(pDX, IDC_CHECK_ZOOM_EXTENTS, m_bZoomExtents);
	DDX_Check(pDX, IDC_CHECK_MAKE_PREVIEW, m_bMakePreview);
	DDX_Check(pDX, IDC_CHECK_INIT_UCS, m_bInitUcs);
	DDX_Check(pDX, IDC_CHECK_CONVERT_FORMAT, m_bConvertFormat);
	DDX_Control(pDX, IDC_COMBO_FORMAT, m_comboFormat);
}


BEGIN_MESSAGE_MAP(ApplyFuncDlg, CDialog)
	//{{AFX_MSG_MAP(ApplyFuncDlg)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// ApplyFuncDlg 메시지 처리기입니다.

BOOL ApplyFuncDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	SET_ICON_ARX_APP	//-- by iknow... 2006.11.1 --// 아이콘 추가.

//-- by iknow... 2006.10.23 --//
#if	defined(_ACR15)
	m_comboFormat.AddString(_T("AutoCAD 2000 도면 (*.dwg)"));  
	m_comboFormat.AddString(_T("AutoCAD R14 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD R13 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD R14 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD R13 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD R12 DXF (*.dxf)"));   
#elif defined(_ACR16)
	m_comboFormat.AddString(_T("AutoCAD 2004 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2004 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD R12 DXF (*.dxf)"));   
#elif defined(_ACR17)
	m_comboFormat.AddString(_T("AutoCAD 2007 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2004 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 도면 (*.dwg)"));  
	m_comboFormat.AddString(_T("AutoCAD R14 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2007 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2004 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD R12 DXF (*.dxf)"));
#elif defined(_ACR18)
	m_comboFormat.AddString(_T("AutoCAD 2010 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2007 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2004 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 도면 (*.dwg)"));  
	m_comboFormat.AddString(_T("AutoCAD R14 도면 (*.dwg)")); 
	m_comboFormat.AddString(_T("AutoCAD 2010 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2007 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2004 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD R12 DXF (*.dxf)"));
#elif (defined(_ACR19) || defined(_ACR23))
	m_comboFormat.AddString(_T("AutoCAD 2013 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2010 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2007 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2004 도면 (*.dwg)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 도면 (*.dwg)"));  
	m_comboFormat.AddString(_T("AutoCAD R14 도면 (*.dwg)")); 
	m_comboFormat.AddString(_T("AutoCAD 2013 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2010 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2007 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2004 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD 2000 DXF (*.dxf)"));   
	m_comboFormat.AddString(_T("AutoCAD R12 DXF (*.dxf)"));
#endif

	LoadProfile();
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void ApplyFuncDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	SaveProfile();

	switch(m_comboFormat.GetCurSel())
	{
#if	defined(_ACR15)
		case 0:	m_nFormat = static_cast<int>(AcApDocument::kR15_dwg);	break;
		case 1:	m_nFormat = static_cast<int>(AcApDocument::kR14_dwg);	break;
		case 2:	m_nFormat = static_cast<int>(AcApDocument::kR13_dwg);	break;
		case 3:	m_nFormat = static_cast<int>(AcApDocument::kR15_dxf);	break;
		case 4:	m_nFormat = static_cast<int>(AcApDocument::kR14_dxf);	break;
		case 5:	m_nFormat = static_cast<int>(AcApDocument::kR13_dxf);	break;
		case 6:	m_nFormat = static_cast<int>(AcApDocument::kR12_dxf);	break;
#elif defined(_ACR16)
		case 0:	m_nFormat = static_cast<int>(AcApDocument::k2004_dwg);	break;
		case 1:	m_nFormat = static_cast<int>(AcApDocument::k2000_dwg);	break;
		case 2:	m_nFormat = static_cast<int>(AcApDocument::k2004_dxf);	break;
		case 3:	m_nFormat = static_cast<int>(AcApDocument::k2000_dxf);	break;
		case 4:	m_nFormat = static_cast<int>(AcApDocument::kR12_dxf);	break;
#elif defined(_ACR17)
		case 0:	m_nFormat = static_cast<int>(AcApDocument::k2007_dwg);	break;
		case 1:	m_nFormat = static_cast<int>(AcApDocument::k2004_dwg);	break;
		case 2:	m_nFormat = static_cast<int>(AcApDocument::k2000_dwg);	break;
		case 3:	m_nFormat = static_cast<int>(AcApDocument::kR14_dwg);	break;
		case 4:	m_nFormat = static_cast<int>(AcApDocument::k2007_dxf);	break;
		case 5:	m_nFormat = static_cast<int>(AcApDocument::k2004_dxf);	break;
		case 6:	m_nFormat = static_cast<int>(AcApDocument::k2000_dxf);	break;
		case 7:	m_nFormat = static_cast<int>(AcApDocument::kR12_dxf);	break;
#elif defined(_ACR18)
		case 0:	m_nFormat = static_cast<int>(AcApDocument::k2010_dwg);	break;
		case 1:	m_nFormat = static_cast<int>(AcApDocument::k2007_dwg);	break;
		case 2:	m_nFormat = static_cast<int>(AcApDocument::k2004_dwg);	break;
		case 3:	m_nFormat = static_cast<int>(AcApDocument::k2000_dwg);	break;
		case 4:	m_nFormat = static_cast<int>(AcApDocument::kR14_dwg);	break;
		case 5:	m_nFormat = static_cast<int>(AcApDocument::k2010_dxf);	break;
		case 6:	m_nFormat = static_cast<int>(AcApDocument::k2007_dxf);	break;
		case 7:	m_nFormat = static_cast<int>(AcApDocument::k2004_dxf);	break;
		case 8:	m_nFormat = static_cast<int>(AcApDocument::k2000_dxf);	break;
		case 9:	m_nFormat = static_cast<int>(AcApDocument::kR12_dxf);	break;
#elif (defined(_ACR19)||defined(_ACR23))
		case 0:	m_nFormat = static_cast<int>(AcApDocument::k2013_dwg);	break;
		case 1:	m_nFormat = static_cast<int>(AcApDocument::k2010_dwg);	break;
		case 2:	m_nFormat = static_cast<int>(AcApDocument::k2007_dwg);	break;
		case 3:	m_nFormat = static_cast<int>(AcApDocument::k2004_dwg);	break;
		case 4:	m_nFormat = static_cast<int>(AcApDocument::k2000_dwg);	break;
		case 5:	m_nFormat = static_cast<int>(AcApDocument::kR14_dwg);	break;
		case 6:	m_nFormat = static_cast<int>(AcApDocument::k2013_dxf);	break;
		case 7:	m_nFormat = static_cast<int>(AcApDocument::k2010_dxf);	break;
		case 8:	m_nFormat = static_cast<int>(AcApDocument::k2007_dxf);	break;
		case 9:	m_nFormat = static_cast<int>(AcApDocument::k2004_dxf);	break;
		case 10: m_nFormat = static_cast<int>(AcApDocument::k2000_dxf);	break;
		case 11: m_nFormat = static_cast<int>(AcApDocument::kR12_dxf);	break;
#endif
		default: m_nFormat = -1;	break;
	}
	OnOK();
}


int ApplyFuncDlg::LoadProfile(void)
{
	CpCoVariable DelFilter(_T("BkgUtil\\bDelFilter"));  // Unicode 2006.05	
	m_bDelFilter = (DelFilter.Type()==CpCoVariable::VTINT)?(BOOL)DelFilter:TRUE;
	CpCoVariable DelGhost(_T("BkgUtil\\bDelGhost"));  // Unicode 2006.05	
	m_bDelGhost = (DelGhost.Type()==CpCoVariable::VTINT)?(BOOL)DelGhost:TRUE;
	CpCoVariable DelEmptyGroup(_T("BkgUtil\\bDelEmptyGroup"));  // Unicode 2006.05	
	m_bDelEmptyGroup = (DelEmptyGroup.Type()==CpCoVariable::VTINT)?(BOOL)DelEmptyGroup:TRUE;
	CpCoVariable Purge(_T("BkgUtil\\bPurge"));  // Unicode 2006.05	
	m_bPurge = (Purge.Type()==CpCoVariable::VTINT)?(BOOL)Purge:TRUE;
	CpCoVariable UpdateLimits(_T("BkgUtil\\bUpdateLimits"));  // Unicode 2006.05	
	m_bUpdateLimits = (UpdateLimits.Type()==CpCoVariable::VTINT)?(BOOL)UpdateLimits:TRUE;
	CpCoVariable ZoomExtents(_T("BkgUtil\\bZoomExtents"));  // Unicode 2006.05	
	m_bZoomExtents = (ZoomExtents.Type()==CpCoVariable::VTINT)?(BOOL)ZoomExtents:TRUE;
	CpCoVariable MakePreview(_T("BkgUtil\\bMakePreview"));  // Unicode 2006.05	
	m_bMakePreview = (MakePreview.Type()==CpCoVariable::VTINT)?(BOOL)MakePreview:TRUE;
	CpCoVariable InitUcs(_T("BkgUtil\\bInitUcs"));  // Unicode 2006.05	
	m_bInitUcs = (InitUcs.Type()==CpCoVariable::VTINT)?(BOOL)InitUcs:TRUE;
	CpCoVariable ConvertFormat(_T("BkgUtil\\bConvertFormat"));  // Unicode 2006.05	
	m_bConvertFormat = (ConvertFormat.Type()==CpCoVariable::VTINT)?(BOOL)ConvertFormat:FALSE;
	CpCoVariable FormatSelect(_T("BkgUtil\\nFormatSelect"));  // Unicode 2006.05	
	int nSel = (FormatSelect.Type()==CpCoVariable::VTINT)?(int)FormatSelect:0;
	m_comboFormat.SetCurSel(nSel);
	return 0;
}

int ApplyFuncDlg::SaveProfile(void)
{
	CpCoVariable DelFilter(_T("BkgUtil\\bDelFilter"));  // Unicode 2006.05	
	DelFilter = m_bDelFilter;
	CpCoVariable DelGhost(_T("BkgUtil\\bDelGhost"));  // Unicode 2006.05	
	DelGhost = m_bDelGhost;
	CpCoVariable DelEmptyGroup(_T("BkgUtil\\bDelEmptyGroup"));  // Unicode 2006.05	
	DelEmptyGroup = m_bDelEmptyGroup;
	CpCoVariable Purge(_T("BkgUtil\\bPurge"));  // Unicode 2006.05	
	Purge = m_bPurge;
	CpCoVariable UpdateLimits(_T("BkgUtil\\bUpdateLimits"));  // Unicode 2006.05	
	UpdateLimits = m_bUpdateLimits;
	CpCoVariable ZoomExtents(_T("BkgUtil\\bZoomExtents"));  // Unicode 2006.05	
	ZoomExtents = m_bZoomExtents; 
	CpCoVariable MakePreview(_T("BkgUtil\\bMakePreview"));  // Unicode 2006.05	
	MakePreview = m_bMakePreview;
	CpCoVariable InitUcs(_T("BkgUtil\\bInitUcs"));  // Unicode 2006.05	
	InitUcs = m_bInitUcs;
	CpCoVariable ConvertFormat(_T("BkgUtil\\bConvertFormat"));  // Unicode 2006.05	
	ConvertFormat = m_bConvertFormat;
	CpCoVariable FormatSelect(_T("BkgUtil\\nFormatSelect"));  // Unicode 2006.05	
	FormatSelect = m_comboFormat.GetCurSel();
	return 0;
}

void ApplyFuncDlg::GetDlgData(int& rnChkVal, int& rnFormat)
{
	rnChkVal |= m_bDelFilter?kDelFilter:0;
	rnChkVal |= m_bDelGhost?kDelGhost:0;
	rnChkVal |= m_bDelEmptyGroup?kDelEmptyGroup:0;
	rnChkVal |= m_bPurge?kPurge:0;
	rnChkVal |= m_bUpdateLimits?kUpdateLimits:0;
	rnChkVal |= m_bZoomExtents?kZoomExtents:0;
	rnChkVal |= m_bMakePreview?kMakePreview:0;
	rnChkVal |= m_bInitUcs?kInitUcs:0;
	rnChkVal |= m_bConvertFormat?kConvertFormat:0;

	rnFormat = m_nFormat;
}




