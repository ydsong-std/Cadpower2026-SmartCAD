// WallDlg.cpp : implementation file     "벽체 그리기 대화 상자"
//
// 소  속 : 건캐드 기술 연구소
// 개발자 : 안창근 
// 날  짜 : 2000.02.19
//
////////////////////////////////////////////////////////////////////////////////////////////
// 대화상자 편집에 관한 제어 흐름도.
//////////////
// m_typeList에서 편집이 발생 되었을 때.
// 1. CWallListCtrl에서 마우스 더블 클릭 발생시 EditSubLabel 함수 호출
// 2. CInPlaceEdit를 이용해서 편집 
// 3. CInPlaceEdit에서 OnKillFocus 발생시 상위 CWallListCtrl 쪽으로 WM_NOTIFY 메세지 발생
//    이 메세지와 더불어 LV_DISPINFO 구조체가 형성이 되어서 보내진다.
//    편집 상황에 대한 코드는 내부 item.state 변수에 담았다.
// 4. CWallListCtrl 쪽에서 자동적으로 변환이 되어서 LVN_ENDLABELEDIT가 호출이 된다.
// 5. CWallListCtrl::OnEndlabeledit 함수 내부에서 유형에 대한 정보를 자동적으로
//    중복을 검사하면서 갱신을 해 주고, 갱신이 된 경우에 이전 유형명과 현재 변경된 정보들을
//    COPYDATASTRUCT에 담아서 Dialog 쪽으로 WM_COPYDATA 메세지를 보낸다.
// 6. Dialog의 OnCopyData 함수에서 COPYDATASTRUCT를 분석해서 메모리상의 데이타를 갱신한다.
//////////////
// m_infoList에서 편집이 발생 되었을 때.
// 1. CWallListCtrl에서 마우스 더블 클릭 발생시 EditSubLabel 함수 호출
// 2. CInPlaceEdit를 이용해서 편집 
// 3. CInPlaceEdit에서 OnKillFocus 발생시 상위 CWallListCtrl 쪽으로 WM_NOTIFY 메세지 발생
//    이 메세지와 더불어 LV_DISPINFO 구조체가 형성이 되어서 보내진다.
//    편집 상황에 대한 코드는 내부 item.state 변수에 담았다.
// 4. CWallListCtrl 쪽에서 자동적으로 변환이 되어서 LVN_ENDLABELEDIT가 호출이 된다.
// 5. CWallListCtrl::OnEndlabeledit 함수 내부에서 구조에 대한 정보를 자동적으로
//    갱신을 해 주고, 갱신이 된 경우에 변경된 정보들을
//    COPYDATASTRUCT에 담아서 Dialog 쪽으로 WM_COPYDATA 메세지를 보낸다.
// 6. Dialog의 OnCopyData 함수에서 COPYDATASTRUCT를 분석해서 메모리상의 데이타를 갱신한다.
// 7. 마지막으로 해당 유형(m_typeList)의 벽체 폭을 갱신한다.
////////////////////////////////////////////////////////////////////////////////////////////
// 위와 같은 제어 흐름도로 간 이유
//		:: CListCtrl을 SubClass 해서 생성한 경우는 무슨 이유에선지 모르겠지만
//         대화 상자 내부에 OnEndLabelEdit 함수를 생성해도 제어권이 넘어오지 않는다.
//         물론 CInPlaceEdit 상에서 WM_NOTIFY를 CWallListCtrl이 아닌 대화 상자 쪽으로 먼저
//         보내도 되나 이 경우에도 CWallListCtrl 내부의 OnEndLabelEdit는 동작을 하나
//         대화상자쪽에 선언한 동일한 함수는 동작하지 않는다.
//         해서 CInPlaceEdit에서는 단지 CWallListCtrl 쪽으로 WM_NOTIFY를 보내고
//         CWallListCtrl 쪽에서 대화 상자쪽으로 WM_COPYDATA를 통해서 넘겼다.
//         아니면 모든 제어를 대화 상자의 OnNotify에서 해도 된다.
//         (혹시 재구성할 생각이 있다면 OnNotify에서 모두 해결 하기 바란다.)
////////////////////////////////////////////////////////////////////////////////////////////




#include "stdafx.h"
#include "WallDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadColor.h"
//#include "extDxfLib.h" // modified by lado
//#include "CpVersion.h" // modified by lado
//#include "profilefunc.h"


//#include "getAppPath.h"
//#include "cpReg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWallDlg dialog


CWallDlg::CWallDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWallDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWallDlg)
	m_bFin = TRUE;
	m_alignment = 1;
	m_downfin = 50;
	m_userpos = 0;
	m_upfin = 50;
	//}}AFX_DATA_INIT
	m_WTI = NULL;
	m_selWall.Empty();
	m_hBmpLogo = NULL;
}

