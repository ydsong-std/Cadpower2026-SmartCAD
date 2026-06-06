// ErasePurgeDlg.cpp : implementation file
//

#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // rxLib.h 때문.. - added by lado
//#include "rxLib.h"
//#include "common.h"

#include "ErasePurgeCFG.h"
#include "ErasePurgeDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
//#include "header.h"


/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

//static HWND hWndACAD = NULL; // blocked by lado
CErasePurgeCFG* m_pErasePurgeCFG = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

int 
DXFFindItem(struct resbuf *rb, int code);

//extern struct resbuf*
//assoc(struct resbuf *rchain, short gcode); // blocked by lado

BOOL InitErasePurgeCFG();

void
ErasePurgeProc(void)
{
	if (m_pErasePurgeCFG == NULL) {
		if (!InitErasePurgeCFG()) {
			return;
		}
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CErasePurgeDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDOK) {
		ads_name ssGrp, ssName;
		TCHAR tBuf[80];  
		long i; Adesk::Int32 ssLen;
		struct resbuf *ebuf, *rb, *rb2;

		if (m_pErasePurgeCFG->getOption() == CErasePurgeCFG::EraseOption) {
			if (ads_ssget(NULL, NULL, NULL, NULL, ssGrp) != RTNORM) {
				return;
			}
			ads_sslength(ssGrp, &ssLen);
		}
		
		rxStrListIterator itemIter(dlg.m_selItems);
		
		switch(m_pErasePurgeCFG->getOption()) {
		case CErasePurgeCFG::EraseOption:
			switch(m_pErasePurgeCFG->getSelect()) {
			// Layer Erase
			case CErasePurgeCFG::LayerSelect:
				for( ;!itemIter.done();itemIter.next()) {					
					for(i = 0L;i < ssLen;i++) {
						ads_ssname(ssGrp, i, ssName);
						if(ads_ssmemb(ssName, ssGrp)==RTNORM){
							ebuf = ads_entget(ssName);
							rb = assoc(ebuf, 8);				

							if (_tcscmp(rb->resval.rstring, itemIter.item()) == 0) {  
								ads_entdel(ssName);
								ads_ssdel(ssName, ssGrp);
								ssLen--;
								i--;
							}				
						}
					}
				}
				break;
			// Block Erase
			case CErasePurgeCFG::BlockSelect:				
				for( ;!itemIter.done();itemIter.next()) {
					for(i = 0L;i < ssLen;i++) {
						ads_ssname(ssGrp, i, ssName);
						if (ads_ssmemb(ssName, ssGrp) == RTNORM) {
							ebuf = ads_entget(ssName);
							rb = assoc(ebuf, 0);

							if (_tcscmp(rb->resval.rstring,_T("INSERT")) == 0) {  
								rb = assoc(ebuf, 2);
								if (_tcscmp(rb->resval.rstring, itemIter.item()) == 0) {  
									ads_entdel(ssName);
									ads_ssdel(ssName, ssGrp);
									ssLen--;
									i--;
								}
							}
						}
					}
				}
				break;
			// Linetype Erase
			case CErasePurgeCFG::LinetypeSelect:
				for( ;!itemIter.done();itemIter.next()) {
					for(i = 0L;i < ssLen;i++) {
						ads_ssname(ssGrp, i, ssName);
						if (ads_ssmemb(ssName, ssGrp) == RTNORM) {
							ebuf = ads_entget(ssName);
							if (DXFFindItem(rb, 6)) {
								rb = assoc(ebuf,6);
								if (_tcscmp(rb->resval.rstring, itemIter.item()) == 0) {  
									ads_entdel(ssName);
									ads_ssdel(ssName, ssGrp);
									ssLen--;
									i--;
								}
							}
							else {
								rb = assoc(ebuf, 8);
								if ((rb2 = ads_tblsearch(_T("LAYER"), rb->resval.rstring, 1)) == NULL) {  
									ads_ssfree(ssGrp);
									return;
								}
								while(rb2 != NULL) {
									if (rb2->restype == 6) {
										if (_tcscmp(rb2->resval.rstring, itemIter.item()) == 0) {  
											ads_entdel(ssName);
											ads_ssdel(ssName, ssGrp);
											ssLen--;
											i--;
											break;
										}
									}
									rb2 = rb2->rbnext;
								}
							}
						}
					}
				}
				break;
			// TextStyle Erase
			case CErasePurgeCFG::TextStyleSelect:
				for( ;!itemIter.done();itemIter.next()) {
					for(i = 0L;i < ssLen;i++) {
						ads_ssname(ssGrp, i, ssName);
						if (ads_ssmemb(ssName, ssGrp) == RTNORM) {
							ebuf = ads_entget(ssName);
							rb = assoc(ebuf, 0);
							if (_tcscmp(rb->resval.rstring, _T("TEXT")) == 0) {  
								rb = assoc(ebuf, 7);
								if (_tcscmp(rb->resval.rstring, itemIter.item()) == 0) {  
									ads_entdel(ssName);
									ads_ssdel(ssName, ssGrp);
									ssLen--;
									i--;
								}					
							}
						}
					}
				}
				break;
			// DimStyle Erase
			case CErasePurgeCFG::DimStyleSelect:
				for( ;!itemIter.done();itemIter.next()) {
					for(i = 0L;i < ssLen;i++) {
						ads_ssname(ssGrp, i, ssName);
						if (ads_ssmemb(ssName, ssGrp) == RTNORM) {
							ebuf = ads_entget(ssName);
							rb = assoc(ebuf, 0);
							if (_tcscmp(rb->resval.rstring, _T("DIMENSION")) == 0) {   
								rb = assoc(ebuf, 3);
								if (_tcscmp(rb->resval.rstring, itemIter.item()) == 0) {   
									ads_entdel(ssName);
									ads_ssdel(ssName, ssGrp);
									ssLen--;
									i--;
								}
							}
						}
					}
				}
				break;
			// Color Erase
			case CErasePurgeCFG::ColorSelect:
				for( ;!itemIter.done();itemIter.next()) {
					for(i = 0L;i < ssLen;i++) {
						ads_ssname(ssGrp, i, ssName);
						if (ads_ssmemb(ssName, ssGrp) == RTNORM) {
							ebuf = ads_entget(ssName);
							rb = assoc(ebuf, 0);
							if (DXFFindItem(rb, 62)) {
								rb = assoc(ebuf, 62);
								_stprintf(tBuf, _T("%d"), rb->resval.rint);   
							}
							else{
								rb = assoc(ebuf, 8);
								if ((rb2 = ads_tblsearch(_T("LAYER"), rb->resval.rstring, 1)) == NULL) {   
									ads_ssfree(ssGrp);
									return;
								}
								while(rb2 != NULL) {
									if (rb2->restype == 62) {
										if (rb2->resval.rint < 0) { 
											_stprintf(tBuf, _T("%d"), rb2->resval.rint * (-1));  
										}
										else {
											_stprintf(tBuf, _T("%d"), rb2->resval.rint);  
										}
									}
									rb2 = rb2->rbnext;
								}
							}

							if (_tcscmp(tBuf, itemIter.item()) == 0) {   
								ads_entdel(ssName);
								ads_ssdel(ssName, ssGrp);
								ssLen--;
								i--;
							}					
						}
					}
				}
				break;
			}			
			break;
		case CErasePurgeCFG::PurgeOption:			
			switch(m_pErasePurgeCFG->getSelect()) {
			// Layer Purge
			case CErasePurgeCFG::LayerSelect:
				for( ;!itemIter.done();itemIter.next()) {
					ads_command(RTSTR, _T("_.purge"),   
								RTSTR, _T("_la"), RTSTR, itemIter.item(), RTSTR, _T("_n"), RTNONE);  
				}
				break;
			// Block Purge
			case CErasePurgeCFG::BlockSelect:
				for( ;!itemIter.done();itemIter.next()) {
					ads_command(RTSTR, _T("_.purge"),  
								RTSTR, _T("_b"), RTSTR, itemIter.item(), RTSTR, _T("_n"), RTNONE);  
				}
				break;
			// Linetype Purge
			case CErasePurgeCFG::LinetypeSelect:
				for( ;!itemIter.done();itemIter.next()) {
					ads_command(RTSTR, _T("_.purge"),  
								RTSTR, _T("_lt"), RTSTR, itemIter.item(), RTSTR, _T("_n"), RTNONE);  
				}
				break;
			// TextStyle Purge
			case CErasePurgeCFG::TextStyleSelect:
				for( ;!itemIter.done();itemIter.next()) {
					ads_command(RTSTR, _T("_.purge"),  
								RTSTR, _T("_st"), RTSTR, itemIter.item(), RTSTR, _T("_n"), RTNONE);  
				}
				break;
			// DimStyle Purge
			case CErasePurgeCFG::DimStyleSelect:
				for( ;!itemIter.done();itemIter.next()) {
					ads_command(RTSTR, _T("_.purge"),  
								RTSTR, _T("_d"), RTSTR, itemIter.item(), RTSTR, _T("_n"), RTNONE);  
				}
				break;
			}
			break;
		} // switch loop

		ads_ssfree(ssGrp);
	}
}

