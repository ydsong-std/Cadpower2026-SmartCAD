// GfxColumnManager.cpp : implementation of the CGfxColumnManager class
//

#include "stdafx.h"
#include "GfxListCtrl.h"
#include "GfxColumnManager.h"


/////////////////////////////////////////////////////////////////////////////
// CGfxColumnManager::CGfxColumn

CGfxColumnManager::CGfxColumn::CGfxColumn()
{
	cText = NULL;
	cTextDt = NULL;
	pSet = NULL;
	iLinkField = -1;
}

CGfxColumnManager::CGfxColumn::~CGfxColumn()
{
	Clear();
}

void CGfxColumnManager::CGfxColumn::Clear()
{
	if (cText)   delete [] cText;
	if (cTextDt) delete [] cTextDt;
	if (cDescr)  delete [] cDescr;
	cText = NULL;
	cTextDt = NULL;
	cDescr = NULL;
	pSet = NULL;
	iLinkField = -1;
}

void CGfxColumnManager::CGfxColumn::Init(const int _iId, 
										 const TCHAR *_cText, 
										 const TCHAR *_cTextDt, 
										 const int _iAlign, 
										 const int _iWidth, 
										 DWORD _dwData, 
										 const int _iImage, 
										 const TCHAR * _cDescr)
{
	iId = _iId;
	iAlign = _iAlign;
	iWidth = _iWidth;
	iImage = _iImage;
	dwData = _dwData;
	cText = NULL;
	if (_cText)
	{
		cText = new TCHAR[lstrlen(_cText) + 1];
		lstrcpy(cText, _cText);
	}
	cTextDt = NULL;
	if (_cTextDt)
	{
		cTextDt = new TCHAR[lstrlen(_cTextDt) + 1];
		lstrcpy(cTextDt, _cTextDt);
	}
	cDescr = NULL;
	if (_cDescr)
	{
		cDescr = new TCHAR[lstrlen(_cDescr) + 1];
		lstrcpy(cDescr, _cDescr);
	}
	pSet = NULL;
	iLinkField = -1;
}


/////////////////////////////////////////////////////////////////////////////
// CGfxColumnManager

CGfxColumnManager::CGfxColumnManager()
{
	iColumnData = 0;
	pColumnData = NULL;

	iDefColumn = 0;
	pDefColumn = NULL;
}

CGfxColumnManager::CGfxColumnManager(const CGfxColumnManager* p)
{
	iColumnData = 0;
	pColumnData = NULL;

	iDefColumn = 0;
	pDefColumn = NULL;

	ASSERT(p);

	if (p->iDefColumn > 0)
	{
		iDefColumn = p->iDefColumn;
		pDefColumn = new int[iDefColumn];
		CopyMemory(pDefColumn, p->pDefColumn, sizeof(int) * iDefColumn);
	}
	if (p->iColumnData)
	{
		for (int t = 0; t < p->iColumnData; t++)
		{
			DefineColumn(p->pColumnData[t].iId, p->pColumnData[t].cText, p->pColumnData[t].cTextDt, p->pColumnData[t].iAlign, p->pColumnData[t].iWidth, p->pColumnData[t].dwData, p->pColumnData[t].iImage, p->pColumnData[t].cDescr);
			ASSERT(p->pColumnData[t].iWidth == pColumnData[t].iWidth);
			p->pColumnData[t].pSet = pColumnData[t].pSet;
			p->pColumnData[t].iLinkField = pColumnData[t].iLinkField;
		}
	}
}


CGfxColumnManager::~CGfxColumnManager()
{
	if (iColumnData > 0 && pColumnData != NULL)
	{
		for (;iColumnData > 0; iColumnData--) pColumnData[iColumnData-1].Clear();
		GlobalFree((HGLOBAL) pColumnData);
	}
	if (iDefColumn > 0 && pDefColumn)
	{
		delete []pDefColumn;
	}
}

