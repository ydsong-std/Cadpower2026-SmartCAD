#include "stdafx.h"
#include "CpUtLIb.h"

#include <direct.h>

//////////////////////////////////////////////////////////////////////////

// 콤보
void SetComboSel(CWnd* pWnd, int id, LPCTSTR str)
{
	if (pWnd==NULL)	  return;
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);

	int index = pCombo->FindStringExact(0, str);
	if (index==-1)
	{
		pCombo->AddString(str);
		pCombo->SetCurSel(pCombo->GetCount()-1);
	}
	else 
		pCombo->SetCurSel(index);
}

CString GetComboSel(CWnd* pWnd, int id)
{
	CString strVal(_T(""));
	if (pWnd==NULL)	  return strVal;

	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (pCombo)
	{
		int index = pCombo->GetCurSel();
		if (index==-1)
			pCombo->GetWindowText(strVal);
		else
			pCombo->GetLBText(index, strVal);
	}
	return strVal;
}

void InitCombo(CWnd* pWnd, int id)
{
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (pCombo)
	{
		while(pCombo->GetCount())
			pCombo->DeleteString(0);
	}
}

BOOL HasCombo(CWnd* pWnd, int id, LPCTSTR str)
{
	CComboBox* pCombo;
	pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	
	int index = pCombo->FindStringExact(0, str);
	if (index==-1)
		return FALSE;
	else
		return TRUE;
}

void SetComboData(CWnd* pWnd, int id, CStringArray& rArray, bool bInit)
{
	if (pWnd==NULL)	  return;

	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (pCombo==NULL)	return;

	if (bInit)
	{
		while(pCombo->GetCount())
			pCombo->DeleteString(0);
	}

	CString str;
	for (int i=0; i<rArray.GetCount(); i++)
	{
		str = rArray.GetAt(i);
		if (str.GetLength())
		{
			pCombo->AddString(str);
		}
	}
}


//////////////////////////////////////////////////////////////////////////

void SetWndData(CWnd* pWnd, int id, LPCTSTR str)
{		
	if (pWnd!=NULL)
		pWnd->SetDlgItemText(id, str);
}

BOOL GetWndData(CWnd* pWnd, int id, CString& sval)
{
	if (pWnd==NULL)	  return false;

	pWnd->GetDlgItemText(id, sval);
	return true;
}

void SetWndData(CWnd* pWnd, int id, int val)
{
	TCHAR szBuf[_MAX_PATH] = {0};
	_stprintf(szBuf, _T("%d"), val);

	SetWndData(pWnd, id, szBuf);
}

BOOL GetWndData(CWnd* pWnd, int id, int& val)
{
	CString strVal;
	BOOL bRet = GetWndData(pWnd, id, strVal);
	val = _ttoi(strVal);
	return bRet;
}	

void SetWndData(CWnd* pWnd, int id, double val)
{
	TCHAR szBuf[_MAX_PATH] = {0};
	_stprintf(szBuf, _T("%f"), val);

	SetWndData(pWnd, id, szBuf);
}

BOOL GetWndData(CWnd* pWnd, int id, double& val)
{
	CString strVal;
	BOOL bRet = GetWndData(pWnd, id, strVal);
	val = _tstof(strVal);
	return bRet;
}	
		
//////////////////////////////////////////////////////////////////////////


void SetCheckData(CWnd* pWnd, int id, int nVal)
{
	if (pWnd==NULL)	  return;
	CButton* pButton = (CButton*)pWnd->GetDlgItem(id);
	if (pButton)
		pButton->SetCheck(nVal);
}

int GetCheckData(CWnd* pWnd, int id)
{
	int nRet = -1;
	if (pWnd==NULL)	  return nRet;
	CButton* pButton = (CButton*)pWnd->GetDlgItem(id);
	if (pButton)
		nRet = pButton->GetCheck();
	return nRet;
}				

//////////////////////////////////////////////////////////////////////////

void GetListCtrlData(CListCtrl* pListCtrl, int isub, CStringArray& rArray)
{
	if (pListCtrl==NULL)	  return;

	CString str;
	int CNT= pListCtrl->GetItemCount();
	for (int in=0; in<CNT; in++)
	{
		str = pListCtrl->GetItemText(in, isub);
		rArray.Add(str);
	}
}


