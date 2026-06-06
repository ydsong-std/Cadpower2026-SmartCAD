// TextEditDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TextEditDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// TextEditDlg dialog


TextEditDlg::TextEditDlg(CWnd* pParent /*=NULL*/)
	: CDialog(TextEditDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(TextEditDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void TextEditDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(TextEditDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(TextEditDlg, CDialog)
	//{{AFX_MSG_MAP(TextEditDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// TextEditDlg message handlers
