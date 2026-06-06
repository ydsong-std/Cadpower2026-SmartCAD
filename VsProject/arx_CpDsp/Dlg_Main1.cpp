// Dlg_Main1.cpp : implementation file
//

#include "stdafx.h"
//#include "DspMfc.h"
#include "Dlg_Main1.h"
//#include "GetAppPath.h"
#include "KSFileDialog.h"
#include "acarray.h"
#include "gepnt2d.h"
//#include "acadcolor.h"		//-- by iknow... 2004.12.13 --//	refactoring...
#include "layer.h"
//#include "profileFunc.h"
#include "gept2dar.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_Main dialog





Dlg_Main::Dlg_Main(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_Main::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_Main)
	m1_bPointMark = FALSE;
	m1_bPointNumber = FALSE;
	m2_nTextHeight = 10;
	m4_nObjectType = 0;
	m4_sTextLayer = _T("0");
	m4_sSymbolLayer = _T("0");
	m3_sSymbolColorName = _T("ByLayer");
	m3_sTextColorName = _T("ByLayer");
	//}}AFX_DATA_INIT

	// Color Button에 Color값을 저장하는 변수.
	m_symcolor = 256;
	m_txtcolor = 256;
}

void Dlg_Main::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_Main)
	DDX_Control(pDX, IDC_DSP_4_TEXT_LAYER, mc4_textLayer);
	DDX_Control(pDX, IDC_DSP_4_SYMBOL_LAYER, mc4_symbolLayer);
	DDX_Control(pDX, IDC_DSP_3_SYMBOL_COLOR, mc3_SymbolColor);
	DDX_Control(pDX, IDC_DSP_3_TEXT_COLOR, mc3_TextColor);
	DDX_Control(pDX, IDC_DSP_3_SYMBOL_SEL, mc3_SymbolSel);
	DDX_Control(pDX, IDC_DSP_3_TEXT_SEL, mc3_TextSel);
	DDX_Control(pDX, IDC_DSP_1_POINT_LIST, mc1_pointList);
	DDX_Control(pDX, IDC_DSP_PREVIEW, mc1_preview);
	DDX_Control(pDX, IDC_DSP_2_TEXT_STYLE, mc2_textStyle);
	DDX_Check(pDX, IDC_DSP_1_POINT_MARK, m1_bPointMark);
	DDX_Check(pDX, IDC_DSP_1_POINT_NUMBER, m1_bPointNumber);
	DDX_Text(pDX, IDC_DSP_2_TEXT_HEIGHT, m2_nTextHeight);
	DDV_MinMaxUInt(pDX, m2_nTextHeight, 1, 1000);
	DDX_Radio(pDX, IDC_DSP_4_OBJECTTYPE, m4_nObjectType);
	DDX_CBString(pDX, IDC_DSP_4_TEXT_LAYER, m4_sTextLayer);
	DDX_CBString(pDX, IDC_DSP_4_SYMBOL_LAYER, m4_sSymbolLayer);
	DDX_Text(pDX, IDC_DSP_3_SYMBOL_COLOR_NAME, m3_sSymbolColorName);
	DDX_Text(pDX, IDC_DSP_3_TEXT_COLOR_NAME, m3_sTextColorName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_Main, CDialog)
	//{{AFX_MSG_MAP(Dlg_Main)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_DSP_1_POINT_LIST, OnEndlabeleditListBuilding)
	ON_BN_CLICKED(IDC_DSP_3_TEXT_SEL, OnDsp3TextSel)
	ON_BN_CLICKED(IDC_DSP_3_SYMBOL_SEL, OnDsp3SymbolSel)
	ON_BN_CLICKED(IDC_DSP_3_SYMBOL_COLOR, OnDsp3SymbolColor)
	ON_BN_CLICKED(IDC_DSP_3_TEXT_COLOR, OnDsp3TextColor)
	ON_COMMAND(ID_DSP_VW_ZOOMIN, OnDspVwZoomin)
	ON_COMMAND(ID_DSP_VW_ZOOMOUT, OnDspVwZoomout)
	ON_COMMAND(ID_DSP_VW_ZOOMEXT, OnDspVwZoomext)
	ON_COMMAND(ID_DSP_VW_ZOOMPREV, OnDspVwZoomprev)
	ON_COMMAND(ID_DSP_VW_ZOOMWIN, OnDspVwZoomwin)
	ON_BN_CLICKED(IDC_DSP_1_OPEN, OnDsp1Open)
	ON_BN_CLICKED(IDC_DSP_1_SAVE, OnDsp1Save)
	ON_WM_MOUSEWHEEL()
	ON_BN_CLICKED(IDC_DSP_1_POINT_NUMBER, OnDsp1PointNumber)
	ON_BN_CLICKED(IDC_DSP_1_POINT_MARK, OnDsp1PointMark)
	ON_WM_CONTEXTMENU()
	ON_BN_CLICKED(IDC_DSP_1_DELALL, OnDsp1Delall)
	ON_CBN_SELCHANGE(IDC_DSP_4_SYMBOL_LAYER, OnSelchangeDsp4SymbolLayer)
	ON_CBN_SELCHANGE(IDC_DSP_4_TEXT_LAYER, OnSelchangeDsp4TextLayer)
	//}}AFX_MSG_MAP
   ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTW, 0, 0xFFFF, OnToolTipNotify)
   ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTA, 0, 0xFFFF, OnToolTipNotify)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_Main message handlers