int CGfxColumnManager::DefineColumn(const int iId, 
									const TCHAR* cText, 
									const TCHAR* cTextDt, 
									const int iAlign, 
									const int iWidth, 
									DWORD dwData, 
									const int iImage, 
									const TCHAR* cDescr)
{
	iColumnData ++;
	if (iColumnData > 1) 
		 pColumnData = (CGfxColumn *)GlobalReAlloc((HGLOBAL) pColumnData, 
						sizeof(CGfxColumn) * (iColumnData), 
						GMEM_MOVEABLE|GMEM_ZEROINIT);
	else pColumnData = (CGfxColumn *)GlobalAlloc(GPTR, sizeof(CGfxColumn));

	ASSERT(pColumnData != NULL);

	pColumnData[iColumnData - 1].Init(iId, cText, cTextDt, iAlign, iWidth, 
		dwData, iImage, cDescr);

	return iColumnData -1;

}

bool CGfxColumnManager::CustomizeColumn(CGfxListCtrl* pList, CWnd* pParent)
{
	return false;
}

bool CGfxColumnManager::SetupColumnData(CGfxListCtrl* pList, 
										const bool bNeedOwnerDraw)
{
	ASSERT(pList && pList->GetSafeHwnd());

	int t, idx, irealidx = 0;
	CHeaderCtrl* pHeader = (CHeaderCtrl*) pList->GetDlgItem(0);
	ASSERT(pHeader);
	if (pHeader == NULL) return false;

	pList->dwhCombo = 0;
	pList->dwhComboEx = 0;
	pList->dwhEdit = 0;
	pList->dwhNumeric = 0;
	pList->dwhValute = 0;
	pList->dwhCombo = 0;
	pList->dwhImages = 0;

	irealidx = pHeader->GetItemCount();
	int iDelTo = irealidx;

	for (t = 0; t < iDefColumn; t++)
	{
		idx = FindColumnById(pDefColumn[t]);
		ASSERT(idx >= 0);
		if (idx >= 0)
		{
			int iChkIdx = pList->InsertColumn(irealidx, pColumnData[idx].cText, pColumnData[idx].iAlign|HDF_OWNERDRAW, pColumnData[idx].iWidth, pColumnData[idx].iId);

			if (pColumnData[idx].dwData & fhComboBox)		pList->dwhCombo   |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhComboBoxEx)		pList->dwhComboEx |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhEdit)			pList->dwhEdit    |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhNumeric)		pList->dwhNumeric |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhValute)			pList->dwhValute  |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhSortAble)		pList->wndHeader.dwSortUp |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhImage)			pList->dwhImages |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhNoSortArrow)	pList->wndHeader.dwDontShowSortArrow |= (1 << pColumnData[idx].iId);
			if (pColumnData[idx].dwData & fhNoResizeColumn) pList->wndHeader.dwNoResizeColumn |= (1 << pColumnData[idx].iId);

			if (pColumnData[idx].dwData & fhColumnHasImage)
				pList->SetColumnImage(iChkIdx, pColumnData[idx].iImage);

			irealidx ++;
		}
	}

	if (iDelTo > 0)
	{
		for (t = 0; t < iDelTo; t++)
			pList->DeleteColumn(0);
	}

	pHeader->Invalidate();

	pList->Invalidate();

	return true;
}

bool CGfxColumnManager::RetrieveColumnData(CGfxListCtrl* pList)
{
	ASSERT(pList && pList->GetSafeHwnd());

	int t, irealidx = 0;
	CHeaderCtrl* pHeader = (CHeaderCtrl *)pList->GetDlgItem(0);
	ASSERT(pHeader);
	if (pHeader == NULL) return false;

	HD_ITEM hditem;
	hditem.mask = HDI_LPARAM|HDI_WIDTH;
	
	ASSERT(pHeader->GetItemCount() == iDefColumn);

	for (t = pHeader->GetItemCount() - 1; t >= 0; t --)
	{
		pHeader->GetItem(t, &hditem);
		pDefColumn[t] = hditem.lParam;
		int id = FindColumnById(pDefColumn[t]);
		ASSERT(id >= 0);
		pColumnData[id].iWidth = hditem.cxy;
	}
	return true;
}

