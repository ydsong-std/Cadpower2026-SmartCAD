// StepDlg2.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "StepDlg2.h"
#include "AcadColor.h"

// StepDlg2 대화 상자입니다.

IMPLEMENT_DYNAMIC(StepDlg2, CDialog)

StepDlg2::StepDlg2(CWnd* pParent /*=NULL*/)
	: CDialog(StepDlg2::IDD, pParent)
{
	m_pParent = pParent;
}

StepDlg2::~StepDlg2()
{
}

void StepDlg2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_SLAY, m_S_ListCtrl);
	DDX_Control(pDX, IDC_LIST_CLAY, m_C_ListCtrl);
	DDX_Control(pDX, IDC_BTN_BASKET, m_BtnBasket);
}


BEGIN_MESSAGE_MAP(StepDlg2, CDialog)
	ON_NOTIFY(LVN_BEGINDRAG, IDC_LIST_SLAY, StepDlg2::OnLvnBegindragListSlay)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_BTN_MAPLOAD, StepDlg2::OnBnClickedBtnMapload)
	ON_BN_CLICKED(IDC_BTN_MAPSAVE, StepDlg2::OnBnClickedBtnMapsave)
	ON_BN_CLICKED(IDC_BTN_SELRELEASE, StepDlg2::OnBnClickedBtnSelrelease)
	ON_BN_CLICKED(IDC_BTN_ALLRELEASE, StepDlg2::OnBnClickedBtnAllrelease)
	ON_BN_CLICKED(IDC_BTN_MOVE, StepDlg2::OnBnClickedBtnMove)
	ON_WM_LBUTTONDOWN()
	ON_NOTIFY(LVN_BEGINDRAG, IDC_LIST_CLAY, StepDlg2::OnLvnBegindragListClay)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// StepDlg2 메시지 처리기입니다.

