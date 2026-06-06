// CpReplaceTextDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpReplaceTextDlg.h"
#include "DirectRenameDlg.h"
#include "CpCommonVars.h"
#include "CpIniUt.h"
//#include "CpToken.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpReplaceTextDlg dialog

extern void CpFilterText(AcDbObjectIdArray& idArr,AcDbVoidPtrArray& textList);
extern BOOL CpRenameTextEntity(AcDbObjectId eid,CString strText);
extern BOOL CpRenameMTextEntity(AcDbObjectId eid,CString strText);

CpReplaceTextDlg::CpReplaceTextDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpReplaceTextDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpReplaceTextDlg)
	m_bCase = FALSE;
	m_bAutoDigit = FALSE;
	m_bInBlock = FALSE;
	m_nAlignMode = 0;
	//}}AFX_DATA_INIT

	m_nDoneMode =0;
	m_bReport = FALSE;
}


void CpReplaceTextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpReplaceTextDlg)
	DDX_Control(pDX, IDC_CP_TLIST, m_textList);
	DDX_Control(pDX, IDC_CP_SELTEXT, m_btnMenu);
	DDX_Control(pDX, IDC_CP_DIGIT, m_cbDigit);
	DDX_Control(pDX, IDC_CP_INCNUM, m_cbIncNum);
	DDX_Control(pDX, IDC_CP_STARTNUM, m_cbStartNum);
	DDX_Control(pDX, IDC_CP_FIND, m_cbFind);
	DDX_Control(pDX, IDC_CP_REPLACE, m_cbReplace);
	DDX_Control(pDX, IDC_CP_SETLIST, m_cbSetting);
	DDX_Control(pDX, IDC_CP_TEXT, m_cbText);
	DDX_Check(pDX, IDC_CP_CASE, m_bCase);
	DDX_Check(pDX, IDC_CP_AUTODIGIT, m_bAutoDigit);
	DDX_Check(pDX, IDC_CP_INBLOCK, m_bInBlock);
	DDX_CBIndex(pDX, IDC_CP_ALIGNMODE, m_nAlignMode);
	DDX_Control(pDX,IDC_CP_SELOBJ,m_btnSelect);
	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpReplaceTextDlg, CDialog)
	//{{AFX_MSG_MAP(CpReplaceTextDlg)
	ON_BN_CLICKED(IDC_CP_SELTEXT, OnCpSeltext)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_CP_ALIGNMODE, OnSelchangeCpAlignmode)
	ON_BN_CLICKED(IDC_CP_INBLOCK, OnCpInblock)
	ON_BN_CLICKED(IDC_CP_SELOBJ, OnCpSelobj)
	ON_BN_CLICKED(IDC_CP_DOWN, OnCpDown)
	ON_BN_CLICKED(IDC_CP_UP, OnCpUp)
	ON_BN_CLICKED(IDC_CP_EDIT, OnCpEdit)
	ON_COMMAND(ID_MENU_STRING, OnMenuString)
	ON_COMMAND(ID_MEMU_FNAME, OnMemuFname)
	ON_COMMAND(ID_MENU_FSUB, OnMenuFsub)
	ON_COMMAND(ID_MENU_DATE, OnMenuDate)
	ON_COMMAND(ID_MENU_TIME, OnMenuTime)
	ON_COMMAND(ID_MENU_AUTONUM, OnMenuAutonum)
	ON_CBN_EDITCHANGE(IDC_CP_TEXT, OnEditchangeCpText)
	ON_CBN_SELCHANGE(IDC_CP_TEXT, OnSelchangeCpText)
	ON_CBN_EDITCHANGE(IDC_CP_FIND, OnEditchangeCpFind)
	ON_CBN_SELCHANGE(IDC_CP_FIND, OnSelchangeCpFind)
	ON_CBN_EDITCHANGE(IDC_CP_REPLACE, OnEditchangeCpReplace)
	ON_CBN_SELCHANGE(IDC_CP_REPLACE, OnSelchangeCpReplace)
	ON_CBN_EDITCHANGE(IDC_CP_STARTNUM, OnEditchangeCpStartnum)
	ON_CBN_SELCHANGE(IDC_CP_STARTNUM, OnSelchangeCpStartnum)
	ON_CBN_EDITCHANGE(IDC_CP_INCNUM, OnEditchangeCpIncnum)
	ON_CBN_SELCHANGE(IDC_CP_INCNUM, OnSelchangeCpIncnum)
	ON_CBN_EDITCHANGE(IDC_CP_DIGIT, OnEditchangeCpDigit)
	ON_CBN_SELCHANGE(IDC_CP_DIGIT, OnSelchangeCpDigit)
	ON_BN_CLICKED(IDC_CP_AUTODIGIT, OnCpAutodigit)
	ON_BN_CLICKED(IDC_CP_SAVE, OnCpSave)
	ON_CBN_SELCHANGE(IDC_CP_SETLIST, OnSelchangeCpSetlist)
	ON_BN_CLICKED(IDC_CP_CHANGE, OnCpChange)
	ON_BN_CLICKED(IDC_CP_UNDO, OnCpUndo)
	ON_BN_CLICKED(IDC_CP_REPORT, OnCpReport)
	ON_CBN_SETFOCUS(IDC_CP_TEXT, OnSetfocusCpText)
	ON_CBN_KILLFOCUS(IDC_CP_TEXT, OnKillfocusCpText)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpReplaceTextDlg message handlers