int CGfxColumnManager::FindColumnById(const int iId) const
{
	ASSERT(iColumnData > 0 && iId >= 0);

	for (int t = 0; t < iColumnData; t++)
		if (pColumnData[t].iId == iId) return t;

	return -1;
}

bool CGfxColumnManager::IsDefColumn(const int iId) const
{
	ASSERT(iDefColumn > 0 && iId >= 0);

	for (int t = 0; t < iDefColumn; t++)
		if (pDefColumn[t] == iId) return true;

	return false;
}

bool CGfxColumnManager::DefineDefaultColumns(const int iCount, const int* iCols)
{
	ASSERT(iCount > 0 && iCols != NULL);

	if (iDefColumn > 0 && pDefColumn != NULL) delete [] pDefColumn;
	if (iCount > 0)
	{
		pDefColumn = new int[iCount];
		ASSERT(pDefColumn);
		CopyMemory(pDefColumn, iCols, sizeof(int) * iCount);
		iDefColumn = iCount;
		return true;
	}
	iDefColumn = 0;
	pDefColumn = NULL;
	return false;
}

void CGfxColumnManager::ReadFromProfile(HKEY hKey, const TCHAR *pszSubKey)
{
	int t, i;

	CString csProfile, cs, cs1;
	//csProfile.Format("GfxLists\\%s", cListName);
	//int iDat = AfxGetApp()->GetProfileInt(csProfile,"NumDef", 0);
	int iDat;
	csProfile.Format(_T("%s\\ColumnManager"), pszSubKey);
	iDat = ReadRegKeyInt(hKey, csProfile, TEXT("NumDef"), 0);
	if (iDat == 0) return;

	if (iDefColumn > 0 && pDefColumn != NULL) delete [] pDefColumn;

	int iDat1;
	iDefColumn = 0;
	pDefColumn = new int[iDat];
	for (t = 0; t < iDat; t++)
	{
		cs.Format(_T("DefColId %d"), t);
		//iDat1 = AfxGetApp()->GetProfileInt(csProfile, cs, -1);
		iDat1 = ReadRegKeyInt(hKey, csProfile, cs, -1);
		if (iDat1 >= 0) pDefColumn[iDefColumn++] = iDat1;
	}

	ASSERT(iDefColumn > 0);

	//iDat = AfxGetApp()->GetProfileInt(csProfile,"DefNum", -1);
	iDat = ReadRegKeyInt(hKey, csProfile, TEXT("DefNum"), -1);

	for (t = 0; t < iDat; t++)
	{
		cs.Format(_T("ColDef_id_%d"), t);
		//iDat1 = AfxGetApp()->GetProfileInt(csProfile, cs, -1);
		iDat1 = ReadRegKeyInt(hKey, csProfile, cs, -1);
		if (iDat1 >= 0)
		{
			for (i = 0; i < iColumnData; i++)
			{
				if (iDat1 == pColumnData[i].iId)
				{
					cs.Format(_T("ColDef_align_%d"), t);
					//pColumnData[i].iAlign = AfxGetApp()->GetProfileInt(csProfile, cs, pColumnData[i].iAlign);
					pColumnData[i].iAlign = ReadRegKeyInt(hKey, csProfile, cs, pColumnData[i].iAlign);

					cs.Format(_T("ColDef_width_%d"), t);
					//pColumnData[i].iWidth = AfxGetApp()->GetProfileInt(csProfile, cs, pColumnData[i].iWidth);
					pColumnData[i].iWidth = ReadRegKeyInt(hKey, csProfile, cs, pColumnData[i].iWidth);

					cs.Format(_T("ColDef_image_%d"), t);
					//pColumnData[i].iImage = AfxGetApp()->GetProfileInt(csProfile, cs, pColumnData[i].iImage);
					pColumnData[i].iImage = ReadRegKeyInt(hKey, csProfile, cs, pColumnData[i].iImage);

					cs.Format(_T("ColDef_dwdata_%d"), t);
					//pColumnData[i].dwData = AfxGetApp()->GetProfileInt(csProfile, cs, pColumnData[i].dwData);
					pColumnData[i].dwData = ReadRegKeyInt(hKey, csProfile, cs, pColumnData[i].dwData);


					cs.Format(_T("ColDef_text_%d"), t);
					//cs1 = AfxGetApp()->GetProfileString(csProfile, cs, "");
					cs1 = ReadRegKeyStr(hKey, csProfile, cs, _T(""));
					if (pColumnData[t].cText) delete [] pColumnData[t].cText;
					pColumnData[t].cText = new TCHAR[cs1.GetLength() + 1];
					ASSERT(pColumnData[t].cText);
					lstrcpy(pColumnData[t].cText, cs1);


					cs.Format(_T("ColDef_textdt_%d"), t);
					//cs1 = AfxGetApp()->GetProfileString(csProfile, cs, "");
					cs1 = ReadRegKeyStr(hKey, csProfile, cs, _T(""));
					if (pColumnData[t].cTextDt) delete [] pColumnData[t].cTextDt;
					pColumnData[t].cTextDt = new TCHAR[cs1.GetLength() + 1];
					ASSERT(pColumnData[t].cTextDt);
					lstrcpy(pColumnData[t].cTextDt, cs1);

					cs.Format(_T("ColDef_descr_%d"), t);
					//cs1 = AfxGetApp()->GetProfileString(csProfile, cs, "");
					cs1 = ReadRegKeyStr(hKey, csProfile, cs, _T(""));
					if (pColumnData[t].cDescr) delete [] pColumnData[t].cDescr;
					pColumnData[t].cDescr = new TCHAR[cs1.GetLength() + 1];
					ASSERT(pColumnData[t].cDescr);
					lstrcpy(pColumnData[t].cDescr, cs1);

					break;
				}
			}
		}
	}
}

