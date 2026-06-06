// ApShadeDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ApShadeDlg.h"
//#include "xImage.h"		//-- by iknow... 2005.7.4 --//
#include "ApCommonVars.h"
//#include "ApRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..
#include "ApUserColorDlg.h"
#include "ApNewColorDlg.h"
#include "ApAcadColorDlg.h"

// CApShadeDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CApShadeDlg, CDialog)
CApShadeDlg::CApShadeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CApShadeDlg::IDD, pParent)
{
	m_strRegPath=acpxProductKey()+_T("\\ApShadeImage");	

	m_nCurColor = RGB(255,0,0);

	RegRead();	
}

CApShadeDlg::~CApShadeDlg()
{
}

void CApShadeDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(HKEY_CURRENT_USER, m_strRegPath)){
		reg.Open(HKEY_CURRENT_USER,m_strRegPath);		
		int nColor;		
		reg.ReadValue(_T("ShadeColor"), nColor);	
		m_nColor=nColor;

		reg.ReadValue(_T("Opacity"),	 m_nOpacity);	
		reg.ReadValue(_T("ApplyOpacity"),m_bOpacity);	
		reg.ReadValue(_T("Type"),		 m_nCurType);	
		reg.ReadValue(_T("UserColor"),   m_bUserColor);	
	}
	else{
		reg.CreateKey(HKEY_CURRENT_USER, m_strRegPath);
		m_nColor=RGB(128,128,128);		
		m_nOpacity=50;
		m_nCurType=1;
		m_bOpacity=FALSE;
		m_bUserColor = FALSE;

		RegWrite();
	}
}


void CApShadeDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(HKEY_CURRENT_USER,m_strRegPath);
	
	reg.WriteValue(_T("ShadeColor"),    (int)m_nColor);	
	reg.WriteValue(_T("Opacity"),	    m_nOpacity);		
	reg.WriteValue(_T("ApplyOpacity"),  m_bOpacity);	
	reg.WriteValue(_T("Type"),          m_nCurType);	
	reg.WriteValue(_T("UserColor"),     m_bUserColor);	
	
}

void CApShadeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX,IDC_AP_SOPACITY,m_nOpacity);	
	DDX_Check(pDX,IDC_AP_SAPPOPACITY,m_bOpacity);
	DDX_Check(pDX,IDC_AP_UCOLOR, m_bUserColor);
	DDX_Control(pDX,IDC_AP_SSCROLLBAR,m_ScrollBar);
	DDX_Control(pDX, IDC_AP_UCLIST, m_colorList);
}


BEGIN_MESSAGE_MAP(CApShadeDlg, CDialog)
	ON_BN_CLICKED(IDC_AP_SCOLOR, OnBnClickedApScolor)
	ON_BN_CLICKED(IDC_AP_STYPE1, OnTypeButton1)
	ON_BN_CLICKED(IDC_AP_STYPE2, OnTypeButton2)
	ON_BN_CLICKED(IDC_AP_STYPE3, OnTypeButton3)
	ON_BN_CLICKED(IDC_AP_STYPE4, OnTypeButton4)	
	ON_EN_CHANGE(IDC_AP_SOPACITY, OnEnChangeOpacity)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_AP_SAPPOPACITY, OnBnClickedApAopacity)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_AP_UCOLOR, OnBnClickedApUser)
	ON_BN_CLICKED(IDC_AP_ADD, OnBnClickedApAdd)
	ON_BN_CLICKED(IDC_AP_MODIFY, OnBnClickedApModify)
	ON_BN_CLICKED(IDC_AP_DELETE, OnBnClickedApDelete)
	ON_NOTIFY(NM_DBLCLK, IDC_AP_UCLIST, OnNMDblclkApUlist)
END_MESSAGE_MAP()


// CApShadeDlg 메시지 처리기입니다.

BOOL CApShadeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_btnColor.SubclassDlgItem(IDC_AP_SCOLOR, this);
	m_btnColor.SetColor(m_nColor);

	InitType(m_btnType[0],IDC_AP_STYPE1,IDB_AP_GTYPE1);
	InitType(m_btnType[1],IDC_AP_STYPE2,IDB_AP_GTYPE2);
	InitType(m_btnType[2],IDC_AP_STYPE3,IDB_AP_GTYPE3);
	InitType(m_btnType[3],IDC_AP_STYPE4,IDB_AP_GTYPE4);

	m_btnType[m_nCurType].SetCheck(TRUE);
	InitTypeText();
	
	InitOpacity();
	
	m_ScrollBar.SetScrollRange(1,100);
	m_ScrollBar.SetScrollPos(m_nOpacity);

	InitListData();

	if(!ReadUserColor()){
		AddNewColor(_T("거실"),RGB(255,0,0));	
	}

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CApShadeDlg::InitOpacity()
{
	CWnd* pWnd=GetDlgItem(IDC_AP_SOPACITY);
	if(m_bOpacity){
		m_ScrollBar.EnableWindow(TRUE);
		pWnd->EnableWindow(TRUE);
	}
	else{
		m_ScrollBar.EnableWindow(FALSE);
		pWnd->EnableWindow(FALSE);
	}
}