void CpReplaceTextDlg::AddObjectList(AcDbObjectIdArray& idArr)
{ 
	for(int i=0;i<idArr.length();i++){
		if(m_idArr.contains(idArr[i])) continue;
		
		m_idArr.append(idArr[i]);
	}
}

BOOL CpReplaceTextDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_btnSelect.SetIcon(IDI_SELOBJ,16,16);
	m_btnSelect.SetFlat(FALSE);
	m_btnSelect.DrawTransparent();
	
	InitTextList();	
	
	ClearDataList();
	
	CpFilterText(m_idArr,m_dataList);
	
	SortTextList();
	ShowTextData();

	ReadSetting();

	if(ReadVar()==FALSE){	
		m_cbText.AddString(_T("<S>"));  
		m_cbText.SetCurSel(0);
		
		m_cbStartNum.AddString(_T("1"));  
		m_cbStartNum.SetCurSel(0);

		m_cbIncNum.AddString(_T("1"));  
		m_cbIncNum.SetCurSel(0);
		
		m_cbDigit.AddString(_T("3"));  
		m_cbDigit.SetCurSel(0);
	}


	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpReplaceTextDlg::InitTextList()
{
	m_ImageList.Create(IDB_EMPTY, 1, 4, RGB(255,0,0));	
	m_textList.SetImageList(&(m_ImageList));

	m_textList.SetGridLines(TRUE);

	m_textList.InsertColumn(0, _T("이전 문자열"), LVCFMT_LEFT, 200, 0);	// 50
	m_textList.InsertColumn(1, _T("새 문자열"), LVCFMT_LEFT, 200, 0);	// 100	
}

void CpReplaceTextDlg::ShowTextData()
{
	m_textList.SetRedraw(FALSE);
	m_textList.DeleteAllItems();
	
	if(m_dataList.length()==0) return;

	int nIndex=0;

	for(int i=0;i<m_dataList.length();i++) {		
		CPTEXTINFO* pInfo = (CPTEXTINFO*)m_dataList[i];
		if(!m_bInBlock && pInfo->bBlock) continue;
		
		if(pInfo->strText.GetLength()>0){
			if(pInfo->bMtext==FALSE){			
				m_textList.InsertItem(nIndex,pInfo->strText);
				m_textList.SetItemText(nIndex,1,pInfo->strNewText);
			}
			else{
				CString strText,strNewText;

				for(int i=0;i<pInfo->strArr.GetSize();i++){
					strText+=pInfo->strArr.GetAt(i);
					strNewText+=pInfo->strNewArr.GetAt(i);
				}

				m_textList.InsertItem(nIndex,strText);
				m_textList.SetItemText(nIndex,1,strNewText);				
			}
			nIndex++;
		}
	}

	m_textList.SetItemTextColor(-1,1,RGB(255,0,0));
	m_textList.SetRedraw();
}

void CpReplaceTextDlg::SortTextList()
{
	int i,j;

	for(i=0;i<m_dataList.length()-1;i++){
		for(j=m_dataList.length()-1;j>i;--j){
			CPTEXTINFO* pInfo2 = (CPTEXTINFO*)m_dataList[j];
			CPTEXTINFO* pInfo1 = (CPTEXTINFO*)m_dataList[j-1];
			
			BOOL bCheck=FALSE;
			
			if(m_nAlignMode==0)			bCheck = CheckAsAlphabet(pInfo1,pInfo2,0);
			else if(m_nAlignMode==1)	bCheck = CheckAsAlphabet(pInfo1,pInfo2,1);
			else if(m_nAlignMode==2)	bCheck = CheckAsCoord(pInfo1,pInfo2,0);
			else if(m_nAlignMode==3)	bCheck = CheckAsCoord(pInfo1,pInfo2,1);
					
			if(bCheck){
				m_dataList.swap(j,j-1);					
			}			
		}
	}
	
}

BOOL CpReplaceTextDlg::CheckAsAlphabet(CPTEXTINFO* pInfo1,CPTEXTINFO* pInfo2,int mode)
{
	CString strText1,strText2;

	if(pInfo1->bMtext){		
		for(int i=0;i<pInfo1->strArr.GetSize();i++) strText1+=pInfo1->strArr.GetAt(i);
	}
	else			   strText1 = pInfo1->strText;

	if(pInfo2->bMtext){
		for(int i=0;i<pInfo2->strArr.GetSize();i++) strText2+=pInfo2->strArr.GetAt(i);
	}
	else			   strText2 = pInfo2->strText;

	if(mode==0){
		if(strText1.Compare(strText2)>0) return TRUE;
		return FALSE;
	}
	else{	
		if(strText1.Compare(strText2)<0) return TRUE;
	
		return FALSE;
	}
	return FALSE;	
}

BOOL CpReplaceTextDlg::CheckAsCoord(CPTEXTINFO* pInfo1,CPTEXTINFO* pInfo2,int mode)
{
	AcGePoint3d bpt1,bpt2;

	bpt1 = pInfo1->bpt;
	bpt2 = pInfo2->bpt;

	if(mode==0)
	{		
		if(fabs(bpt1.x-bpt2.x)<1){
			if(fabs(bpt1.y-bpt2.y)<1) return FALSE;
			else if(bpt1.y<bpt2.y) return TRUE;

			return FALSE;
		}
		else if(bpt1.x>bpt2.x) return TRUE;
		return FALSE;
	}
	else{
		if(fabs(bpt1.y-bpt2.y)<1){  //같으면
			if(fabs(bpt1.x-bpt2.x)<1) return FALSE;
			else if(bpt1.x>bpt2.x) return TRUE;

			return FALSE;
		}
		else if(bpt1.y<bpt2.y){
			return TRUE;
		}
		
		return FALSE;
	}
	return FALSE;
}