void CGfxColumnManager::WriteToProfile(HKEY hKey, const TCHAR *pszSubKey)
{
	int t;

	CString csProfile, cs;
	//csProfile.Format("GfxLists\\%s", cListName);
	csProfile.Format(_T("%s\\ColumnManager"), pszSubKey);
	//AfxGetApp()->WriteProfileInt(csProfile,"NumDef", iDefColumn);
	SaveRegKeyInt(hKey, csProfile, TEXT("NumDef"), iDefColumn);

	for (t = 0; t < iDefColumn; t++)
	{
		cs.Format(_T("DefColId %d"), t);
		//AfxGetApp()->WriteProfileInt(csProfile, cs, pDefColumn[t]);
		SaveRegKeyInt(hKey, csProfile, cs, pDefColumn[t]);
	}
	//AfxGetApp()->WriteProfileInt(csProfile,"DefNum", iDefColumn);
	SaveRegKeyInt(hKey, csProfile, _T("DefNum"), iDefColumn);

	for (t = 0; t < iColumnData; t++)
	{
		cs.Format(_T("ColDef_id_%d"), t);
		//AfxGetApp()->WriteProfileInt(csProfile, cs, pColumnData[t].iId);
		SaveRegKeyInt(hKey, csProfile, cs, pColumnData[t].iId);

		cs.Format(_T("ColDef_align_%d"), t);
		//AfxGetApp()->WriteProfileInt(csProfile, cs, pColumnData[t].iAlign);
		SaveRegKeyInt(hKey, csProfile, cs, pColumnData[t].iAlign);

		cs.Format(_T("ColDef_width_%d"), t);
		//AfxGetApp()->WriteProfileInt(csProfile, cs, pColumnData[t].iWidth);
		SaveRegKeyInt(hKey, csProfile, cs, pColumnData[t].iWidth);

		cs.Format(_T("ColDef_image_%d"), t);
		//AfxGetApp()->WriteProfileInt(csProfile, cs, pColumnData[t].iImage);
		SaveRegKeyInt(hKey, csProfile, cs, pColumnData[t].iImage);

		cs.Format(_T("ColDef_dwdata_%d"), t);
		//AfxGetApp()->WriteProfileInt(csProfile, cs, pColumnData[t].dwData);
		SaveRegKeyInt(hKey, csProfile, cs, pColumnData[t].dwData);


		cs.Format(_T("ColDef_text_%d"), t);
		//AfxGetApp()->WriteProfileString(csProfile, cs, pColumnData[t].cText ? pColumnData[t].cText : "");
		SaveRegKeyStr(hKey, csProfile, cs, pColumnData[t].cText ? pColumnData[t].cText : _T(""));

		cs.Format(_T("ColDef_textdt_%d"), t);
		//AfxGetApp()->WriteProfileString(csProfile, cs, pColumnData[t].cTextDt ? pColumnData[t].cTextDt : "");
		SaveRegKeyStr(hKey, csProfile, cs, pColumnData[t].cTextDt ? pColumnData[t].cTextDt : _T(""));

		cs.Format(_T("ColDef_descr_%d"), t);
		//AfxGetApp()->WriteProfileString(csProfile, cs, pColumnData[t].cDescr ? pColumnData[t].cDescr : "");
		SaveRegKeyStr(hKey, csProfile, cs, pColumnData[t].cDescr ? pColumnData[t].cDescr : _T(""));

	}
}


