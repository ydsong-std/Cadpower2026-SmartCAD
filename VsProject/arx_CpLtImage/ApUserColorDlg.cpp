// ApUserColorDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ApUserColorDlg.h"
#include "ApNewColorDlg.h"
#include "ApCommonVars.h"

// CApUserColorDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CApUserColorDlg, CDialog)
CApUserColorDlg::CApUserColorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CApUserColorDlg::IDD, pParent)
{
	m_nCurColor = RGB(255,0,0);
}

CApUserColorDlg::~CApUserColorDlg()
{
}

void CApUserColorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_AP_ULIST, m_colorList);
}


BEGIN_MESSAGE_MAP(CApUserColorDlg, CDialog)
	ON_BN_CLICKED(IDC_AP_ADD, OnBnClickedApAdd)
	ON_BN_CLICKED(IDC_AP_MODIFY, OnBnClickedApModify)
	ON_BN_CLICKED(IDC_AP_DELETE, OnBnClickedApDelete)
	ON_BN_CLICKED(IDC_AP_UAPPLY, OnBnClickedApUapply)
	ON_NOTIFY(NM_DBLCLK, IDC_AP_ULIST, OnNMDblclkApUlist)
END_MESSAGE_MAP()


// CApUserColorDlg 메시지 처리기입니다.

BOOL CApUserColorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	InitListData();

	if(!ReadUserColor()){
		AddNewColor(_T("거실"),RGB(255,0,0));	
	}

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CApUserColorDlg::InitListData()
{
	m_colorList.SetFullRowSel(TRUE);
	m_colorList.SetParent(this);

	m_colorList.InsertColumn(0, _T("용도"), LVCFMT_CENTER, 120, 0);	// 50
	m_colorList.InsertColumn(1, _T("색상"), LVCFMT_CENTER, 80, 0);	// 100
	m_colorList.InsertColumn(2, _T("색상번호"), LVCFMT_LEFT, 80, 0);	// 85	
}


void CApUserColorDlg::AddNewColor(CString strText,COLORREF newColor)
{
	CString strColor;

	strColor.Format(_T("%d"),newColor);	
	
	int count = m_colorList.GetItemCount();
	int index = m_colorList.InsertItem(count, strText);
	m_colorList.SetItemText(index, 1, strColor);	
	m_colorList.SetItemText(index, 2, GetColorText(newColor));	
}

void CApUserColorDlg::ChangeColor(int index,CString strText,COLORREF newColor)
{
	CString strColor;

	strColor.Format(_T("%d"),newColor);	

	m_colorList.SetItemText(index,0, strText);
	m_colorList.SetItemText(index, 1, strColor);	
	m_colorList.SetItemText(index, 2, GetColorText(newColor));
}

CString CApUserColorDlg::GetColorText(COLORREF color)
{
	CString strText;

	strText.Format(_T("%d,%d,%d"),GetRValue(color),GetGValue(color),GetBValue(color));	

	return strText;
}

void CApUserColorDlg::OnBnClickedApAdd()
{
	CApNewColorDlg dlg;
	
	dlg.SetColor(m_nCurColor);
	if(dlg.DoModal()==IDOK){
		AddNewColor(dlg.GetText(),dlg.GetColor());
		m_nCurColor = dlg.GetColor();
	}
}

void CApUserColorDlg::OnBnClickedApModify()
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

void CApUserColorDlg::OnBnClickedApDelete()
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
	for(int i=0;i<selArr.GetSize();i++){
		m_colorList.DeleteItem(selArr.GetAt(i)-nCount++);
	}
}

void CApUserColorDlg::OnBnClickedApUapply()
{
	SaveUserColor();
	
	int index = m_colorList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1){
		AfxMessageBox(_T("선택한 색상이 없습니다."));	
		return;
	}

	CString strColor= m_colorList.GetItemText(index,1);
	m_nColor=_ttol((LPCTSTR)strColor);	

	OnOK();
}


void CApUserColorDlg::SaveUserColor()
{
	FILE* fp;
	CString strFile;
	TCHAR szLine[100];	
	
	strFile = acpxDataLocation(8) + _T("\\UserColor.dat");	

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
BOOL CApUserColorDlg::ReadUserColor()
{
	FILE* fp;
	CString strFile = acpxDataLocation(8) + _T("\\UserColor.dat");		

	fp=_tfopen((LPCTSTR)strFile,_T("r"));	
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

BOOL CApUserColorDlg::GetToken(TCHAR* str,CString& strText,CString& strColor)	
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
void CApUserColorDlg::OnNMDblclkApUlist(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnBnClickedApModify();
	*pResult = 0;
}