CWallDlg::~CWallDlg()
{
	CWallTypeInfo *WTI = NULL;
	while (m_WallTypeList.GetCount()) {
		WTI = m_WallTypeList.RemoveHead();
		delete WTI;
	}

	if (m_hBmpLogo) ::DeleteObject(m_hBmpLogo);
}

void CWallDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallDlg)
	DDX_Control(pDX, IDC_TYPE_INFO_LIST, m_infoList);
	DDX_Control(pDX, IDC_TYPE_LIST, m_typeList);
	DDX_Check(pDX, IDC_FINCHECK, m_bFin);
	DDX_CBIndex(pDX, IDC_DRAW_ALIGN, m_alignment);
	DDX_Text(pDX, IDC_DOWN_FIN, m_downfin);
	DDX_Text(pDX, IDC_POS, m_userpos);
	DDX_Text(pDX, IDC_UP_FIN, m_upfin);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CWallDlg, CDialog)
	//{{AFX_MSG_MAP(CWallDlg)
	ON_BN_CLICKED(IDC_TYPE_NEW, OnTypeNew)
	ON_BN_CLICKED(IDC_TYPE_COPY, OnTypeCopy)
	ON_BN_CLICKED(IDC_TYPE_DELETE, OnTypeDelete)
	ON_BN_CLICKED(IDC_TYPE_INFO_COPY, OnTypeInfoCopy)
	ON_BN_CLICKED(IDC_TYPE_INFO_DELETE, OnTypeInfoDelete)
	ON_BN_CLICKED(IDC_TYPE_INFO_NEW, OnTypeInfoNew)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_TYPE_LIST, OnItemchangedTypeList)
	ON_CBN_SELCHANGE(IDC_DRAW_ALIGN, OnSelchangeDrawAlign)
	ON_BN_CLICKED(IDC_FINCHECK, OnFincheck)
	ON_BN_CLICKED(IDC_TYPE_INFO_UP, OnTypeInfoUp)
	ON_BN_CLICKED(IDC_TYPE_INFO_DOWN, OnTypeInfoDown)
	ON_BN_CLICKED(IDC_TYPE_INFO_HOME, OnTypeInfoHome)
	ON_BN_CLICKED(IDC_TYPE_INFO_END, OnTypeInfoEnd)
//	ON_WM_COPYDATA()	//-- by iknow... 2003.08.20 --//
	ON_MESSAGE(WM_ITEM_UPDATE, OnItemUpdate)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallDlg message handlers

BOOL CWallDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	//Initialize ListCtrl OutLine 
	m_typeList.SetFullRowSel(TRUE);
	m_typeList.SetParent(this);
	m_typeList.SetType(TRUE); //Wall Type로 가동하도록 셋팅
//-- by iknow... 2003.08.20 --//
	m_typeList.InsertColumn(0, _T("이름"), LVCFMT_CENTER, 100, 0);	// 80
	m_typeList.InsertColumn(1, _T("총너비"), LVCFMT_CENTER, 53, 0);	// 53
	m_typeList.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_typeList.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));

	m_infoList.SetFullRowSel(TRUE);
	m_infoList.SetParent(this);
//-- by iknow... 2003.08.20 --//
	m_infoList.InsertColumn(0, _T("위치"), LVCFMT_CENTER, 40, 0);	// 50
	m_infoList.InsertColumn(1, _T("LAYER"), LVCFMT_CENTER, 100, 0);	// 100
	m_infoList.InsertColumn(2, _T("COLOR"), LVCFMT_CENTER, 85, 0);	// 85

	CString strPath = acpxLocation(2) + _T("\\CpResource.dll");
	

	HMODULE hModule = ::LoadLibrary(strPath);
	if (!hModule) return FALSE;
	m_hBmpLogo = (HBITMAP)::LoadImage(hModule, _T("CPLOGO"), IMAGE_BITMAP, 0, 0, LR_LOADMAP3DCOLORS);  
	((CStatic*)GetDlgItem(IDC_LOGO))->SetBitmap(m_hBmpLogo);
	::FreeLibrary(hModule);

	LoadProfile();
	UpdateData(false);

	InitWallTypeInfo();

	InitBmpBtn();

	UpdateBtnStatus();

	GetDlgItem(IDOK)->SetFocus();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

