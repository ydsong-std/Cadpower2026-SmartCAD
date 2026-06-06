// ComboLayer.cpp : implementation file
//

#include "stdafx.h"
#include "ComboLayer.h"
//#include <fstream.h> // blocked for R16..
#include <dbmain.h>
#include <dbsymtb.h>
//#include "cpreg.h" // blocked by lado

/////////////////////////////////////////////////////////////////////////////
// CComboLayer

CComboLayer::CComboLayer()
{
	m_pBtnColor = NULL;
	m_pStatic = NULL;
}

CComboLayer::~CComboLayer()
{
}


BEGIN_MESSAGE_MAP(CComboLayer, CComboBox)
	//{{AFX_MSG_MAP(CComboLayer)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboLayer message handlers


void CComboLayer::Init(CString csCurLayerName,
					   int  iEntityColor,
					   UINT idBtnColor,
					   UINT idStaticByLayer,
					   CWnd *pParant)
{
	m_pParant = pParant;
	if (idBtnColor != NULL) {
		m_pBtnColor = (CButtonColor *)pParant->GetDlgItem(idBtnColor);
		m_pBtnColor->Attach(idBtnColor, pParant);
	}

	if (idStaticByLayer != NULL) 
		m_pStatic = (CWnd *)pParant->GetDlgItem(idStaticByLayer);
/*
	CPReg cpReg;
	CString csFilePath = cpReg.Location();
	if (csFilePath.Right(1) != "\\") csFilePath += "\\";
	csFilePath += "Info\\default.lah";

	CString csTitle;
	CString csLayerName;
	int iColor;
	CString csLineType;
	int id;

	if (!csFilePath.IsEmpty()) 
	{
		ifstream fin;
		fin.open(csFilePath);
		if (fin.good())
		{
			char buf[100], ch;
			bool ok = true;
			while (ok)
			{
				fin.get(buf, 100).get(ch);
				if (strlen(buf) == 0) { ok = false; break; }
				SpliteString(buf, csTitle, csLayerName, iColor, csLineType); 
				if (!csLayerName.IsEmpty())
				{
					id = FindString(-1, csLayerName);
					if (id == CB_ERR)
					{
						id = AddString(csLayerName);
						SetItemData(id, (DWORD_PTR)iColor);		//-- by iknow... 2007.5.2 --// x64 Migration
					}
				}
			}
			fin.close();
		}
	}
*/ // blocked by lado
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}

	CString csLayerName; // added by lado
	int iColor; // added by lado
	int id; // added by lado	
	int icol;
	TCHAR* szName;
	AcCmColor color;
	AcDbLayerTableRecord* pRecord;

	for( ; !pIter->done(); pIter->step()) 
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}

		pRecord->getName(szName);
		csLayerName = szName;
		free(szName);
		color = pRecord->color();
		iColor = color.colorIndex();
		pRecord->close();

		if (!csLayerName.IsEmpty())
		{
			id = FindString(-1, csLayerName);
			if (id == CB_ERR){
				id = AddString(csLayerName);
				SetItemData(id, (DWORD_PTR)iColor);		//-- by iknow... 2007.5.2 --// x64 Migration
			}
			else {
				icol = (int)GetItemData(id);
				if (iColor != icol) SetItemData(id, (DWORD_PTR)iColor);		//-- by iknow... 2007.5.2 --// x64 Migration
			}
		}
	}
	delete pIter;
	pTable->close();

	id = 0;
	id = FindString(-1, csCurLayerName);
	if (id == CB_ERR) id = 0;
	SetCurSel(id);
	GetLBText(id, m_csLayerName);
	m_iLayerColor = (int)GetItemData(id);

	SetColor(iEntityColor);

}

void CComboLayer::SpliteString(CString csString,
							   CString &csTitle,
							   CString &csLayerName, 
							   int &iColor,
							   CString &csLineType) 
{
	csTitle.Empty();
	csLayerName.Empty();
	csLineType.Empty();
	iColor = 0;

	TCHAR *SourceStr = csString.GetBuffer(csString.GetLength());
	int len = _tcslen(SourceStr);
	if (len == 0) return;

	TCHAR szTitle[40];
	TCHAR szName[40];
	TCHAR szColor[20];
	TCHAR szLine[20];
//-- by iknow... 2006.5.11 --//	unicode...
	memset(szTitle, _T('\0'), sizeof(szTitle));
	memset(szName, _T('\0'), sizeof(szName));
	memset(szColor, _T('\0'), sizeof(szColor));
	memset(szLine, _T('\0'), sizeof(szLine));
	//memset(szTitle, _T('\0'), 40);
	//memset(szName, _T('\0'), 40);
	//memset(szColor, _T('\0'), 20);
	//memset(szLine, _T('\0'), 20);
//
	int i;
	for (i = 0; i < len; i++) {
		if (i < 36) szTitle[i] = SourceStr[i];
		else if (i >= 36 && i < 51) szName[i - 36] = SourceStr[i];
		else if (i >= 51 && i < 63) szColor[i - 51] = SourceStr[i];
		else if (i >= 63) szLine[i - 63] = SourceStr[i];
	}

	len = _tcslen(szTitle);
	for (i = len - 1; i >= 0; i--) {
		if (szTitle[i] == _T(' ')) szTitle[i] = _T('\0');
		else break;
	}

	len = _tcslen(szName);
	for (i = len - 1; i >= 0; i--) {
		if (szName[i] == _T(' ')) szName[i] = _T('\0');
		else break;
	}

	len = _tcslen(szColor);
	for (i = len - 1; i >= 0; i--) {
		if (szColor[i] == _T(' ')) szColor[i] = _T('\0');
		else break;
	}

	len = _tcslen(szLine);
	for (i = len - 1; i >= 0; i--) {
		if (szLine[i] == _T(' ')) szLine[i] = _T('\0');
		else break;
	}

	csTitle = szTitle;
	csLayerName = szName;
	csLineType = szLine;
	iColor = _ttoi(szColor);

}

void CComboLayer::OnSelchange() 
{
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) m_csLayerName.Empty();

	GetLBText(nIndex, m_csLayerName);
	m_iLayerColor = (int)GetItemData(nIndex);
	SetColor(m_iLayerColor);

	m_pParant->SendMessage(WM_COMBOLAYER_SELCHANGE, (WPARAM)this,
		(LPARAM)m_csLayerName.GetBuffer(m_csLayerName.GetLength()));

}

void CComboLayer::SetColor(int iColor)
{
	if (iColor == 0 || iColor == 256) 
		 m_iColor = m_iLayerColor;
	else m_iColor = iColor;

	m_pParant->SendMessage(WM_LAYERCOLOR_SELCHANGE, 
		(WPARAM)this, (LPARAM)m_iColor);

	if (m_pStatic) {
		if (m_iColor == m_iLayerColor) {
			m_pStatic->ShowWindow(SW_SHOW);
			m_pStatic->SetWindowText(_T("bylayer"));
		}
		else m_pStatic->ShowWindow(SW_HIDE);
	}
	if (m_pBtnColor)
	{
		COLORREF color;
		color = acedGetRGB(m_iColor);
		m_pBtnColor->SetBkColor(color);
	}

}