void CpReplaceTextDlg::OnCpSeltext() 
{
	CRect	rWnd;
	m_btnMenu.GetWindowRect(rWnd);
	
	CMenu menu;
	menu.LoadMenu (IDR_MENU1);
	
	CMenu* menu1;
	menu1=menu.GetSubMenu(0);
	menu1->TrackPopupMenu (TPM_RIGHTBUTTON,rWnd.right, rWnd.top,this);
	
}

void CpReplaceTextDlg::OnDestroy() 
{
	CDialog::OnDestroy();

	if(m_ImageList.m_hImageList) {		
		m_ImageList.DeleteImageList();
	}
	
	if(m_renList.size()==0) return;

	CpRenameIterator it;
	
	for(it = m_renList.begin(); it != m_renList.end(); it++) {		
		delete (*it).second;
	}
	m_renList.clear();
	

	ClearDataList();
	
}

void CpReplaceTextDlg::ClearDataList()
{
	if(m_dataList.length()==0) return;

	for(int i=0;i<m_dataList.length();i++)
	{
		CPTEXTINFO* pInfo = (CPTEXTINFO*)m_dataList[i];
		if(pInfo!=NULL) delete pInfo;		
	}
	m_dataList.removeSubArray(0,m_dataList.length()-1);
}

void CpReplaceTextDlg::OnSelchangeCpAlignmode() 
{
	UpdateData(TRUE);

	SortTextList();
	ShowTextData();	
}

void CpReplaceTextDlg::OnCpInblock() 
{
	UpdateData(TRUE);

	ShowTextData();	
}

void CpReplaceTextDlg::OnCpSelobj() 
{
	m_nDoneMode = 1;
	
	
	CDialog::OnOK();	
	
}

void CpReplaceTextDlg::OnCpDown() 
{
	int index = m_textList.GetNextItem( -1, LVNI_SELECTED);

	if(index<0 || index>=m_dataList.length()-1) return;
	
	m_dataList.swap(index,index+1);	

	ShowTextData();	

	m_textList.SetItemState(index+1,LVIS_SELECTED | LVIS_FOCUSED , LVIS_SELECTED | LVIS_FOCUSED);
	
}

void CpReplaceTextDlg::OnCpUp() 
{
	int index = m_textList.GetNextItem( -1, LVNI_SELECTED);
	if(index<=0 || index>=m_dataList.length()) return;
	
	m_dataList.swap(index,index-1);	
	ShowTextData();	

	m_textList.SetItemState(index-1,LVIS_SELECTED | LVIS_FOCUSED , LVIS_SELECTED | LVIS_FOCUSED);
}

void CpReplaceTextDlg::OnCpEdit() 
{
	DirectRenameDlg dd;
	CString strNames;
	
	if(m_textList.GetItemCount()==0) return;
	
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<m_textList.GetItemCount();i++)
	{
		strNames += m_textList.GetItemText(i,0);		
		strNames += _T("\r\n");  
	}
	
	dd.SetNames(strNames);
	
	if(dd.DoModal()!=IDOK) return;
		
	CStringArray strArr;
	
	dd.GetLineStr(strArr);

	if(strArr.GetSize() != m_textList.GetItemCount() || strArr.GetSize() != m_dataList.length()){
		AfxMessageBox(_T("입력한 파일명 갯수가 맞지 않습니다."));  
		return;
	}

	for(i=0;i<m_dataList.length();i++)
	{
		CString strNewText;
		strNewText = strArr.GetAt(i);

		CPTEXTINFO* pInfo = (CPTEXTINFO*)m_dataList[i];
		if(pInfo->strText.GetLength()>0){
			if(pInfo->bMtext==FALSE){				
				pInfo->strNewText = strNewText;
				m_textList.SetItemText(i,1,strNewText);
			}
			else{
				//CString strSumText;

				//for(int j=0;j<pInfo->strArr.GetSize();j++){
				//	strText = ReplaceNameExpr(pInfo->strArr.GetAt(j),strExpr,nStartNum,nIncNum,m_bAutoDigit,nDigit,i);
	
				//	if(strFind.GetLength()>0 ) {		
				//		strNewText = ReplaceString(strText,strFind,strReplace,m_bCase);			
				//	}
				//	else{
				//		strNewText = strText;			
				//	}	
				//	strSumText+= strNewText;

				//	pInfo->strNewArr.SetAt(j,strNewText);
				//}			
				//m_textList.SetItemText(i,1,strSumText);
			}
		}
	}	
}

void CpReplaceTextDlg::InsertTag(LPCTSTR lpszTag)
{
	CString strText;

	m_cbText.GetWindowText(strText);
	strText.Insert(m_nStart, lpszTag);
	m_cbText.SetWindowText(strText);
}

void CpReplaceTextDlg::OnMenuString() 
{
	InsertTag(_T("<S>"));  

	RenameTextString();
	
}

void CpReplaceTextDlg::OnMemuFname() 
{
	InsertTag(_T("<N>"));  

	RenameTextString();
	
}