//-- by iknow... 2003.08.20 --// 스페이스바로 OnOK 동작 시키기위해.
BOOL CWallDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class	
	if (pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_SPACE) {
		OnOK();
		return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CWallDlg::OnOK() 
{
	UpdateData(true);
	int index = m_typeList.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) {
		AfxMessageBox(_T("벽체 유형을 선택하시기 바랍니다."), MB_ICONSTOP); 
		return;
	}
	CString tName = m_typeList.GetItemText(index, 0);
	POSITION POS = m_WallTypeList.GetHeadPosition();
	CWallTypeInfo *WTI = NULL;
	m_WTI = NULL;
	while (POS) {
		WTI = m_WallTypeList.GetNext(POS);
		if (tName.CompareNoCase(WTI->Name()) == 0) {
			m_WTI = WTI;
			break;
		}
	}
	//마지막 작업 벽체 저장
	if (m_WTI) m_selWall = m_WTI->Name();

	SaveProfile();
	
	CDialog::OnOK();
}

void CWallDlg::OnTypeNew()
{
	//////////유일한 새이름 만들기//////////////////////////
	CString tName;
	int status;
	LV_FINDINFO FI;
	FI.flags = LVFI_STRING;
	for (int index=0;;index++) {
		if (index) tName.Format(_T("새유형%d"), index); 
		else tName = _T("새유형"); 
		FI.psz = (LPCTSTR)tName; 
		status = m_typeList.FindItem(&FI, -1);
		if (status == -1) break;
	} 
	int count = m_typeList.GetItemCount();
	int iItem = m_typeList.InsertItem(count, tName);
	m_typeList.SetItemText(iItem, 1, _T("0")); 
	
	//////////////새로운 Type///////////////////////////
	CWallTypeInfo *WTI = NULL;
	WTI = new CWallTypeInfo(tName);
	WTI->Append(0.0, _T("0"), 256); 
	m_WallTypeList.AddTail(WTI);
	////////////////////////////////////////////////////

	m_typeList.SelectItem(iItem);

	SaveWallInformation();
}

void CWallDlg::OnTypeCopy() 
{
	int index = m_typeList.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) return;
	CString tName = m_typeList.GetItemText(index, 0);
	CString width = m_typeList.GetItemText(index, 1);
	int count = m_typeList.GetItemCount();
		
	//////////복사 표기 및 유일한 이름 만들기////////////////////////////////
	CString newName;
	LV_FINDINFO FI;
	FI.flags = LVFI_STRING;
	int status;
	for (int tail=0;;tail++) {
		if (tail) newName.Format(_T("복사%d-%s"), tail, tName); 
		else newName.Format(_T("복사-%s"), tName); 
		FI.psz = (LPCTSTR)newName; 
		status = m_typeList.FindItem(&FI, -1);
		if (status == -1) break;
	}
	//////////리스트에 추가//////////////////////////////////
	int iItem = m_typeList.InsertItem(count, newName);
	m_typeList.SetItemText(iItem, 1, width);
	//////////////////Type 복사//////////////////////////////////////////////
	CWallTypeInfo *WTI = NULL;
	POSITION POS = m_WallTypeList.GetHeadPosition(), bPOS;
	CWallTypeInfo *nWTI = NULL;
	CWallInfo *WI = NULL;
	while (POS) {
		bPOS = POS;
		WTI = m_WallTypeList.GetNext(POS);
		if (tName.CompareNoCase(WTI->Name()) == 0) {
			nWTI = new CWallTypeInfo(newName);
			POS = WTI->GetHeadPosition();
			while (POS) {
				WI = WTI->GetNext(POS);
				nWTI->Append(WI->distance(), WI->layer(), WI->color());
			}
			m_WallTypeList.AddTail(nWTI);
			break;
		}//end if
	}//end while
	/////////////////////////////////////////////////////////////////////////

	m_typeList.SelectItem(iItem);
	m_typeList.EditSubLabel(iItem, 0);

	SaveWallInformation();
}

void CWallDlg::OnTypeDelete() 
{
	int index = m_typeList.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) return;
	CString tName = m_typeList.GetItemText(index, 0);
	m_typeList.DeleteItem(index);
	if (--index == -1) index = 0;
	m_typeList.SelectItem(index);

	////////////////삭제///////////////////////////////////
	CWallTypeInfo *WTI = NULL;
	POSITION POS = m_WallTypeList.GetHeadPosition(), bPOS;
	while (POS) {
		bPOS = POS;
		WTI = m_WallTypeList.GetNext(POS);
		if (tName.CompareNoCase(WTI->Name()) == 0) {
			delete WTI;
			m_WallTypeList.RemoveAt(bPOS);
			break;
		}//end if
	}//end while

	SaveWallInformation();
}

void CWallDlg::OnTypeInfoCopy() 
{
	int index = m_infoList.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) return;
	int count = m_infoList.GetItemCount();
	int iItem = m_infoList.InsertItem(count, m_infoList.GetItemText(index, 0));
	m_infoList.SetItemText(iItem, 1, m_infoList.GetItemText(index, 1));
	m_infoList.SetItemText(iItem, 2, m_infoList.GetItemText(index, 2));

	UpdateTypeInformation();

	m_infoList.SelectItem(iItem);
}

