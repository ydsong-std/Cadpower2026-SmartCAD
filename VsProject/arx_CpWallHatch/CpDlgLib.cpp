#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpDlgLib.h"


//#include "xac.h"	//-- by iknow... 2006.6.9 --// CommonArx의 xac.h 로 통합..
//#include "CpRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif

void dlgSetLtypeList(CDialog* pDlg,int nID,CString& style)
{
	CComboBox* pCombo=(CComboBox*)pDlg->GetDlgItem(nID);
	
	AcDbLinetypeTable *pLtypeTable;
    acdbCurDwg()->getLinetypeTable(pLtypeTable,AcDb::kForRead);
    
    AcDbLinetypeTableIterator *pIterator;
    pLtypeTable->newIterator(pIterator);
    
    AcDbLinetypeTableRecord *pLtypeTableRecord;
    TCHAR *pLtypeName; 
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLtypeTableRecord, AcDb::kForRead);
        pLtypeTableRecord->getName(pLtypeName);
		pCombo->InsertString(-1, pLtypeName);		
        pLtypeTableRecord->close();
		
        free(pLtypeName);
    }
    delete pIterator;
    pLtypeTable->close();	

	int nSelect=pCombo->FindStringExact(-1,(const TCHAR*)style); 
	if(nSelect==LB_ERR)	nSelect=pCombo->FindStringExact(-1,_T("ByLayer")); 
    
	pCombo->SetCurSel(nSelect);
}

void dlgSetLayerList(CDialog* pDlg,int nID,CString& style)
{
	CComboBox* pCombo=(CComboBox*)pDlg->GetDlgItem(nID);
	
	AcDbLayerTable *pLayerTable;
    acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
    
    AcDbLayerTableIterator *pIterator;
    pLayerTable->newIterator(pIterator);
    
    AcDbLayerTableRecord *pLayerTableRecord;
    TCHAR *pLayerName; 
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLayerTableRecord, AcDb::kForRead);
        pLayerTableRecord->getName(pLayerName);
		pCombo->InsertString(-1, pLayerName);		
        pLayerTableRecord->close();
		
        free(pLayerName);
    }
    delete pIterator;
    pLayerTable->close();	

	int nSelect=pCombo->FindStringExact(-1,(const TCHAR*)style); 
	if(nSelect==LB_ERR)	nSelect=pCombo->FindStringExact(-1,_T("0")); 
    
	pCombo->SetCurSel(nSelect);
}

void dlgSetTextStyleList(CDialog* pDlg,int nID,CString& style)
{
	CComboBox* pCombo=(CComboBox*)pDlg->GetDlgItem(nID);
	
	AcDbTextStyleTable *pTextStyleTable;
    acdbCurDwg()->getTextStyleTable(pTextStyleTable,AcDb::kForRead);
    
    AcDbTextStyleTableIterator *pIterator;
    pTextStyleTable->newIterator(pIterator);
    
    AcDbTextStyleTableRecord *pTextStyleTableRecord;
    TCHAR *pStyleName; 
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pTextStyleTableRecord, AcDb::kForRead);
        pTextStyleTableRecord->getName(pStyleName);
		pCombo->InsertString(-1, pStyleName);		
        pTextStyleTableRecord->close();
		
        free(pStyleName);
    }
    delete pIterator;
    pTextStyleTable->close();	

	int nSelect=pCombo->FindStringExact(-1,(const TCHAR*)style); 
	if(nSelect==LB_ERR)	nSelect=pCombo->FindStringExact(-1,_T("STANDARD")); 
    
	pCombo->SetCurSel(nSelect);
}

