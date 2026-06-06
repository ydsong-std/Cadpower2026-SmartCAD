// StairSymDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "StairSymDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStairSymDlg dialog


CStairSymDlg::CStairSymDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStairSymDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStairSymDlg)
	m_strShape = _T("직사각형");
	m_strSymName = _T("SS1");
	m_dFontSize = 100.0;
	//}}AFX_DATA_INIT
}


void CStairSymDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStairSymDlg)
	DDX_CBString(pDX, IDC_COMBO_TYPE, m_strShape);
	DDX_Text(pDX, IDC_EDIT_NAME, m_strSymName);
	DDX_Text(pDX, IDC_EDIT_FONTSIZE, m_dFontSize);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStairSymDlg, CDialog)
	//{{AFX_MSG_MAP(CStairSymDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStairSymDlg message handlers

void CStairSymDlg::OnOK() 
{
	// TODO: Add extra validation here
/*
	if (m_strShape == _T("원형")) m_strShape = _T("Circle");
	else if (m_strShape == _T("타원형")) m_strShape = _T("Ellipse");
	else if (m_strShape == _T("직사각형")) m_strShape = _T("Box");
	else if (m_strShape == _T("마름모")) m_strShape = _T("Diamond");
	else if (m_strShape == _T("육각형")) m_strShape = _T("hexagon");
*/
	CDialog::OnOK();
}