/*----------------------------------------------------------------------------*/
int DXFFindItem(struct resbuf *rb, int code)
{
	int ret = kFalse;

	while(rb!=NULL) {
		if (rb->restype == code) 
			ret = kTrue;
		rb = rb->rbnext;
	}
	return ret;
}

BOOL InitErasePurgeCFG()
{
	if ((m_pErasePurgeCFG = new CErasePurgeCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));  
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	m_pErasePurgeCFG->setOption(CErasePurgeCFG::EraseOption);	
	m_pErasePurgeCFG->setSelect(CErasePurgeCFG::LayerSelect);
	m_pErasePurgeCFG->setTotalSelect(FALSE);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CErasePurgeDlg dialog


CErasePurgeDlg::CErasePurgeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CErasePurgeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CErasePurgeDlg)
	m_nOption = m_pErasePurgeCFG->getOption();
	m_nSelect = m_pErasePurgeCFG->getSelect();
	m_bTotalSelect = m_pErasePurgeCFG->getTotalSelect();
	//}}AFX_DATA_INIT
}


void CErasePurgeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CErasePurgeDlg)
	DDX_Radio(pDX, IDC_ERASE_OPTION, m_nOption);
	DDX_Radio(pDX, IDC_ERASE_PURGE_LAYER, m_nSelect);
	DDX_Check(pDX, IDC_ERASE_PURGE_ALL, m_bTotalSelect);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CErasePurgeDlg, CDialog)
	//{{AFX_MSG_MAP(CErasePurgeDlg)
	ON_BN_CLICKED(IDC_ERASE_PURGE_ALL, OnErasePurgeAll)
	ON_BN_CLICKED(IDC_ERASE_PURGE_LAYER, OnErasePurgeLayer)
	ON_BN_CLICKED(IDC_ERASE_PURGE_BLOCK, OnErasePurgeBlock)
	ON_BN_CLICKED(IDC_ERASE_PURGE_LINETYPE, OnErasePurgeLinetype)
	ON_BN_CLICKED(IDC_ERASE_PURGE_TEXTSTYLE, OnErasePurgeTextstyle)
	ON_BN_CLICKED(IDC_ERASE_PURGE_COLOR, OnErasePurgeColor)
	ON_BN_CLICKED(IDC_ERASE_PURGE_DIMSTYLE, OnErasePurgeDimstyle)
	ON_BN_CLICKED(IDC_ERASE_OPTION, OnEraseOption)
	ON_BN_CLICKED(IDC_PURGE_OPTION, OnPurgeOption)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CErasePurgeDlg message handlers