BOOL StepDlg2::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnBasket.SetBitmapMode(IDB_BITMAP_TRACE, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnBasket.SetFlat(true);

	initData();

	m_bDragging = false;
	m_nDragIndex = -1;
	m_nDropIndex = -1;
	m_pDragImage = NULL;

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void StepDlg2::initData()
{
	SetCurListData(true);
	SetSelListData(true);
}
	
BOOL StepDlg2::SetCurListData(BOOL binit)
{
	try{
		CRect rect;
		m_C_ListCtrl.GetClientRect(&rect);
		
		int nColWid[] = {(int)((rect.Width() - 16)*0.5), (int)((rect.Width() - 16)*0.5)};
		if(binit)
		{
			m_C_ListCtrl.InsertColumn(0, _T("선택한 도면의 레이어"), LVCFMT_LEFT, nColWid[0]);
			m_C_ListCtrl.InsertColumn(1, _T("적용할 레이어"), LVCFMT_LEFT, nColWid[1]);
			m_C_ListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
			m_C_ListCtrl.SetSortable(FALSE);
		}
		else
		{
			m_C_ListCtrl.DeleteAllItems();
		}

		CString str = _T("");
		for(int in=0; in<m_DwgPathList.Length(); in++)
		{	
			RgStringArray slist;
			rg_strsplit(m_DwgPathList[in], slist, _T(';'), false);
			if(rg_ExistFile(slist[1])){
				str += slist[1]; str += _T("\n");
			}
		}
		if(!str.IsEmpty())
		{
			int ret = IDYES;
			str += _T("\n");
			str += _T("위와 같은 경로에 존재합니다. 덮어 쓰시겠습니까?");
			ret = rg_MessageBoxYesNo(m_pParent, _T("새로운 파일 생성 경고"), str);
			if(ret != IDYES)
				return FALSE;
		}
		
		Acad::ErrorStatus es;
		es = acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);
		if(es!=Acad::eOk)	
			return FALSE;

		int index = 0;
		for(int in=0; in<m_DwgPathList.Length(); in++)
		{	
			RgStringArray slist;
			rg_strsplit(m_DwgPathList[in], slist, _T(';'), false);
			if(rg_ExistFile(slist[0]))
			{
			    Acad::ErrorStatus es;
				AcDbDatabase* pDataBase = new AcDbDatabase(false, true);
				if(pDataBase == NULL){
					str.Format(_T("도면 메모리 생성 실패: %s"), rg_getFileName(slist[0]));
					AfxMessageBox(str);
					acDocManager->unlockDocument(acDocManager->curDocument());
					return FALSE;
				}
				
				if((es = pDataBase->readDwgFile(slist[0], (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare)) != Acad::eOk){
					str.Format(_T("도면 읽기 실패 : %s"), rg_getFileName(slist[0]));
					AfxMessageBox(str);
					pDataBase->closeInput(false);
					delete pDataBase;
					acDocManager->unlockDocument(acDocManager->curDocument());
					return FALSE;
				}
				
				
				int i, j, index=0;
				RgStringArray LayerNameList = rg_GetSymbolTableNameList(pDataBase, _T("LAYER"));
				for(i=0; i<LayerNameList.Length(); i++)
				{
					if(LayerNameList[i] != _T("0"))
					{
						BOOL bChk = TRUE;
						for(j=0; j<m_C_ListCtrl.GetItemCount(); j++)
						{
							CString tempLayer = m_C_ListCtrl.GetItemText(j, 0);
							if(LayerNameList[i] == tempLayer){
								bChk = FALSE;
								break;
							}
						}
						if(bChk==TRUE){
							m_C_ListCtrl.InsertItem(index, _T(""));
							m_C_ListCtrl.SetItemText(index, 0, LayerNameList[i]);
						}
					}
				}
				
				pDataBase->closeInput(false);
				delete pDataBase;

			}
		}
		acDocManager->unlockDocument(acDocManager->curDocument());
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg2 SetCurListData error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}

	return TRUE;
}
	
void StepDlg2::SetSelListData(BOOL binit)
{
	CRect rect;
	m_S_ListCtrl.GetClientRect(&rect);
	
	int nColWid[] = {(int)((rect.Width() - 16)*0.4), (int)((rect.Width() - 16)*0.15), (int)((rect.Width() - 16)*0.45)};
	if(binit)
	{
		m_S_ListCtrl.InsertColumn(0, _T("레이어"), LVCFMT_LEFT, nColWid[0]);
		m_S_ListCtrl.InsertColumn(1, _T("색상"), LVCFMT_CENTER, nColWid[1]);
		m_S_ListCtrl.InsertColumn(2, _T("내용"), LVCFMT_LEFT, nColWid[2]);
		m_S_ListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_S_ListCtrl.SetSortable(FALSE);
	}
	else
	{
		m_S_ListCtrl.DeleteAllItems();
	}

	int index = 0;
	POSITION pos = m_pSelLayList.GetHeadPosition();
	while(pos){
		STDLAY* pLay = m_pSelLayList.GetNext(pos);	
		COLORREF rgb = AcadRgb(rg_atoi(pLay->sColor));
		m_S_ListCtrl.InsertItem(index, pLay->sLayer);
		m_S_ListCtrl.SetItemText(index, 1, pLay->sColor);
		m_S_ListCtrl.SetItemBkColor(index, 1, rgb, false);
		m_S_ListCtrl.SetItemTextColor(index, 1, CompleRgb(rgb), false);
		m_S_ListCtrl.SetItemText(index, 2, pLay->sDoc);
		index++;
	}
}

void StepDlg2::DropItemOnListFromList(CListCtrl* pDragList, CListCtrl* pDropList)
{
	try{
		// Unhilight the drop target
		pDropList->SetItemState (m_nDropIndex, 0, LVIS_DROPHILITED);

		//Set up the LV_ITEM for retrieving item from pDragList and adding the new item to the pDropList
		TCHAR szLabel[256] = {0};
		LVITEM lviT;

		ZeroMemory(&lviT, sizeof (LVITEM)); //allocate and clear memory space for LV_ITEM
		lviT.iItem		= m_nDragIndex;
		lviT.mask		= LVIF_TEXT;
		lviT.pszText	= szLabel;
		lviT.cchTextMax	= 255;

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
			lvi.sCol2 = pDragList->GetItemText(lvi.plvi->iItem, 0);
			lvi.sCol2 += _T(';');
			lvi.sCol2 += pDragList->GetItemText(lvi.plvi->iItem, 1);
			lvi.sCol2 += _T(';');
			lvi.sCol2 += pDragList->GetItemText(lvi.plvi->iItem, 2);

			RgStringArray slist;
			rg_strsplit(lvi.sCol2, slist, _T(';'), false);
			if(slist.Length() == 3){
				if(m_nDropIndex != -1)
				{
					lvi.plvi->iItem = m_nDropIndex;
					pDropList->SetItemText(lvi.plvi->iItem, 1, (LPCTSTR)slist[0]);
					pDropList->SetItemState (lvi.plvi->iItem, LVIS_SELECTED, LVIS_SELECTED);
				}
			}
		}
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg2 DropItemOnListFromList error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
}


void StepDlg2::OnLvnBegindragListSlay(NMHDR *pNMHDR, LRESULT *pResult)
{
	try{
		LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
		
		////  This will be used later for retrieving the info dragged
		m_nDragIndex = pNMLV->iItem;

		//// Create a drag image
		POINT pt;
		int nOffset = -10; //offset in pixels for drag image (positive is up and to the left; neg is down and to the right)
		if(m_S_ListCtrl.GetSelectedCount() > 1){ //more than one item is selected
			return;
		}

		m_pDragImage = m_S_ListCtrl.CreateDragImage(m_nDragIndex, &pt);
		ASSERT(m_pDragImage); //make sure it was created
		//We will call delete later (in LButtonUp) to clean this up

		CBitmap bitmap;
		bitmap.LoadBitmap(IDB_BITMAP_BOX);
		m_pDragImage->Replace(0, &bitmap, &bitmap);

		//// Change the cursor to the drag image
		////	(still must perform DragMove() in OnMouseMove() to show it moving)
		m_pDragImage->BeginDrag(0, CPoint(nOffset, nOffset - 4));
		m_pDragImage->DragEnter(GetDesktopWindow(), pNMLV->ptAction);
		
		//// Set dragging flag and others
		m_bDragging = TRUE;	//we are in a drag and drop operation
		m_nDropIndex = -1;	//we don't have a drop index yet
		m_pDragList = &m_S_ListCtrl; //make note of which list we are dragging from
		m_pDropWnd = &m_S_ListCtrl;	//at present the drag list is the drop list

		//// Capture all mouse messages
		SetCapture ();
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg2 OnLvnBegindragListSlay error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
}

void StepDlg2::OnLvnBegindragListClay(NMHDR *pNMHDR, LRESULT *pResult)
{
	try{
		LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
		
		////  This will be used later for retrieving the info dragged
		m_nDragIndex = pNMLV->iItem;

		//// Create a drag image
		POINT pt;
		int nOffset = -10; //offset in pixels for drag image (positive is up and to the left; neg is down and to the right)
		if(m_C_ListCtrl.GetSelectedCount() > 1){ //more than one item is selected
			return;
		}

		m_pDragImage = m_C_ListCtrl.CreateDragImage(m_nDragIndex, &pt);
		ASSERT(m_pDragImage); //make sure it was created
		//We will call delete later (in LButtonUp) to clean this up

		CBitmap bitmap;
		bitmap.LoadBitmap(IDB_BITMAP_BOX);
		m_pDragImage->Replace(0, &bitmap, &bitmap);

		//// Change the cursor to the drag image
		////	(still must perform DragMove() in OnMouseMove() to show it moving)
		m_pDragImage->BeginDrag(0, CPoint(nOffset, nOffset - 4));
		m_pDragImage->DragEnter(GetDesktopWindow(), pNMLV->ptAction);
		
		//// Set dragging flag and others
		m_bDragging = TRUE;	//we are in a drag and drop operation
		m_nDropIndex = -1;	//we don't have a drop index yet
		m_pDragList = &m_C_ListCtrl; //make note of which list we are dragging from
		m_pDropWnd = &m_C_ListCtrl;	//at present the drag list is the drop list

		//// Capture all mouse messages
		SetCapture ();
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("StepDlg2 OnLvnBegindragListClay error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
}

void StepDlg2::OnMouseMove(UINT nFlags, CPoint point)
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
		if (pDropWnd != m_pDropWnd && pDropWnd != m_pDragList)
		{
			if (m_nDropIndex != -1) //If we drag over the CListCtrl header, turn off the hover highlight
			{
				TRACE("m_nDropIndex is -1\n");
				CListCtrl* pList = (CListCtrl*)m_pDropWnd;
				VERIFY (pList->SetItemState (m_nDropIndex, 0, LVIS_DROPHILITED));
				// redraw item
				VERIFY (pList->RedrawItems (m_nDropIndex, m_nDropIndex));
				pList->UpdateWindow();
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
		if(pDropWnd->IsKindOf(RUNTIME_CLASS (CListCtrl)) ||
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

void StepDlg2::OnLButtonUp(UINT nFlags, CPoint point)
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
			if(m_pDropList==&m_C_ListCtrl && m_pDropList != m_pDragList) //---> ryu code
			{
				m_pDropList->SetFocus();
				DropItemOnListFromList(m_pDragList, m_pDropList); //Call routine to perform the actual drop
			}
		}
		else if(pDropWnd->IsKindOf (RUNTIME_CLASS (CButton)))
		{
			if(m_pDragList == &m_C_ListCtrl && ((RgButtonST*)pDropWnd)==&m_BtnBasket)
				ReleaseSelectedList(m_pDragList);
		}
	}
	CDialog::OnLButtonUp(nFlags, point);
}


BOOL StepDlg2::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN){
		if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
		{
			m_pParent->PostMessage(pMsg->message, pMsg->wParam, pMsg->lParam);
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void StepDlg2::OnBnClickedBtnMove()
{
	DWORD SelIndex;
	CDWordArray anDragIndexes;

	anDragIndexes.RemoveAll();
	POSITION pos = m_C_ListCtrl.GetFirstSelectedItemPosition(); //iterator for the CListCtrl
	while(pos){
		anDragIndexes.Add(m_C_ListCtrl.GetNextSelectedItem(pos));
	}

	pos = m_S_ListCtrl.GetFirstSelectedItemPosition(); //iterator for the CListCtrl
	SelIndex = m_S_ListCtrl.GetNextSelectedItem(pos);
	CString sLay = m_S_ListCtrl.GetItemText(SelIndex, 0);

	if(sLay.IsEmpty())
		return;

	int nSize = anDragIndexes.GetSize();
	int index = 0;
	while( index < nSize ){	
	    m_C_ListCtrl.SetItemText(anDragIndexes[index], 1, sLay);
		index++;
	}	
}

void StepDlg2::OnBnClickedBtnMapload()
{
	TCHAR szFilter[] = _T("Mapping File Format(.map) | *.MAP||");
	CFileDialog dlg(true, _T("MAP"),_T(".map"), OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, szFilter);
		
	if(IDOK == dlg.DoModal())
	{
		CString str = _T("");
		CString sFilePath = dlg.GetPathName();

		RgFileCtrl file;
		file.readOpen(sFilePath);

		CString sget=_T("");
		if(!file.getString(sget) || sget.Find(_T("#COSPEC_STANDARD_LAYER_MAPFILE"))==-1){
			return;
		}
	
		RgStringArray slist;
		while(true)
		{
			if(!file.getString(str))
				break;
			rg_strsplit(str, slist, _T(';'), false);
			if(slist.Length() != 2)
				continue;

			for(int in=0; in<m_C_ListCtrl.GetItemCount(); in++)
			{
				CString sLay = m_C_ListCtrl.GetItemText(in, 0);
				if(slist[0] == sLay && m_stdLayList.HasData(slist[1], _T("")))
				{	
					m_C_ListCtrl.SetItemText(in, 1, slist[1]);
				}
			}
		}

		file.fileClose();
	}
}

void StepDlg2::OnBnClickedBtnMapsave()
{
	TCHAR szFilter[] = _T("Mapping File Format(.map) | *.MAP||");
	CFileDialog dlg(false, _T("MAP"),_T(".map"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter);
		
	if(IDOK == dlg.DoModal())
	{
		CString sFilePath = dlg.GetPathName();
		RgFileCtrl file;
		file.writeOpen(sFilePath);

		file.putString(_T("#COSPEC_STANDARD_LAYER_MAPFILE\n"));
		for(int in=0; in<m_C_ListCtrl.GetItemCount(); in++)
		{
			file.putStringf(_T("%s;%s\n"), m_C_ListCtrl.GetItemText(in, 0), m_C_ListCtrl.GetItemText(in, 1));
		}
		file.putString(_T("\n"));

		file.fileClose();
	}
}

void StepDlg2::OnBnClickedBtnSelrelease()
{
	ReleaseSelectedList(&m_C_ListCtrl);
}

void StepDlg2::OnBnClickedBtnAllrelease()
{
	ReleaseSelectedList(&m_C_ListCtrl, true);	
}

void StepDlg2::ReleaseSelectedList(CListCtrl* pDragList, BOOL bAll)
{
	CDWordArray anDragIndexes;
	
	if(bAll==TRUE)
	{
		for(int in=0; in<pDragList->GetItemCount(); in++)
			anDragIndexes.Add(in);
	}
	else
	{
		POSITION pos = pDragList->GetFirstSelectedItemPosition();
		while (pos)
			anDragIndexes.Add(pDragList->GetNextSelectedItem(pos));
	}

    int nSize = anDragIndexes.GetSize();    
	while( nSize-- ){
		pDragList->SetItemText( anDragIndexes[nSize], 1, _T("") );
	}
	
    anDragIndexes.RemoveAll();
}

void StepDlg2::GetLayerMapList(MapLayList* pLayMapList)
{
	pLayMapList->clear();

	int CNT = m_C_ListCtrl.GetItemCount();
	for(int in=0; in<CNT; in++)
	{
		CString str1, str2;
		str1 = m_C_ListCtrl.GetItemText(in, 0);
		str2 = m_C_ListCtrl.GetItemText(in, 1);

		if(!str1.IsEmpty() && !str2.IsEmpty())
			pLayMapList->Append(str1, str2, LAY_C_DEF, LAY_L_DEF, LAY_W_DEF);
	}
}

void StepDlg2::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	
	m_S_ListCtrl.RedrawWindow();
	m_C_ListCtrl.RedrawWindow();
}
