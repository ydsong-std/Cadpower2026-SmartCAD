// CHTDialog.cpp : implementation file
//

#include "stdafx.h"
//#include "postToDb.h"
#include "CHTDialog.h"
#include "CHTFunc.h"


CHTDialog* CHTDialog::m_pDlg = NULL;
HHOOK CHTDialog::m_hHook = NULL;
BOOL CHTDialog::m_bMouseWithIn = FALSE;
HWND CHTDialog::m_hWindow = NULL;
CRect CHTDialog::m_Rect = CRect(0,0,0,0);



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHTDialog dialog

afx_msg LONG CHTDialog::onAcadKeepFocus(UINT, LONG)
{
	return TRUE;
}

BOOL CHTDialog::StartDlg(AcApDocument* pDoc, AcDbObjectIdArray& idArray)
{
	if (pDoc==NULL || idArray.length()==0)
		return FALSE;

	BOOL bOk = TRUE;
	if(!m_pDlg)
	{
		CAcModuleResourceOverride over;
		m_pDlg = new CHTDialog(acedGetAcadFrame());
		bOk = m_pDlg->Create(IDD);
	}
	m_pDlg->m_pDoc = pDoc;
	m_pDlg->m_idArray = idArray;
	m_pDlg->m_lPos = 0;

	m_pDlg->ShowWindow(SW_SHOW);

//-- by iknow... 2005.12.20 --// 포커스 변경중 문제 문자열 변경되는 문제 발생하여 비활성화
//	StartWatchingMouse(m_pDlg->m_hWnd);

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	return bOk;
}

BOOL CHTDialog::StartDlg()
{
	BOOL bOk = TRUE;
	if(!m_pDlg)
	{
		CAcModuleResourceOverride over;
		m_pDlg = new CHTDialog(acedGetAcadFrame());
		bOk = m_pDlg->Create(IDD);
	}
	m_pDlg->ShowWindow(SW_SHOW);

//-- by iknow... 2005.12.20 --// 포커스 변경중 문제 문자열 변경되는 문제 발생하여 비활성화
//	StartWatchingMouse(m_pDlg->m_hWnd);
	return bOk;
}

BOOL CHTDialog::EndDlg()
{
	if (!m_pDlg)
		return TRUE;
	BOOL bOk = m_pDlg->DestroyWindow();
	if (m_pDlg)
		m_pDlg = NULL;
	return bOk;
}

BOOL CHTDialog::StartWatchingMouse(HWND hWnd)
{
  if(!hWnd)
     return FALSE;

  m_hWindow = hWnd;
  m_hHook = SetWindowsHookEx(WH_MOUSE, (HOOKPROC)MouseProc, (HINSTANCE)NULL, GetCurrentThreadId());
  
  if(!m_hHook)
     return FALSE;

    return TRUE;
}

void CHTDialog::StopWatchingMouse()
{
	if(m_hHook) {
		UnhookWindowsHookEx(m_hHook);
		m_hHook = NULL;
	}
}

LRESULT CALLBACK CHTDialog::MouseProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	static HWND lastHwnd = NULL;
	
	if(nCode < 0)
		return CallNextHookEx(m_hHook, nCode, wParam, lParam);

	MOUSEHOOKSTRUCT *pMouseHookStruct;
	pMouseHookStruct = (MOUSEHOOKSTRUCT *) lParam;
	
	if(lastHwnd == pMouseHookStruct->hwnd)
		return CallNextHookEx(m_hHook, nCode, wParam, lParam);
	
	lastHwnd = pMouseHookStruct->hwnd;	
	
	// is it the same window or a child of
	if (pMouseHookStruct->hwnd == m_hWindow || ::IsChild(m_hWindow, pMouseHookStruct->hwnd)) {
		if(!m_bMouseWithIn) {
			m_pDlg->SetFocus();
			m_bMouseWithIn = TRUE;
		}
	}
	else {
		if(m_bMouseWithIn) {
			//-- by iknow... 2004.11.18 --//
			CComboBox* pCombo = (CComboBox* )GetPtr()->GetDlgItem(IDC_COMBO_CHT_TEXT);
			if (pCombo && pCombo->GetDroppedState())
				return CallNextHookEx(m_hHook, nCode, wParam, lParam);
			//
			::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
			m_bMouseWithIn = FALSE;
		}
	}
	return CallNextHookEx(m_hHook, nCode, wParam, lParam);
}