//////////////////////////////////////////////////////////////////////////

void DlgCtrlMove(CWnd* pWnd, int x, int y, int width, int height)
{
	if (!pWnd || !pWnd->m_hWnd)
		return;

	CRect rc;
	pWnd->GetWindowRect(&rc);
	height = (height==-1 ? rc.Height() : height);
	width = (width==-1 ? rc.Width() : width);
	pWnd->MoveWindow(x, y, width, height);
}


void DlgCtrlOffset(CWnd* pParent, int id, int offX, int offY)
{
	CWnd* pWnd = pParent->GetDlgItem(id);
	if (!pWnd || !pWnd->m_hWnd)
		return;

	CRect rc;
	pWnd->GetWindowRect(&rc);
	pParent->ScreenToClient(&rc);
	int width = rc.Width();
	int height = rc.Height();

	pWnd->MoveWindow(rc.left + offX, rc.top + offY, width, height);
}

//////////////////////////////////////////////////////////////////////////



BOOL DeleteFolder(LPCTSTR lpszTarget)
{
	SHFILEOPSTRUCT FileOp = {0};
	TCHAR szTemp[MAX_PATH] = {0};
	_tcscpy(szTemp, lpszTarget);
	szTemp[_tcslen(szTemp) + 1] = NULL;		// NULL문자가 두개 들어가야 한다.

	FileOp.hwnd = NULL;
	FileOp.wFunc = FO_DELETE;
	FileOp.pFrom = szTemp;	//	FileOp.pFrom = NULL;
	FileOp.pTo = NULL;
	FileOp.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI; // 확인메시지가 안뜨도록 설정
	FileOp.fAnyOperationsAborted = false;
	FileOp.hNameMappings = NULL;
	FileOp.lpszProgressTitle = NULL;

	SHFileOperation(&FileOp);
	return true;
}		 

BOOL CopyFolder(LPCTSTR lpszSource, LPCTSTR lpszTarget)
{
	SHFILEOPSTRUCT FileOp = {0};

	TCHAR szSrc[MAX_PATH] = {0};
	_tcscpy(szSrc, lpszSource);
	szSrc[_tcslen(szSrc) + 1] = NULL;		// NULL문자가 두개 들어가야 한다.

	TCHAR szTgt[MAX_PATH] = {0};
	_tcscpy(szTgt, lpszTarget);
	szTgt[_tcslen(szTgt) + 1] = NULL;		// NULL문자가 두개 들어가야 한다.

	FileOp.hwnd = NULL;
	FileOp.wFunc = FO_COPY;
	FileOp.pFrom = szSrc;	//	FileOp.pFrom = NULL;
	FileOp.pTo = szTgt;		//	FileOp.pTo = NULL;
	FileOp.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI; // 확인메시지가 안뜨도록 설정
	FileOp.fAnyOperationsAborted = false;
	FileOp.hNameMappings = NULL;
	FileOp.lpszProgressTitle = NULL;

	SHFileOperation(&FileOp);
	return true;
}

void MakeDir(CString Path)
{
	TCHAR drive[_MAX_DRIVE]={0};
	TCHAR dir[_MAX_DIR]={0};
	TCHAR fname[_MAX_FNAME]={0};
	TCHAR ext[_MAX_EXT]={0};

	if (Path.Right(1)==_T("\\")) Path = Path.Left(Path.GetLength()-1);
	_tsplitpath(Path, drive, dir, fname, ext);
	if (dir[0]) {
		CString mPath;
		mPath.Format(_T("%s%s"), drive, dir);
		MakeDir(mPath);
		_tmkdir(Path);
	}
}

CString xxGetFileTitle(LPCTSTR lpszFilePath)
{
	TCHAR szDrive[_MAX_DRIVE] = {0};
	TCHAR szPath[_MAX_PATH] = {0};
	TCHAR szFilename[_MAX_FNAME] = {0};
	TCHAR szExt[_MAX_EXT] = {0};
	_tsplitpath(lpszFilePath, szDrive, szPath, szFilename, szExt);
	return CString(szFilename);
}