BOOL CErasePurgeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	UpdateData(FALSE);

	if (!InitList())
		return FALSE;
	
	OnErasePurgeAll(); // m_bTotalSelect가 true로 초기화되면... -  added by lado

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CErasePurgeDlg::InitList()
{
	// Layer Table
	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);	
	rxStrListIterator layerIter(layerList);

	// Block Table
	rxSortedStrList blockList;
	rxSymTbl::iterateBlockTable(blockList);
	rxStrListIterator blockIter(blockList);

	// Linetype Table
	rxSortedStrList ltypeList;
	rxSymTbl::iterateLinetypeTable(ltypeList);
	rxStrListIterator ltypeIter(ltypeList);

	// TextStyle Table
	rxSortedStrList txtStyleList;
	rxSymTbl::iterateTextStyleTable(txtStyleList);
	rxStrListIterator txtStyleIter(txtStyleList);

	// DimStyle Table
	rxSortedStrList dimStyleList;
	rxSymTbl::iterateDimStyleTable(dimStyleList);
	rxStrListIterator dimStyleIter(dimStyleList);

	// Color
	rxUnsortedStrList colorList;
	for(int i = 1;i <= 256;i++) {
		CString szTemp;
		szTemp.Format(_T("%d"), i);  
		colorList.Insert(szTemp);
	}
	rxStrListIterator colorIter(colorList);

	CListBox* pList = (CListBox*)GetDlgItem(IDC_ERASE_PURGE_LIST);
	if (!pList)
		return FALSE;
	int nCount = pList->GetCount();	
	pList->SelItemRange(FALSE, 0, nCount);
	pList->ResetContent();

	switch(m_nSelect) {
	case CErasePurgeCFG::LayerSelect:				
		for( ;!layerIter.done();layerIter.next())
			pList->AddString((LPCTSTR)layerIter.item());		
		break;
	case CErasePurgeCFG::BlockSelect:
		for( ;!blockIter.done();blockIter.next())
			pList->AddString((LPCTSTR)blockIter.item());		
		break;
	case CErasePurgeCFG::LinetypeSelect:
		for( ;!ltypeIter.done();ltypeIter.next())
			pList->AddString((LPCTSTR)ltypeIter.item());		
		break;
	case CErasePurgeCFG::TextStyleSelect:
		for( ;!txtStyleIter.done();txtStyleIter.next())
			pList->AddString((LPCTSTR)txtStyleIter.item());		
		break;
	case CErasePurgeCFG::DimStyleSelect:
		for( ;!dimStyleIter.done();dimStyleIter.next())
			pList->AddString((LPCTSTR)dimStyleIter.item());		
		break;
	case CErasePurgeCFG::ColorSelect:
		for( ;!colorIter.done();colorIter.next())
			pList->AddString((LPCTSTR)colorIter.item());		
		break;
	}

	return TRUE;
}