void CWallDlg::OnTypeInfoDelete() 
{
	int count = m_infoList.GetItemCount();
	if (count < 2) return;
	int index = m_infoList.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) return;
	m_infoList.DeleteItem(index);
	if (--index == -1) index = 0;
	m_infoList.SelectItem(index);
	
	UpdateTypeInformation();
}

void CWallDlg::OnTypeInfoNew() 
{
	int count = m_infoList.GetItemCount();
	int index = m_infoList.InsertItem(count, _T("0")); 
	m_infoList.SetItemText(index, 1, _T("0")); 
	//m_infoList.SetItemText(index, 2, "BYLAYER");
	m_infoList.SetItemText(index, 2, _T("256")); 
	
	UpdateTypeInformation();
	
	m_infoList.SelectItem(index);
	m_infoList.EditSubLabel(index, 0);
}

void CWallDlg::InitWallTypeInfo()
{
	CWallTypeInfo *WTI = NULL;
	POSITION POS = m_WallTypeList.GetHeadPosition();
	int nItem;
	CString width;
	while (POS) {
		WTI = m_WallTypeList.GetNext(POS);
		nItem = m_typeList.InsertItem(0, WTI->Name());
		width.Format(_T("%.0lf"), WTI->Width()); 
		m_typeList.SetItem(nItem, 1, LVIF_TEXT, width, 0, 0, 0, 0);
	}
	//마지막으로 작업한 벽체 선택
	if (m_selWall.IsEmpty()) {
		if (m_typeList.GetItemCount()) m_typeList.SelectItem(0);
	} else {
		LV_FINDINFO FI;
		FI.flags = LVFI_STRING;
		FI.psz = (LPCTSTR)m_selWall; 
		nItem = m_typeList.FindItem(&FI, -1);
		if (nItem == -1) {
			if (m_typeList.GetItemCount()) m_typeList.SelectItem(0);
		} else m_typeList.SelectItem(nItem);
	}
}

void CWallDlg::DisplayWallInfo()
{
	int index = m_typeList.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) {
		m_infoList.DeleteAllItems();
		return;
	}

	CString name = m_typeList.GetItemText(index, 0);
	CWallTypeInfo *WTI = NULL;
	POSITION POS = m_WallTypeList.GetHeadPosition();
	while (POS) {
		WTI = m_WallTypeList.GetNext(POS);
		if (name.CompareNoCase(WTI->Name()) == 0) {
			//Display Wall Information
			m_infoList.DeleteAllItems();
			CWallInfo *WI = NULL;
			POS = WTI->GetHeadPosition();
			int index = 0;
			CString str;
			while (POS) {
				WI = WTI->GetNext(POS);
				str.Format(_T("%.lf"), WI->distance()); 
				m_infoList.InsertItem(index, str);
				m_infoList.SetItemText(index, 1, WI->layer());
				str.Format(_T("%d"), WI->color()); 
				//m_infoList.SetItem(index, 2, LVIF_TEXT, 
				//	acadColorTextMake(WI->color(), TRUE), 0, 0, 0, 0);
				m_infoList.SetItemText(index, 2, str);
				index ++;
			}
			break;
		}
	}
}

