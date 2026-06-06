// TextConvDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TextConvDlg.h"
#include "HanConv.h"
#include "utility.h"
#include <dbsymtb.h>
#include <dbents.h>
#include "acdocman.h"

//#include "cpReg.h"
//#include "CpVersion.h" // modified by lado


//#ifdef _DEBUG
//#define new DEBUG_NEW
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#endif

#ifndef WM_ACAD_MFC_BASE
#define WM_ACAD_MFC_BASE        (1000)
#endif

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
#endif

extern bool startTextConvDlg();
extern bool endTextConvDlg();
//extern void sendCommandToAutoCAD(CString cmd);

TCHAR *HanCodeDesc[] = {  
	_T("정보없음"),  
	_T("KS완성형"),  
	_T("상용조합형"),  
	_T("KS조합형"),  
	_T("삼성조합형"),  
	_T("금성조합형"),  
	_T("도깨비II조합형"), 
	_T("진한글조합형"),  
	_T("KOSDIC")  
}; 


//////////////////////////////////////////////////////////////////////////////
static int CALLBACK FindFontFunc(ENUMLOGFONT* lpelf, NEWTEXTMETRIC* lpntm,
								 int nFontType, LPARAM lParam)
{
	if (_tcscmp((TCHAR *)lpelf->elfStyle, _T("Regular")) == 0) 
		memcpy((LOGFONT *)lParam, &lpelf->elfLogFont, sizeof(LOGFONT));
	return(TRUE);
}
//////////////////////////////////////////////////////////////////////////////
int CompareFontStyle(void *pStyle1, void *pStyle2)
{
	tSTYLE *ps1 = (tSTYLE *)pStyle1;
	tSTYLE *ps2 = (tSTYLE *)pStyle2;
	return(ps1->name.CompareNoCase(ps2->name));
}
/////////////////////////////////////////////////////////////////////////////
// CTextConvDlg dialog


CTextConvDlg::CTextConvDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTextConvDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTextConvDlg)
	m_bCheckName = TRUE;
	//}}AFX_DATA_INIT
}


void CTextConvDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTextConvDlg)
	DDX_Control(pDX, IDC_CHECK_ALL, m_CheckAll);
	DDX_Control(pDX, IDC_STATIC_MSG, m_StaticMsg);
	DDX_Control(pDX, IDC_COMBO2, m_ComboBigFont);
	DDX_Control(pDX, IDC_COMBO1, m_ComboUniFont);
	DDX_Control(pDX, IDC_LIST1, m_ListCtrl);
	DDX_Control(pDX, IDC_BUTTON_CONVERT, m_BtnConvert);
	DDX_Check(pDX, IDC_CHECK_NAME, m_bCheckName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTextConvDlg, CDialog)
	//{{AFX_MSG_MAP(CTextConvDlg)
	ON_WM_CLOSE()
	ON_WM_SYSCOMMAND()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST1, OnItemchangedList1)
	ON_BN_CLICKED(IDC_BUTTON_CONVERT, OnButtonConvert)
	ON_BN_CLICKED(IDC_CHECK_ALL, OnCheckAll)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_MESSAGE(WM_COMBOBIGFONT_SELCHANGE, OnBigFontSelChange)
	ON_MESSAGE(WM_COMBOUNIFONT_SELCHANGE, OnUniFontSelChange)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
//	CTextConvDlg::onAcadKeepFocus()
//
//	This function gets called repeatedly whenever the mouse is moved over
//	the AutoCAD window.
//

//afx_msg LONG CTextConvDlg::onAcadKeepFocus(UINT, LONG) // 2007.1 x64 Migration
//{
//	return TRUE;
//}

afx_msg void CTextConvDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	CDialog::OnSysCommand(nID, lParam);
	if (nID == SC_CLOSE) OnClose();
}

/////////////////////////////////////////////////////////////////////////////
// CTextConvDlg message handlers

BOOL CTextConvDlg::Create(CWnd* pParent) 
{
	return CDialog::Create(CTextConvDlg::IDD, pParent);
}

void CTextConvDlg::OnClose() 
{
	m_StyleList.FreeAll();
	endTextConvDlg();
}