void CApShadeDlg::InitType(CImageButton& button,int nId,int nBitmap)
{
	button.SubclassDlgItem(nId, this);
	button.SetImage(nBitmap);
	button.SetSelectType(RGB(255,255,255),2);
}


void CApShadeDlg::OnBnClickedApScolor()
{
	/*
	AcCmColor col;
	col.setRGB(GetRValue(m_nColor),GetGValue(m_nColor),GetBValue(m_nColor));

	if(acedSetColorDialogTrueColor(col,FALSE,col)){
		if(col.isByACI()) m_nColor=acedGetRGB((int)col.colorIndex());		
		else              m_nColor=RGB(col.red(),col.green(),col.blue());
		
		m_btnColor.SetColor(m_nColor);				
	}
	*/

	ApAcadColorDlg dlg;	
	//dlg.SetColor(m_nColor);

	if(dlg.DoModal()==IDOK){
		m_nColor = dlg.GetColor();
		m_btnColor.SetColor(m_nColor);		
	}
}

void CApShadeDlg::OnTypeButton1()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[0].SetCheck(TRUE);
	m_nCurType=0;

	CWnd* pWnd=GetDlgItem(IDC_AP_STYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 내부점"));	
}

void CApShadeDlg::OnTypeButton2()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[1].SetCheck(TRUE);
	m_nCurType=1;

	CWnd* pWnd=GetDlgItem(IDC_AP_STYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 사각형"));	
}

void CApShadeDlg::OnTypeButton3()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[2].SetCheck(TRUE);
	m_nCurType=2;

	CWnd* pWnd=GetDlgItem(IDC_AP_STYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 다각형"));	
}

void CApShadeDlg::OnTypeButton4()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[3].SetCheck(TRUE);
	m_nCurType=3;

	CWnd* pWnd=GetDlgItem(IDC_AP_STYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 요소선택"));	
}

void CApShadeDlg::InitTypeText()
{
	CWnd* pWnd=GetDlgItem(IDC_AP_STYPETEXT);

	switch(m_nCurType){
		case 0: pWnd->SetWindowText(_T("생성방법: 내부점")); break;	
		case 1: pWnd->SetWindowText(_T("생성방법: 사각형")); break;	
		case 2: pWnd->SetWindowText(_T("생성방법: 다각형")); break;	
		case 3: pWnd->SetWindowText(_T("생성방법: 요소선택")); break;	
	}
}



void CApShadeDlg::OnBnClickedOk()
{
	UpdateData(TRUE);
	
	if(m_nOpacity<1 || m_nOpacity>100){
		AfxMessageBox(_T("농도값이 잘못되었습니다."));	
		return;
	}
	
	RegWrite();

	SaveUserColor();
	
	if(m_bUserColor){
		int index = m_colorList.GetNextItem( -1, LVNI_SELECTED);
		if (index==-1){
			AfxMessageBox(_T("선택된 사용자 색상이 없습니다."));	
			return;
		}

		CString strColor= m_colorList.GetItemText(index,1);
		m_nColor=_ttol((LPCTSTR)strColor);	
	}

	OnOK();
}

void CApShadeDlg::OnBnClickedApAopacity()
{
	UpdateData(TRUE);
	
	InitOpacity();
}

void CApShadeDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	if (nSBCode == SB_ENDSCROLL) return;

	int pos = pScrollBar->GetScrollPos();

	switch (nSBCode)
	{
		case SB_BOTTOM:        pos =  100;    break;
		case SB_LINEDOWN:      pos += 4;      break;
		case SB_LINEUP:        pos -= 4;      break;
		case SB_PAGEDOWN:      pos += 16;     break;
		case SB_PAGEUP:        pos -= 16;     break;
		case SB_THUMBTRACK:    pos =  nPos;   break;
		case SB_THUMBPOSITION: pos =  nPos;   break;
		case SB_TOP:           pos =  1;      break;
	}

	if (pos < 1) pos = 1;
	else if (pos > 100)	pos = 100;
	pScrollBar->SetScrollPos(pos, TRUE);
	
	m_nOpacity=pos;

	UpdateData(FALSE);

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

// 사용자 색상
void CApShadeDlg::OnBnClickedApUser()
{	
	
}

void CApShadeDlg::InitListData()
{
	m_colorList.SetFullRowSel(TRUE);
	m_colorList.SetParent(this);

	m_colorList.InsertColumn(0, _T("용도"), LVCFMT_CENTER, 120, 0);	// 50
	m_colorList.InsertColumn(1, _T("색상"), LVCFMT_CENTER, 80, 0);	// 100
	m_colorList.InsertColumn(2, _T("색상번호"), LVCFMT_LEFT, 80, 0);	// 85	
}