//-- by iknow... 2003.08.20 --//
//	OnCopyData 함수가 릴리즈 버전에서는 동작을 안하는 관계로
//	OnItemUpdate 를 추가하고 내용을 실행.
LRESULT CWallDlg::OnItemUpdate(WPARAM wParam, LPARAM lParam)
{
	switch ((int)wParam) {
	case IDC_TYPE_LIST : //Wall Type
		///////////////Change Wall Type////////////////////////////////////
		{
			T_ITEM_UPDATE* pCDS = (T_ITEM_UPDATE*)lParam;
			//COPYDATASTRUCT* pCDS = (COPYDATASTRUCT*)lParam;
			if (pCDS->dwData != 2000) 		return 0L;

			NMHDR* pNMHDR = (NMHDR *)pCDS->lpData;
			if (pNMHDR->code != LVN_ENDLABELEDIT)		return 0L;
			//변경된 데이타를 메모리 정보에 반영한다.
			LV_DISPINFO *pDI = (LV_DISPINFO *)pNMHDR;
			LV_ITEM *pItem = &pDI->item;
			int iItem = pItem->iItem;
			int iSubItem = pItem->iSubItem;

			CString* lpTemp = (CString*)(pCDS->cbData);
			CString OldData = *lpTemp;
			CString NewData = m_typeList.GetItemText(iItem, iSubItem);
			CWallTypeInfo *WTI = NULL;
			POSITION POS = m_WallTypeList.GetHeadPosition();
			while (POS) {
				WTI = m_WallTypeList.GetNext(POS);
				if (WTI)
				{
					if (OldData.CompareNoCase(WTI->Name()) == 0) {
						WTI->SetName(NewData);
						break;
					}//end if
				}
			}//end while
		}
		////////////////////////////////////////////////////////////////////
		break;
	case IDC_TYPE_INFO_LIST : //Wall Type Info
		////////////Change Wall Type Information/////////////////////////////////////////
		{
			COPYDATASTRUCT* pCDS = (COPYDATASTRUCT*)lParam;
			if (pCDS->dwData != 2000) 		return 0L;

			NMHDR* pNMHDR = (NMHDR *)pCDS->lpData;
			if (pNMHDR->code != LVN_ENDLABELEDIT)		return 0L;
			//변경된 데이타를 메모리 정보에 반영한다.
			LV_DISPINFO *pDI = (LV_DISPINFO *)pNMHDR;
			LV_ITEM *pItem = &pDI->item;
			int iItem = pItem->iItem;
			int iSubItem = pItem->iSubItem;

			CString Data = m_infoList.GetItemText(iItem, iSubItem);
			//Wall Type 획득
			int selItem = m_typeList.GetNextItem(-1, LVNI_FOCUSED);
			if (selItem == -1) break;

			CString name = m_typeList.GetItemText(selItem, 0);
			CWallTypeInfo *WTI = NULL;
			POSITION POS = m_WallTypeList.GetHeadPosition();
			while (POS) {
				WTI = m_WallTypeList.GetNext(POS);
				if (name.CompareNoCase(WTI->Name()) == 0) {
					//Display Wall Information
					CWallInfo *WI = NULL;
					POS = WTI->GetHeadPosition();
					int index = 0;
					while (POS) {
						WI = WTI->GetNext(POS);
						CString layer = m_infoList.GetItemText(iItem, 1);
						if (index == iItem) {
							switch (iSubItem) {
							case 0 : WI->setDistance(_tstof(Data.GetBuffer(0))); 
								break;
							case 1 : WI->setLayer(Data);
								break;
							case 2 : 
								//WI->setColor(RgbAcad(colorFromAcadString(layer, Data)));
								WI->setColor(_ttoi(Data.GetBuffer(0))); 
								break;
							} //end switch
							break;
						} //end if
						index ++;
					}//end while
					//Update Wall Width
					Data.Format(_T("%.0lf"), WTI->Width()); 
					m_typeList.SetItemText(selItem, 1, Data);
					break;
				}//end if
			}//end while
		}
		///////////////////////////////////////////////////////////////////////////////
		break;
	} //end switch
	SaveWallInformation();	
	return 1L;
}

//BOOL CWallDlg::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCDS) 
//{
//	BOOL bStatus = CDialog::OnCopyData(pWnd, pCDS);
//	if (pCDS->dwData != 2000) return bStatus;
//
//	NMHDR* pNMHDR = (NMHDR *)pCDS->lpData;
//	if (pNMHDR->code != LVN_ENDLABELEDIT) return bStatus;
//	//변경된 데이타를 메모리 정보에 반영한다.
//	LV_DISPINFO *pDI = (LV_DISPINFO *)pNMHDR;
//	LV_ITEM *pItem = &pDI->item;
//	int iItem = pItem->iItem;
//	int iSubItem = pItem->iSubItem;
//	
//	int nID = pWnd->GetDlgCtrlID();
//	switch (nID) {
//	case IDC_TYPE_LIST : //Wall Type
//		///////////////Change Wall Type////////////////////////////////////
//		{
//			CString OldData = (char *)pCDS->cbData;
//			CString NewData = m_typeList.GetItemText(iItem, iSubItem);
//			CWallTypeInfo *WTI = NULL;
//			POSITION POS = m_WallTypeList.GetHeadPosition();
//			while (POS) {
//				WTI = m_WallTypeList.GetNext(POS);
//				if (OldData.CompareNoCase(WTI->Name()) == 0) {
//					WTI->SetName(NewData);
//					break;
//				}//end if
//			}//end while
//		}
//		////////////////////////////////////////////////////////////////////
//		break;
//	case IDC_TYPE_INFO_LIST : //Wall Type Info
//		////////////Change Wall Type Information/////////////////////////////////////////
//		{
//			CString Data = m_infoList.GetItemText(iItem, iSubItem);
//			//Wall Type 획득
//			int selItem = m_typeList.GetNextItem(-1, LVNI_FOCUSED);
//			if (selItem == -1) break;
//
//			CString name = m_typeList.GetItemText(selItem, 0);
//			CWallTypeInfo *WTI = NULL;
//			POSITION POS = m_WallTypeList.GetHeadPosition();
//			while (POS) {
//				WTI = m_WallTypeList.GetNext(POS);
//				if (name.CompareNoCase(WTI->Name()) == 0) {
//					//Display Wall Information
//					CWallInfo *WI = NULL;
//					POS = WTI->GetHeadPosition();
//					int index = 0;
//					while (POS) {
//						WI = WTI->GetNext(POS);
//						CString layer = m_infoList.GetItemText(iItem, 1);
//						if (index == iItem) {
//							switch (iSubItem) {
//							case 0 : WI->setDistance(atof(Data.GetBuffer(0)));
//								break;
//							case 1 : WI->setLayer(Data);
//								break;
//							case 2 : 
//								//WI->setColor(RgbAcad(colorFromAcadString(layer, Data)));
//								WI->setColor(atoi(Data.GetBuffer(0)));
//								break;
//							} //end switch
//							break;
//						} //end if
//						index ++;
//					}//end while
//					//Update Wall Width
//					Data.Format("%.0lf", WTI->Width());
//					m_typeList.SetItemText(selItem, 1, Data);
//					break;
//				}//end if
//			}//end while
//		}
//		///////////////////////////////////////////////////////////////////////////////
//		break;
//	} //end switch
//	SaveWallInformation();
//	
//	return bStatus;
//}


