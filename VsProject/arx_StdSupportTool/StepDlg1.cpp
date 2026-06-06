// StepDlg1.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "StepDlg1.h"
#include "AcadColor.h"

#include "DNChangeDlg.h"
// StepDlg1 대화 상자입니다.

IMPLEMENT_DYNAMIC(StepDlg1, CDialog)

StepDlg1::StepDlg1(CWnd* pParent /*=NULL*/)
	: CDialog(StepDlg1::IDD, pParent)
	, m_FileOpt(0)
	, m_OrgPath(_T(""))
	, m_NewPath(_T(""))
{
	m_pParent = pParent;

	m_PlusCode = _T("_NEW");
}

StepDlg1::~StepDlg1()
{
	
}

void StepDlg1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_STLAY, m_SListCtrl);
	DDX_Control(pDX, IDC_LIST_APLAY, m_AListCtrl);
	DDX_Control(pDX, IDC_LIST_DWG, m_DwgListCtrl);
	DDX_Radio(pDX, IDC_OPT1, m_FileOpt);
	DDX_Text(pDX, IDC_EDIT_ORG, m_OrgPath);
	DDX_Text(pDX, IDC_EDIT_NEW, m_NewPath);
	DDX_Control(pDX, IDC_BTN_BASKET, m_BtnBasket);
	DDX_Control(pDX, IDC_BTN_ORG, m_BtnOrg);
	DDX_Control(pDX, IDC_BTN_NEW, m_BtnNew);
}

BEGIN_MESSAGE_MAP(StepDlg1, CDialog)
	
	ON_CBN_SELCHANGE(IDC_CB_MID, StepDlg1::OnCbnSelchangeCbMid)
	ON_NOTIFY(LVN_BEGINDRAG, IDC_LIST_STLAY, StepDlg1::OnLvnBegindragListStlay)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_BTN_ORG, StepDlg1::OnBnClickedBtnOrg)
	ON_BN_CLICKED(IDC_BTN_NEW, StepDlg1::OnBnClickedBtnNew)
	ON_BN_CLICKED(IDC_BTN_MOVE, StepDlg1::OnBnClickedBtnMove)
	ON_BN_CLICKED(IDC_OPT1, StepDlg1::OnBnClickedOpt1)
	ON_BN_CLICKED(IDC_OPT2, StepDlg1::OnBnClickedOpt2)
	ON_BN_CLICKED(IDC_BTN_DEL, StepDlg1::OnBnClickedBtnDel)
	ON_BN_CLICKED(IDC_BTN_ALLDEL, StepDlg1::OnBnClickedBtnAlldel)
	ON_NOTIFY(LVN_BEGINDRAG, IDC_LIST_APLAY, StepDlg1::OnLvnBegindragListAplay)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_DWG, StepDlg1::OnNMDblclkListDwg)
	ON_BN_CLICKED(IDC_OPT3, StepDlg1::OnBnClickedOpt3)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_CBN_SELCHANGE(IDC_CB_BIG, OnCbnSelchangeCbBig)
END_MESSAGE_MAP()


// StepDlg1 메시지 처리기입니다.