CHTDialog::CHTDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CHTDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHTDialog)
	m_strComboText = _T("");
	//}}AFX_DATA_INIT
	m_strArray.SetSize(MAX_RECENT_TEXT_NUM);
}


void CHTDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHTDialog)
	DDX_CBString(pDX, IDC_COMBO_CHT_TEXT, m_strComboText);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHTDialog, CDialog)
	//{{AFX_MSG_MAP(CHTDialog)
	ON_MESSAGE( WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_WM_SETFOCUS()
	ON_BN_CLICKED(IDC_BUTTON_SELECT, OnButtonSelect)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHTDialog message handlers

void CHTDialog::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	
	// TODO: Add your message handler code here
	if(bShow) {
		UpdateProfile(TRUE);

		// 콤보에 추가.
		CComboBox* pCombo = (CComboBox* )GetDlgItem(IDC_COMBO_CHT_TEXT);
		pCombo->ResetContent();
		for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) {
			if(!m_strArray[i].IsEmpty())
				pCombo->AddString(m_strArray[i]);
		}

		SetDlgByCurrentId();
		if (m_Rect.Width()!=0) {
			MoveWindow(&m_Rect, TRUE);
		}
	} else {
		m_pDoc = NULL;
		m_lPos = 0;
		m_idArray.setLogicalLength(0);

		// 배열에 저장
		for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) {
			if(!m_strComboText.IsEmpty() && m_strComboText==m_strArray[i])
				m_strArray.RemoveAt(i);
		}
		m_strArray.InsertAt(0, m_strComboText);

		GetWindowRect(&m_Rect);
		UpdateProfile(FALSE);
	}
}

void CHTDialog::OnSetFocus(CWnd*)
{
	CComboBox* pCombo = (CComboBox* )GetDlgItem(IDC_COMBO_CHT_TEXT);
	if (pCombo) {
		pCombo->SetEditSel(0, -1);
		pCombo->SetFocus();
	}
}

void CHTDialog::OnOK()
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	CString msg;
	if (m_pDoc==NULL) {
		AfxMessageBox(_T("선택된 객체의 도면이 닫혀 있으므로 종료됩니다.")); // Unicode 2006.05
		CDialog::OnOK();
		return;
	} else if (m_pDoc!=acDocManager->curDocument()) {
		msg.Format(_T("\"%s\" 도면이 활성화 되어야 합니다."), m_pDoc->docTitle()); // Unicode 2006.05
		AfxMessageBox(msg);
		return;
	}	

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	acDocManager->lockDocument(acDocManager->curDocument());

	ads_name lname;
	ads_entlast(lname);
	ads_entdel(lname);
	
	ChangeText(m_idArray.at(m_lPos), m_strComboText);
	m_lPos++;

	// 배열에 저장
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<MAX_RECENT_TEXT_NUM;i++) 
	{
		if(!m_strComboText.IsEmpty() && m_strComboText==m_strArray[i])
			m_strArray.RemoveAt(i);
	}
	m_strArray.InsertAt(0, m_strComboText);

	// 콤보에 추가.
	CComboBox* pCombo = (CComboBox* )GetDlgItem(IDC_COMBO_CHT_TEXT);
	pCombo->ResetContent();
	for(i=0;i<MAX_RECENT_TEXT_NUM;i++) {
		if(!m_strArray[i].IsEmpty())
			pCombo->AddString(m_strArray[i]);
	}

	SetDlgByCurrentId();

	// 작업이 완료 되면 종료..
	if (m_lPos>=m_idArray.length())
		ShowWindow(SW_HIDE);

	acDocManager->unlockDocument(acDocManager->curDocument());	
	SetFocus();
}

void CHTDialog::OnCancel() 
{
	// TODO: Add extra cleanup here
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	acDocManager->lockDocument(acDocManager->curDocument());

	ads_name lname;
	ads_entlast(lname);
	ads_entdel(lname);

	ShowWindow(SW_HIDE);

	acDocManager->unlockDocument(acDocManager->curDocument());		
	CDialog::OnCancel();
}