void CpReplaceTextDlg::OnMenuFsub() 
{
	InsertTag(_T("<N#-#>"));  
	
	RenameTextString();
	
}

void CpReplaceTextDlg::OnMenuDate() 
{
	InsertTag(_T("<YMD>"));	  

	RenameTextString();
	
}

void CpReplaceTextDlg::OnMenuTime() 
{
	InsertTag(_T("<HMS>"));	  	

	RenameTextString();
	
}

void CpReplaceTextDlg::OnMenuAutonum() 
{
	InsertTag(_T("<C>"));  		

	RenameTextString();	
}

void CpReplaceTextDlg::RenameTextString()
{	CString strFind,strReplace;
	CString strExpr,strStartNum,strIncNum,strDigit;
	int nStartNum,nIncNum,nDigit;

	UpdateData(TRUE);

	m_cbFind.GetWindowText(strFind);
	m_cbReplace.GetWindowText(strReplace);
	m_cbText.GetWindowText(strExpr);
	
	m_cbStartNum.GetWindowText(strStartNum);

	m_cbIncNum.GetWindowText(strIncNum);
	m_cbDigit.GetWindowText(strDigit);

	nStartNum = _ttoi((LPCTSTR)strStartNum);  
	nIncNum = _ttoi((LPCTSTR)strIncNum);  
	nDigit = _ttoi((LPCTSTR)strDigit);  

	if(nIncNum<=0){
		//AfxMessageBox("증가값이 잘못되었습니다.");
		return;
	}

	if(!m_bAutoDigit &&  nIncNum<=0){
		//AfxMessageBox("자릿수가 잘못되었습니다.");
		return;
	}

	
	for(int i=0;i<m_dataList.length();i++)
	{
		CPTEXTINFO* pInfo = (CPTEXTINFO*)m_dataList[i];
		
		CString strText,strNewText;
		if(pInfo->strText.GetLength()>0){
			if(pInfo->bMtext==FALSE){	
				strText = ReplaceNameExpr(pInfo->strText,strExpr,nStartNum,nIncNum,m_bAutoDigit,nDigit,i);
	
				if(strFind.GetLength()>0 ) {		
					strNewText = ReplaceString(strText,strFind,strReplace,m_bCase);			
				}
				else{
					strNewText = strText;			
				}			
				pInfo->strNewText = strNewText;
				m_textList.SetItemText(i,1,strNewText);
			}
			else{
				CString strSumText;

				
				for(int j=0;j<pInfo->strArr.GetSize();j++){
					strText = ReplaceNameExpr(pInfo->strArr.GetAt(j),strExpr,nStartNum,nIncNum,m_bAutoDigit,nDigit,i);
	
					if(strFind.GetLength()>0 ) {		
						strNewText = ReplaceString(strText,strFind,strReplace,m_bCase);			
					}
					else{
						strNewText = strText;			
					}	
					strSumText+= strNewText;

					pInfo->strNewArr.SetAt(j,strNewText);
				}			
				m_textList.SetItemText(i,1,strSumText);
			}			
		}
	}
	m_textList.SetItemTextColor(-1,1,RGB(255,0,0));

}


CString CpReplaceTextDlg::ReplaceString(CString strOld,CString strFind, CString strReplace,BOOL bCase)
{
	CString strRet;

	if(bCase){		
		strOld.Replace(strFind,strReplace);
		return strOld;
	}
	
	CString strTempName = strOld;

	strTempName.MakeUpper();
	strFind.MakeUpper();
	
	int nPos=0;
	
	for(;;){			
		int pos=strTempName.Find(strFind,nPos);

		CString strTemp;
		if(pos>=0){
			int nStart = pos+strFind.GetLength();
			strTemp.Format(_T("%s%s"),strOld.Mid(nPos,pos),strReplace);  
									

			strRet += strTemp;
			nPos = nStart;
		}
		else break;				
	}

	strRet+= strOld.Mid(nPos,strOld.GetLength()-nPos);
	
	return strRet;		
}

CString CpReplaceTextDlg::ReplaceNameExpr(CString strBase,CString strExpr,int nStartNum,int nIncNum, BOOL bAutoDigit,int nDigit,int index)
{
//	strExpr.MakeUpper();
	strExpr.Replace(_T("<S>"),strBase);  

	CString strFileName,strFileTitle;

	strFileName = xacGetVarStr(_T("DWGNAME"));
	strFileName = strFileName.MakeUpper();

	int pos = strFileName.Find(_T(".DWG"));  
	strFileTitle = strFileName.Mid(0,pos);
	
	strExpr.Replace(_T("<N>"),strFileTitle);  
	
	CTime t = CTime::GetCurrentTime();

	CString strDate = t.Format( _T("%Y%m%d")); 		
	CString strTime = t.Format( _T("%H%M%S"));	

	strExpr.Replace(_T("<YMD>"),strDate); 
	strExpr.Replace(_T("<HMS>"),strTime); 

	int nPos=0;
	
	CString strNewExpr;

	for(;;){			
		int pos=strExpr.Find(_T("<N"),nPos); 
		if(pos<0) break;
		
		int pos1 = pos+2;
		if( pos1 >= strExpr.GetLength()) break;

		int pos3 = strExpr.Find(_T(">"),pos1); 
		if(pos3<0) break;

		strNewExpr += strExpr.Mid(nPos,pos);

		CString strTemp,strRet;
		strTemp = strExpr.Mid(pos,pos3-pos+1);
		
		strRet = EvalExpr(strFileTitle,strTemp);

		
		if(strRet.GetLength()>0){
			strNewExpr += strRet;
		}
		else{
			strNewExpr += strTemp;
		}

		nPos = pos3+1;
	}

	strNewExpr += strExpr.Mid(nPos,strExpr.GetLength()-nPos);


	CString strNum;

	if(bAutoDigit){
		strNum.Format(_T("%d"),nStartNum+index*nIncNum); 
	}
	else{
		strNum.Format(_T("%d"),nStartNum+index*nIncNum); 
		
		if(strNum.GetLength()<nDigit){
			CString strDigit;

			for(int i=0;i<(nDigit-strNum.GetLength());i++) strDigit += _T("0"); 

			strNum = strDigit+strNum;
		}
	}
	
	strNewExpr.Replace(_T("<C>"),strNum); 

	return strNewExpr;
}