BOOL CTextConvDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_ComboUniFont.Init(_T(""), IDC_COMBO2, this); 
	m_ComboBigFont.Init(_T(""), this); 
	
	CRect rect;
	m_ListCtrl.GetWindowRect(&rect);

	int num_columns = 4;
	TCHAR *ColumnLabel[] = {	_T("Style"), _T("UniFont"), _T("BigFont"), _T("한글코드") }; 
	int ColumnFmt[] = { LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_LEFT };
	int ColumnWidth[] = { 70, 140, 140, 150 };

	m_ImageList = new CImageList;
	m_ImageList->Create(IDB_BITMAP_DUMMY, 1, 1, RGB(255,0,255));
	m_ListCtrl.SetImageList(m_ImageList, LVSIL_SMALL);

	m_ListCtrl.SetFullRowSel(TRUE);

	while (m_ListCtrl.DeleteColumn(0));

	LV_COLUMN lvc;
	lvc.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;

	for(int i = 0; i < num_columns; i++)
	{
		lvc.iSubItem = i;
		lvc.pszText = ColumnLabel[i];
		lvc.cx = ColumnWidth[i];
		lvc.fmt = ColumnFmt[i];
		m_ListCtrl.InsertColumn(i,&lvc);
	}

	MakeTextStyleList(0);

	if (m_StyleList.Count() == 0) {
		m_BtnConvert.EnableWindow(FALSE);
		m_StaticMsg.ShowWindow(SW_SHOW);
		m_ListCtrl.ShowWindow(SW_HIDE);
	}
	else {
		m_BtnConvert.EnableWindow(TRUE);
		m_StaticMsg.ShowWindow(SW_HIDE);
		m_ListCtrl.ShowWindow(SW_SHOW);
		tSTYLE *pStyle = m_StyleList.Top();
		while (pStyle)
		{
			PutDataListItem(m_StyleList.CurNo(), pStyle, true);
			pStyle = m_StyleList.Next();
		}
	}

	return TRUE;
}

void CTextConvDlg::PutDataListItem(const int index, tSTYLE *pStyle, const bool bInsert)
{
	if (pStyle == NULL) return;
	CString name, unifont, bigfont, codes;
	
	name = pStyle->name;
	
	unifont = pStyle->unifont;
	if (!pStyle->newunifont.IsEmpty()) {
		unifont += _T("->"); 
		unifont += pStyle->newunifont;
		if (pStyle->newunifont.Find(_T(".shx")) == -1) { 
			//new unifont가 true type font이면 new bigfont를 지운다.
			pStyle->newbigfont.Empty();
			pStyle->newhancode = 1;
		}
	}

	bigfont.Empty();
	if (!pStyle->bigfont.IsEmpty())
	{
		bigfont = pStyle->bigfont;
		if (!pStyle->newbigfont.IsEmpty()) {
			bigfont += _T("->"); 
			if (!pStyle->newunifont.IsEmpty()) {
				if (pStyle->newunifont.Find(_T(".shx")) == -1) { 
					pStyle->newhancode = 1;
					bigfont += _T("삭제"); 
				}
				else bigfont += pStyle->newbigfont;
			}
			else bigfont += pStyle->newbigfont;
		}
		else if (pStyle->newbigfont.IsEmpty() && bInsert == false) {
			if (pStyle->newunifont.Find(_T(".shx")) == -1) { 
				pStyle->newhancode = 1;
				bigfont += _T("->삭제"); 
			}
		}
	}
	else {
		if (!pStyle->newbigfont.IsEmpty()) {
			if (!pStyle->newunifont.IsEmpty()) {
				if (pStyle->newunifont.Find(_T(".shx")) >= 0) { 
					bigfont += _T("->"); 
					bigfont += pStyle->newbigfont;
				}
			}
		}
	}

	codes.Empty();
	if (!pStyle->bigfont.IsEmpty()) {
		if (pStyle->newhancode >= 0)
			codes.Format(_T("%s->%s"), HanCodeDesc[pStyle->hancode], HanCodeDesc[pStyle->newhancode]); 
		else 
			codes =  HanCodeDesc[pStyle->hancode]; // x64...
	}
	else codes = _T(" "); 

	LV_ITEM lvi;
	lvi.mask = LVIF_TEXT|LVIF_IMAGE;
	lvi.iItem = index;
	lvi.iSubItem = 0;
	lvi.pszText = name.GetBuffer(name.GetLength());
	lvi.iImage = 0;
	if (bInsert) m_ListCtrl.InsertItem(&lvi);
	else m_ListCtrl.SetItemText(index, 0, (LPCTSTR)name);
	m_ListCtrl.SetItemText(index, 1, (LPCTSTR)unifont);
	m_ListCtrl.SetItemText(index, 2, (LPCTSTR)bigfont);
	m_ListCtrl.SetItemText(index, 3, (LPCTSTR)codes);
}

