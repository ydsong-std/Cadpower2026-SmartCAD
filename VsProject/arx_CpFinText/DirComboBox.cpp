// DirComboBox.cpp : implementation file
//

#include "stdafx.h"
#include "DirComboBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDirComboBox

CDirComboBox::CDirComboBox()
{
	m_bInitialized = false;
}

CDirComboBox::~CDirComboBox()
{
	m_DirList.FreeAll();
}


BEGIN_MESSAGE_MAP(CDirComboBox, CComboBox)
	//{{AFX_MSG_MAP(CDirComboBox)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDirComboBox message handlers

int CDirComboBox::OnCreate( LPCREATESTRUCT pCStruct ) 
{
	if (CComboBox::OnCreate(pCStruct) == -1) return(-1);
	return(0);
}


void CDirComboBox::PreSubclassWindow() 
{
	CComboBox::PreSubclassWindow();
	
	m_pBmHardDisk = new CBitmap;
	m_pBmHardDisk->LoadBitmap(_T("HARDDISK"));	
	m_pBmFolderClose = new CBitmap;
	m_pBmFolderClose->LoadBitmap(_T("FOLDERCLOSE"));	
	m_pBmFolderOpen = new CBitmap;
	m_pBmFolderOpen->LoadBitmap(_T("FOLDEROPEN"));	

	SetItemHeight(0, 16);

	return;
}


void CDirComboBox::Initialize(TCHAR *SourcePath)	
{
	int SelectId = 0;
	tDIRNAME *tItem;
	TCHAR sDrive[_MAX_DRIVE], sDir[_MAX_DIR];	
	TCHAR sFname[_MAX_FNAME], sExt[_MAX_EXT];		

	if (m_DirList.Count() > 0) m_DirList.FreeAll();
	RemoveItemAll();

	if (SourcePath[_tcslen(SourcePath)-1] == _T('\\'))	
		SourcePath[_tcslen(SourcePath)-1] = _T('\0');	
	_tsplitpath(SourcePath, sDrive, sDir, sFname, sExt);	
	if (_tcslen(sExt) == 0 && _tcslen(sFname) > 0) _stprintf(sDir, _T("%s%s\\"), sDir, sFname);	

	TCHAR *ps;	
	int iDrive = _T('C');	
	TCHAR sItem[128];	
	TCHAR sDrv[_MAX_DRIVE];	
	TCHAR sFileSysName[128];
	TCHAR sLabel[128];
	DWORD dwVolumnSerialNumber;
	DWORD dwMaxNameLength;
	DWORD dwFileSystemFlags;
	TCHAR sPath[_MAX_PATH];	

	int iAddedItem = -1;
	int i;
	tItem = (tDIRNAME *) new tDIRNAME;
	int iCount = 0;
	for (;;) {
		_stprintf(sDrv, _T("%c:\\"), iDrive);	
		if (::GetDriveType(sDrv) == DRIVE_FIXED) {
			::GetVolumeInformation(sDrv, sLabel, sizeof(sLabel)-1,
				&dwVolumnSerialNumber, &dwMaxNameLength, &dwFileSystemFlags,
				sFileSysName, sizeof(sFileSysName)-1);
			
			_stprintf(sItem, _T("(%c:) %s"), iDrive, sLabel);	
			_stprintf(sPath, _T("%c:\\"), iDrive);	

			iAddedItem = AddString(sItem);
			
			if (iAddedItem == CB_ERRSPACE) break;
			else SetItemData(iAddedItem, (DWORD_PTR)0);	//-- by iknow... 2007.5.2 --// x64 Migration
			if ((_tcslen(sFname) == 0) && (sDrive[0] == iDrive)) SelectId = iCount;	

			tItem->iType = 0;
			tItem->iOffset = 0;
			_tcscpy(tItem->sPath, sPath);	
			_tcscpy(tItem->sName, sItem);	
			
			m_DirList.Add(tItem);

			iCount++;

			if (sDrive[0] == iDrive) {
				i = 1;
				ps = _tcstok(sDir, _T("\\"));	
				while (ps != NULL) {
					_tcscpy(sItem, ps);	
					iAddedItem = AddString(sItem);
					if (iAddedItem == CB_ERRSPACE) break;
					else SetItemData(iAddedItem, (DWORD_PTR)1);	//-- by iknow... 2007.5.2 --// x64 Migration
					
					_tcscat(sPath, sItem);	
					_tcscat(sPath, _T("\\"));	

					if (_tcscmp(sFname, sItem) == 0) {	
						tItem->iType = 2;
						SelectId = iCount;
					}
					else {
						tItem->iType = 1;
					}

					tItem->iOffset = i * 12;
					_tcscpy(tItem->sPath, sPath);	
					_tcscpy(tItem->sName, sItem);	
					m_DirList.Add(tItem);
			
					iCount++;
					ps = _tcstok(NULL, _T("\\"));	
					i++;
				}
			}
		}
		else break;
		iDrive++;
	}
	delete tItem;
	m_bInitialized = true;
	SetCurSel(SelectId);
	
}


