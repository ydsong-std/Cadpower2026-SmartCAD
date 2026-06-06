#include "stdafx.h"
//#include "RG_DlgUtil.h"

//--- 실수, 정수 설정

void rg_SetDlgData(CWnd* pWnd, int id, double rval, int iDigit, UNITS* pUnits)
{
	CString sbuf;
	if (pUnits)
		sbuf = rg_strUnitValue(rval, 2, *pUnits);
	else
		sbuf = rg_strFtos(rval, iDigit);
	pWnd->SetDlgItemText(id, sbuf);
}

//--- 문자설정

void rg_SetDlgData(CWnd* pWnd, int id, LPCTSTR str)
{
	pWnd->SetDlgItemText(id, str);
}

//--- 콤보설정


BOOL rg_HasCombo(CWnd* pWnd, int id, LPCTSTR str)
{
	CComboBox* pCombo;
	pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	
	int index = pCombo->FindStringExact(0, str);
	if (index==-1)
		return FALSE;
	else
		return TRUE;
}


void rg_SetCombo(CWnd* pWnd, int id, LPCTSTR str)
{
	CComboBox* pCombo;
	pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	
	int index = pCombo->FindStringExact(0, str);
	if (index==-1)
	{
		pCombo->AddString(str);
		pCombo->SetCurSel(pCombo->GetCount()-1);
	}
	else pCombo->SetCurSel(index);
	
}


//--- 콤보설정

void rg_SetCombo(CWnd* pWnd, int id, double rval, int iDigit, UNITS* pUnits)
{
	CString sbuf;
	if (pUnits)
		sbuf = rg_strUnitValue(rval, 2, *pUnits);
	else
		sbuf = rg_strFtos(rval, iDigit);
	rg_SetCombo(pWnd, id, sbuf);
}

//--- Combo

void rg_SetComboEnum(CWnd* pWnd, int id, int start, int end, int offset, LPCTSTR sformat)
{
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (!pCombo)
		return;

	CString str;
	for (int in=start; in<=end; in+=offset)
	{
		str.Format(sformat, in);
		pCombo->AddString(str);
	}
}


void rg_SetComboEnum(CWnd* pWnd, int id, int start, int end, LPCTSTR sformat)
{
	rg_SetComboEnum(pWnd, id, start, end, 1, sformat);
}

//--- Combo

void rg_SetComboList(CWnd* pWnd, int id, RgStringArray* pList, BOOL bInit)
{
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (pCombo)
	{
		if (bInit)
		{
			while(pCombo->GetCount())
				pCombo->DeleteString(0);
		}
		if (pList)
		{
			CString str;
			for (int in=0; in<pList->Length(); in++)
			{
				str = pList->At(in);
				if (str.GetLength())
					pCombo->AddString(str);
			}
		}
	}
}

//--- Combo

void rg_SetComboIndex(CWnd* pWnd, int id, int index)
{
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (pCombo)
		pCombo->SetCurSel(index);
}


void rg_DeleteAllCombo(CWnd* pWnd, int id)
{
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (pCombo)
	{
		while(pCombo->GetCount())
			pCombo->DeleteString(0);
	}
}

//--- 정수형

BOOL rg_GetDlgData(CWnd* pWnd, int id, int& ival)
{
	CString sbuf;
	pWnd->GetDlgItemText(id, sbuf);
	ival = rg_atoi(sbuf);
	return true;
}

//--- 실수형

BOOL rg_GetDlgData(CWnd* pWnd, int id, double& rval, UNITS* pUnits)
{
	CString sbuf;
	pWnd->GetDlgItemText(id, sbuf);
	if (sbuf=="VAR")
	{
		rval=-1;
		return true;
	}
	else if (pUnits)
		return rg_convUnitValue(sbuf, rval, *pUnits);
	else
		rval = rg_atof(sbuf);
	return true;
}

//--- 문자형

BOOL rg_GetDlgData(CWnd* pWnd, int id, CString& sval)
{
	pWnd->GetDlgItemText(id, sval);
	return true;
}

//--- 문자형, Mutiline (CEdit형 이어야 함)

BOOL rg_GetDlgData(CWnd* pWnd, int id, RgStringArray& slist)
{
	CString sbuf;
	pWnd->GetDlgItemText(id, sbuf);
	rg_strsplit(sbuf, slist, _T('\n'));

	CString str;
	for (int in=0; in<slist.Length(); in++)
	{
		str = slist[in];
		if (str.Right(1)==_T("\r"))
			slist[in] = str.Mid(0, str.GetLength()-1);
	}
	return true;
}

//--- Combo

BOOL rg_GetDlgData(CComboBox* pCombo, double& rval, UNITS* pUnits)
{
	CString sbuf;
	int index = pCombo->GetCurSel();
	if (index==-1)
		pCombo->GetWindowText(sbuf);
	else
		pCombo->GetLBText(index, sbuf);

	if (pUnits)
		return rg_convUnitValue(sbuf, rval, *pUnits);
	else
		rval = rg_atof(sbuf);
	return true;
}

//--- Combo

BOOL rg_GetCombo(CWnd* pWnd, int id, CString& sval)
{
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (!pCombo)
		return false;

	int index = pCombo->GetCurSel();
	if (index==-1)
		pCombo->GetWindowText(sval);
	else
		pCombo->GetLBText(index, sval);
	return true;
}

//--- Combo

BOOL rg_GetCombo(CWnd* pWnd, int id, int& ival)
{
	CString sval;
	if (!rg_GetCombo(pWnd, id, sval))
		return false;
	ival = rg_atoi(sval);
	return true;
}

//--- Combo

int rg_GetComboIndex(CWnd* pWnd, int id)
{
	CComboBox* pCombo = (CComboBox*)pWnd->GetDlgItem(id);
	if (!pCombo)
		return false;
	return pCombo->GetCurSel();
}

//--- CListCtrl

void rg_GetListCtrl(CListCtrl* pListCtrl, int isub, RgStringArray& slist)
{
	CString str;
	int CNT= pListCtrl->GetItemCount();
	for (int in=0; in<CNT; in++)
	{
		str = pListCtrl->GetItemText(in, isub);
		str.MakeLower();
		slist.Append(str);
	}
}


void rg_SetTabInsert(CWnd* pWnd, int id, int index, LPCTSTR sString)
{
	CTabCtrl* pTab = (CTabCtrl*)pWnd->GetDlgItem(id);
	if(!pTab)
		return;

	pTab->InsertItem(index, sString);
}

//--- Button Check 설정

void rg_SetButtonCheck(CWnd* pWnd, int id, int check)
{
	CButton* pButton;
	pButton = (CButton*)pWnd->GetDlgItem(id);
	pButton->SetCheck(check);
}

//--- Check 상태이면 check에 value 적용

BOOL rg_GetButtonCheck(CWnd* pWnd, int id, int* pCheck, int value)
{
	CButton* pButton;
	pButton = (CButton*)pWnd->GetDlgItem(id);
	if (pButton->GetCheck())
	{
		if (pCheck)
			*pCheck = value;
		return true;
	}
	return false;
}


//////////////////////////////////////////////////////////////////////////////
///

void rg_MoveControl(CWnd* pWnd, int x, int y, int width, int height)
{
	if (!pWnd || !pWnd->m_hWnd)
		return;

	CRect rc;
	pWnd->GetWindowRect(&rc);
	height = (height==-1 ? rc.Height() : height);
	width = (width==-1 ? rc.Width() : width);
	pWnd->MoveWindow(x, y, width, height);
}


void rg_OffsetControl(CWnd* pParent, int id, int offX, int offY)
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