BOOL Dlg_Main::OnToolTipNotify(UINT id, NMHDR *pNMHDR,LRESULT *pResult)
{
   // need to handle both ANSI and UNICODE versions of the message
   TOOLTIPTEXTA* pTTTA = (TOOLTIPTEXTA*)pNMHDR;
   TOOLTIPTEXTW* pTTTW = (TOOLTIPTEXTW*)pNMHDR;
   TCHAR szFullText[256];
   CString strTipText;
   UINT nID = pNMHDR->idFrom;
   if (pNMHDR->code == TTN_NEEDTEXTA && (pTTTA->uFlags & TTF_IDISHWND) ||
      pNMHDR->code == TTN_NEEDTEXTW && (pTTTW->uFlags & TTF_IDISHWND))
   {
      // idFrom is actually the HWND of the tool
      nID = ::GetDlgCtrlID((HWND)nID);
   }

   if (nID != 0) // will be zero on a separator
	{
		// don't handle the message if no string resource found
		if (AfxLoadString(nID, szFullText) == 0)
			return FALSE;

		// this is the command id, not the button index
		AfxExtractSubString(strTipText, szFullText, 1, _T('\n'));	
	}

#ifndef _UNICODE
	if (pNMHDR->code == TTN_NEEDTEXTA)
		lstrcpyn(pTTTA->szText, strTipText, _countof(pTTTA->szText));
	else
		_mbstowcsz(pTTTW->szText, strTipText, _countof(pTTTW->szText));
#else
	if (pNMHDR->code == TTN_NEEDTEXTA)
		_wcstombsz(pTTTA->szText, strTipText, _countof(pTTTA->szText));
	else
		lstrcpyn(pTTTW->szText, strTipText, _countof(pTTTW->szText));
#endif
   *pResult = 0;

   return TRUE;    // message was handled
}


void Dlg_Main::InitHeader()
{
int g_DbMarkItemTitleNum=3;
TCHAR g_DbMarkItemTitle[15][32]={_T("번호"),_T("X"), _T("Y")};	
	mc1_pointList.InsertColumn(0, g_DbMarkItemTitle[0], LVCFMT_CENTER, 40, 0);
	mc1_pointList.InsertColumn(1, g_DbMarkItemTitle[1], LVCFMT_CENTER, 75, 0);
	mc1_pointList.InsertColumn(2, g_DbMarkItemTitle[2], LVCFMT_CENTER, 75, 0);
}

void Dlg_Main::InitListCtrl()
{
	//mc1_pointList.
}

void Dlg_Main::UpdateList()
{
	// Setting ListCtrl Body

/*	CString s;
	int iItem = 0, iSubItem, iActualItem;
	LV_ITEM		lvitem;
	CString		stName, msg;

	mc1_pointList.DeleteAllItems();
	POSITION pos = m_tmpScheduleObjList.GetHeadPosition();
	while(pos)
	{
		ncDbScheduleItem *pSI = (ncDbScheduleItem *) m_tmpScheduleObjList.GetNext(pos);

		//for(int i=0; i<1; i++)
		for (iSubItem = 0; iSubItem <3; iSubItem++)
		{
			lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
			lvitem.iItem = (iSubItem == 0)? iItem : iActualItem;
			lvitem.iSubItem = iSubItem;
			lvitem.iImage = (iItem%2)?0:2;
			
			// Data Setting LV_ITEM;
			if(iSubItem == 0){
				msg.Format("%d", iItem);
				lvitem.pszText = msg.GetBuffer(0);
			}
			if(iSubItem == 1){
				CTime stm(pSI->ncs_time1);
				//msg.Format("%s", asctime(stm.GetLocalTm()));
				//lvitem.pszText = msg.GetBuffer(0);
				msg = stm.Format("%A,%B,%d, %p %I:%M:%S, %Y");
				lvitem.pszText = msg.GetBuffer(0);
			}
			else if(iSubItem == 2)
			{
				CTime etm(pSI->ncs_time2);
				msg = etm.Format("%A,%B,%d, %p %I:%M:%S, %Y");
				lvitem.pszText = msg.GetBuffer(0);
			}
			else if (iSubItem == 3){
				char buf[32];
				sprintf(buf, "%d", pSI->ncs_rseats);
				lvitem.pszText = buf;
			}

			// Insert Data from ListCtrl
			if (iSubItem == 0)
				iActualItem = mc1_pointList.InsertItem(&lvitem);
			else
				mc1_pointList.SetItem(&lvitem);
		}
		iItem++;
	}*/
}