void CWallDlg::InitBmpBtn()
{
	int nID[10] = {
		IDC_TYPE_NEW, IDC_TYPE_DELETE, IDC_TYPE_COPY,
		IDC_TYPE_INFO_NEW, IDC_TYPE_INFO_DELETE, IDC_TYPE_INFO_COPY,
		IDC_TYPE_INFO_HOME, IDC_TYPE_INFO_UP, IDC_TYPE_INFO_DOWN, IDC_TYPE_INFO_END
	};
	int rID[10] = {
		IDB_INSERT, IDB_DELETE, IDB_COPY,
		IDB_INSERT, IDB_DELETE, IDB_COPY,
		IDB_HOME, IDB_UP, IDB_DOWN, IDB_END
	};
	TCHAR nTip[10][50] = 
	{
		_T("유형 추가"), _T("유형 삭제"), _T("유형 복사해서 추가"),
		_T("선 추가"), _T("선 삭제"), _T("선 복사해서 추가"),
		_T("처음으로 이동"), _T("한칸 위로 이동"), _T("한칸 아래로 이동"), _T("끝으로 이동")
	};
	for (int i=0; i<10; i++) 
	{
		m_bmp[i].SetInfo(nID[i], this, rID[i], false);
		m_bmp[i].SetToolTip(nTip[i]);
	}
}

void CWallDlg::UpdateTypeInformation()
{
	//Wall Type 획득
	int selItem = m_typeList.GetNextItem(-1, LVNI_FOCUSED);
	if (selItem == -1) return;

	CString name = m_typeList.GetItemText(selItem, 0);
	CWallTypeInfo *WTI = NULL;
	POSITION POS = m_WallTypeList.GetHeadPosition();
	while (POS) {
		WTI = m_WallTypeList.GetNext(POS);
		if (name.CompareNoCase(WTI->Name()) == 0) {
			WTI->RemoveAll(); //Remove All Wall Information
			int count = m_infoList.GetItemCount();
			CString Dist, Layer, Color;
			for (int i=0; i<count; i++) {
				Dist = m_infoList.GetItemText(i, 0);
				Layer = m_infoList.GetItemText(i, 1);
				Color = m_infoList.GetItemText(i, 2);
				WTI->Append(_tstof(Dist.GetBuffer(0)), Layer,  
				_ttoi(Color.GetBuffer(0))); 
			}
			//Update Wall Width
			Dist.Format(_T("%.0lf"), WTI->Width()); 
			m_typeList.SetItemText(selItem, 1, Dist);
			break;
		}//end if
	}
	SaveWallInformation();
}

//ListCtrl 상의 변화가 발생하면 다음 코드가 불리워 진다.
void CWallDlg::OnItemchangedTypeList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	//NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	DisplayWallInfo();	
	*pResult = 0;
}

void CWallDlg::OnSelchangeDrawAlign() 
{
	UpdateBtnStatus();	
}

void CWallDlg::UpdateBtnStatus()
{
	UpdateData(true);
	GetDlgItem(IDC_DOWN_FIN)->EnableWindow(m_bFin);
	GetDlgItem(IDC_UP_FIN)->EnableWindow(m_bFin);

	if (m_alignment == 3) GetDlgItem(IDC_POS)->EnableWindow(TRUE);
	else GetDlgItem(IDC_POS)->EnableWindow(FALSE);
}