//////////////////////////////////////////////////////////////////////
void CTextConvDlg::MakeTextStyleList(int bCheck)
{
	int id1, id2;
	Acad::ErrorStatus es;
	AcDbTextStyleTable* pTable;
	bool bold, italic;
	Charset charset;
	Autodesk::AutoCAD::PAL::FontUtils::FontPitch pitch;
	Autodesk::AutoCAD::PAL::FontUtils::FontFamily family;
	bool bTrueTypeFont;
	int hancode;

	m_StyleList.FreeAll();

	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;
	
	AcDbTextStyleTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}

	AcDbTextStyleTableRecord* pRecord;	
	TCHAR* szName = NULL; 
	TCHAR* szUniFont = NULL; 
	TCHAR* szBigFont = NULL; 
	TCHAR* szTrueType = NULL; 
	CString csuni, csbig;

	for( ;!pIter->done();pIter->step())
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) break;
		
		pRecord->getName(szName);
		
		bTrueTypeFont = false;
		pRecord->font(szTrueType, bold, italic, charset, pitch, family);
		if (_tcslen(szTrueType) > 0) bTrueTypeFont = true; 
		else pRecord->fileName(szUniFont);

		csbig.Empty();
		pRecord->bigFontFileName(szBigFont);
		csbig = szBigFont;
		if (!csbig.IsEmpty()) {
			csbig.MakeLower();
			if (csbig.Find(_T(".shx")) == -1) csbig += _T(".shx"); 
		}

		if (_tcslen(szTrueType) > 0) 
			csuni =  szTrueType; // x64...
		else
		{
			csuni =  _tcslwr(szUniFont); // x64...
			if (csuni.Find(_T(".shx")) == -1) csuni += _T(".shx"); 
		}

		id1 = -1;
		id2 = -1;
		if (bCheck == 0) {
			// 폰트가 기존파일에 없으면 목록에 추가한다.
			id1 = m_ComboUniFont.IsExistFont((LPCTSTR)csuni);
			if (!csbig.IsEmpty())
				 id2 = m_ComboBigFont.IsExistFont((LPCTSTR)csbig);
			else id2 = 1;
		}
		
		if (id1 == -1 || id2 == -1) 
		{ 
			tSTYLE *pStyle = new tSTYLE;
			pStyle->recordId = AcDbObjectId::kNull;
			pStyle->name =  szName; // x64...
			pStyle->unifont = csuni;
			pStyle->hancode = -1;
			pStyle->bigfont.Empty();
			
			if (!csbig.IsEmpty()) {
				pStyle->bigfont = csbig;
				hancode = GetBigFontCode((LPCTSTR)csbig);
				pStyle->hancode = hancode;
			}
			
			pStyle->textSize = pRecord->textSize();
			pStyle->xScale = pRecord->xScale();

			pStyle->newname.Empty();
			pStyle->newunifont.Empty();
			pStyle->newbigfont.Empty();
			pStyle->newhancode = -1;
			m_StyleList.AddSort(pStyle, CompareFontStyle);
		}

		pRecord->close();

		free(szName);
		if (szUniFont != NULL) free(szUniFont);
		if (szTrueType != NULL) free(szTrueType);
		if (szBigFont != NULL) free(szBigFont);

		szName = NULL;
		szUniFont = NULL;
		szBigFont = NULL;
		szTrueType = NULL;

	}

	delete pIter;
	pTable->close();


}
//////////////////////////////////////////////////////////////////
int CTextConvDlg::GetBigFontCode(const TCHAR *Hfont) 
{
    int i, code;
    FILE *stream;
    TCHAR path[_MAX_PATH]; 
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR]; 
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT]; 
    TCHAR buffer[125], *ps; 
    TCHAR name[20], ns[5]; 

	CString DataPath;
	//CPReg cpReg;
	//DataPath = cpReg.Location();
	DataPath = acpxDataLocation(8);
	if (DataPath.Right(1) != _T("\\")) DataPath += _T("\\"); 
	DataPath += _T("TextConv.cvt"); 
	_stprintf(path, _T("%s"), DataPath); // modified by lado 

	_tsplitpath(Hfont, drive, dir, fname, ext); 

    stream = _tfopen(path, _T("rt")); 
    if (stream == NULL) return(0);

    while (_fgetts(buffer, 125, stream) != NULL)  
	{
        ps = _tcschr(buffer, _T('\n')); 
        if (ps != NULL) *ps = _T('\0'); 
        _tcscat(buffer, _T(",")); 
        if (_tcslen(buffer) > 0 && buffer[0] != _T(';'))  
		{
            i = 0;
//-- by iknow... 2006.5.25 --//
			memset(name, 0, sizeof(name));
			memset(ns, 0, sizeof(ns));
            //strset(name, _T('\0'));
            //strset(ns, _T('\0'));
//
            ps = _tcstok(buffer, _T(", ")); 
            while (ps != NULL) 
			{
                if (i == 0) _tcscpy(name, ps); 
                else if (i == 1) _tcscpy(ns, ps); 
                i++;
                ps = _tcstok(NULL, _T(", ")); 
            }
            if (_tcsicmp(name, fname) == 0) 
			{
                code = _ttoi(ns); 
                fclose(stream);
                return(code);
            }
        }
    }
    fclose(stream);

    return(0);

}

