

#include "stdafx.h"
#include "DlgCT.h"


/////////////////////////////////////////////////////////////////////////////
// DlgCT dialog

DlgCT::DlgCT(CWnd* pParent /*=NULL*/)
	: CDialog(DlgCT::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgCT)
	//}}AFX_DATA_INIT
	m_strTextOld = _T("");
	m_strTextNew = _T("");
}

void DlgCT::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgCT)
	DDX_Control(pDX, IDC_COMBO_TEXT_OLD, m_comboTextOld);
	DDX_Control(pDX, IDC_COMBO_TEXT_NEW, m_comboTextNew);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(DlgCT, CDialog)
	//{{AFX_MSG_MAP(DlgCT)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgCT message handlers

BOOL DlgCT::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	//-- by iknow... 2006.9.5 --// 이동..
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());


	// 문자 콤보 로딩..
	m_strArrayOld.SetSize(MAX_RECENT_TEXT_NUM);
	m_strArrayNew.SetSize(MAX_RECENT_TEXT_NUM);

	UpdateProfile(TRUE);
	int i;
	m_comboTextOld.ResetContent();
	m_comboTextNew.ResetContent();
	for(i=0;i<MAX_RECENT_TEXT_NUM;i++) 
	{
		if(!m_strArrayOld[i].IsEmpty())
			m_comboTextOld.AddString(m_strArrayOld[i]);
	}
	for(i=0;i<MAX_RECENT_TEXT_NUM;i++)
	{
		if(!m_strArrayNew[i].IsEmpty())
			m_comboTextNew.AddString(m_strArrayNew[i]);
	}
	m_comboTextOld.SetCurSel(0);
	m_comboTextNew.SetCurSel(0);
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgCT::OnOK()
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
	m_comboTextOld.GetWindowText(m_strTextOld);
	if (!m_strTextOld.IsEmpty())
	{
		for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) 
		{
			CString strTmp = m_strArrayOld[i];
			if(!strTmp.IsEmpty() && strTmp==m_strTextOld)
			{
				m_strArrayOld.RemoveAt(i);
				break;
			}
		}
		m_strArrayOld.InsertAt(0, m_strTextOld);
	}
	m_comboTextNew.GetWindowText(m_strTextNew);
	if (!m_strTextNew.IsEmpty())
	{
		for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) 
		{
			CString strTmp = m_strArrayNew[i];
			if(!strTmp.IsEmpty() && strTmp==m_strTextNew)
			{
				m_strArrayNew.RemoveAt(i);
				break;
			}
		}
		m_strArrayNew.InsertAt(0, m_strTextNew);
	}
	UpdateProfile(FALSE);

	acedGetAcadFrame()->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);

	ChangeTextEntity();

	acedGetAcadFrame()->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);

	CDialog::OnOK();
}

void DlgCT::SetSSname(ads_name& ssname)
{
	ads_name_set(ssname, m_ssname);
}

void DlgCT::UpdateProfile(BOOL bGet)
{
	CString file = acpxDataLocation(8) + _T("\\") + FUNC_INI_FILE;	 
	CIni ini(file, _T("CT"), FALSE); 

	CString* RecentStrOld = &m_strArrayOld[0];
	ini.SER_ARR(bGet, RecentStrOld, MAX_RECENT_TEXT_NUM);
	CString* RecentStrNew = &m_strArrayNew[0];
	ini.SER_ARR(bGet, RecentStrNew, MAX_RECENT_TEXT_NUM);
}


void DlgCT::ChangeTextEntity()
{
	long length;
	ads_sslength(m_ssname, (Adesk::Int32*)&length);
	for(int i=0; i<length; i++)
	{
		ads_name ename;
		ads_ssname(m_ssname, i, ename);
		AcDbObjectId idTxt;
		acdbGetObjectId(idTxt, ename);
		AcDbEntity* pEnt = NULL;
		if (acdbOpenAcDbEntity(pEnt, idTxt, AcDb::kForWrite)==Acad::eOk)		
		{
			CString strTemp = _T("");
			TCHAR* pszString = NULL;
			if ( pEnt->isKindOf(AcDbText::desc()) )
			{
				AcDbText* pText = (AcDbText *)AcDbEntity::cast(pEnt);
				pszString = pText->textString();
				strTemp = pszString;
				strTemp.Replace(m_strTextOld, m_strTextNew);
				if (strTemp.IsEmpty())
					pText->erase();
				else
					pText->setTextString(strTemp);
			}
			else if ( pEnt->isKindOf(AcDbMText::desc()) )
			{
				AcDbMText* pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
				pszString = pMText->contents();
				strTemp = pszString;
				strTemp.Replace(m_strTextOld, m_strTextNew);
				if (strTemp.IsEmpty())
					pMText->erase();
				else
					pMText->setContents(strTemp);
			}
			pEnt->close();

			if (pszString)
				free(pszString);
		}
	}
}