void CHTDialog::OnButtonSelect() 
{
	// TODO: Add your control notification handler code here
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	acDocManager->lockDocument(acDocManager->curDocument());

	ads_point pt;
	ads_name ename;
	int ret = ads_entsel(_T("\n바꿀 내용의 문자를 선택하세요 : "), ename, pt); // Unicode 2006.05

	ads_name lname;
	ads_entlast(lname);
	ads_entdel(lname);

	if (ret==RTCAN) {
		acDocManager->unlockDocument(acDocManager->curDocument());
		ShowWindow(SW_HIDE);
	} else if (ret!=RTNORM) {
		ads_printf(_T("\n문자 객체를 정확하게 선택하세요.")); // Unicode 2006.05
	} else {
		ChangeText(m_idArray.at(m_lPos), ename);
		m_lPos++;

		// 배열에 저장
		int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for(i=0;i<MAX_RECENT_TEXT_NUM;i++) 
		{
			if(!m_strComboText.IsEmpty() && m_strComboText==m_strArray[i])
				m_strArray.RemoveAt(i);
		}
		m_strArray.InsertAt(0, m_strComboText);

		// 콤보에 추가.
		CComboBox* pCombo = (CComboBox* )GetDlgItem(IDC_COMBO_CHT_TEXT);
		pCombo->ResetContent();
		for(i=0;i<MAX_RECENT_TEXT_NUM;i++) {
			if(!m_strArray[i].IsEmpty())
				pCombo->AddString(m_strArray[i]);
		}

		SetDlgByCurrentId();

		// 작업이 완료 되면 종료..
		if (m_lPos>=m_idArray.length())
			ShowWindow(SW_HIDE);
	}
	acDocManager->unlockDocument(acDocManager->curDocument());
	acedPostCommandPrompt();
	SetFocus();
}


void CHTDialog::UpdateProfile(BOOL bGet)
{
	CString file = acpxProductPath(8) + _T("\\") + FUNC_INI_FILE;	 // Unicode 2006.05
	CIni ini(file, _T("CHT"), FALSE); // Unicode 2006.05

	CString* RecentStr = &m_strArray[0];
	ini.SER_ARR(bGet, RecentStr, MAX_RECENT_TEXT_NUM);
}

void CHTDialog::SetDlgByCurrentId()
{
	if (m_lPos>=m_idArray.length())		return;

	acDocManager->lockDocument(acDocManager->curDocument());

	DrawPline(m_idArray.at(m_lPos));
	GetText(m_idArray.at(m_lPos), m_strComboText);
	UpdateData(FALSE);
	OnSetFocus(NULL);

	acDocManager->unlockDocument(acDocManager->curDocument());	
}

void CHTDialog::ChangeText(AcDbObjectId idTarget, ads_name ename)
{
	CString strText;
	AcDbObjectId idObj;
	if (acdbGetObjectId(idObj, ename)==Acad::eOk) {
		if (GetText(idObj, strText))
			ChangeText(idTarget, strText);
	}
}

void CHTDialog::ChangeText(AcDbObjectId idTarget, CString& strText)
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

BOOL CHTDialog::GetText(AcDbObjectId idSource, CString& rStr)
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

void CHTDialog::DrawPline(AcDbObjectId objId)
{
	Acad::ErrorStatus es;
	AcDbEntity* pEnt;
	if ((es=acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite))!= Acad::eOk) {
		acadErrorStatusText(es);
		return;
	}
	AcDbExtents* extents = new AcDbExtents;
	AcDbText* pText = (AcDbText *)AcDbText::cast(pEnt);
	AcDbMText* pMText = (AcDbMText *)AcDbMText::cast(pEnt);
	if (pText)
        pText->getGeomExtents(*extents);
	else if (pMText)
        pMText->getGeomExtents(*extents);
	else { // 캐스팅 실패..
		pEnt->close();
		delete extents;
		return;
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
	postToDb(pPoly);
	ads_name lname;
	ads_entlast(lname);
	ads_entupd(lname);	
	acedUpdateDisplay();		//-- by iknow... 2004.11.16 --//
}