void CTextConvDlg::OnItemchangedList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int index = pNMListView->iItem;
	if (index < 0) return;

	tSTYLE *pStyle = m_StyleList.Goto(index);
	if (pStyle == NULL) return;

	CString csfont;
	csfont = pStyle->unifont;
	if (!pStyle->newunifont.IsEmpty()) csfont = pStyle->newunifont;
	int id = m_ComboUniFont.IsExistFont(csfont);
	if (id >= 0) m_ComboUniFont.SetCurSel(id);

	if (m_ComboBigFont.IsWindowEnabled()) {
		csfont = pStyle->bigfont;
		if (!pStyle->newbigfont.IsEmpty()) csfont = pStyle->newbigfont;
		if (!csfont.IsEmpty()) {
			id = m_ComboBigFont.IsExistFont(csfont);
			if (id >= 0) {
				m_ComboBigFont.SetCurSel(id);
			}
		}
	}

	UpdateData(FALSE);

	*pResult = 0;
}

LRESULT CTextConvDlg::OnBigFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CString bigfont;
	bigfont = (TCHAR *)lParam; 

	int maxn = m_ListCtrl.GetSelectedCount();
	if (maxn == 0) return(0);

	int id = m_ListCtrl.GetNextItem(-1, LVNI_SELECTED);
	while (id >= 0)
	{
		tSTYLE *pStyle = m_StyleList.Goto(id);
		if (pStyle == NULL) return(0);
		pStyle->newbigfont = bigfont;
		int hancode = GetBigFontCode(bigfont);
		pStyle->newhancode = hancode;
		PutDataListItem(id, pStyle, false);
		id = m_ListCtrl.GetNextItem(id, LVNI_SELECTED);
	}

	return(0);

}

LRESULT CTextConvDlg::OnUniFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CString unifont;
	unifont = (TCHAR *)lParam; 

	int maxn = m_ListCtrl.GetSelectedCount();
	if (maxn == 0) return(0);

	int id = m_ListCtrl.GetNextItem(-1, LVNI_SELECTED);
	while (id >= 0)
	{
		tSTYLE *pStyle = m_StyleList.Goto(id);
		if (pStyle == NULL) return(0);
		pStyle->newunifont = unifont;
		PutDataListItem(id, pStyle, false);
		id = m_ListCtrl.GetNextItem(id, LVNI_SELECTED);
	}

	return(0);

}
///////////////////////////////////////////////////////////////////////////
void CTextConvDlg::TextEntityConvert(const tSTYLE *pStyle)
{
    long l, maxl;
    ads_name sset, ename;
    struct resbuf *pRb;
    TCHAR style[40]; 
	AcDbObjectId objectId;
	Acad::ErrorStatus es;
	AcDbEntity *pEntity;

	_tcscpy(style, pStyle->name); 
	pRb = ads_buildlist(RTDXF0, _T("TEXT"), 7, style, RTNONE); 
    if (ads_ssget(_T("X"), NULL, NULL, pRb, sset) == RTNORM) { 
	    ads_sslength(sset, (Adesk::Int32*)&maxl);
		for (l = 0L; l < maxl; l++)
		{
			ads_ssname(sset, l, ename);
			acdbGetObjectId(objectId, ename);
			es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
			if (es == Acad::eOk) {
				if (ModifyTextEntity(pStyle, pEntity))
					ads_printf(_T("  %s - %ld"), style, l+1); 
				pEntity->close();
			}
		}
		ads_ssfree(sset);
	}
	ads_relrb(pRb);

	pRb = ads_buildlist(RTDXF0, _T("MTEXT"), 7, style, RTNONE); 
    if (ads_ssget(_T("X"), NULL, NULL, pRb, sset) == RTNORM) { 
	    ads_sslength(sset, (Adesk::Int32*)&maxl);
		for (l = 0L; l < maxl; l++)
		{
			ads_ssname(sset, l, ename);
			acdbGetObjectId(objectId, ename);
			es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
			if (es == Acad::eOk) {
				if (ModifyTextEntity(pStyle, pEntity))
					ads_printf(_T("  %s - %ld"), style, l+1); 
				pEntity->close();
			}
		}
		ads_ssfree(sset);
	}
	ads_relrb(pRb);


	//INSERT entity를 찿아 블록안의 TEXT를 Convert한다
	pRb = ads_buildlist(RTDXF0, _T("INSERT"), RTNONE); 
	if (ads_ssget(_T("X"), NULL, NULL, pRb, sset) == RTNORM) 
	{
	    ads_sslength(sset, (Adesk::Int32*)&maxl);
		for (l = 0L; l < maxl; l++)
		{
			ads_ssname(sset, l, ename);
			acdbGetObjectId(objectId, ename);
			acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
			if (pEntity->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue)
			{
				AcDbBlockReference *pBlockRef;
				pBlockRef = AcDbBlockReference::cast(pEntity);
				AcDbObjectId blockId = pBlockRef->blockTableRecord();
				pBlockRef->close();
				if (blockId != AcDbObjectId::kNull)
				{
					BlockItemModifyText(blockId, pStyle);
				}
			}
			pEntity->close();
		}
		ads_ssfree(sset);
	}
	ads_relrb(pRb);

}