bool CGfxColumnManager::LinkRecordset(const int iId, CDaoRecordset * ps, const int iLnk, const int iTxtLnk)
{
	int idx = FindColumnById(iId);
	if (idx >= 0)
	{
		pColumnData[idx].pSet = ps;
		pColumnData[idx].iLinkField = iLnk;
		pColumnData[idx].iTextField = iTxtLnk;
		pColumnData[idx].dwData |= fhComboBox;
		pColumnData[idx].dwData &= ~(fhEdit);
		return true;
	}
	return false;
}

/////////////////////////////////////////////////////////////////////////

BOOL CGfxColumnManager::SaveRegKeyInt(HKEY hKey_p,
							   LPCTSTR pszSubKey_p,
							   LPCTSTR pszValueName_p,
							   int Value_p) 
{
	ASSERT( pszSubKey_p != 0 ) ;
	ASSERT( pszValueName_p != 0 ) ;
	ASSERT( hKey_p != 0 ) ;

	HKEY hSubKey ;
	DWORD dwDisposition ;

	LONG lRet =	RegCreateKeyEx(
					hKey_p,					// handle of an open key 
					pszSubKey_p,			// address of subkey name 
					0,						// reserved 
					0,						// address of class string 
					REG_OPTION_NON_VOLATILE,// special options flag 
					KEY_WRITE,				// desired security access 
					0,						// address of key security structure 
					&hSubKey,				// address of buffer for opened handle  
					&dwDisposition 			// address of disposition value buffer 
				) ;

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegCreateKeyEx() failed.\n");
		return FALSE;
	}
	
	DWORD dwValue = (DWORD)Value_p;
	
	lRet = RegSetValueEx(
				hSubKey,				// handle of key to set value for
				pszValueName_p,			// address of value to set
				0,						// reserved
				REG_DWORD,				// flag for value type
				(unsigned char *)&dwValue, // address of value data
				sizeof(dwValue)			// size of value data
			);


	RegCloseKey(hSubKey) ;
	RegCloseKey(hKey_p) ;

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegSetValueEx() failed.\n");
		return FALSE ;
	}

	return TRUE ;

}

BOOL CGfxColumnManager::SaveRegKeyStr(HKEY hKey_p,
							   LPCTSTR pszSubKey_p,
							   LPCTSTR pszValueName_p,
							   TCHAR *Value_p) 
{
	ASSERT( pszSubKey_p != 0 ) ;
	ASSERT( pszValueName_p != 0 ) ;
	ASSERT( hKey_p != 0 ) ;

	HKEY hSubKey ;
	DWORD dwDisposition ;

	LONG lRet =	RegCreateKeyEx(
					hKey_p,					// handle of an open key 
					pszSubKey_p,			// address of subkey name 
					0,						// reserved 
					0,						// address of class string 
					REG_OPTION_NON_VOLATILE,// special options flag 
					KEY_WRITE,				// desired security access 
					0,						// address of key security structure 
					&hSubKey,				// address of buffer for opened handle  
					&dwDisposition 			// address of disposition value buffer 
				) ;

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegCreateKeyEx() failed.\n");
		return FALSE;
	}
	
	lRet = RegSetValueEx(
				hSubKey,				// handle of key to set value for
				pszValueName_p,			// address of value to set
				0,						// reserved
				REG_SZ,					// flag for value type

//-- by iknow... 2006.5.11 --//
				(LPBYTE)Value_p,		// address of value data
				(DWORD)(_tcslen(Value_p)*sizeof(TCHAR))		// size of value data
				//(unsigned char *)Value_p,
				//(DWORD)_tcslen(Value_p)			
//
			);


	RegCloseKey(hSubKey) ;
	RegCloseKey(hKey_p) ;

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegSetValueEx() failed.\n");
		return FALSE ;
	}

	return TRUE ;

}
/////////////////////////////////////////