void CDirComboBox::DrawItem(LPDRAWITEMSTRUCT pDIStruct)
{
	if (GetCount() == 0) return;

    tDIRNAME *tItem;
	CDC		dcContext;
	CRect	rItemRect(pDIStruct->rcItem);
	CRect	rTextRect(rItemRect);
	CRect	rBlockRect;
	CBrush	brFrameBrush;
	int		iItem = pDIStruct->itemID;
	int		iAction = pDIStruct->itemAction;
	int		iState = pDIStruct->itemState;
	COLORREF crColor = 0;
	COLORREF crNormal = GetSysColor(COLOR_WINDOW);
	COLORREF crSelected = GetSysColor(COLOR_HIGHLIGHT);
	COLORREF crText = GetSysColor(COLOR_WINDOWTEXT);

	 
	if (m_DirList.Count() == 0) return;
	tItem = m_DirList.Goto(iItem);
	if (!tItem) return;

	if (!dcContext.Attach(pDIStruct->hDC)) return;

	brFrameBrush.CreateStockObject(BLACK_BRUSH);
	if (iState & ODS_COMBOBOXEDIT)
		rTextRect.left = rItemRect.left + 20;
	else rTextRect.left = rItemRect.left + tItem->iOffset + 20;

	SIZE size;
	::GetTextExtentPoint32(pDIStruct->hDC, tItem->sName, _tcslen(tItem->sName), &size);	
	rTextRect.right = rTextRect.left + size.cx + 2;

	if (iState & ODS_SELECTED) { 
		// If Selected
		//Set Inverted Text Color (With Mask)
		dcContext.SetTextColor((0x00FFFFFF & ~(crText)));
		//Set BG To Highlight Color
		dcContext.SetBkColor(crSelected);
		//Erase Item
		//dcContext.FillSolidRect(&rTextRect, crSelected);
		dcContext.FillSolidRect(&rTextRect, crSelected);
	}
	else {
		// If Not Selected Set Standard Attributes
		dcContext.SetTextColor(crText); // Set Text Color
		dcContext.SetBkColor(crNormal); // Set BG Color
		//dcContext.FillSolidRect(&rTextRect, crNormal); // Erase Item
		dcContext.FillSolidRect(&rTextRect, crNormal);
	}

	
	// Bitmap output
	CDC *pDisplayMemDC = new CDC;
	pDisplayMemDC->CreateCompatibleDC(&dcContext);
	CBitmap *pOldBitMap;
	if ((iState & ODS_COMBOBOXEDIT)) {
		tItem = m_DirList.Top();
		while (tItem) {
			if (iItem == m_DirList.CurNo()) {
				if (tItem->iType == 1) tItem->iType = 2;
				//else if (tItem->iType == 2) tItem->iType = 1;
			}
			tItem = m_DirList.Next();
		}
		tItem = m_DirList.Goto(iItem);
		if (tItem->iType == 0)
			pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBmHardDisk);
		else if (tItem->iType == 1)
			pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBmFolderClose);
		else pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBmFolderOpen);

		dcContext.BitBlt(rItemRect.left, rItemRect.top, 16, 16, 
			pDisplayMemDC, 0, 0, SRCCOPY);
	}
	else {

		if (tItem->iType == 0)
			pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBmHardDisk);
		else if (tItem->iType == 1)
			pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBmFolderClose);
		else pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBmFolderOpen);

		dcContext.BitBlt(rItemRect.left + tItem->iOffset, rItemRect.top, 16, 16, 
			pDisplayMemDC, 0, 0, SRCCOPY);
	}

	dcContext.SelectObject(pOldBitMap);
	delete pDisplayMemDC;

	// Text Output	
	if (iItem != -1) {
		if (iState & ODS_DISABLED) {
			crColor = GetSysColor(COLOR_INACTIVECAPTIONTEXT);
			dcContext.SetTextColor(crColor);
		}
		dcContext.SetBkMode(TRANSPARENT);

		if ((iState & ODS_COMBOBOXEDIT)) {
			dcContext.TextOut(rItemRect.left + 20, rItemRect.top+2, tItem->sName);
		}
		else {
			dcContext.TextOut(rItemRect.left + tItem->iOffset + 20, 
				rItemRect.top+2, tItem->sName);
		}
	}

	if (iState & ODS_FOCUS)	// If Item Has The Focus
		dcContext.DrawFocusRect(&rTextRect);// Draw Focus Rect
	
	dcContext.Detach();

}


bool CDirComboBox::RemoveItemAll (void)
{
	int iItems = GetCount();
	if (iItems == CB_ERR) return(true);
	bool bRemoved = false;

	for (int iItem = iItems-1; iItem >= 0; iItem-- ) {
		DeleteString(iItem);
		bRemoved = true;
	}

	return(bRemoved);
}

void CDirComboBox::GetSelectedDir (TCHAR *sDirectory)	
{
	int iSelectedItem = GetCurSel();

	if (iSelectedItem == CB_ERR) return;

	tDIRNAME *tItem;
	tItem = m_DirList.Goto(iSelectedItem);
	_tcscpy(sDirectory, tItem->sPath);	

}


