

#include "stdafx.h"
#include "DlgTC.h"


/////////////////////////////////////////////////////////////////////////////
// DlgTC dialog

DlgTC::DlgTC(CWnd* pParent /*=NULL*/)
	: CDialog(DlgTC::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgTC)
	//}}AFX_DATA_INIT
	m_lTotal = 0;
	m_lTarget = 0;
	m_strText = _T("");
}

void DlgTC::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgTC)
	DDX_Control(pDX, IDC_COMBO_TEXT, m_comboText);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgTC, CDialog)
	//{{AFX_MSG_MAP(DlgTC)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_SEL, OnBnClickedButtonSel)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgTC message handlers

BOOL DlgTC::OnInitDialog() 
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
	m_strArray.SetSize(MAX_RECENT_TEXT_NUM);
	UpdateProfile(TRUE);

	CEdit*pEdit = (CEdit*)m_comboText.GetDlgItem(1001);
	pEdit->SetLimitText(5000);

	m_comboText.ResetContent();
	for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) 
	{
		if(!m_strArray[i].IsEmpty())
			m_comboText.AddString(m_strArray[i]);
	}

	//UpdateData(TRUE);

	// 문자 선택 상태...
	if (!ShowTargetText())
		SendMessage(WM_CLOSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgTC::OnOK()
{
	// TODO: Add extra validation here
	//CDialog::OnOK();
}

void DlgTC::OnBnClickedButtonSel()
{
	// TODO: Add your control notification handler code here
	acedGetAcadFrame()->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);

	ads_name ename;
	ads_point pt;
	if (EntSel(_T("\n입력할 내용의 문자열을 선택하세요 : "), ename, pt)==RTNORM)
	{
		AcDbObjectId idTxt;
		acdbGetObjectId(idTxt, ename);
		AcDbEntity* pEnt = NULL;
		if (acdbOpenAcDbEntity(pEnt, idTxt, AcDb::kForRead)==Acad::eOk)		
		{
			// 현재 문자열 내용 구해서 대화상자에 표시..
			TCHAR* pszString = NULL;
			if ( pEnt->isKindOf(AcDbText::desc()) )
			{
				AcDbText* pText = (AcDbText *)AcDbEntity::cast(pEnt);
				pszString = pText->textString();
				m_strText = pszString;
			}
			else if ( pEnt->isKindOf(AcDbMText::desc()) )
			{
				AcDbMText* pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
				pszString = pMText->contents();
				m_strText = pszString;
			}
			pEnt->close();

			if (pszString)
				free(pszString);
			m_comboText.SetFocus();
			m_comboText.SetWindowText(m_strText);
			m_comboText.SetEditSel(0, -1);
		}
	}

	acedGetAcadFrame()->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);

	m_comboText.SetFocus();
}

void DlgTC::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here

	m_comboText.GetWindowText(m_strText);
	if (!m_strText.IsEmpty())
	{
		for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) 
		{
			CString strTmp = m_strArray[i];
			if(!strTmp.IsEmpty() && strTmp==m_strText)
			{
				m_strArray.RemoveAt(i);
				break;
			}
		}
		m_strArray.InsertAt(0, m_strText);
	}
	UpdateProfile(FALSE);


	acedGetAcadFrame()->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);

	ChangeProc();

	acedGetAcadFrame()->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);

	UpdateProfile(TRUE);

	m_comboText.SetFocus();
	//OnOK();
}

void DlgTC::OnCancel()
{
	// TODO: Add your specialized code here and/or call the base class

	// 이전에 생성된 박스 삭제..
	ads_entdel(m_enamel);

	CDialog::OnCancel();
}

void DlgTC::SetSSname(ads_name& ssname)
{
	ads_name_set(ssname, m_ssname);
	ads_sslength(m_ssname, (Adesk::Int32*)&m_lTotal);

	m_lTarget = 0;
}

void DlgTC::UpdateProfile(BOOL bGet)
{
	CString file = acpxDataLocation(8) + _T("\\") + FUNC_INI_FILE;	 
	CIni ini(file, _T("TC"), FALSE); 

	CString* RecentStr = &m_strArray[0];
	ini.SER_ARR(bGet, RecentStr, MAX_RECENT_TEXT_NUM);
}