BOOL StepDlg1::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnBasket.SetBitmapMode(IDB_BITMAP_TRACE, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnOrg.SetBitmapMode(IDB_BITMAP_OPEN, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnNew.SetBitmapMode(IDB_BITMAP_OPEN, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnBasket.SetFlat(true);
	m_BtnOrg.SetFlat(true);
	m_BtnNew.SetFlat(true);
	
	rg_SetDlgData(this, IDC_PLUS_CODE, m_PlusCode);

	initData();

	SetChangeOption(m_FileOpt);

	m_bDragging = false;
	m_nDragIndex = -1;
	m_nDropIndex = -1;
	m_pDragImage = NULL;

	return TRUE;  // return TRUE unless you set the focus to a control
}

void StepDlg1::initData()
{
	int index=0;
	CString sTempGroup1 = _T(""), sTempGroup2 = _T("");
	
	POSITION pos = m_pStdLayList.GetHeadPosition();
	STDLAY* pFirstLay = m_pStdLayList.GetAt(pos);
	if(!pFirstLay)
		return;

	sTempGroup1 = pFirstLay->sGroup1;
	rg_SetCombo(this, IDC_CB_BIG, pFirstLay->sGroup1);
	sTempGroup2 = pFirstLay->sGroup2;
	rg_SetCombo(this, IDC_CB_MID, pFirstLay->sGroup2);
	while(pos){
		STDLAY* pLay = m_pStdLayList.GetNext(pos);	
		if(pLay && sTempGroup1 != pLay->sGroup1){
			rg_SetCombo(this, IDC_CB_BIG, pLay->sGroup1);
			sTempGroup1 = pLay->sGroup1;
		}
		if(pLay && sTempGroup2 != pLay->sGroup2){
			rg_SetCombo(this, IDC_CB_MID, pLay->sGroup2);
			sTempGroup2 = pLay->sGroup2;
		}
	}


	rg_GetCombo(this, IDC_CB_BIG, sTempGroup1);
	rg_GetCombo(this, IDC_CB_MID, sTempGroup2);

	SetSTListData(sTempGroup1, sTempGroup2, true);
	SetDWGListData(true);
	SetALListData(true);
}

void StepDlg1::SetChangeOption(int iOpt)
{	
	if(iOpt == 0)
	{
		rg_SetDlgData(this, IDC_STATIC_ORG, _T("원본 도면 :"));
		rg_SetDlgData(this, IDC_STATIC_NEW, _T("생성 도면 :"));
		((CEdit*)GetDlgItem(IDC_EDIT_ORG))->SetReadOnly(true);
		((CEdit*)GetDlgItem(IDC_EDIT_NEW))->SetReadOnly(false);

		rg_GetDlgData(this, IDC_PLUS_CODE, m_PlusCode);

		rg_SetDlgData(this, IDC_EDIT_ORG, rg_getCurDwgFile());
		CString sNewFile = rg_getFilePath(rg_getCurDwgFile(), _T('.'));
		sNewFile += m_PlusCode + _T(".dwg");

		rg_SetDlgData(this, IDC_EDIT_NEW, sNewFile);

		GetDlgItem(IDC_BTN_ORG)->EnableWindow(false);
		GetDlgItem(IDC_LIST_DWG)->EnableWindow(true);
		m_DwgListCtrl.DeleteAllItems();
				
	}
	else if(iOpt == 1)
	{
		rg_SetDlgData(this, IDC_STATIC_ORG, _T("원본 도면 :"));
		rg_SetDlgData(this, IDC_STATIC_NEW, _T("생성 도면 :"));	
		((CEdit*)GetDlgItem(IDC_EDIT_ORG))->SetReadOnly(false);
		((CEdit*)GetDlgItem(IDC_EDIT_NEW))->SetReadOnly(false);

		rg_SetDlgData(this, IDC_EDIT_ORG, _T(""));
		rg_SetDlgData(this, IDC_EDIT_NEW, _T(""));

		GetDlgItem(IDC_BTN_ORG)->EnableWindow(true);
		GetDlgItem(IDC_LIST_DWG)->EnableWindow(true);
		m_DwgListCtrl.DeleteAllItems();
	}
	else
	{
		rg_SetDlgData(this, IDC_STATIC_ORG, _T("원본 경로 :"));
		rg_SetDlgData(this, IDC_STATIC_NEW, _T("생성 경로 :"));
		((CEdit*)GetDlgItem(IDC_EDIT_ORG))->SetReadOnly(true);
		((CEdit*)GetDlgItem(IDC_EDIT_NEW))->SetReadOnly(true);

		rg_SetDlgData(this, IDC_EDIT_ORG, _T(""));
		rg_SetDlgData(this, IDC_EDIT_NEW, _T(""));

		GetDlgItem(IDC_BTN_ORG)->EnableWindow(true);
		GetDlgItem(IDC_LIST_DWG)->EnableWindow(true);
	}
}

void StepDlg1::OnCbnSelchangeCbBig()
{
	CString sTempGroup1 = _T(""), sTempGroup2 = _T("");
	rg_GetCombo(this, IDC_CB_BIG, sTempGroup1);
	
	rg_DeleteAllCombo(this, IDC_CB_MID);;

	POSITION pos = m_pStdLayList.GetHeadPosition();
	STDLAY* pFirstLay = m_pStdLayList.GetAt(pos);
	if(!pFirstLay)
		return;

	sTempGroup2 = pFirstLay->sGroup2;
	rg_SetCombo(this, IDC_CB_MID, pFirstLay->sGroup2);
	while(pos){
		STDLAY* pLay = m_pStdLayList.GetNext(pos);	
		if(pLay && sTempGroup1 == pLay->sGroup1 && sTempGroup2 != pLay->sGroup2){
			rg_SetCombo(this, IDC_CB_MID, pLay->sGroup2);
			sTempGroup2 = pLay->sGroup2;
		}
	}

	OnCbnSelchangeCbMid();
}

void StepDlg1::OnCbnSelchangeCbMid()
{
	CString sTempGroup1 = _T(""), sTempGroup2 = _T("");
	rg_GetCombo(this, IDC_CB_BIG, sTempGroup1);
	rg_GetCombo(this, IDC_CB_MID, sTempGroup2);
	
	SetSTListData(sTempGroup1, sTempGroup2);
}

void StepDlg1::SetDWGListData(BOOL binit)
{
	CRect rect;
	m_DwgListCtrl.GetClientRect(&rect);
	
	int nColWid[] = {(int)((rect.Width() - 16)*0.5), (int)((rect.Width() - 16)*0.5)};
	if(binit)
	{
		m_DwgListCtrl.InsertColumn(0, _T("원본 도면"), LVCFMT_LEFT, nColWid[0]);
		m_DwgListCtrl.InsertColumn(1, _T("새로운 도면"), LVCFMT_LEFT, nColWid[1]);
		m_DwgListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_DwgListCtrl.SetSortable(FALSE);
	}
	else
	{
		m_DwgListCtrl.DeleteAllItems();
	}
}
	
void StepDlg1::SetALListData(BOOL binit)
{
	CRect rect;
	m_AListCtrl.GetClientRect(&rect);

	int nColWid[] = {(int)((rect.Width() - 16)*0.4), (int)((rect.Width() - 16)*0.15), (int)((rect.Width() - 16)*0.45)};
	if(binit)
	{
		m_AListCtrl.InsertColumn(0, _T("레이어"), LVCFMT_LEFT, nColWid[0]);
		m_AListCtrl.InsertColumn(1, _T("색상"), LVCFMT_CENTER, nColWid[1]);
		m_AListCtrl.InsertColumn(2, _T("내용"), LVCFMT_LEFT, nColWid[2]);
		m_AListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_AListCtrl.SetSortable(FALSE);
	}
	else
	{
		m_AListCtrl.DeleteAllItems();
	}
}

void StepDlg1::SetSTListData(CString sGroup1, CString sGroup2, BOOL binit)
{
	try{
		CRect rect;
		m_SListCtrl.GetClientRect(&rect);

		int nColWid[] = {(int)((rect.Width() - 16)*0.15), (int)((rect.Width() - 16)*0.3), (int)((rect.Width() - 16)*0.1), (int)((rect.Width() - 16)*0.45)}; 
		if(binit)
		{		
			m_SListCtrl.InsertColumn(0, _T("분류"), LVCFMT_LEFT, nColWid[0]);
			m_SListCtrl.InsertColumn(1, _T("레이어"), LVCFMT_LEFT, nColWid[1]);
			m_SListCtrl.InsertColumn(2, _T("색상"), LVCFMT_CENTER, nColWid[2]);
			m_SListCtrl.InsertColumn(3, _T("내용"), LVCFMT_LEFT, nColWid[3]);
			m_SListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
			m_SListCtrl.SetSortable(FALSE);
		}
		else
		{
			m_SListCtrl.DeleteAllItems();
		}
		
		int index = 0;
		CString sTempGroup3 = _T("");
		POSITION pos = m_pStdLayList.GetHeadPosition();
		while(pos){
			STDLAY* pLay = m_pStdLayList.GetNext(pos);			
			if(pLay && sGroup1 == pLay->sGroup1 && sGroup2 == pLay->sGroup2){
				m_SListCtrl.InsertItem(index, _T(""));
				if(sTempGroup3 != pLay->sGroup3)
				{
					m_SListCtrl.SetItemText(index, 0, pLay->sGroup3);
					sTempGroup3 = pLay->sGroup3;
				}
				else
				{
					m_SListCtrl.SetItemText(index, 0, _T(""));
				}
				
				COLORREF rgb = AcadRgb(rg_atoi(pLay->sColor));
				m_SListCtrl.SetItemText(index, 1, pLay->sLayer);
				m_SListCtrl.SetItemText(index, 2, pLay->sColor);
				m_SListCtrl.SetItemBkColor(index, 2, rgb, false);
				m_SListCtrl.SetItemTextColor(index, 2, CompleRgb(rgb), false);
				m_SListCtrl.SetItemText(index, 3, pLay->sDoc);
				index++;
			}
		}	
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg1 SetSTListData error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
}

void StepDlg1::DropItemOnListFromList(CListCtrl* pDragList, CListCtrl* pDropList)
{
	try{
		pDropList->SetItemState (m_nDropIndex, 0, LVIS_DROPHILITED);

		//Set up the LV_ITEM for retrieving item from pDragList and adding the new item to the pDropList
		TCHAR szLabel[256] = {0};
		LVITEM lviT;
		LVITEM* plvitem;

		ZeroMemory(&lviT, sizeof (LVITEM)); //allocate and clear memory space for LV_ITEM
		lviT.iItem		= m_nDragIndex;
		lviT.mask		= LVIF_TEXT;
		lviT.pszText	= szLabel;
		lviT.cchTextMax	= 255;

		lvItem* pItem;
		lvItem lvi;
		lvi.plvi = &lviT;
		lvi.plvi->iItem = m_nDragIndex;
		lvi.plvi->mask = LVIF_TEXT;
		lvi.plvi->pszText = szLabel;
		lvi.plvi->cchTextMax = 255;

		if(pDragList->GetSelectedCount() == 1)
		{
			// Get item that was dragged
			pDragList->GetItem (lvi.plvi);
			lvi.sCol2 = pDragList->GetItemText(lvi.plvi->iItem, 1);
			lvi.sCol2 += _T(';');
			lvi.sCol2 += pDragList->GetItemText(lvi.plvi->iItem, 2);
			lvi.sCol2 += _T(';');
			lvi.sCol2 += pDragList->GetItemText(lvi.plvi->iItem, 3);

			RgStringArray slist;
			rg_strsplit(lvi.sCol2, slist, _T(';'), false);
			if(slist.Length() == 3){
				for(int in=0; in<pDropList->GetItemCount(); in++)
				{
					CString sLay = pDropList->GetItemText(in, 0);
					if(sLay == slist[0])
						return;
				}
				lvi.plvi->iItem = (m_nDropIndex == -1) ? pDropList->GetItemCount () : m_nDropIndex;
				((CReportCtrl*)pDropList)->InsertItem (lvi.plvi);
				
				COLORREF rgb = AcadRgb(rg_atoi(slist[1]));
				((CReportCtrl*)pDropList)->SetItemText(lvi.plvi->iItem, 0, slist[0].GetBuffer(slist[0].GetLength()-1));
				((CReportCtrl*)pDropList)->SetItemText(lvi.plvi->iItem, 1, slist[1].GetBuffer(slist[0].GetLength()-1));
				((CReportCtrl*)pDropList)->SetItemBkColor(lvi.plvi->iItem, 1, rgb, false);
				((CReportCtrl*)pDropList)->SetItemTextColor(lvi.plvi->iItem, 1, CompleRgb(rgb), false);
				((CReportCtrl*)pDropList)->SetItemText(lvi.plvi->iItem, 2, slist[2].GetBuffer(slist[0].GetLength()-1));

			}

			// Select the new item we just inserted
			pDropList->SetItemState (lvi.plvi->iItem, LVIS_SELECTED, LVIS_SELECTED);
		}
		else //more than 1 item is being dropped
		{
			//We have to parse through all of the selected items from the DragList
			//1) Retrieve the info for the items and store them in memory
			//2) If we are reordering, delete the items from the list
			//3) Insert the items into the list (either same list or different list)

			CList<lvItem*, lvItem*> listItems;
			POSITION listPos;
				
			//Retrieve the selected items
			POSITION pos = pDragList->GetFirstSelectedItemPosition(); //iterator for the CListCtrl
			while(pos) //so long as we have a valid POSITION, we keep iterating
			{
				plvitem = new LVITEM;
				ZeroMemory(plvitem, sizeof(LVITEM));
				pItem = new lvItem;
				//ZeroMemory(pItem, sizeof(lvItem)); //If you use ZeroMemory on the lvItem struct, it creates an error when you try to set sCol2
				pItem->plvi = plvitem;
				pItem->plvi->iItem = m_nDragIndex;
				pItem->plvi->mask = LVIF_TEXT;
				pItem->plvi->pszText = new TCHAR[256]; //since this is a pointer to the string, we need a new pointer to a new string on the heap
				pItem->plvi->cchTextMax = 255;

				m_nDragIndex = pDragList->GetNextSelectedItem(pos);

				//Get the item
				pItem->plvi->iItem = m_nDragIndex; //set the index in the drag list to the selected item
				pDragList->GetItem(pItem->plvi); //retrieve the information
				pItem->sCol2 = pDragList->GetItemText(pItem->plvi->iItem, 1);
				pItem->sCol2 += _T(';');
				pItem->sCol2 += pDragList->GetItemText(pItem->plvi->iItem, 2);
				pItem->sCol2 += _T(';');
				pItem->sCol2 += pDragList->GetItemText(pItem->plvi->iItem, 3);

				//Save the pointer to the new item in our CList
				listItems.AddTail(pItem);
			} //EO while(pos) -- at this point we have deleted the moving items and stored them in memory

			//Iterate through the items stored in memory and add them back into the CListCtrl at the drop index
			listPos = listItems.GetHeadPosition();
			while(listPos)
			{
				pItem = listItems.GetNext(listPos);
				
				RgStringArray slist;
				rg_strsplit(pItem->sCol2, slist, _T(';'), TRUE);
				if(slist.Length() == 3){
					BOOL bChk = true;
					for(int in=0; in<pDropList->GetItemCount(); in++)
					{
						CString sLay = pDropList->GetItemText(in, 0);
						if(sLay == slist[0]){
							bChk = FALSE; break;
						}
					}

					if(bChk==TRUE)
					{
						m_nDropIndex = (m_nDropIndex == -1) ? pDropList->GetItemCount() : m_nDropIndex;
						pItem->plvi->iItem = m_nDropIndex;
						((CReportCtrl*)pDropList)->InsertItem(pItem->plvi); //add the item
				
						COLORREF rgb = AcadRgb(rg_atoi(slist[1]));
						((CReportCtrl*)pDropList)->SetItemText(pItem->plvi->iItem, 0, slist[0].GetBuffer(slist[0].GetLength()-1));
						((CReportCtrl*)pDropList)->SetItemText(pItem->plvi->iItem, 1, slist[1].GetBuffer(slist[0].GetLength()-1));
						((CReportCtrl*)pDropList)->SetItemBkColor(pItem->plvi->iItem, 1, rgb, false);
						((CReportCtrl*)pDropList)->SetItemTextColor(pItem->plvi->iItem, 1, CompleRgb(rgb), false);
						((CReportCtrl*)pDropList)->SetItemText(pItem->plvi->iItem, 2, slist[2].GetBuffer(slist[0].GetLength()-1));

					}
				}
				
				((CReportCtrl*)pDropList)->SetItemState(pItem->plvi->iItem, LVIS_SELECTED, LVIS_SELECTED); //highlight/select the item we just added

				m_nDropIndex++; //increment the index we are dropping at to keep the dropped items in the same order they were in in the Drag List
			} //EO while(listPos)

			listPos = listItems.GetHeadPosition();
			while(listPos)
			{
				pItem = listItems.GetNext(listPos);
				if(pItem && pItem->plvi && pItem->plvi->pszText){
					delete pItem->plvi->pszText;
					delete pItem->plvi;
					delete pItem;
				}
			}
			listItems.RemoveAll();
		}
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg1 DropItemOnListFromList error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
}

void StepDlg1::DeleteSelectedList(CListCtrl* pDragList)
{
	CDWordArray anDragIndexes;
    POSITION pos = pDragList->GetFirstSelectedItemPosition();
    while (pos)
    {
        anDragIndexes.Add(pDragList->GetNextSelectedItem(pos));
    }

    int nSize = anDragIndexes.GetSize();    
    while( nSize-- )
        pDragList->DeleteItem( anDragIndexes[nSize] );

    anDragIndexes.RemoveAll();
}


void StepDlg1::OnLvnBegindragListStlay(NMHDR *pNMHDR, LRESULT *pResult)
{
	try{
		LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
		
		////  This will be used later for retrieving the info dragged
		m_nDragIndex = pNMLV->iItem;

		//// Create a drag image
		POINT pt;
		int nOffset = -10; //offset in pixels for drag image (positive is up and to the left; neg is down and to the right)
		if(m_SListCtrl.GetSelectedCount() > 1){ //more than one item is selected
			pt.x = nOffset;
			pt.y = nOffset;
		}

		m_pDragImage = m_SListCtrl.CreateDragImage(m_nDragIndex, &pt);
		ASSERT(m_pDragImage); //make sure it was created
		//We will call delete later (in LButtonUp) to clean this up

		CBitmap bitmap;
		if(m_SListCtrl.GetSelectedCount() > 1) //more than 1 item in list is selected
			//bitmap.LoadBitmap(IDB_BITMAP_MULTI);
			bitmap.LoadBitmap(IDB_BITMAP_MULTI_BOXES);
		else
			bitmap.LoadBitmap(IDB_BITMAP_BOX);
		m_pDragImage->Replace(0, &bitmap, &bitmap);

		//// Change the cursor to the drag image
		////	(still must perform DragMove() in OnMouseMove() to show it moving)
		m_pDragImage->BeginDrag(0, CPoint(nOffset, nOffset - 4));
		m_pDragImage->DragEnter(GetDesktopWindow(), pNMLV->ptAction);
		
		//// Set dragging flag and others
		m_bDragging = TRUE;	//we are in a drag and drop operation
		m_nDropIndex = -1;	//we don't have a drop index yet
		m_pDragList = &m_SListCtrl; //make note of which list we are dragging from
		m_pDropWnd = &m_SListCtrl;	//at present the drag list is the drop list

		//// Capture all mouse messages
		SetCapture ();
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg1 OnLvnBegindragListStlay error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
}

void StepDlg1::OnLvnBegindragListAplay(NMHDR *pNMHDR, LRESULT *pResult)
{
	try{
		LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
		
		////  This will be used later for retrieving the info dragged
		m_nDragIndex = pNMLV->iItem;

		//// Create a drag image
		POINT pt;
		int nOffset = -10; //offset in pixels for drag image (positive is up and to the left; neg is down and to the right)
		if(m_AListCtrl.GetSelectedCount() > 1){ //more than one item is selected
			pt.x = nOffset;
			pt.y = nOffset;
		}

		m_pDragImage = m_AListCtrl.CreateDragImage(m_nDragIndex, &pt);
		ASSERT(m_pDragImage); //make sure it was created
		//We will call delete later (in LButtonUp) to clean this up

		CBitmap bitmap;
		if(m_AListCtrl.GetSelectedCount() > 1) //more than 1 item in list is selected
			//bitmap.LoadBitmap(IDB_BITMAP_MULTI);
			bitmap.LoadBitmap(IDB_BITMAP_MULTI_BOXES);
		else
			bitmap.LoadBitmap(IDB_BITMAP_BOX);
		m_pDragImage->Replace(0, &bitmap, &bitmap);

		//// Change the cursor to the drag image
		////	(still must perform DragMove() in OnMouseMove() to show it moving)
		m_pDragImage->BeginDrag(0, CPoint(nOffset, nOffset - 4));
		m_pDragImage->DragEnter(GetDesktopWindow(), pNMLV->ptAction);
		
		//// Set dragging flag and others
		m_bDragging = TRUE;	//we are in a drag and drop operation
		m_nDropIndex = -1;	//we don't have a drop index yet
		m_pDragList = &m_AListCtrl; //make note of which list we are dragging from
		m_pDropWnd = &m_AListCtrl;	//at present the drag list is the drop list

		//// Capture all mouse messages
		SetCapture ();
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg1 OnLvnBegindragListAplay error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
}

void StepDlg1::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_bDragging)
	{
		//// Move the drag image
		CPoint pt(point);	//get our current mouse coordinates
		ClientToScreen(&pt); //convert to screen coordinates
		m_pDragImage->DragMove(pt); //move the drag image to those coordinates
		// Unlock window updates (this allows the dragging image to be shown smoothly)
		m_pDragImage->DragShowNolock(false);

		//// Get the CWnd pointer of the window that is under the mouse cursor
		CWnd* pDropWnd = WindowFromPoint (pt);
		ASSERT(pDropWnd); //make sure we have a window

		//// If we drag outside current window we need to adjust the highlights displayed
		if (pDropWnd != m_pDropWnd)
		{
			if (m_nDropIndex != -1) //If we drag over the CListCtrl header, turn off the hover highlight
			{
				TRACE("m_nDropIndex is -1\n");
				CListCtrl* pList = (CListCtrl*)m_pDropWnd;
				VERIFY (pList->SetItemState (m_nDropIndex, 0, LVIS_DROPHILITED));
				// redraw item
				VERIFY (pList->RedrawItems (m_nDropIndex, m_nDropIndex));
				pList->UpdateWindow ();
				m_nDropIndex = -1;
			}
			else //If we drag out of the CListCtrl altogether
			{
				TRACE("m_nDropIndex is not -1\n");
				CListCtrl* pList = (CListCtrl*)m_pDropWnd;
				int i = 0;
				int nCount = pList->GetItemCount();
				for(i = 0; i < nCount; i++)
				{
					pList->SetItemState(i, 0, LVIS_DROPHILITED);
				}
				pList->RedrawItems(0, nCount);
				pList->UpdateWindow();
			}
		}

		// Save current window pointer as the CListCtrl we are dropping onto
		m_pDropWnd = pDropWnd;

		// Convert from screen coordinates to drop target client coordinates
		pDropWnd->ScreenToClient(&pt);

		//If we are hovering over a CListCtrl we need to adjust the highlights
		if((pDropWnd->IsKindOf(RUNTIME_CLASS (CListCtrl)) && ((CReportCtrl*)pDropWnd)==&m_AListCtrl)||
		   (pDropWnd->IsKindOf(RUNTIME_CLASS (CButton)) && ((RgButtonST*)pDropWnd)==&m_BtnBasket))
		{			
			//Note that we can drop here
			SetCursor(LoadCursor(NULL, IDC_ARROW));
			UINT uFlags;
			CListCtrl* pList = (CListCtrl*)pDropWnd;

			// Turn off hilight for previous drop target
			pList->SetItemState (m_nDropIndex, 0, LVIS_DROPHILITED);
			// Redraw previous item
			pList->RedrawItems (m_nDropIndex, m_nDropIndex);
			
			// Get the item that is below cursor
			m_nDropIndex = ((CListCtrl*)pDropWnd)->HitTest(pt, &uFlags);
			// Highlight it
			pList->SetItemState(m_nDropIndex, LVIS_DROPHILITED, LVIS_DROPHILITED);
			// Redraw item
			pList->RedrawItems(m_nDropIndex, m_nDropIndex);
			pList->UpdateWindow();
		}
		else
		{
			//If we are not hovering over a CListCtrl, change the cursor
			// to note that we cannot drop here
			SetCursor(LoadCursor(NULL, IDC_NO));
		}
		// Lock window updates
		m_pDragImage->DragShowNolock(true);
	}

	CDialog::OnMouseMove(nFlags, point);
}

void StepDlg1::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDragging)
	{
		// Release mouse capture, so that other controls can get control/messages
		ReleaseCapture ();

		// Note that we are NOT in a drag operation
		m_bDragging = FALSE;

		// End dragging image
		if(m_pDragImage){
			m_pDragImage->DragLeave (GetDesktopWindow ());
			m_pDragImage->EndDrag ();
			m_pDragImage->DeleteImageList();
			delete m_pDragImage; //must delete it because it was created at the beginning of the drag
			m_pDragImage = NULL;
		}

		CPoint pt (point); //Get current mouse coordinates
		ClientToScreen (&pt); //Convert to screen coordinates
		// Get the CWnd pointer of the window that is under the mouse cursor
		CWnd* pDropWnd = WindowFromPoint (pt);
		ASSERT (pDropWnd); //make sure we have a window pointer
		// If window is CListCtrl, we perform the drop
		if (pDropWnd->IsKindOf (RUNTIME_CLASS (CListCtrl)))
		{
			m_pDropList = (CReportCtrl*)pDropWnd; //Set pointer to the list we are dropping on
			if(m_pDropList==&m_AListCtrl && m_pDropList != m_pDragList) //---> ryu code
			{
				m_pDropList->SetFocus();
				DropItemOnListFromList(m_pDragList, m_pDropList); //Call routine to perform the actual drop
			}
		}
		else if(pDropWnd->IsKindOf (RUNTIME_CLASS (CButton)))
		{

			if(m_pDragList == &m_AListCtrl && ((RgButtonST*)pDropWnd)==&m_BtnBasket)
				DeleteSelectedList(m_pDragList);
		}
	}

	CDialog::OnLButtonUp(nFlags, point);
}

void StepDlg1::OnBnClickedOpt1()
{
	UpdateData(TRUE);
	SetChangeOption(m_FileOpt);
}

void StepDlg1::OnBnClickedOpt2()
{
	UpdateData(TRUE);
	SetChangeOption(m_FileOpt);
}

void StepDlg1::OnBnClickedOpt3()
{
	UpdateData(TRUE);
	SetChangeOption(m_FileOpt);
}

void StepDlg1::OnBnClickedBtnOrg()
{
	UpdateData(TRUE);

	rg_GetDlgData(this, IDC_PLUS_CODE, m_PlusCode);

	if(m_FileOpt == 2)
	{
		TCHAR szSelectedFolder[256]=_T("");
		BROWSEINFO bi={0};
		bi.hwndOwner=GetSafeHwnd( );
		bi.lpszTitle=_T("원본도면 디렉토리를 선택하세요");
		bi.ulFlags = BIF_RETURNONLYFSDIRS;
		ITEMIDLIST *pidl=SHBrowseForFolder(&bi);
		if(pidl == NULL)
			return;

		SHGetPathFromIDList(pidl, szSelectedFolder);
		
		m_OrgPath = szSelectedFolder;
		m_NewPath = szSelectedFolder;

		UpdateData(FALSE);

		m_DwgListCtrl.DeleteAllItems();

		RgStringArray sDwgList;
		SetFindDwgFile(m_OrgPath, &sDwgList);


		for(int in=0; in<sDwgList.Length(); in++)
		{
			m_DwgListCtrl.InsertItem(in, sDwgList[in]);
			
			CString sNewFile = rg_getFileNameExt(sDwgList[in]);
			sNewFile += m_PlusCode + _T(".dwg");
			m_DwgListCtrl.SetItemText(in, 1, sNewFile);
		}
	}
	else if(m_FileOpt == 1)
	{
		TCHAR szFilter[] = _T("AutoCad File Format(.DWG) | *.DWG||");
		CFileDialog dlg(true, _T("DWG"),_T(".dwg"), OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, szFilter);
		
		if(IDOK == dlg.DoModal())
		{

			m_OrgPath = dlg.GetPathName();
			CString sNewFile = rg_getFilePath(m_OrgPath, _T('.'));
			sNewFile += m_PlusCode + _T(".dwg");
			m_NewPath = sNewFile;

			UpdateData(FALSE);
		}
	}
}

void StepDlg1::OnBnClickedBtnNew()
{
	UpdateData(TRUE);

	if(m_FileOpt == 2)
	{
		TCHAR szSelectedFolder[256]=_T("");
		::GetCurrentDirectory(255,szSelectedFolder);
		BROWSEINFO bi={0};
		bi.hwndOwner=GetSafeHwnd( );  
		bi.lpszTitle=_T("새로운도면 디렉토리를 선택하세요");
		bi.ulFlags = BIF_RETURNONLYFSDIRS;

		ITEMIDLIST *pidl=SHBrowseForFolder(&bi);
		if(pidl == NULL)
			return;

		SHGetPathFromIDList(pidl, szSelectedFolder);
		m_NewPath = szSelectedFolder;
		UpdateData(FALSE);
	}
	else
	{
		TCHAR szFilter[] = _T("AutoCad File Format(.DWG) | *.DWG||");
		CFileDialog dlg(false, _T("DWG"),_T(".dwg"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter);
		
		if(IDOK == dlg.DoModal())
		{
			m_NewPath = dlg.GetPathName();
			UpdateData(FALSE);
		}
	}
}

void StepDlg1::SetFindDwgFile(CString sPath, RgStringArray* sDwgList)
{
	CFileFind finder;

	sDwgList->RemoveAll();

	rg_setCurWorkPath(sPath);
	BOOL bWorking = finder.FindFile(_T("*.dwg"));
	while (bWorking)
	{
		 bWorking = finder.FindNextFile();
		if( finder.IsDirectory() )
		{
			//if( finder.IsDots() ) ; // '.', '..'은 제외
			//else   SetFindDwgFile(sPath + _T("\\") + finder.GetFileName(), sDwgList);
		}
		else
		{
			sDwgList->Append(finder.GetFileName());
		}
	}
}

void StepDlg1::OnBnClickedBtnMove()
{			
	CDWordArray anDragIndexes;
	anDragIndexes.RemoveAll();
	POSITION pos = m_SListCtrl.GetFirstSelectedItemPosition(); //iterator for the CListCtrl
	while(pos) //so long as we have a valid POSITION, we keep iterating
	{
		anDragIndexes.Add(m_SListCtrl.GetNextSelectedItem(pos));
	}

	 int nSize = anDragIndexes.GetSize();
	 int index = 0;
	 while( index < nSize ){
        CString row1 = m_SListCtrl.GetItemText(anDragIndexes[index], 1);
		CString row2 = m_SListCtrl.GetItemText(anDragIndexes[index], 2);
		CString row3 = m_SListCtrl.GetItemText(anDragIndexes[index], 3);
		
		BOOL bChk = true;
		for(int in=0; in<m_AListCtrl.GetItemCount(); in++)
		{
			CString sLay = m_AListCtrl.GetItemText(in, 0);
			if(sLay == row1){
				bChk = FALSE; break;
			}
		}

		if(bChk)
		{
			int ACnt = m_AListCtrl.GetItemCount();
			m_AListCtrl.InsertItem(ACnt, _T(""));
			COLORREF rgb = AcadRgb(rg_atoi(row2));
			m_AListCtrl.SetItemText(ACnt, 0, row1);
			m_AListCtrl.SetItemText(ACnt, 1, row2);
			m_AListCtrl.SetItemBkColor(ACnt, 1, rgb, false);
			m_AListCtrl.SetItemTextColor(ACnt, 1, CompleRgb(rgb), false);
			m_AListCtrl.SetItemText(ACnt, 1, row2);
			m_AListCtrl.SetItemText(ACnt, 2, row3);

		}
		index++;
	 }	

	 m_AListCtrl.RedrawWindow();
}

void StepDlg1::OnBnClickedBtnDel()
{
	DeleteSelectedList(&m_AListCtrl);
}

void StepDlg1::OnBnClickedBtnAlldel()
{
	m_AListCtrl.DeleteAllItems();
}

int StepDlg1::GetSelectLayerList(StdLayList* pLayList)
{
	pLayList->clear();

	CString sLayer=_T(""), sType = _T(""), sColor = _T(""), sLinetype = _T(""), sLweight = _T(""), sDoc = _T("");
	int cnt = m_AListCtrl.GetItemCount();
	for(int in=0; in<cnt; in++)
	{
		sLayer = m_AListCtrl.GetItemText(in, 0);
		
		m_pStdLayList.GetData(sLayer, sType, sColor, sLinetype, sLweight, sDoc);
		pLayList->Append(_T(""), sLayer, sType, sColor, sLinetype, sLweight, sDoc, _T(""), _T(""), _T(""));
	}
	
	return cnt;
}

int StepDlg1::GetDwgPathList(RgStringArray* sDwgPathList)
{
	UpdateData(true);
	CString sOrgPath = _T(""), sNewPath = _T("");
	
	sDwgPathList->RemoveAll();

	if(m_FileOpt==0 || m_FileOpt==1)
	{
		sDwgPathList->Append(m_OrgPath + _T(";") + m_NewPath);
	}
	else
	{
		if(m_OrgPath.IsEmpty() || m_NewPath.IsEmpty()){
			AfxMessageBox(_T("원본 도면 경로와 생성 도면 경로를 설정하십시요."));
			return 0;
		}

		sOrgPath = m_OrgPath + _T("\\");
		sNewPath = m_NewPath + _T("\\");

		int cnt = m_DwgListCtrl.GetItemCount();
		for(int in=0; in<cnt; in++)
		{
			CString row1 = m_DwgListCtrl.GetItemText(in, 0);
			CString row2 = m_DwgListCtrl.GetItemText(in, 1);
			sDwgPathList->Append(CString(sOrgPath+row1) + _T(";") + CString(sNewPath+row2));
		}
	}
	
	return sDwgPathList->Length();
}

BOOL StepDlg1::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN){
		if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
		{
			m_pParent->PostMessage(pMsg->message, pMsg->wParam, pMsg->lParam);
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void StepDlg1::OnNMDblclkListDwg(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
    
	int idx = pNMListView->iItem;
    CString sOrgDwg, sNewDwg;
    sOrgDwg = m_DwgListCtrl.GetItemText(idx,0);
	sNewDwg = m_DwgListCtrl.GetItemText(idx,1);
       
	DNChangeDlg dlg;
	
	CRect rect;
	GetDlgItem(IDC_LIST_DWG)->GetWindowRect(rect);
	dlg.m_post = CPoint(rect.left, rect.bottom);
	dlg.m_sDwgOrg = sOrgDwg;
	dlg.m_sDwgNew = sNewDwg;

	if(dlg.DoModal() == IDOK)
	{
		m_DwgListCtrl.SetItemText(idx, 1, dlg.m_sDwgNew);
	}

	*pResult = 0;
}

void StepDlg1::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	
	m_SListCtrl.RedrawWindow();
	m_DwgListCtrl.RedrawWindow();
	m_AListCtrl.RedrawWindow();
}