void CApShadeDlg::AddNewColor(CString strText,COLORREF newColor)
{
	CString strColor;

	strColor.Format(_T("%d"),newColor);	
	
	int count = m_colorList.GetItemCount();
	int index = m_colorList.InsertItem(count, strText);
	m_colorList.SetItemText(index, 1, strColor);	
	m_colorList.SetItemText(index, 2, GetColorText(newColor));	
}

void CApShadeDlg::ChangeColor(int index,CString strText,COLORREF newColor)
{
	CString strColor;

	strColor.Format(_T("%d"),newColor);	

	m_colorList.SetItemText(index,0, strText);
	m_colorList.SetItemText(index, 1, strColor);	
	m_colorList.SetItemText(index, 2, GetColorText(newColor));
}

CString CApShadeDlg::GetColorText(COLORREF color)
{
	CString strText;

	strText.Format(_T("%d,%d,%d"),GetRValue(color),GetGValue(color),GetBValue(color));	

	return strText;
}

void CApShadeDlg::SaveUserColor()
{
	FILE* fp;
	CString strFile;
	TCHAR szLine[100];	
	
	strFile =acpxDataLocation(8) + _T("\\UserColor.dat");	

	fp=_tfopen((LPCTSTR)strFile,_T("w+"));	
	if(fp==NULL) return;	
	
	int count = m_colorList.GetItemCount();
	for(int i=0;i<count;i++){
		_stprintf(szLine,_T("%s|%s|%s\n"),m_colorList.GetItemText(i,0),m_colorList.GetItemText(i,1),m_colorList.GetItemText(i,2));	
		_fputts(szLine,fp);	
	}

	fclose(fp);
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
BOOL CApShadeDlg::ReadUserColor()
{
	FILE* fp;
	CString strFile = acpxDataLocation(8) + _T("\\UserColor.dat");	

	fp=_tfopen(strFile,_T("r"));	
	if(fp==NULL) return FALSE;	
	
	char szLine[100] = {0};	
	for(;;)
	{
		fgets(szLine,100,fp);
		if(feof(fp)) break;
		
		szLine[strlen(szLine)-1] = '\0';
		
		CString strText,strColor;
		if(GetToken(CA2T(szLine), strText, strColor))
			AddNewColor(strText,_ttol(strColor));
	}

	fclose(fp);
	return TRUE;
}

BOOL CApShadeDlg::GetToken(TCHAR* str,CString& strText,CString& strColor)	
{
	TCHAR seps[]   = _T("|");	
	TCHAR *token;	

	token = _tcstok( str, seps );	
	if(token==NULL) return FALSE;
	
	strText = token;		// x64...
	
	token = _tcstok( NULL, seps );	
	if(token==NULL) return FALSE;

	strColor = token;		// x64...
	
	return TRUE;
}
void CApShadeDlg::OnBnClickedApAdd()
{
	CApNewColorDlg dlg;
	
	dlg.SetColor(m_nCurColor);
	if(dlg.DoModal()==IDOK){
		AddNewColor(dlg.GetText(),dlg.GetColor());
		m_nCurColor = dlg.GetColor();
	}
}

void CApShadeDlg::OnBnClickedApModify()
{
	int index = m_colorList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	
	BOOL bMultiSelect;

	if(m_colorList.GetSelectedCount()>1) 
		bMultiSelect=TRUE;
	else		
		bMultiSelect=FALSE;

	CString strText,strColor;
	long nColor;

	strText = m_colorList.GetItemText(index,0);
	strColor= m_colorList.GetItemText(index,1);
	nColor=_ttol((LPCTSTR)strColor);	

	CApNewColorDlg dlg;
	
	dlg.SetText(strText);
	dlg.SetColor(nColor);
	dlg.SetMultiMode(bMultiSelect);
	dlg.m_nMode =1;

	if(dlg.DoModal()==IDOK){
		m_nCurColor = dlg.GetColor();

		if(bMultiSelect){
			POSITION pos = m_colorList.GetFirstSelectedItemPosition();
			while (pos){
				int index = m_colorList.GetNextSelectedItem(pos);
				strText = m_colorList.GetItemText(index,0);
				ChangeColor(index,strText,dlg.GetColor());				
			}
		}
		else{
			ChangeColor(index,dlg.GetText(),dlg.GetColor());
		}
	}
	
}

void CApShadeDlg::OnBnClickedApDelete()
{
	int index = m_colorList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	
	CUIntArray selArr;

	POSITION pos = m_colorList.GetFirstSelectedItemPosition();
	while (pos){
		index = m_colorList.GetNextSelectedItem(pos);
		selArr.Add(index);			
	}

	int nCount=0;
	for(int i=0;i<selArr.GetSize();i++){	//-- by iknow... 2005.7.4 --//
		m_colorList.DeleteItem(selArr.GetAt(i)-nCount++);
	}
}


void CApShadeDlg::OnNMDblclkApUlist(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnBnClickedApModify();
	*pResult = 0;
}

void CApShadeDlg::OnEnChangeOpacity()
{
	UpdateData(TRUE);

	if(m_nOpacity<0 || m_nOpacity>100) return;

	m_ScrollBar.SetScrollPos(m_nOpacity, TRUE);	
}