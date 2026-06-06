// Dlg_SelectItem.cpp : implementation file
//

#include "stdafx.h"
#include "Dlg_SelectItem.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_SelectItem dialog


Dlg_SelectItem::Dlg_SelectItem(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_SelectItem::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_SelectItem)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_strStatic= _T("");
	m_strTitle=_T("");
	m_ItemArray.RemoveAll();
}


void Dlg_SelectItem::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_SelectItem)
	DDX_Control(pDX, IDC_COMBO_SELECTITEM, m_ItemCombo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_SelectItem, CDialog)
	//{{AFX_MSG_MAP(Dlg_SelectItem)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_SelectItem message handlers

BOOL Dlg_SelectItem::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	Init();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Dlg_SelectItem::OnOK() 
{
	// TODO: Add extra validation here
	m_ItemCombo.GetLBText(m_ItemCombo.GetCurSel(), m_strName);
	CDialog::OnOK();
}

void Dlg_SelectItem::setName(CStringArray& Items, LPCTSTR Item)
{
	m_ItemArray.Copy(Items);
	m_strName = Item;
}

void Dlg_SelectItem::Init()
{
	SetWindowText(m_strTitle);

	CStatic *pStatic = (CStatic *) GetDlgItem(IDC_STATIC_SELECTITEM);
	if(pStatic){
		pStatic->SetWindowText(m_strStatic);
	}

	int len = m_ItemArray.GetSize();
	if (len!=0)
	{
		for (int i = 0; i < len ; i++)
			m_ItemCombo.AddString((LPCTSTR)m_ItemArray.GetAt(i));

		int nIndex = m_ItemCombo.FindString(-1, m_strName);
		if (nIndex==-1)		
			nIndex = 0;
		m_ItemCombo.SetCurSel(nIndex);
	}

	m_ItemCombo.Init();		//

	UpdateData(FALSE);
}