void CWallDlg::OnFincheck() 
{
	UpdateBtnStatus();	
}


///////////////////외부 참조 함수///////////////////////////////////////////////
CWallTypeInfo *CWallDlg::GetWallInfo()
{
	return m_WTI;
}

BOOL CWallDlg::IsFin()
{
	return m_bFin;
}

int CWallDlg::Alignment()
{
	return m_alignment;
}

double CWallDlg::UserPos()
{
	return m_userpos;
}

double CWallDlg::UpFin()
{
	return m_upfin;
}

double CWallDlg::DownFin()
{
	return m_downfin;
}
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////SAVE DIALOG Information & WALL Information///////////////////
void CWallDlg::SaveProfile()
{
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile += "Info\\WALL.info";
	CString inifile = acpxDataLocation(8) + _T("\\WALL.info"); // modified bu lado 

	TCHAR section[50] = _T("WALL DIALOG"); 
	_SavePro(section, _T("ISFIN"),  m_bFin, inifile); 
	_SavePro(section, _T("UPFIN"), m_upfin, inifile); 
	_SavePro(section, _T("DOWNFIN"), m_downfin, inifile); 
	_SavePro(section, _T("USERPOS"), m_userpos, inifile); 
	_SavePro(section, _T("ALIGNMENT"), m_alignment, inifile); 
	_SavePro(section, _T("SELWALL"), m_selWall, inifile); 

	SaveWallInformation();
}

void CWallDlg::LoadProfile()
{
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile += "Info\\WALL.info";
	CString inifile = acpxDataLocation(8) + _T("\\WALL.info"); // modified bu lado     

	TCHAR section[50] = _T("WALL DIALOG"); 
	_LoadPro(section, _T("ISFIN"), m_bFin, m_bFin, inifile); 
	_LoadPro(section, _T("UPFIN"), m_upfin, m_upfin, inifile); 
	_LoadPro(section, _T("DOWNFIN"), m_downfin, m_downfin, inifile); 
	_LoadPro(section, _T("USERPOS"), m_userpos, m_userpos, inifile); 
	_LoadPro(section, _T("ALIGNMENT"), m_alignment, m_alignment, inifile); 
	_LoadPro(section, _T("SELWALL"), m_selWall, m_selWall, inifile); 

	LoadWallInformation();
}

void CWallDlg::SaveWallInformation()
{
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile += "Info\\WALL.info";
	CString inifile = acpxDataLocation(8) + _T("\\WALL.info"); // modified bu lado 

	TCHAR section[50] = _T("WALL TYPE"), subsection[50]; 
	TCHAR title[50], data[256];
	_SavePro(section, _T("COUNT"), (int)m_WallTypeList.GetCount(), inifile); // 2007.1 x64 Migration //벽체 유형 수 저장  /
	POSITION tPOS = m_WallTypeList.GetHeadPosition();
	CWallTypeInfo *WTI=NULL;
	CWallInfo *WI=NULL;
	for (int i=0; tPOS; i++)
	{
		//벽체 유형 저장
		_stprintf(title, _T("TYPE%d"), i);
		WTI = m_WallTypeList.GetNext(tPOS);
		_SavePro(section, title, WTI->Name(), inifile);
		//해당 벽체 정보 저장
		_stprintf(subsection, _T("%s"), WTI->Name());  
		_SavePro(subsection, _T("COUNT"), (int)WTI->Count(), inifile); // 2007.1 x64 Migration //벽체 선 수 저장  
		POSITION iPOS = WTI->GetHeadPosition();
		for (int j=0; iPOS; j++) 
		{
			_stprintf(title, _T("LINE%d"), j);
			WI = WTI->GetNext(iPOS);
			_stprintf(data, _T("%lf,%s,%d"), WI->distance(), WI->layer(), WI->color());  
			_SavePro(subsection, title, data, inifile);
		}
	}
}

BOOL DataParsing(TCHAR data[], double& D, CString& L, int& C); 

void CWallDlg::LoadWallInformation()
{
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile += "Info\\WALL.info";
	CString inifile = acpxDataLocation(8) + _T("\\WALL.info"); // modified bu lado 

	TCHAR section[50] = _T("WALL TYPE"), subsection[50]; 
	TCHAR title[50], data[256]; 
	int count, lcount;
	_LoadPro(section, _T("COUNT"), count, 0, inifile); 
	CWallTypeInfo *WTI=NULL;
	CWallInfo *WI=NULL;
	for (int i=0; i<count; i++) {
		//벽체 유형 읽기
		_stprintf(title, _T("TYPE%d"), i); 
		_LoadPro(section, title, data, _T(""), inifile); 
		if (data == _T("")) continue; 
		WTI = new CWallTypeInfo(data);
		m_WallTypeList.AddTail(WTI);
		_stprintf(subsection, _T("%s"), data); 
		_LoadPro(subsection, _T("COUNT"), lcount, 0, inifile); 
		//해당 벽체 정보 읽기
		for (int j=0; j<lcount; j++) {
			_stprintf(title, _T("LINE%d"), j); 
			_LoadPro(subsection, title, data, _T(""), inifile); 
			if (data == _T("")) continue; 
			double D;
			CString L;
			int C;
			if (DataParsing(data, D, L, C))
				WTI->Append(D, L, C);
		}
	}
}