void CErasePurgeDlg::OnErasePurgeAll() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CListBox* pList = (CListBox*)GetDlgItem(IDC_ERASE_PURGE_LIST);
	if (!pList)
		return;
	int nCount = pList->GetCount();

	m_bTotalSelect ? 
		pList->SelItemRange(TRUE, 0, nCount) :
		pList->SelItemRange(FALSE, 0, nCount);
}

void CErasePurgeDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pErasePurgeCFG->setOption(m_nOption);
	m_pErasePurgeCFG->setSelect(m_nSelect);
	m_pErasePurgeCFG->setTotalSelect(m_bTotalSelect);

	CListBox* pList = (CListBox*)GetDlgItem(IDC_ERASE_PURGE_LIST);
	if (!pList)
		return;
	int nCount = pList->GetSelCount();
	if (nCount <= 0) {
		AfxMessageBox(_T("선택된 항목이 하나도 없습니다."));  
		return;
	}

	//int nItems[200];
	int nItems[300]; // 색깔을 전부 선택할 경우 256개가 된다. - modified by lado
	//nItems = new int(nCount+1);
	int result = pList->GetSelItems(nCount, nItems);

	for(int i = 0;i < nCount;i++) {
		CString szTemp;
		pList->GetText(nItems[i], szTemp);
		
		m_selItems.Insert(szTemp);
	}

	//delete[] nItems;

	int nRet = MessageBox(_T("정말로 삭제하시겠습니까 ?"), _T("경고"),   
		MB_YESNOCANCEL | MB_ICONEXCLAMATION);
	if (nRet != IDYES)
		return;

	CDialog::OnOK();
}

void CErasePurgeDlg::OnErasePurgeLayer() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_bTotalSelect = FALSE;
	UpdateData(FALSE);

	InitList();
}

void CErasePurgeDlg::OnErasePurgeBlock() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_bTotalSelect = FALSE;
	UpdateData(FALSE);

	InitList();
}

void CErasePurgeDlg::OnErasePurgeLinetype() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_bTotalSelect = FALSE;
	UpdateData(FALSE);

	InitList();
}

void CErasePurgeDlg::OnErasePurgeTextstyle() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_bTotalSelect = FALSE;
	UpdateData(FALSE);

	InitList();
}

void CErasePurgeDlg::OnErasePurgeColor() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_bTotalSelect = FALSE;
	UpdateData(FALSE);

	InitList();
}

void CErasePurgeDlg::OnErasePurgeDimstyle() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_bTotalSelect = FALSE;
	UpdateData(FALSE);

	InitList();
}

void CErasePurgeDlg::OnEraseOption() 
{
	// TODO: Add your control notification handler code here
	m_nOption= CErasePurgeCFG::EraseOption;
	UpdateData(FALSE);

	CButton* pButton = (CButton*)GetDlgItem(IDC_ERASE_PURGE_COLOR);
	if (!pButton)
		return;
	pButton->EnableWindow();
}

void CErasePurgeDlg::OnPurgeOption() 
{
	// TODO: Add your control notification handler code here
	m_nOption = CErasePurgeCFG::PurgeOption;
	UpdateData(FALSE);

	CButton* pButton = (CButton*)GetDlgItem(IDC_ERASE_PURGE_COLOR);
	if (!pButton)
		return;	
	pButton->EnableWindow(FALSE);

	if (m_nSelect == CErasePurgeCFG::ColorSelect) {
		m_nSelect = CErasePurgeCFG::DimStyleSelect;

		UpdateData(FALSE);
		
		InitList();
	}
}