//strExpr  =  "<N1-3>"
CString CpReplaceTextDlg::EvalExpr(CString strBase,CString strExpr)
{
	CString strRet=_T("");	
	int pos;


	pos = strExpr.Find(_T("-"));
	if(pos<0) return strRet;

	CString strTemp1,strTemp2;

	strTemp1 = strExpr.Mid(2,pos-2);
	strTemp2 = strExpr.Mid(pos+1, strExpr.GetLength()-pos-1);

	int nPos = _ttoi((LPCTSTR)strTemp1); 
	int nCount = _ttoi((LPCTSTR)strTemp2); 

	if(nPos ==0 || nCount ==0) return strRet;

	
	strRet = GetSubString(strBase,nPos-1,nCount);
	
	return strRet;
}



CString CpReplaceTextDlg::GetSubString(CString strText,int nPos,int nCount)
{
	int nStart,nEnd;
	int pos1 = 0,pos2=0;
	
	nStart=0;
	nEnd =0;

	while(pos1<strText.GetLength())
	{
		if(nStart==nPos) break;

		if(IsDBCSLeadByte(strText.GetAt(pos1))) pos1+=2;
		else pos1++;
		
		nStart++;
	}
	
	while(pos2<strText.GetLength())
	{
		if(nEnd==(nPos+nCount)) break;

		if(IsDBCSLeadByte(strText.GetAt(pos2))) pos2+=2;
		else pos2++;
		
		nEnd++;
	}
	
	return strText.Mid(pos1,pos2-pos1);	
}

void CpReplaceTextDlg::OnEditchangeCpText() 
{
	RenameTextString();	
	
}

void CpReplaceTextDlg::OnSelchangeCpText() 
{
	int index=m_cbText.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbText.GetLBText(index,strTemp);

	m_cbText.SetWindowText(strTemp);

	RenameTextString();			
}

void CpReplaceTextDlg::OnEditchangeCpFind() 
{
	RenameTextString();	
	
}

void CpReplaceTextDlg::OnSelchangeCpFind() 
{
	int index=m_cbFind.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbFind.GetLBText(index,strTemp);

	m_cbFind.SetWindowText(strTemp);

	RenameTextString();		
	
}

void CpReplaceTextDlg::OnEditchangeCpReplace() 
{
	RenameTextString();	
	
}

void CpReplaceTextDlg::OnSelchangeCpReplace() 
{
	int index=m_cbReplace.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbReplace.GetLBText(index,strTemp);

	m_cbReplace.SetWindowText(strTemp);

	RenameTextString();		
	
}

void CpReplaceTextDlg::OnEditchangeCpStartnum() 
{
	RenameTextString();	
	
}

void CpReplaceTextDlg::OnSelchangeCpStartnum() 
{
	int index=m_cbStartNum.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbStartNum.GetLBText(index,strTemp);

	m_cbStartNum.SetWindowText(strTemp);

	RenameTextString();		
	
}

void CpReplaceTextDlg::OnEditchangeCpIncnum() 
{
	RenameTextString();	
}

void CpReplaceTextDlg::OnSelchangeCpIncnum() 
{
	int index=m_cbIncNum.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbIncNum.GetLBText(index,strTemp);

	m_cbIncNum.SetWindowText(strTemp);

	RenameTextString();		
	
}

void CpReplaceTextDlg::OnEditchangeCpDigit() 
{
	RenameTextString();	
	
}

void CpReplaceTextDlg::OnSelchangeCpDigit() 
{
	int index=m_cbDigit.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbDigit.GetLBText(index,strTemp);

	m_cbDigit.SetWindowText(strTemp);

	RenameTextString();		
	
}

void CpReplaceTextDlg::OnCpAutodigit() 
{
	RenameTextString();		
	
}

void CpReplaceTextDlg::OnCancel() 
{
	UpdateData(TRUE);	

	AddComboString(&m_cbText);
	AddComboString(&m_cbFind);
	AddComboString(&m_cbReplace);
	AddComboString(&m_cbStartNum);
	AddComboString(&m_cbIncNum);
	AddComboString(&m_cbDigit);

	SaveVar();
	
	CDialog::OnCancel();
}

void CpReplaceTextDlg::AddComboString(CComboBox* pCombo)
{
	CString strTemp;

	pCombo->GetWindowText(strTemp);

	if(pCombo->FindString(0,strTemp)>=0) return;

	pCombo->AddString(strTemp);

}
void CpReplaceTextDlg::GetComboString(CComboBox* pCombo,CString& strLine)
{
	CString strTemp;

	strLine = _T(""); 
	
	for(int i=0;i<pCombo->GetCount();i++)
	{
		pCombo->GetLBText(i,strTemp);
	
		if(strTemp.GetLength()==0) continue;
		
		strLine +=strTemp;
		strLine +=_T(","); 

		if(i>10) break;
	}

}