BOOL Dlg_Main::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// List Control
	InitHeader();
	//DWORD dwStyle = mc1_pointList.GetStyle();
	mc1_pointList.SetFullRowSel(true);
	mc1_pointList.ModifyStyle(0, WS_BORDER|WS_CHILD|WS_VISIBLE|LVS_EDITLABELS|LVS_EDITLABELS);

	// Text Style
	mc2_textStyle.setTable(AcDbTextStyleTableRecord::desc());
	mc2_textStyle.Init();

	//	Setting Color Button (Layer & Text)
	mc3_SymbolColor.Attach(IDC_DSP_3_SYMBOL_COLOR, this);
	mc3_TextColor.Attach(IDC_DSP_3_TEXT_COLOR, this);

	// ToolBar
	CRect rect, preRect;
	rect.SetRectEmpty();
	BOOL bRet = m_wndToolBar.Create(this);
	m_wndToolBar.LoadToolBar(IDR_TB_DSP);
	m_wndToolBar.SetBarStyle(CBRS_ALIGN_ANY | CBRS_TOOLTIPS | CBRS_FLYBY);
	m_wndToolBar.GetWindowRect(rect);
	
//	rect+= CPoint(100,0);
//	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0, reposDefault , rect);
//	m_wndToolBar.ShowWindow(SW_SHOW);
	
	CWnd *pPreview = GetDlgItem(IDC_DSP_PREVIEW);
	if(pPreview == NULL) return TRUE;
	pPreview->GetClientRect(preRect);

	WINDOWPLACEMENT wpl;
	CSize sizeToolbar = m_wndToolBar.CalcFixedLayout(false,true);
	this->GetWindowPlacement(&wpl);
	wpl.rcNormalPosition.bottom = sizeToolbar.cy;
	wpl.rcNormalPosition.right  = wpl.rcNormalPosition.left + sizeToolbar.cx + 4;
	rect = wpl.rcNormalPosition;
	//rect+= CPoint(150,-84);
	//rect+= CPoint(150,-84);
	rect.SetRect(preRect.TopLeft(), rect.BottomRight());
	//rect+= CPoint(0,-16);
	wpl.rcNormalPosition = rect;
	m_wndToolBar.SetWindowPlacement(&wpl);

	// Must be done to make tooltips work
	EnableToolTips(true);
	

	// Button 
	mc3_SymbolColor.Attach(IDC_DSP_3_SYMBOL_COLOR, this);
	mc3_TextColor.Attach(IDC_DSP_3_TEXT_COLOR, this);

	// Layer
	int index;
	mc4_symbolLayer.Initialize(m4_sSymbolLayer);
/*	index = mc4_symbolLayer.FindString(-1, "DEFPOINTS");
	if (index != CB_ERR)
		mc4_symbolLayer.DeleteString(index);*/
	mc4_textLayer.Initialize(m4_sTextLayer);
/*	index = mc4_symbolLayer.FindString(-1, "DEFPOINTS");
	if (index != CB_ERR)
		mc4_symbolLayer.DeleteString(index);*/


// 1. 레이어를 바꾸면 color button과 color text가 바뀐다.
// color button	--> SetColorButton()
// color text	--> PrintColorText()
// 2. Color만 바꾸면 color text만 바뀐다.// 1. 레이어를 바꾸면 color button과 color text가 마뀐다.
// color button	--> SetColorButton()
// color text	--> PrintColorText()
	SetColorBtn();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Dlg_Main::SetColorBtn()
{
	GetLayers();
	COLORREF color;
	// Layer이름으로 AutoCAD Color(0~256)와 RGB Color를 얻어낸다.
	color = GetRGBColor(m_symcolor, m4_sSymbolLayer);
	mc3_SymbolColor.SetBkColor(color);
	color = GetRGBColor(m_txtcolor, m4_sTextLayer);
	mc3_TextColor.SetBkColor(color);
	PrintColorText();
	UpdateData(FALSE);
}