BOOL DlgTC::ShowTargetText()
{
	if (m_lTarget >= m_lTotal)		
	{
		// 이전에 생성된 박스 삭제..
		ads_entdel(m_enamel);
		return FALSE;
	}

	if (ads_ssname(m_ssname, m_lTarget, m_ename) != RTNORM)		
	{
		ads_printf(_T("\n문자객체 획득 실패..."));
		return FALSE;
	}

	AcDbObjectId idTxt;
	acdbGetObjectId(idTxt, m_ename);
	AcDbEntity* pEnt = NULL;
	if (acdbOpenAcDbEntity(pEnt, idTxt, AcDb::kForRead)!=Acad::eOk)		
	{
		ads_printf(_T("\n문자열 열기 실패..."));
		return FALSE;
	}

	// 현재 문자열 내용 구해서 대화상자에 표시..
	TCHAR* pszString = NULL;
	if ( pEnt->isKindOf(AcDbText::desc()) )
	{
		AcDbText* pText = (AcDbText *)AcDbEntity::cast(pEnt);
		pszString = pText->textString();
		m_strText = pszString;
		pText->close();
	}
	else if ( pEnt->isKindOf(AcDbMText::desc()) )
	{
		AcDbMText* pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
		pszString = pMText->contents();
		m_strText = pszString;
		pMText->close();
	}
	if (pszString)
		free(pszString);
	m_comboText.SetFocus();
	m_comboText.SetWindowText(m_strText);
	m_comboText.SetEditSel(0, -1);


	// 박스 표시..
	AcDbExtents* extents = new AcDbExtents;
	if (pEnt->getGeomExtents(*extents)!=Acad::eOk) 
	{
		pEnt->close();
		delete extents;
		return FALSE;
	}	
	AcGePoint3d pMax = extents->maxPoint();
	AcGePoint3d pMin = extents->minPoint();
	AcGeVector3d vec(pMax-pMin);
	AcGeVector3d vecX = vec.orthoProject(AcGeVector3d(0,1,0));
	AcGeVector3d vecY = vec.orthoProject(AcGeVector3d(1,0,0));
	pEnt->close();
	delete extents;

	AcGePoint3d pt0 = AcGePoint3d(pMin-vecX*0.1-vecY*0.1);
	AcGePoint3d pt1 = AcGePoint3d(pMin+vecX*1.2-vecY*0.1);
	AcGePoint3d pt2 = AcGePoint3d(pMin+vecX*1.2+vecY*1.2);
	AcGePoint3d pt3 = AcGePoint3d(pMin-vecX*0.1+vecY*1.2);

	AcDbPolyline *pPoly = new AcDbPolyline;
	pPoly->addVertexAt(0, AcGePoint2d(pt0.x, pt0.y));
	pPoly->addVertexAt(1, AcGePoint2d(pt1.x, pt1.y));
	pPoly->addVertexAt(2, AcGePoint2d(pt2.x, pt2.y));
	pPoly->addVertexAt(3, AcGePoint2d(pt3.x, pt3.y));
	pPoly->setClosed(Adesk::kTrue);
	pPoly->setColorIndex(1);
	pPoly->setThickness(0);

	if (postToDb(pPoly)!=Acad::eOk)
	{
		ads_printf(_T("\n문자열 표시 실패..."));
		delete pPoly;
		return FALSE;
	}

	ads_entlast(m_enamel);
	ads_entupd(m_enamel);
	acedUpdateDisplay();

	m_lTarget++;	// 다음문자열...

	return TRUE;
}

void DlgTC::ChangeProc()
{
	UpdateData(TRUE);

	// 이전에 생성된 박스 삭제..
	ads_entdel(m_enamel);

	ChangeTextEntity();
	
	if (!ShowTargetText())
		SendMessage(WM_CLOSE);
}

BOOL DlgTC::ChangeTextEntity()
{
	AcDbObjectId idTxt;
	acdbGetObjectId(idTxt, m_ename);

	AcDbEntity* pEnt = NULL;
	if (acdbOpenAcDbEntity(pEnt, idTxt, AcDb::kForWrite)!=Acad::eOk)		
	{
		ads_printf(_T("\n문자열 열기 실패..."));
		return FALSE;
	}
	
	if (m_strText.IsEmpty())	// 빈문자 객체대신 삭제...
	{
		pEnt->erase();
		pEnt->close();
		return TRUE;
	}

	if ( pEnt->isKindOf(AcDbText::desc()) )
	{
		AcDbText* pText = (AcDbText *)AcDbEntity::cast(pEnt);
		pText->setTextString(m_strText);
		pText->recordGraphicsModified();
	}
	else if ( pEnt->isKindOf(AcDbMText::desc()) )
	{
		AcDbMText* pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
		pMText->setContents(m_strText);
		pMText->recordGraphicsModified();
	}
	pEnt->close();

	actrTransactionManager->flushGraphics();

	return TRUE;
}