BOOL CpReplaceTextDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->wParam == VK_DELETE)
	{
		if (GetFocus()->GetDlgCtrlID()==IDC_CP_TLIST)		//-- by iknow... 2005.11.16 --//
		{
			OnDeleteTextList();
			return TRUE;
		}
	}

		//-- by iknow... 2005.7.11 --//
	if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_LBUTTONUP )
	{
		CWnd *pWnd = GetFocus();
		if (pWnd && m_bDetect)
		{
			if (pWnd->GetParent()->GetDlgCtrlID()==IDC_CP_TEXT || pWnd->GetDlgCtrlID()==IDC_CP_TEXT)
			{				
				DWORD dwVal = m_cbText.GetEditSel();
				m_nStartTmp = HIWORD(dwVal);
				m_nEndTmp = LOWORD(dwVal);
			}
		}	
	}

	
	return CDialog::PreTranslateMessage(pMsg);
}

void CpReplaceTextDlg::OnDeleteTextList()
{
	int index = m_textList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	

	CUIntArray selArr;

	POSITION pos = m_textList.GetFirstSelectedItemPosition();
	while (pos){
		index = m_textList.GetNextSelectedItem(pos);
		selArr.Add(index);			
	}

	int nCount=0;
	for(int i=0;i<selArr.GetSize();i++){
		m_textList.DeleteItem(selArr.GetAt(i)-nCount);
		m_dataList.removeAt(selArr.GetAt(i)-nCount);

		nCount++;
	}	
}