void CTextConvDlg::BlockItemModifyText(const AcDbObjectId blockId, const tSTYLE *pStyle)
{
	AcDbBlockTableRecord *pBlockDef;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pBlockDef, blockId, AcDb::kForWrite);
	if (es != Acad::eOk) return;

	AcDbEntity *pEntity;
	AcDbBlockTableRecordIterator *pBlockIter;
	pBlockDef->newIterator(pBlockIter);
	
	for (pBlockIter->start(); !pBlockIter->done(); pBlockIter->step())
	{
		es = pBlockIter->getEntity(pEntity, AcDb::kForWrite);
		if (es == Acad::eOk)
		{
			if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue)
			{
				ModifyTextEntity(pStyle, pEntity);
			}
			else if (pEntity->isKindOf(AcDbMText::desc()) == Adesk::kTrue)
			{
				ModifyTextEntity(pStyle, pEntity);
			}
			else if (pEntity->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue)
			{
				AcDbBlockReference *pBlockRef;
				pBlockRef = AcDbBlockReference::cast(pEntity);
				AcDbObjectId objectId = pBlockRef->blockTableRecord();
				if (objectId != AcDbObjectId::kNull)
				{
					BlockItemModifyText(objectId, pStyle);
				}
			}
			pEntity->close();
		}
	}
	delete pBlockIter;
	pBlockDef->close();

}

BOOL CTextConvDlg::ModifyTextEntity(const tSTYLE *pStyle, AcDbEntity *pEntity)
{

	if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue)
	{
		AcDbText *pText;
		pText = AcDbText::cast(pEntity);
		TCHAR *pString; 
		pString = pText->textString();
		CString msg;
		msg = _T("\n>>> Convert text "); 
		int SourceCode = pStyle->hancode;
		int DestCode = pStyle->newhancode;
		if (SourceCode > 0 && DestCode > 0)
		{
			HangulCodeConvStr(SourceCode, DestCode, pString);
			msg += HanCodeDesc[SourceCode];
			msg += _T(" 한글코드 ->"); 
			msg += HanCodeDesc[DestCode];
			msg += _T(" 한글코드로 변환"); 
		}
		pText->setTextString(pString);
		free(pString);
		ads_printf(msg);
		return TRUE;
	}

	if (pEntity->isKindOf(AcDbMText::desc()) == Adesk::kTrue)
	{
		AcDbMText *pMText;
		pMText = AcDbMText::cast(pEntity);
		TCHAR *pString; 
		pString = pMText->contents();
		CString msg;
		msg = _T("\n>>> Convert text "); 
		int SourceCode = pStyle->hancode;
		int DestCode = pStyle->newhancode;
		if (SourceCode > 0 && DestCode > 0)
		{
			HangulCodeConvStr(SourceCode, DestCode, pString);
			msg += HanCodeDesc[SourceCode];
			msg += _T(" 한글코드 ->"); 
			msg += HanCodeDesc[DestCode];
			msg += _T(" 한글코드로 변환"); 
		}
		pMText->setContents(pString);
		free(pString);
		ads_printf(msg);
		return TRUE;
	}

	return FALSE;

}