void Dlg_Main::PrintColorText()
{
	// 여기서 UpdateData(TRUE)를 하면 Combo의 OnSelChange()에서 부를 경우
	// Combo의 text가 갱신이 안되는 현상이 생긴다.
//	UpdateData(TRUE);
	m3_sSymbolColorName = AcadColorText(m_symcolor, TRUE);
	m3_sTextColorName = AcadColorText(m_txtcolor, TRUE);
	UpdateData(FALSE);
}

// 콤보가 변경되면 선택한 레이어이름으로 변수를 갱신한다.
// - 콤보 Control Text를 변수로 갖고 있게 하기 위해서 만듬
// - 이상하게 Wizard에서 만든 변수가 update가 잘 안된다.
void Dlg_Main::GetLayers()
{
	int index;
	// 콤보의 index로 Text를 얻어내 layer 이름을 갱신한다.
	index = mc4_symbolLayer.GetCurSel();
	if (index != CB_ERR) mc4_symbolLayer.GetLBText(index, m4_sSymbolLayer);
	else m4_sSymbolLayer.Format(_T("0"));	

	index = mc4_textLayer.GetCurSel();
	if (index != CB_ERR) mc4_textLayer.GetLBText(index, m4_sTextLayer);
	else m4_sTextLayer.Format(_T("0"));	
}


COLORREF Dlg_Main::GetRGBColor(int acadcolor, CString LAYER)
{
	COLORREF color;
	int layercolor = acadLayer::getLayerColor(LAYER.GetBuffer(LAYER.GetLength()));

	if (acadcolor == 0 || acadcolor == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layercolor); //layer color로 구하기....
	else color = AcadRgb(acadcolor);
	return color;
}

void Dlg_Main::OnDsp3TextSel() 
{
	// TODO: Add your control notification handler code here
	typedef BOOL (*CallFunc)(AcDbDatabase*pDB, TCHAR *curLayer, TCHAR *layer);	
	HINSTANCE hDll;
//-- by iknow... 2006.5.22 --//

	CString strPath;	
	strPath = acpxDataLocation(3) + _T("\\SelLayer.irx");

	hDll = LoadLibrary(strPath);
	//hDll = LoadLibrary(getAppPath(_T("DSP.irx"))+_T("SelLayer.Dll"));
//
	if (hDll) {
		CallFunc lpCallFunc;
		lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallSelLayerDlg");
		CString curLayer = _T("");// = GetItemText(index, colnum);
		TCHAR Layer[256];	
		if (lpCallFunc(acdbCurDwg(), curLayer.GetBuffer(0), Layer)) {
			/*SetItemText(index, colnum, Layer);
			Invalidate();
			//부모에게 변경된 정보를 알려준다.
			if (GetParent()) {
				LV_DISPINFO dispinfo;
				dispinfo.hdr.hwndFrom = m_hWnd;
				dispinfo.hdr.idFrom = GetDlgCtrlID();
				dispinfo.hdr.code = LVN_ENDLABELEDIT;

				dispinfo.item.mask = LVIF_TEXT;
				dispinfo.item.iItem = index;
				dispinfo.item.iSubItem = colnum;
				dispinfo.item.pszText = NULL;
				dispinfo.item.cchTextMax = 0;
				COPYDATASTRUCT CDS;
				CDS.dwData = 2000;
				CDS.lpData = (VOID *)&dispinfo;
				GetParent()->SendMessage(WM_COPYDATA, (WPARAM)m_hWnd, (LPARAM)&CDS);
			}*/
			m3_sTextColorName = Layer;
			GetRGBColor(m_txtcolor, m3_sTextColorName);
			UpdateData(false);
		}
		FreeLibrary(hDll);
	}	
}


