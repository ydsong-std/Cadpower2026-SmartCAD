// CTDialog.cpp : implementation file
//

#include "stdafx.h"
#include "CTDialog.h"
#include ".\ctdialog.h"


CTDialog* CTDialog::m_pDlg = NULL;
CString g_strTmp1 = _T("");


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTDialog dialog

afx_msg LONG CTDialog::onAcadKeepFocus(UINT, LONG)
{
	return TRUE;
}

BOOL CTDialog::StartDlg()
{
	BOOL bOk = TRUE;
	if(!m_pDlg)
	{
		CAcModuleResourceOverride over;
		m_pDlg = new CTDialog(acedGetAcadFrame());
		bOk = m_pDlg->Create(IDD);
	}
	m_pDlg->ShowWindow(SW_SHOW);

//-- by iknow... 2005.12.20 --// 포커스 변경중 문제 문자열 변경되는 문제 발생하여 비활성화
//	StartWatchingMouse(m_pDlg->m_hWnd);

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	return bOk;
}

BOOL CTDialog::EndDlg()
{
	if (!m_pDlg)
		return TRUE;
	BOOL bOk = m_pDlg->DestroyWindow();
	if (m_pDlg)
		m_pDlg = NULL;
	return bOk;
}

CTDialog::CTDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CTDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTDialog)
	m_strComboNew = _T("");
	m_strComboOld = _T("");
	//}}AFX_DATA_INIT
	m_strArrayOld.SetSize(MAX_RECENT_TEXT_NUM);
	m_strArrayNew.SetSize(MAX_RECENT_TEXT_NUM);
}

void CTDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTDialog)
	DDX_CBString(pDX, IDC_COMBO_TEXT_NEW, m_strComboNew);
	DDX_CBString(pDX, IDC_COMBO_TEXT_OLD, m_strComboOld);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CTDialog, CDialog)
	//{{AFX_MSG_MAP(CTDialog)
	ON_MESSAGE( WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_WM_SETFOCUS()
	ON_BN_CLICKED(IDC_BUTTON_SELECT, OnButtonSelect)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTDialog message handlers


BOOL CTDialog::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// 콤보에 추가.
	CComboBox* pOld = (CComboBox* )GetDlgItem(IDC_COMBO_TEXT_OLD);
	CComboBox* pNew = (CComboBox* )GetDlgItem(IDC_COMBO_TEXT_NEW);
	pOld->ResetContent();
	pNew->ResetContent();
	for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) {
		if(!m_strArrayOld[i].IsEmpty())
			pOld->AddString(m_strArrayOld[i]);
		if(!m_strArrayNew[i].IsEmpty())
			pNew->AddString(m_strArrayNew[i]);
	}
	pOld->SetCurSel(0);
	pNew->SetCurSel(0);


	//-- by iknow... 2006.9.5 --// 이동..
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}



BOOL CTDialog::DestroyWindow()
{
	// TODO: Add your specialized code here and/or call the base class

	// 배열에 저장
	for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) {
		if(!m_strComboOld.IsEmpty() && m_strComboOld==m_strArrayOld[i])
		{
			m_strArrayOld.RemoveAt(i);
			break;
		}
		if(!m_strComboNew.IsEmpty() && m_strComboNew==m_strArrayNew[i])
		{
			m_strArrayNew.RemoveAt(i);
			break;
		}
	}
	m_strArrayOld.InsertAt(0, m_strComboOld);
	m_strArrayNew.InsertAt(0, m_strComboNew);

	UpdateProfile(FALSE);

	return CDialog::DestroyWindow();
}


void CTDialog::OnCancel() 
{
	// TODO: Add extra cleanup here

	// 대화상자 종료...
	EndDlg();

	//-- by iknow... 2006.9.6 --// 진행중인 명령 취소..
	acDocManager->sendStringToExecute(acDocManager->curDocument(), _T("\x1B\x1B"));	

	//ShowWindow(SW_HIDE);	//-- by iknow... 2006.9.6 --// 감추기에서 종료로 대체..

	CDialog::OnCancel();
}