int CGfxColumnManager::ReadRegKeyInt(HKEY hKey_p,
							   LPCTSTR pszSubKey_p,
							   LPCTSTR pszValueName_p,
							   int DefaultValue_p) 
{
	ASSERT( pszSubKey_p != 0 ) ;
	ASSERT( pszValueName_p != 0 ) ;
	ASSERT( hKey_p != 0 ) ;

	HKEY hSubKey ;
	LONG lRet =	RegOpenKeyEx(
						hKey_p,			// key handle at root level
						pszSubKey_p,	// path name of child key
						0,				// reserved
						KEY_READ,		// requesting read access
						&hSubKey		// address of key to be returned
					) ;
	
	if( lRet != ERROR_SUCCESS ) {
		TRACE0( "RegOpenKeyEx() failed.\n" ) ;
		return(DefaultValue_p);
	}

	DWORD dwMaxValueData;
	DWORD dwType;
	DWORD dwValue;

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					pszValueName_p,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					0,					// address of data buffer 
					&dwMaxValueData 	// address of data buffer size 
			);

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey( hSubKey );
		RegCloseKey(hKey_p);
		return(DefaultValue_p);
	}

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					pszValueName_p,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					//-- by iknow... 2006.5.10 --//
					(LPBYTE)&dwValue, // address of data buffer
					//(unsigned char *)&dwValue,
					&dwMaxValueData 	// address of data buffer size 
			);

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(hKey_p);
		return(DefaultValue_p);
	}

	RegCloseKey(hSubKey);
	RegCloseKey(hKey_p);

	return((int)dwValue);

}

CString CGfxColumnManager::ReadRegKeyStr(HKEY hKey_p,
							   LPCTSTR pszSubKey_p,
							   LPCTSTR pszValueName_p,
							   TCHAR *DefaultValue_p) 
{
	ASSERT( pszSubKey_p != 0 ) ;
	ASSERT( pszValueName_p != 0 ) ;
	ASSERT( hKey_p != 0 ) ;

	HKEY hSubKey ;
	LONG lRet =	RegOpenKeyEx(
						hKey_p,			// key handle at root level
						pszSubKey_p,	// path name of child key
						0,				// reserved
						KEY_READ,		// requesting read access
						&hSubKey		// address of key to be returned
					) ;
	
	if( lRet != ERROR_SUCCESS ) {
		TRACE0( "RegOpenKeyEx() failed.\n" ) ;
		return(DefaultValue_p);
	}

	DWORD dwMaxValueData;
	DWORD dwType;

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					pszValueName_p,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					0,					// address of data buffer 
					&dwMaxValueData 	// address of data buffer size 
			);

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey( hSubKey );
		RegCloseKey(hKey_p);
		return(DefaultValue_p);
	}

	TCHAR szValue[125];

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					pszValueName_p,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					//-- by iknow... 2006.5.10 --//
					(LPBYTE)szValue, // address of data buffer
					//(unsigned char *)szValue,
					&dwMaxValueData 	// address of data buffer size 
			);

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(hKey_p);
		return(DefaultValue_p);
	}

	RegCloseKey(hSubKey);
	RegCloseKey(hKey_p);

	CString rStr;
	rStr =  szValue;	// x64...

	return(rStr);

}

//////////////////////////////////////////////////////