BOOL DataParsing(TCHAR data[], double& D, CString& L, int& C) 
{
	TCHAR sep[] = _T(", "); 
	TCHAR *token=NULL;  
	token = _tcstok(data, sep);  

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; token != NULL; i++) {
		switch (i) {
		case 0 : //distance
			D = _tstof(token); 
			break;
		case 1 : //layer
			L =  token;  // x64...
			break;
		case 2 : //color
			C = _ttoi(token); 
			break;
		default : return FALSE;
		}
		token = _tcstok(NULL, sep); 
	}
	if (i==3) return TRUE;
	return FALSE;
}
///////////////////////////End SAVE DIALOG Information & WALL Information///////////////////

//////////////////////////////Wall Type Information Item Move////////////////////////
void CWallDlg::OnTypeInfoUp() 
{
	int sel = m_infoList.GetNextItem(-1, LVNI_FOCUSED);
	if (sel == 0 || sel < 0) return;

	m_infoList.SetRedraw(FALSE);

	CString D, L, C;
	
	D = m_infoList.GetItemText(sel, 0);
	L = m_infoList.GetItemText(sel, 1);
	C = m_infoList.GetItemText(sel, 2);
	m_infoList.DeleteItem(sel);
	sel--;
	m_infoList.InsertItem(sel, D);
	m_infoList.SetItemText(sel, 1, L);
	m_infoList.SetItemText(sel, 2, C);
	m_infoList.SelectItem(sel);
	m_infoList.SetRedraw(TRUE);

	UpdateTypeInformation();
}

void CWallDlg::OnTypeInfoDown() 
{
	int sel = m_infoList.GetNextItem(-1, LVNI_FOCUSED);
	if (sel == (m_infoList.GetItemCount()-1) || sel < 0) return;

	m_infoList.SetRedraw(FALSE);

	CString D, L, C;
	
	D = m_infoList.GetItemText(sel, 0);
	L = m_infoList.GetItemText(sel, 1);
	C = m_infoList.GetItemText(sel, 2);
	m_infoList.DeleteItem(sel);
	sel++;
	m_infoList.InsertItem(sel, D);
	m_infoList.SetItemText(sel, 1, L);
	m_infoList.SetItemText(sel, 2, C);
	m_infoList.SelectItem(sel);
	m_infoList.SetRedraw(TRUE);

	UpdateTypeInformation();
}

void CWallDlg::OnTypeInfoHome() 
{
	int sel = m_infoList.GetNextItem(-1, LVNI_FOCUSED);
	if (sel == 0 || sel < 0) return;

	m_infoList.SetRedraw(FALSE);

	CString D, L, C;
	
	D = m_infoList.GetItemText(sel, 0);
	L = m_infoList.GetItemText(sel, 1);
	C = m_infoList.GetItemText(sel, 2);
	m_infoList.DeleteItem(sel);
	m_infoList.InsertItem(0, D);
	m_infoList.SetItemText(0, 1, L);
	m_infoList.SetItemText(0, 2, C);
	m_infoList.SelectItem(0);
	m_infoList.SetRedraw(TRUE);

	UpdateTypeInformation();
}

void CWallDlg::OnTypeInfoEnd() 
{
	int sel = m_infoList.GetNextItem(-1, LVNI_FOCUSED);
	if (sel == (m_infoList.GetItemCount()-1) || sel < 0) return;

	m_infoList.SetRedraw(FALSE);

	CString D, L, C;
	
	D = m_infoList.GetItemText(sel, 0);
	L = m_infoList.GetItemText(sel, 1);
	C = m_infoList.GetItemText(sel, 2);
	m_infoList.DeleteItem(sel);
	sel = m_infoList.GetItemCount();
	m_infoList.InsertItem(sel, D);
	m_infoList.SetItemText(sel, 1, L);
	m_infoList.SetItemText(sel, 2, C);
	m_infoList.SelectItem(sel);
	m_infoList.SetRedraw(TRUE);

	UpdateTypeInformation();
}
//////////////////////////////End Wall Type Information Item Move////////////////////////