void dlgSetDimStyleList(CDialog* pDlg,int nID,CString& style)
{
	CComboBox* pCombo=(CComboBox*)pDlg->GetDlgItem(nID);
	
	AcDbDimStyleTable *pDimStyleTable;
    acdbCurDwg()->getDimStyleTable(pDimStyleTable,AcDb::kForRead);
    
    AcDbDimStyleTableIterator *pIterator;
    pDimStyleTable->newIterator(pIterator);
    
    AcDbDimStyleTableRecord *pDimStyleTableRecord;
    TCHAR *pStyleName; 
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pDimStyleTableRecord, AcDb::kForRead);
        pDimStyleTableRecord->getName(pStyleName);
		pCombo->InsertString(-1, pStyleName);		
        pDimStyleTableRecord->close();
		
        free(pStyleName);
    }
    delete pIterator;
    pDimStyleTable->close();	

	int nSelect=pCombo->FindStringExact(-1,(const TCHAR*)style); 
	if(nSelect==LB_ERR)	nSelect=pCombo->FindStringExact(-1,_T("STANDARD")); 
    
	pCombo->SetCurSel(nSelect);
}


CString dlgColorToString(int color)
{
	CString strColor;
    switch(color){
		case   0: strColor = _T("ByBlock"); break;	// x64...
		case   1: strColor = _T("Red"); break; 
		case   2: strColor = _T("Yellow"); break; 
		case   3: strColor = _T("Green"); break; 
		case   4: strColor = _T("Cyan"); break; 
		case   5: strColor = _T("Blue"); break; 
		case   6: strColor = _T("Magenta"); break; 
		case   7: strColor = _T("White"); break; 
		case 256: strColor = _T("ByLayer"); break; 
		default : strColor.Format(_T("%d"),color); break; 
    }
	return strColor;
}

double dlgGetDoubleValue(CDialog* pDlg,int nID)
{
	CString tempStr;
	tempStr=dlgGetWindowText(pDlg,nID);
	tempStr.TrimLeft();
	tempStr.TrimRight();
	return _tstof((LPCTSTR)tempStr);		
}
void dlgMoveWindow(CDialog* pDlg,int nID,int dx,int dy)
{
	CWnd* pWnd=(CWnd*)pDlg->GetDlgItem(nID);
	CRect rect;
	pWnd->GetWindowRect(rect);	
	rect.OffsetRect(dx,dy);

	pDlg->ScreenToClient(rect);
	pWnd->MoveWindow(rect);
}

void dlgShowWindow(CDialog* pDlg,int nID,BOOL bCmdShow)
{
	CWnd* pWnd=(CWnd*)pDlg->GetDlgItem(nID);
	if(bCmdShow) pWnd->ShowWindow(SW_SHOW);
	else	pWnd->ShowWindow(SW_HIDE);
}

void dlgSetWindowText(CDialog* pDlg,int nID,const TCHAR* text) 
{
	CWnd* pWnd=(CWnd*)pDlg->GetDlgItem(nID);
	pWnd->SetWindowText(text);
}

void dlgSetWindowText(CDialog* pDlg,int nID,CString& text)
{
	CWnd* pWnd=(CWnd*)pDlg->GetDlgItem(nID);
	pWnd->SetWindowText(text);
}

CString dlgGetWindowText(CDialog* pDlg,int nID)
{
	CString text;
	CWnd* pWnd=(CWnd*)pDlg->GetDlgItem(nID);
	pWnd->GetWindowText(text);
	return text;
}

void dlgEnableWindow(CDialog* pDlg,int nID,BOOL mode)
{
	CWnd* pWnd=(CWnd*)pDlg->GetDlgItem(nID);		
	pWnd->EnableWindow(mode);
}


void dlgComboSetCurSel(CDialog* pDlg,int nID,int cIndex)
{
	CComboBox* pCombo=(CComboBox*)pDlg->GetDlgItem(nID);
	if(cIndex<pCombo->GetCount()){
		pCombo->SetCurSel(cIndex);
	}
}

void dlgButtonSetCheck(CDialog* pDlg,int nID,BOOL mode)
{
	CButton* pButton=(CButton*)pDlg->GetDlgItem(nID);
	pButton->SetCheck(mode);
}