void CTDialog::OnButtonSelect() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	static int _nEditTag = 0;	// 편집상태에서 중복실행 방지..
	if (_nEditTag==1)	return;


	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

	acDocManager->lockDocument(acDocManager->curDocument());

	//-- by iknow... 2006.9.6 --// 함수 분리
	_nEditTag = 1;
	ChangeProc();
	_nEditTag = 0;

	acDocManager->unlockDocument(acDocManager->curDocument());

	// 배열에 저장
	int i;
	for(i=0;i<MAX_RECENT_TEXT_NUM;i++) 
	{
		if(!m_strComboOld.IsEmpty() && m_strComboOld==m_strArrayOld[i])
		{
			m_strArrayOld.RemoveAt(i);
			break;	//-- by iknow... 2006.9.6 --//
		}
		if(!m_strComboNew.IsEmpty() && m_strComboNew==m_strArrayNew[i])
		{
			m_strArrayNew.RemoveAt(i);
			break;	//-- by iknow... 2006.9.6 --//
		}
	}
	m_strArrayOld.InsertAt(0, m_strComboOld);
	m_strArrayNew.InsertAt(0, m_strComboNew);

	// 콤보에 추가.
	CComboBox* pOld = (CComboBox* )GetDlgItem(IDC_COMBO_TEXT_OLD);
	CComboBox* pNew = (CComboBox* )GetDlgItem(IDC_COMBO_TEXT_NEW);
	pOld->ResetContent();
	pNew->ResetContent();
	for(i=0;i<MAX_RECENT_TEXT_NUM;i++) {
		if(!m_strArrayOld[i].IsEmpty())
			pOld->AddString(m_strArrayOld[i]);
		if(!m_strArrayNew[i].IsEmpty())
			pNew->AddString(m_strArrayNew[i]);
	}
	pOld->SetCurSel(0);
	pNew->SetCurSel(0);
}

//-- by iknow... 2006.9.6 --//
void CTDialog::ChangeProc()
{
	ads_name ssname;
	int status;
	struct resbuf *filter;

	ads_printf(_T("\n>> Text Change..")); // Unicode 2006.05
	filter = ads_buildlist(-4, _T("<or"), // Unicode 2006.05
		RTDXF0, _T("TEXT"), // Unicode 2006.05
		RTDXF0, _T("MTEXT"), // Unicode 2006.05
		-4, _T("or>"), // Unicode 2006.05
		NULL);
	if (!filter) {
		ads_fail(_T(" 필터 초기화 실패...\n")); // Unicode 2006.05
		return;
	}

	ads_printf(_T("\n바꾸기 원하는 문자 선택...")); // Unicode 2006.05
	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	long count;
	if (status != RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (ads_sslength(ssname, &count)!=RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (count == 0) return;

	ads_name ename;
	AcDbObjectId objId;
	Acad::ErrorStatus es;
	CString strText;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<count; i++)
	{
		ads_ssname(ssname, i, ename);
		if ((es=acdbGetObjectId(objId, ename))!= Acad::eOk)
		{
			acadErrorStatusText(es);
			continue;
		}
		// 문자 변경..
		GetText(objId, strText);
		strText.Replace(m_strComboOld, m_strComboNew);
		ChangeText(objId, strText);
	}
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);	
}

void CTDialog::UpdateProfile(BOOL bGet)
{
	CString file = acpxProductPath(8) + _T("\\") + FUNC_INI_FILE; // Unicode 2006.05	
	CIni ini(file, _T("CT"), FALSE); // Unicode 2006.05

	CString* RecentOld = &m_strArrayOld[0];
	CString* RecentNew = &m_strArrayNew[0];
	ini.SER_ARR(bGet, RecentOld, MAX_RECENT_TEXT_NUM);
	ini.SER_ARR(bGet, RecentNew, MAX_RECENT_TEXT_NUM);
}

void CTDialog::ChangeText(AcDbObjectId idTarget, ads_name ename)
{
	CString strText;
	AcDbObjectId idObj;
	if (acdbGetObjectId(idObj, ename)==Acad::eOk) {
		if (GetText(idObj, strText))
			ChangeText(idTarget, strText);
	}
}

void CTDialog::ChangeText(AcDbObjectId idTarget, CString& strText)
{
	AcDbEntity* pEnt;
	if (acdbOpenAcDbEntity(pEnt, idTarget, AcDb::kForWrite)==Acad::eOk) {
		if (strText.IsEmpty()) {
			pEnt->erase();			
		}
		AcDbText* pText = (AcDbText *)AcDbText::cast(pEnt);
		AcDbMText* pMText = (AcDbMText*)AcDbMText::cast(pEnt);
		if (pText)
			pText->setTextString(strText);
		else if (pMText)
			pMText->setContents(strText);
		pEnt->close();
	}
}

BOOL CTDialog::GetText(AcDbObjectId idSource, CString& rStr)
{
	BOOL bOk = TRUE;
	TCHAR* str=NULL; // Unicode 2006.05
	AcDbEntity* pEnt;
	if (acdbOpenAcDbEntity(pEnt, idSource, AcDb::kForWrite)!=Acad::eOk)
		bOk = FALSE;
	else {
		AcDbText* pText = (AcDbText *)AcDbText::cast(pEnt);
		AcDbMText* pMText = (AcDbMText*)AcDbMText::cast(pEnt);
		if (pText)
			str = pText->textString();
		else if (pMText)
			str = pMText->contents();
		else {
			bOk = FALSE;
		}
		pEnt->close();
		rStr = str;
		free(str);
	}
	return bOk;
}