/*
bool LayerDlg(ads_name& sname, long& count)
{
	//1.Step Layer가 두개 이상 존재하는지 검색한다.
	//하나의 레이어만 존재한다면 대화상자는 올라오지 않는다.
	ads_name ename;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	CString sLayer;
	CStringList sList;
	bool OneLayer=true;

	if (count < 1) return true;
	sList.RemoveAll();
	for(int i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다.");
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다.");
			return false;
		}
		if (i==0) {//First 레이어 저장
			sLayer.Format("%s", pEnt->layer());
		} else {
			if (sLayer.CompareNoCase(pEnt->layer())) 
				OneLayer = false;
		}
		if (sList.Find(pEnt->layer()) == NULL)
			sList.AddTail(pEnt->layer());
		pEnt->close();
	}
	if (OneLayer) return true; //Layer 한개

	//2.Step 대화상자를 이용해 표현할 레이어 목록을 가져온다.
	CTemporaryResourceOverride thisResource;

	CDLayerSelDlg LSD(CWnd::FromHandle(adsw_acadMainWnd()));

	LSD.SetStringList(sList);
	if (LSD.DoModal()==IDCANCEL) return false;
	//IDOK 순간에 선택된 레이어 리스트가 형성이 된다.
	sList.RemoveAll();
	LSD.GetStringList(sList);//형성된 리스트를 가져온다.
	if (!sList.GetCount()) return false;

	//3.Step 목록에 없는 레이어는 삭제한다.
	for(i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		if (sList.Find(pEnt->layer()) == NULL) {
			pEnt->close();
			ads_ssdel(ename, sname);
			i--;
			count--;
		} else pEnt->close();
	}

	return true;
}
*/
void Dlg_Main::OnDsp3SymbolSel() 
{
	typedef BOOL (*CallFunc)(AcDbDatabase*pDB, TCHAR *curLayer, TCHAR *layer);	
	HINSTANCE hDll;
//-- by iknow... 2006.5.22 --//
	CString strPath;	
	strPath = acpxDataLocation(3) + _T("\\SelLayer.irx");

	hDll = LoadLibrary(strPath);
	//hDll = LoadLibrary(getAppPath(_T("DSP.irx"))+_T("SelLayer.Dll"));
//
	if (hDll) {
		CallFunc lpCallFunc;
		lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallSelLayerDlg");	
		CString curLayer = _T("");// = GetItemText(index, colnum);
		TCHAR Layer[256];	
		if (lpCallFunc(acdbCurDwg(), curLayer.GetBuffer(0), Layer)) {
			m3_sSymbolColorName = Layer;
			GetRGBColor(m_symcolor, m3_sSymbolColorName);
			UpdateData(false);
		}
		FreeLibrary(hDll);
	}

	//원하는 레이어를 선택한다.
    /*ads_name ename;
	if (!LayerDlg(ename, l)) {
		ads_ssfree(ename);
		return 1;
	}*/
}

void Dlg_Main::OnDsp3SymbolColor() 
{
	// TODO: Add your control notification handler code here
	GetLayers();
	int nColor = m_symcolor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, 
		acadLayer::getLayerColor(m3_sSymbolColorName.GetBuffer(m3_sSymbolColorName.GetLength()))) == Adesk::kTrue) {
		m_symcolor = nColor;
	}
	SetColorBtn();		
}

void Dlg_Main::OnDsp3TextColor() 
{
	// TODO: Add your control notification handler code here
	GetLayers();
	int nColor = m_txtcolor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, 
		acadLayer::getLayerColor(m3_sTextColorName.GetBuffer(m3_sTextColorName.GetLength()))) == Adesk::kTrue) {
		m_txtcolor = nColor;
	}
	SetColorBtn();	
}

void Dlg_Main::OnDspVwZoomin() 
{
	// TODO: Add your command handler code here
	mc1_preview.ZoomIn();
}

void Dlg_Main::OnDspVwZoomout() 
{
	// TODO: Add your command handler code here
	mc1_preview.ZoomOut();	
}

void Dlg_Main::OnDspVwZoomext() 
{
	// TODO: Add your command handler code here
	mc1_preview.ZoomExt();		
}

void Dlg_Main::OnDspVwZoomprev() 
{
	// TODO: Add your command handler code here
	mc1_preview.ZoomPrevious();		
}