bool CTextConvDlg::ModifyStyle(tSTYLE *pStyle)
{

	Acad::ErrorStatus es;
	AcDbTextStyleTable* pTable;

	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForWrite);
	if (es != Acad::eOk) return false;

	AcDbObjectId recordId;
	es = pTable->getAt((LPCTSTR)pStyle->name, recordId);
	if (es != Acad::eOk) {
		pTable->close();
		return false;
	}
	pStyle->recordId = recordId;

	AcDbTextStyleTableRecord* pRecord;
	es = pTable->getAt((LPCTSTR)pStyle->name, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		pTable->close();
		return false;
	}
	pTable->close();

	bool bEdited = false;
	if (!pStyle->newunifont.IsEmpty()) 
	{
		//새 unifont가 정의 되어있으면
		if (pStyle->unifont.CompareNoCase(pStyle->newunifont) != 0)
		{
			//기존 unifont를 지운다
			if (pStyle->unifont.Find(_T(".shx")) > 0) 
				 pRecord->setFileName(NULL);
			else pRecord->setFont(NULL, false, false, (Charset)0, (Autodesk::AutoCAD::PAL::FontUtils::FontPitch)0, (Autodesk::AutoCAD::PAL::FontUtils::FontFamily)0);

			//새 unifont를 등록한다.
			if (pStyle->newunifont.Find(_T(".shx")) > 0) 
			{
				//.shx type font
				pRecord->setFileName((LPCTSTR)pStyle->newunifont);
			}
			else
			{
				//true type font
				CDC *pDC = GetDC();
				LOGFONT *pLogFont = new LOGFONT;
				::EnumFonts(pDC->m_hDC, (LPCTSTR)pStyle->newunifont, 
					(FONTENUMPROC)FindFontFunc, (LPARAM)pLogFont);
	
				pRecord->setFont((LPCTSTR)pStyle->newunifont, false, false,
					(Charset)pLogFont->lfCharSet, (Autodesk::AutoCAD::PAL::FontUtils::FontPitch)LOBYTE(pLogFont->lfPitchAndFamily), (Autodesk::AutoCAD::PAL::FontUtils::FontFamily)HIBYTE(pLogFont->lfPitchAndFamily));

				delete pLogFont;
				ReleaseDC(pDC);

				//true type font 일경우는 big font가 지원되지 않음.
				pRecord->setBigFontFileName(NULL);
				pStyle->newbigfont.Empty();

			}
			bEdited = false;
		}
	}

	if (!pStyle->newbigfont.IsEmpty()) {
		if (pStyle->newbigfont.CompareNoCase(pStyle->bigfont) != 0) {
			pRecord->setBigFontFileName((LPCTSTR)pStyle->newbigfont);
			bEdited = false;
		}
	}

	pRecord->close();
	

	if (pStyle->unifont.CompareNoCase(pStyle->newunifont) != 0)
		ads_printf(_T("\n>> Text style %s변환 : %s->%s"), pStyle->name, 
			pStyle->unifont, pStyle->newunifont);

	if (!pStyle->newbigfont.IsEmpty()) {
		if (pStyle->newbigfont.CompareNoCase(pStyle->bigfont) != 0) {
			ads_printf(_T("\n>> Text style %s변환 : %s->%s"), pStyle->name, 
				pStyle->bigfont, pStyle->newbigfont);
		}
	}

	return(bEdited);

}

void CTextConvDlg::OnOK() 
{
	OnClose();	
}