void CpReplaceTextDlg::SaveVar()
{
	FILE* fp;

	m_strVarFile = gapRootPath + _T("\\CpRenText.info"); 
	
	fp = _tfopen((LPCTSTR)m_strVarFile,_T("w+")); 

	if(fp==NULL) return;
	
	_fputts(_T("[CpRenameText]\n"),fp); 

	CString strLine,strTemp;

	GetComboString(&m_cbText,strTemp);

	strLine.Format(_T("TextDefs=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbFind,strTemp);

	strLine.Format(_T("FindString=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbReplace,strTemp);

	strLine.Format(_T("ReplaceString=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	
	strLine.Format(_T("UseCase=%d\n"),m_bCase); 
	_fputts((LPCTSTR)strLine,fp); 


	GetComboString(&m_cbStartNum,strTemp);

	strLine.Format(_T("StartNum=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbIncNum,strTemp);

	strLine.Format(_T("IncNum=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 


	strLine.Format(_T("AutoDigit=%d\n"),m_bAutoDigit); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbDigit,strTemp);

	strLine.Format(_T("Digit=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

//	strLine.Format("FolderMode=%d\n",m_bFolder);
//	fputs((LPCTSTR)strLine,fp);

	fclose(fp);
}

BOOL CpReplaceTextDlg::ReadVar()
{	
	CFileFind finder;

	m_strVarFile = gapRootPath + _T("\\CpRenText.info"); 
		
	if(!finder.FindFile(m_strVarFile)) return FALSE;

	
	CIniFile iniFile(m_strVarFile);	
	
	CString strLine;

	strLine = iniFile.GetKeyValue(_T("TextDefs"),_T("CpRenameText")); 	
	SetComboBox(&m_cbText,strLine);

	if(m_cbText.GetCount()>0) m_cbText.SetCurSel(0);

	strLine = iniFile.GetKeyValue(_T("FindString"),_T("CpRenameText"));	 
	SetComboBox(&m_cbFind,strLine);

	strLine = iniFile.GetKeyValue(_T("ReplaceString"),_T("CpRenameText"));	 
	SetComboBox(&m_cbReplace,strLine);
 
	strLine = iniFile.GetKeyValue(_T("StartNum"),_T("CpRenameText"));	 
	SetComboBox(&m_cbStartNum,strLine);

	if(m_cbStartNum.GetCount()>0) m_cbStartNum.SetCurSel(0);

	strLine = iniFile.GetKeyValue(_T("IncNum"),_T("CpRenameText"));	 
	SetComboBox(&m_cbIncNum,strLine);

	if(m_cbIncNum.GetCount()>0) m_cbIncNum.SetCurSel(0);

	strLine = iniFile.GetKeyValue(_T("Digit"),_T("CpRenameText"));	 
	SetComboBox(&m_cbDigit,strLine);

	if(m_cbDigit.GetCount()>0) m_cbDigit.SetCurSel(0);


	strLine = iniFile.GetKeyValue(_T("UseCase"),_T("CpRenameText")); 	
	 
	if(strLine == _T("0"))	m_bCase = FALSE; 
	else				m_bCase = TRUE;
	
	strLine = iniFile.GetKeyValue(_T("AutoDigit"),_T("CpRenameText"));	 

	if(strLine == _T("0"))	m_bAutoDigit = FALSE; 
	else				m_bAutoDigit = TRUE;

//	strLine = iniFile.GetKeyValue("FolderMode","CpRename");	

//	if(strLine == "0")	m_bFolder = FALSE;
//	else				m_bFolder = TRUE;

	return TRUE;
}

void CpReplaceTextDlg::SetComboBox(CComboBox* pCombo,CString strData)
{
	//-- by iknow... 2006.5.25 --//	CpToken -> CTokenizer
 	CTokenizer tok(strData, _T(","));
	CString token;	
	while(tok.Next(token))
	{
		if(token.GetLength()>0)
			pCombo->AddString(token);
	}	
}

void CpReplaceTextDlg::ReadSetting()
{
	m_strSetFile = gapRootPath + _T("\\CpRenameText.dat"); 

	CIniFile iniFile(m_strSetFile);	
	
	CString strLine;

	strLine = iniFile.GetKeyValue(_T("Count"),_T("CpRenameText"));	 
	int nCount = _ttoi((LPCTSTR)strLine); 

	if(nCount<=0) return;

	for(int i=0;i<nCount;i++){
		CString strKey;

		CPRENDATA* pData = new CPRENDATA;

		strKey.Format(_T("RenameData%d"),i+1); 
		strLine = iniFile.GetKeyValue(_T("Name"),strKey);	 
		pData->szName = strLine;
		
		m_cbSetting.AddString(strLine);

		strLine = iniFile.GetKeyValue(_T("TextDefs"),strKey);	 
		pData->szTextDef = strLine;

		strLine = iniFile.GetKeyValue(_T("FindString"),strKey);	 
		pData->szFind = strLine;

		strLine = iniFile.GetKeyValue(_T("ReplaceString"),strKey);	 
		pData->szReplace = strLine;

		strLine = iniFile.GetKeyValue(_T("StartNum"),strKey); 	
		pData->szStartNum = strLine;

		strLine = iniFile.GetKeyValue(_T("IncNum"),strKey); 	
		pData->szIncNum = strLine;
 
		strLine = iniFile.GetKeyValue(_T("Digit"),strKey);	
		pData->szDigit = strLine;

		strLine = iniFile.GetKeyValue(_T("Case"),strKey);	 
		if(strLine == _T("0"))	pData->bCase = FALSE; 
		else				pData->bCase = TRUE;		

		strLine = iniFile.GetKeyValue(_T("AutoDigit"),strKey);	 
		if(strLine == _T("0"))	pData->bAutoDigit = FALSE; 
		else				pData->bAutoDigit = TRUE;		

		m_renList[pData->szName]=pData;
	
	}
}

void CpReplaceTextDlg::OnCpSave() 
{
	CString strName;

	m_cbSetting.GetWindowText(strName);
	if(strName.GetLength()==0){
		AfxMessageBox(_T("이름을 입력하세요")); 
		return;
	}

	if(m_cbSetting.FindString(0,strName)>=0){
		if(AfxMessageBox(_T("같은 이름이 존재합니다.\r\n덮어쓰시겠습니까?"),MB_YESNO|MB_ICONQUESTION)==IDNO) return; 
	}

	CPRENDATA* pData = GetSettingData();
	
	CpRenameIterator it = m_renList.find(strName);
	
	if(it != m_renList.end()){ // 같은이름이 존재
		CPRENDATA* pOldData = m_renList[strName];
		
		delete pOldData;
		m_renList[strName] = pData;
	}
	else{
		m_renList[strName] = pData;
	}
	

	FILE* fp;

	m_strSetFile = gapRootPath + _T("\\CpRenameText.dat"); 
	
	fp = _tfopen((LPCTSTR)m_strSetFile,_T("w+")); 
	if(fp==NULL) return;
	
	_fputts(_T("[CpRenameText]\n"),fp); 

	CString strLine;

	strLine.Format(_T("Count=%d\n"),m_renList.size()); 
	_fputts(strLine,fp); 
	
	int nCount =0;
	for(it = m_renList.begin(); it != m_renList.end(); it++) {				
		CPRENDATA* pData = (*it).second;

		strLine.Format(_T("[RenameData%d]\n"),++nCount);  
		_fputts(strLine,fp); 

		strLine.Format(_T("Name=%s\n"),pData->szName);				_fputts(strLine,fp); 
		strLine.Format(_T("TextDefs=%s\n"),pData->szTextDef);		_fputts(strLine,fp); 
		strLine.Format(_T("FindString=%s\n"),pData->szFind);		_fputts(strLine,fp); 
		strLine.Format(_T("ReplaceString=%s\n"),pData->szReplace);	_fputts(strLine,fp); 
		strLine.Format(_T("StartNum=%s\n"),pData->szStartNum);		_fputts(strLine,fp); 
		strLine.Format(_T("IncNum=%s\n"),pData->szIncNum);			_fputts(strLine,fp); 
		strLine.Format(_T("Digit=%s\n"),pData->szDigit);			_fputts(strLine,fp); 

		strLine.Format(_T("Case=%d\n"),pData->bCase);				_fputts(strLine,fp); 
		strLine.Format(_T("AutoDigit=%d\n"),pData->bAutoDigit);		_fputts(strLine,fp); 

	}
	

	fclose(fp);

	AfxMessageBox(_T("셋팅값이 정상적으로 저장되었습니다.")); 


}

CPRENDATA* CpReplaceTextDlg::GetSettingData()
{	
	CString strData;

	UpdateData(TRUE);
	
	CPRENDATA* pData = new CPRENDATA;

	m_cbSetting.GetWindowText(strData);
	pData->szName = strData;

	m_cbText.GetWindowText(strData);
	pData->szTextDef = strData;

	m_cbFind.GetWindowText(strData);
	pData->szFind = strData;

	m_cbReplace.GetWindowText(strData);
	pData->szReplace = strData;

	m_cbStartNum.GetWindowText(strData);
	pData->szStartNum = strData;

	m_cbIncNum.GetWindowText(strData);
	pData->szIncNum = strData;

	m_cbDigit.GetWindowText(strData);
	pData->szDigit = strData;

	pData->bAutoDigit = m_bAutoDigit;
	pData->bCase = m_bCase;
	
	return pData;
}



void CpReplaceTextDlg::OnSelchangeCpSetlist() 
{
	int index = m_cbSetting.GetCurSel();

	if(index<0) return;

	CString strName;
	m_cbSetting.GetLBText(index,strName);

	CpRenameIterator it = m_renList.find(strName);
	
	if(it != m_renList.end()){ // 같은이름이 존재
		CPRENDATA* pData = m_renList[strName];
		if(pData!=NULL) 	ShowData(pData);
	}	
	
}

void CpReplaceTextDlg::ShowData(CPRENDATA* pData)
{
	m_cbText.ResetContent();
	m_cbFind.ResetContent();
	m_cbReplace.ResetContent();
	m_cbStartNum.ResetContent();
	m_cbIncNum.ResetContent();
	m_cbDigit.ResetContent();

	m_cbText.SetWindowText(pData->szTextDef);
	m_cbFind.SetWindowText(pData->szFind);
	m_cbReplace.SetWindowText(pData->szReplace);
	m_cbStartNum.SetWindowText(pData->szStartNum);
	m_cbIncNum.SetWindowText(pData->szIncNum);
	m_cbDigit.SetWindowText(pData->szDigit);
	
	m_bAutoDigit = pData->bAutoDigit;
	m_bCase = pData->bCase;

	UpdateData(FALSE);
}

void CpReplaceTextDlg::OnCpChange() 
{
	UpdateData(TRUE);

	int nCount=0;

	AddComboString(&m_cbText);
	AddComboString(&m_cbFind);
	AddComboString(&m_cbReplace);
	AddComboString(&m_cbStartNum);
	AddComboString(&m_cbIncNum);
	AddComboString(&m_cbDigit);
	
	CStringArray repList;

	if(m_dataList.length()==0) return;
	
	xacUndoBegin();
	for(int i=0;i<m_dataList.length();i++)
	{
		CPTEXTINFO* pInfo = (CPTEXTINFO*)m_dataList[i];
		
		CString strReport;
		
		if(pInfo->bMtext==FALSE){	
			if(CpRenameTextEntity(pInfo->eid,pInfo->strNewText)){
				strReport.Format(_T("[성공] %s -> %s\n"),pInfo->strText,pInfo->strNewText);	 							 
				repList.Add(strReport);
			}
			else{
				strReport.Format(_T("[실패] %s -> %s\n"),pInfo->strText,pInfo->strNewText);  						 
				repList.Add(strReport);
			}
			
		}
		else{			
			CString strNewText = pInfo->strBaseText;

			for(int j=0;j<pInfo->strNewArr.GetSize();j++){
				CString strItem;

				strItem = pInfo->strArr[j];

				strNewText.Replace(strItem,pInfo->strNewArr[j]);
			}			


			if(CpRenameMTextEntity(pInfo->eid,strNewText)){
				strReport.Format(_T("[성공] %s -> %s\n"),m_textList.GetItemText(i,0),m_textList.GetItemText(i,1));	 							 
				repList.Add(strReport);
			}
			else{
				strReport.Format(_T("[실패] %s -> %s\n"),m_textList.GetItemText(i,0),m_textList.GetItemText(i,1)); 							 
				repList.Add(strReport);
			}
		}	
	}

	xacUndoEnd();

	m_bReport =TRUE;

	AfxMessageBox(_T("문자열 변환이 성공적으로 이루어졌습니다")); 

	
	SaveReport(repList);

	m_textList.DeleteAllItems();	
	ClearDataList();
}

void CpReplaceTextDlg::SaveReport(CStringArray& repList)
{
	if(repList.GetSize()==0) return;

	FILE* fp;

	CString  strReportFile =  gapRootPath + _T("\\CpRenameText.txt"); 
	
	fp = _tfopen((LPCTSTR)strReportFile,_T("w+")); 

	if(fp==NULL) return;

	for(int i=0;i<repList.GetSize();i++)
	{
		_fputts(repList.GetAt(i),fp); 
	}

	fclose(fp);
}

void CpReplaceTextDlg::OnCpUndo() 
{
	xacUndoOne();
	
	CStringArray repList;	//-- by iknow... 2007.5.4 --//  되돌리기는 결과보고서 지원하지 않음...
	repList.Add(_T("실행이 취소되었습니다!!!"));
	SaveReport(repList);	
}

void CpReplaceTextDlg::OnCpReport() 
{
	if(!m_bReport) return;
	
 
	CString  strReportFile = gapRootPath + _T("\\CpRenameText.txt"); 

	ShellExecute(NULL,_T("open"),strReportFile,NULL,NULL,SW_SHOWNORMAL); 
	
}

void CpReplaceTextDlg::OnSetfocusCpText() 
{
	m_bDetect = TRUE;
	
}

void CpReplaceTextDlg::OnKillfocusCpText() 
{
	m_nStart = m_nStartTmp;
	m_nEnd = m_nEndTmp;
	m_bDetect = FALSE;
	
}