void Dlg_Main::OnDspVwZoomwin() 
{
	// TODO: Add your command handler code here
	
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void GetLine(FILE *stream, char str[], bool &done, bool &file_end)	
{
	if(stream  == NULL) return;

	// 초기화 및 변수지정
	int i=-1;
	char ch;	
	done = false;
	file_end = false;

	// 다음(뉴라인, 리턴, 파일끝)이 아닌 문자를 담는다.
	do
	{
		ch = getc(stream);	
		str[++i] = ch;
	}
	while(ch!='\n' && ch!='\r' && ch!=EOF);	

	// 문자의 끝 지정
	if(ch == '\n' || ch == '\r')
	{	
		str[i] = '\0';	
		done = true;
	}

	// 파일의 끝 지정
	if(ch == EOF)
	{
		str[i] = '\0';	
		done = true;
		file_end = true;
	}
	return;
}


void GetCood()
{
	
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void Dlg_Main::OnDsp1Open() 
{
	// TODO: Add your control notification handler code here
	CString pathSelected;
	CString szFile;
	const TCHAR szFilters[]=_T("EXCEL CSV Files (*.CSV)|*.CSV||");	
	CKSFileDialog FD (TRUE, _T("fn2"), NULL,OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, szFilters,this);	
	FD.SetMyParent(this);
	FD.m_ofn.lpstrInitialDir = acpxDataLocation(8);		//-- by iknow... 2007.5.3 --//
	if (FD.DoModal() == IDOK) {
		CString filename, ext;
		filename = FD.GetFileTitle();
		if (filename.IsEmpty()) {
			AfxMessageBox(_T("화일 이름이 명시되지 않았습니다."), MB_ICONSTOP);	
			return;
		}
		szFile = FD.GetPathName();
	}
	else
		return;

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	// 2. Load Dwg
	FILE *stream = NULL;
	char str[_MAX_PATH] = {0};	
	char buf[_MAX_PATH] = {0};	
	char *pDest = NULL;	
	bool done, file_end;
	int result;

	AcGePoint2dArray ptArr;
	AcGePoint2d pt2d;
	if((stream = _tfopen(szFile, _T("r"))) == NULL) return;	
	
	GetLine(stream, str, done, file_end);

	while(!file_end)
	{
		pDest = strchr(str, ',');	
		result = pDest - str+1;

		if(pDest != NULL)
		{
			memset(buf, 0, sizeof(buf));
			strncpy(buf, str, result-1);	
			pt2d[0] = atof(buf);

			memset(buf, 0, sizeof(buf));
			strncpy(buf, str+result, strlen(str)- result);
			pt2d[1] = atof(buf);
			ptArr.append(pt2d);
		}

		memset(buf, 0, sizeof(buf));
		GetLine(stream, str, done, file_end);
	}

	// 불러들인 point를 리스트 콘트롤에 뿌린다.
	mc1_pointList.DeleteAllItems();		// RemoveAll List Control
	for(int i=0; i<ptArr.length(); i++) 
		AddListItem(i, ptArr.at(i)[0], ptArr.at(i)[1]);			
	fclose(stream);

	// 리스트에 있는 좌표를 Preview창의 데이터로 전송한다.
	ListToPreview();
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...  추후 걷어낼것..
void Dlg_Main::OnDsp1Save() 
{
	// TODO: Add your control notification handler code here
	CString pathSelected;
	CString szFile;

	const TCHAR szFilters[]=_T("EXCEL CSV Files (*.CSV)|*.CSV||");
	CKSFileDialog FD (FALSE, _T("fn2"), NULL,OFN_OVERWRITEPROMPT| OFN_HIDEREADONLY, szFilters);	
	FD.m_ofn.lpstrInitialDir = acpxDataLocation(8);		//-- by iknow... 2007.5.3 --//
	FD.SetMyParent(this);
	if (FD.DoModal() == IDOK) {
		CString filename, ext;
		filename = FD.GetFileTitle();
		if (filename.IsEmpty()) {
			AfxMessageBox(_T("화일 이름이 명시되지 않았습니다."), MB_ICONSTOP);	
			return;
		}
		szFile = FD.GetPathName();
	}
	else
		return;

	CString ext = szFile.Right(4);
	ext.MakeLower();
	if(ext.Compare(_T(".csv")) != 0)	
		szFile += _T(".csv");	

	// Write Routine.
	CString sx, sy;
	FILE *fp;
	fp = _tfopen(szFile.GetBuffer(0), _T("w"));	
	for(int i=0; i<mc1_pointList.GetItemCount(); i++)
	{
		sx = mc1_pointList.GetItemText(i,1);
		sy = mc1_pointList.GetItemText(i,2);

		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지, 유니코드 지원..
		char szBuf1[_MAX_PATH]={0}, szBuf2[_MAX_PATH]={0};
		strcpy(szBuf1, CT2A(sx));
		strcpy(szBuf2, CT2A(sy));		
		fprintf(fp, "%s,%s\n", szBuf1, szBuf2);	
	}
	fclose(fp);
}


void Dlg_Main::ListToPreview()
{
	CString sX, sY;
	CpDbList *pList = mc1_preview.GetObjList();
	CpDbPoint *fpt, *pPt = NULL;

	//-- by iknow... 2007.5.4 --//
	if (pList==NULL||mc1_pointList.GetItemCount()==0)	return;

	pList->RemoveAllData();
	for(int i=0; i<mc1_pointList.GetItemCount(); i++)
	{
		sX = mc1_pointList.GetItemText(i,1);
		sY = mc1_pointList.GetItemText(i,2);
		if(sX.IsEmpty() || sY.IsEmpty()) continue;

		pPt = new CpDbPoint;
		pPt->SetPoint(_tstof(sX), _tstof(sY));
		pList->AddTail(pPt);
		if(i==0) fpt = pPt;
	}
	if(fpt != pPt)
	{
		pPt = new CpDbPoint(*fpt);
		pList->AddTail(pPt);
	}

	OnDspVwZoomext();
}
void Dlg_Main::AddListItem(int nPos, double x, double y)
{
	CString s;
	int iItem = nPos, iSubItem, iActualItem;
	LV_ITEM		lvitem;
	CString		stName, msg;


	// Data Setting LV_ITEM;
	for (iSubItem = 0; iSubItem <3; iSubItem++)
	{
		lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
		lvitem.iItem = (iSubItem == 0)? iItem : iActualItem;
		lvitem.iSubItem = iSubItem;
		//lvitem.iImage = (iItem%2)?0:2;

		if(iSubItem == 0){
			msg.Format(_T("%d"), iItem);	
			lvitem.pszText = msg.GetBuffer(0);
		}
		if(iSubItem == 1){
			msg.Format(_T("%.2f"), x);	
			lvitem.pszText = msg.GetBuffer(0);
		}
		if(iSubItem == 2){
			msg.Format(_T("%.2f"), y);	
			lvitem.pszText = msg.GetBuffer(0);
		}

		// Insert Data from ListCtrl
		if (iSubItem == 0)
			iActualItem = mc1_pointList.InsertItem(&lvitem);
		else
			mc1_pointList.SetItem(&lvitem);
	}
}



BOOL Dlg_Main::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) 
{
	// TODO: Add your message handler code here and/or call default
	BOOL ret = CDialog::OnMouseWheel(nFlags, zDelta, pt);
	return ret;
}

void Dlg_Main::OnDsp1PointNumber() 
{
	UpdateData(true);
	DWORD dwCfg=mc1_preview.GetDispCfg();
	if(dwCfg & PreviewCtrl::DISP_POINTNUMBER){
		dwCfg &= ~PreviewCtrl::DISP_POINTNUMBER;
		mc1_preview.SetDispCfg(dwCfg);
		// 마크까지 꺼져 있으면 콘트롤 모두 끈다.
		if(!(dwCfg & PreviewCtrl::DISP_POINTMARK)) EnableText(false);
	}else{
		dwCfg = dwCfg | PreviewCtrl::DISP_POINTNUMBER;
		mc1_preview.SetDispCfg(dwCfg);
		// Text관련 콘트롤 모두 켠다.
		EnableText(true);
	}
	mc1_preview.Repaint();
}

void Dlg_Main::OnDsp1PointMark() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	DWORD dwCfg=mc1_preview.GetDispCfg();
	if(dwCfg & PreviewCtrl::DISP_POINTMARK){
		dwCfg &= ~PreviewCtrl::DISP_POINTMARK;
		mc1_preview.SetDispCfg(dwCfg);
		// 번호까지 꺼져 있으면 콘트롤 모두 끈다.
		if(!(dwCfg & ~PreviewCtrl::DISP_POINTNUMBER)) EnableText(false);
	}else{
		dwCfg = dwCfg | PreviewCtrl::DISP_POINTMARK;
		mc1_preview.SetDispCfg(dwCfg);
		// Text관련 콘트롤 모두 켠다.
		EnableText(true);
	}
	mc1_preview.Repaint();	
}

BOOL Dlg_Main::PreTranslateMessage(MSG* pMsg) 
{
	// 040709, mania
	// 1. 여기서 MSG를 받아서 그대로 넘기면 된다.
	// 2. 이런 방식으로 App에서 다른 App로도 넘길수 잇다.
	// 3. SendMessage()와 PostMessage()의 차이는
	//		SendMessage()는 동기식이고, PostMessage()는 비 동기식이다.
	//		다시 말해 PostMessage()는 Thread처럼 순서를 보장 할 수 없고
	//		SendMessage()는 순서를 지치면서 순차적으로 처리된다.
	// 4. Window Message는 SendMessage(), PostMessage()로 넘긴다면
	//		Wnd의 Event에 대한 것은 NotifyMessaeg로 넘길 수 있다.
	//		예를 들어 ListCtrl에 EN_SELCOLUMN과 같은 Event는 NotifyMessage로
	//		넘겨야 한다.
	// 5. Autocad도 마찬가지로 Arx를 이용해서 AutoCAD안에 보이지 않는 Wnd를 만들고
	//		이 Wnd와 외부 프로그램 간에 서로 통신하여 작업을 할 수 도 있다.
	//
/*	if(pMsg->message == WM_USER+1)
		AfxMessageBox("ListtoPreview");
	switch(pMsg->message){
	case WM_MOUSEWHEEL:
		::SendMessage(mc1_preview.GetSafeHwnd(), pMsg->message, pMsg->wParam, pMsg->lParam);
		break;	
	case WM_USER+1:
		AfxMessageBox("ListtoPreview");
		break;
	}*/
	return CDialog::PreTranslateMessage(pMsg);
}

void Dlg_Main::EnableText(bool bMode)
{
	CWnd *pWnd = GetDlgItem(IDC_DSP_2_TEXT_STYLE);
	CWnd *pWnd1 = GetDlgItem(IDC_DSP_2_TEXT_HEIGHT);
	if(pWnd && pWnd1){
		pWnd->EnableWindow(bMode);
		pWnd1->EnableWindow(bMode);
	}
}

void Dlg_Main::loadProfile()
{
/*	char inifile[_MAX_PATH]="\0", section[] = "DSP";
	sprintf(inifile, "%s\\CPCFG.info", acpxDataLocation(8));

	_LoadPro(section, "TABMAIN", m_nSelTab, 0, inifile);
	_LoadPro(section, "METHOD", m_method_radio, 0, inifile);
	_LoadPro(section, "OPTION1", m_option_HVA, 0, inifile);
	_LoadPro(section, "OPTION2", m_option_UpDn, 0, inifile);
	_LoadPro(section, "OPTION3", m_option_MaAt, 0, inifile);
	_LoadPro(section, "BLOCKHEIGHT", m_block_height, 2.5, inifile);
	_LoadPro(section, "BLOCKWIDTH", m_block_width, 0.5, inifile);
	_LoadPro(section, "BLOCKLENGTH", m_block_length, 2, inifile);
	_LoadPro(section, "FIXMODE", m_fix_length_check, 0, inifile);
	_LoadPro(section, "FIXLENGTH", m_fix_length, 100.0, inifile);
	_LoadPro(section, "BASEDRAW", m_base_draw_check, 0, inifile);
	_LoadPro(section, "LASTDIMSTY", m_dimSty, "", inifile);*/

}

void Dlg_Main::saveProfile()
{
/*	char inifile[_MAX_PATH]="\0", section[] = "DSP";
	sprintf(inifile, "%s\\CPCFG.info", acpxDataLocation(8));

	_SavePro(section, "TABMAIN", m_nSelTab, inifile);
	_SavePro(section, "METHOD", m_method_radio, inifile);
	_SavePro(section, "OPTION1", m_option_HVA, inifile);
	_SavePro(section, "OPTION2", m_option_UpDn, inifile);
	_SavePro(section, "OPTION3", m_option_MaAt, inifile);
	_SavePro(section, "BLOCKHEIGHT", m_block_height, inifile);
	_SavePro(section, "BLOCKWIDTH", m_block_width, inifile);
	_SavePro(section, "BLOCKLENGTH", m_block_length, inifile);
	_SavePro(section, "FIXMODE", m_fix_length_check, inifile);
	_SavePro(section, "FIXLENGTH", m_fix_length, inifile);
	_SavePro(section, "BASEDRAW", m_base_draw_check, inifile);
	_SavePro(section, "LASTDIMSTY", m_dimSty, inifile);*/
}

void Dlg_Main::OnContextMenu(CWnd* pWnd, CPoint point) 
{
	// TODO: Add your message handler code here

}

BOOL Dlg_Main::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	// TODO: Add your specialized code here and/or call the base class
	//AfxMessageBox("OnNotify");
	//const MSG *pMsg = GetCurrentMessage();
//	if(wParam ==  WM_USER+1)
//		AfxMessageBox("WM_USER+1");

	return CDialog::OnNotify(wParam, lParam, pResult);
}

void Dlg_Main::OnDsp1Delall() 
{
	// TODO: Add your control notification handler code here
	mc1_pointList.DeleteAllItems();
	ListToPreview();
}

void Dlg_Main::OnEndlabeleditListBuilding(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;

	LV_ITEM Item = pDispInfo->item;
	UINT code = Item.state;
//	if (code == ITEM_KILLFOCUS || code == ITEM_RETURN) {
		if (!Item.pszText) return; //Null Check
		if (!_tcslen(Item.pszText)) return;	

		// 처음 입력된 Level 이름은 Edit할 수 없다. 
		if (Item.iSubItem == 0)
		{
			AfxMessageBox(_T("레벨의 이름은 고칠 수 없습니다."));	
			return;
		}
		mc1_pointList.SetItemText(Item.iItem, Item.iSubItem, Item.pszText);
//	}	
	ListToPreview();
	*pResult = 0;
}

void Dlg_Main::OnSelchangeDsp4SymbolLayer() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	SetColorBtn();	
}

void Dlg_Main::OnSelchangeDsp4TextLayer() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	SetColorBtn();
}