void CTextConvDlg::OnCheckAll() 
{
	int bCheck;
	CButton *pB = (CButton *)GetDlgItem(IDC_CHECK_ALL);
	bCheck = pB->GetCheck();

	m_ListCtrl.DeleteAllItems();

	MakeTextStyleList(bCheck);
	if (m_StyleList.Count() == 0) {
		m_BtnConvert.EnableWindow(FALSE);
		m_StaticMsg.ShowWindow(SW_SHOW);
		m_ListCtrl.ShowWindow(SW_HIDE);
	}
	else {
		m_BtnConvert.EnableWindow(TRUE);
		m_StaticMsg.ShowWindow(SW_HIDE);
		m_ListCtrl.ShowWindow(SW_SHOW);
		tSTYLE *pStyle = m_StyleList.Top();
		while (pStyle)
		{
			PutDataListItem(m_StyleList.CurNo(), pStyle, true);
			pStyle = m_StyleList.Next();
		}
	}

}
///////////////////////////////////////////////////////////////////////
void CTextConvDlg::OnButtonConvert() 
{
	int maxn = m_StyleList.Count(); 
	if (maxn == 0) return;

	UpdateData(TRUE);

	acDocManager->lockDocument(acDocManager->mdiActiveDocument());
	tSTYLE *pStyle = m_StyleList.Top();
	while (pStyle) 
	{
		BOOL bCheck = FALSE;
		if (!pStyle->newunifont.IsEmpty()) bCheck = TRUE;
		if (!pStyle->newbigfont.IsEmpty()) bCheck = TRUE;

		if (pStyle->hancode == 0) {
			ads_printf(_T("\n[ %s ] 정보가 없는 한글은 Convert하지 않았습니다.."), pStyle->bigfont);  
		}
		else {
			if (bCheck)	{
				if (ModifyStyle(pStyle) == true) {
					if (pStyle->newhancode != pStyle->hancode)
						TextEntityConvert(pStyle);
				}
			}
		}
		pStyle = m_StyleList.Next();
	}

	/*
	//////////////////////////////////////////////
	// Style name를 바꾼다.
	if (m_bCheckName == TRUE) {
		tSTYLE *pStyle = m_StyleList.Top();
		while (pStyle) 
		{
			pStyle->newname = GetStyleName(pStyle->newunifont, pStyle->newbigfont);
			if (pStyle->name.CompareNoCase(pStyle->newname) != 0) {
				ads_printf("\n>> 스타일 이름변경 %s -> %s ",pStyle->name,pStyle->newname);
				ChangeDBStyleName(pStyle);
			}
			pStyle = m_StyleList.Next();
		}
	}
	//////////////////////////////////////////////
	*/

	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
	ads_printf(_T("\n>>> Text convert 완료.!")); 

	icedPostCommand(_T("regen"));
	//CString cmd(_T("regen "));
	//sendCommandToAutoCAD(cmd);

	OnClose();


}
//////////////////////////////////////////////////////////////////////
void CTextConvDlg::ChangeDBStyleName(tSTYLE *pStyle)
{
	AcDbObjectId orgStyleId;
	AcDbObjectId newStyleId;
	struct resbuf *pRb;
	ads_name sset;
	long maxl, l;
	ads_name ename;
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	AcDbText *pText;
	AcDbMText *pMText;
	double ht, wf;

	if (!IsExistStyleName(pStyle->name, orgStyleId)) return;

	if (!IsExistStyleName(pStyle->newname, newStyleId))
	{
		CreateTextStyle(pStyle->newunifont, pStyle->newbigfont);
		newStyleId = acdbCurDwg()->textstyle();
	}

	pRb = ads_buildlist(RTDXF0, _T("TEXT"), 7, (LPCTSTR)pStyle->name, RTNONE); 
	if (ads_ssget(_T("X"), NULL, NULL, pRb, sset) == RTNORM)  
	{
		ads_sslength(sset, (Adesk::Int32*)&maxl);
		if (maxl > 0L) {
			for (l = 0L; l < maxl; l++)
			{
				ads_ssname(sset, l, ename);
				acdbGetObjectId(objectId, ename);
				acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
				if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue)
				{
					pText = AcDbText::cast(pEntity);
					ht = RoundDn(pText->height(), 2);
					wf = RoundDn(pText->widthFactor(), 2);
					pText->setTextStyle(newStyleId);
					if (ht == 0) pText->setHeight(pStyle->textSize);
					if (wf == 0) pText->setWidthFactor(pStyle->xScale);
				}
				pEntity->close();
			}
		}
		ads_ssfree(sset);
	}
	ads_relrb(pRb);

	pRb = ads_buildlist(RTDXF0, _T("MTEXT"), 7, (LPCTSTR)pStyle->name, RTNONE); 
	if (ads_ssget(_T("X"), NULL, NULL, pRb, sset) == RTNORM)  
	{
		ads_sslength(sset, (Adesk::Int32*)&maxl);
		if (maxl > 0L) {
			for (l = 0L; l < maxl; l++)
			{
				ads_ssname(sset, l, ename);
				acdbGetObjectId(objectId, ename);
				acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
				if (pEntity->isKindOf(AcDbMText::desc()) == Adesk::kTrue)
				{
					pMText = AcDbMText::cast(pEntity);
					ht = RoundDn(pMText->textHeight(), 2);
					pMText->setTextStyle(newStyleId);
					if (ht == 0) pMText->setTextHeight(pStyle->textSize);
				}
				pEntity->close();
			}
		}
		ads_ssfree(sset);
	}
	ads_relrb(pRb);

	//INSERT entity를 찿아 블록안의 TEXT STYLE를 검토한다
	pRb = ads_buildlist(RTDXF0, _T("INSERT"), RTNONE); 
	if (ads_ssget(_T("X"), NULL, NULL, pRb, sset) == RTNORM) 
	{
		ads_sslength(sset, (Adesk::Int32*)&maxl);
		AcDbBlockReference *pBlockRef;
		for (l = 0L; l < maxl; l++)
		{
			ads_ssname(sset, l, ename);
			acdbGetObjectId(objectId, ename);
			acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
			if (pEntity->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue)
			{
				pBlockRef = AcDbBlockReference::cast(pEntity);
				AcDbObjectId blockId = pBlockRef->blockTableRecord();
				if (blockId != AcDbObjectId::kNull)
				{
					ChangeDBStyleNameBlockItem(blockId, pStyle, orgStyleId, newStyleId);
				}
			}
			pEntity->close();
		}
		ads_ssfree(sset);
	}
	ads_relrb(pRb);
	
	/*
	//orgStyleId가 purgeable이면 style을 지운다.
	Acad::ErrorStatus es;
	Adesk::Boolean bBoolean;
	AcDbObject* pObj;
	es = acdbOpenObject(pObj, orgStyleId, AcDb::kForWrite);
	if (es != Acad::eOk) return;
	AcDbTextStyleTableRecord *pRecord;
	pRecord = AcDbTextStyleTableRecord::cast(pObj);
	bBoolean = pRecord->isReferenced();//??????????????????????
	if (bBoolean != Adesk::kTrue) pRecord->erase();
	pRecord->close();
	*/

}
void CTextConvDlg::ChangeDBStyleNameBlockItem(const AcDbObjectId blockId, 
											  const tSTYLE *pStyle,
											  const AcDbObjectId orgStyleId,
											  const AcDbObjectId newStyleId)
{
	AcDbBlockTableRecord *pBlockDef;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pBlockDef, blockId, AcDb::kForWrite);
	if (es != Acad::eOk) return;

	double ht, wf;
	AcDbEntity *pEntity;
	AcDbBlockTableRecordIterator *pBlockIter;
	pBlockDef->newIterator(pBlockIter);
	
	for (pBlockIter->start(); !pBlockIter->done(); pBlockIter->step())
	{
		es = pBlockIter->getEntity(pEntity, AcDb::kForWrite);
		if (es == Acad::eOk)
		{
			if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue)
			{
				AcDbText *pText;
				pText = AcDbText::cast(pEntity);
				AcDbObjectId styleId = pText->textStyle();
				if (orgStyleId == styleId)
				{
					ht = RoundDn(pText->height(), 2);
					wf = RoundDn(pText->widthFactor(), 2);
					pText->setTextStyle(newStyleId);
					if (ht == 0) pText->setHeight(pStyle->textSize);
					if (wf == 0) pText->setWidthFactor(pStyle->xScale);
				}
			}
			else if (pEntity->isKindOf(AcDbMText::desc()) == Adesk::kTrue)
			{
				AcDbMText *pMText;
				pMText = AcDbMText::cast(pEntity);
				AcDbObjectId styleId = pMText->textStyle();
				if (orgStyleId == styleId)
				{
					ht = RoundDn(pMText->textHeight(), 2);
					pMText->setTextStyle(newStyleId);
					if (ht == 0) pMText->setTextHeight(pStyle->textSize);
				}
			}
			else if (pEntity->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue)
			{
				AcDbBlockReference *pBlockRef;
				pBlockRef = AcDbBlockReference::cast(pEntity);
				AcDbObjectId objectId = pBlockRef->blockTableRecord();
				if (objectId != AcDbObjectId::kNull)
				{
					ChangeDBStyleNameBlockItem(objectId, pStyle, orgStyleId, newStyleId);
				}
			}
			pEntity->close();
		}
	}
	delete pBlockIter;
	pBlockDef->close();

}












