#include "stdafx.h"
#include "LegalPaletteDlg.h"
#include "AcadColor.h"

IMPLEMENT_DYNAMIC(CLegalPaletteDlg, CDialog)

CLegalPaletteDlg::CLegalPaletteDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLegalPaletteDlg::IDD, pParent)
	, m_drawMode(0)
{

}

CLegalPaletteDlg::~CLegalPaletteDlg()
{
}

void CLegalPaletteDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_STD, m_report_std);
	DDX_Control(pDX, IDC_LIST_LEGALITY, m_report_legality);
	DDX_Control(pDX, IDC_GRIDCTRL, m_gridCtrl);
	DDX_Control(pDX, IDC_BTN_TOOLS, m_btn_tools);
	DDX_Control(pDX, IDC_BTN_REMOVE, m_btn_remove);
	DDX_Control(pDX, IDC_BTN_CHECK, m_btn_check);
	DDX_Control(pDX, IDC_BTN_INSPECT, m_btn_inspect);
}

BEGIN_MESSAGE_MAP(CLegalPaletteDlg, CDialog)
	ON_WM_MEASUREITEM()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_TOOLS, &CLegalPaletteDlg::OnBnClickedBtnTools)
	ON_COMMAND(ID_STDMANAGE, &CLegalPaletteDlg::OnMenuStdManage)
	ON_COMMAND(ID_STDLAYER_CHANGE, &CLegalPaletteDlg::OnStdlayerChange)
	ON_COMMAND(ID_STDCHECK, &CLegalPaletteDlg::OnStdcheck)
	ON_COMMAND(ID_STDMAKE, &CLegalPaletteDlg::OnStdmake)
	ON_COMMAND(ID_ENTLAYER_CHANGE, &CLegalPaletteDlg::OnEntlayerChange)
	ON_COMMAND(ID_CURLAYER_CHANGE, &CLegalPaletteDlg::OnCurlayerChange)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_STD, &CLegalPaletteDlg::OnNMDblclkListStd)
	ON_NOTIFY(NM_CLICK, IDC_LIST_STD, &CLegalPaletteDlg::OnNMClickListStd)
	ON_NOTIFY(NM_CLICK, IDC_LIST_LEGALITY, &CLegalPaletteDlg::OnNMClickListLegality)
	ON_BN_CLICKED(IDC_BTN_REMOVE, &CLegalPaletteDlg::OnBnClickedBtnRemove)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_LEGALITY, &CLegalPaletteDlg::OnNMDblclkListLegality)
	ON_BN_CLICKED(IDC_BTN_CHECK, &CLegalPaletteDlg::OnBnClickedBtnCheck)
	ON_MESSAGE(MSG_SELCHANGE, &CLegalPaletteDlg::OnSelChangeMessage)
	ON_BN_CLICKED(IDC_BTN_INSPECT, &CLegalPaletteDlg::OnBnClickedBtnInspect)
END_MESSAGE_MAP()

BOOL CLegalPaletteDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InitContol();
	InitGridCtrl();
	LoadStdList();
	LoadLegalityList();

	return TRUE;
}

void CLegalPaletteDlg::InitContol()
{
	// 표준화 작성
	m_report_std.InsertColumn(0, _T("작성 목록"), LVCFMT_CENTER, 245);
	m_report_std.ModifyStyle( LVS_OWNERDRAWFIXED, 0, 0 );
	m_report_std.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_report_std.SetSortable(FALSE);
	// 적법성 검토
	m_report_legality.InsertColumn(0, _T("작성 목록"), LVCFMT_CENTER, 245);
	m_report_legality.ModifyStyle( LVS_OWNERDRAWFIXED, 0, 0 );
	m_report_legality.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_report_legality.SetSortable(FALSE);
}

void CLegalPaletteDlg::InitGridCtrl()
{
	m_gridCtrl.EnableDragAndDrop(FALSE);
	m_gridCtrl.EnableTitleTips(FALSE);
	m_gridCtrl.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xFF));

	m_gridCtrl.SetEditable(false);
	m_gridCtrl.SetAutoSizeStyle();
	m_gridCtrl.SetListMode();
	m_gridCtrl.AutoSize();
	m_gridCtrl.SetFixedColumnSelection(FALSE);
	m_gridCtrl.SetCompareFunction(CGridCtrl::pfnCellTextCompare);
	m_gridCtrl.SetHeaderSort();

	m_gridCtrl.SetRowCount(5);
	m_gridCtrl.SetColumnCount(2);

	m_gridCtrl.SetFixedBkColor(RGB(255, 255, 255));
	m_gridCtrl.SetFixedTextColor(RGB(0, 0, 0));

	GV_ITEM Item;
	TCHAR* lpszHeaders[] = { _T("요소명"), _T("레이어"), _T("색상"), _T("면적 또는 길이"), _T("요소 속성") };
	int headerSize = sizeof(lpszHeaders) / sizeof(TCHAR*);
	int rowCount = m_gridCtrl.GetRowCount();

	if( headerSize == rowCount ) 
	{
		for(int i=0; i < headerSize; i++)
		{
			Item.mask = GVIF_TEXT;
			Item.row = i;
			Item.col = 0;
			Item.strText = lpszHeaders[i];
			m_gridCtrl.SetItem(&Item);
			m_gridCtrl.SetItemBkColour(i,0,RGB(200,200,200));
		}
	}
}

void CLegalPaletteDlg::ClearStdList()
{
	m_report_std.DeleteAllItems();
}

void CLegalPaletteDlg::ClearLegalityList()
{
	m_report_legality.DeleteAllItems();
}

void CLegalPaletteDlg::AddList(CReportCtrl* pCtrl,CString newItem)
{
	if( pCtrl == NULL )
		return;

	int nItemCount = pCtrl->GetItemCount();

	pCtrl->InsertItem(nItemCount, _T(""));
	pCtrl->SetItemText(nItemCount, 0, newItem);
}

void CLegalPaletteDlg::LoadStdList()
{
	ClearStdList();

	LPCTSTR lptszList[] = {
		                  _T("표지 작성"), _T("표제 수정"), _T("도면명 표시 그리기"), _T("실명 표시 그리기"),
						  _T("평면-단면-입면-전개 표시 그리기"), _T("창호부호 표시 그리기"),
						  _T("구름개정 표시 그리기")
	                    };

	for(int i=0; i < sizeof(lptszList) / sizeof(LPTSTR); i++)
		AddList(&m_report_std, lptszList[i]);
}

void CLegalPaletteDlg::LoadLegalityList()
{
	ClearLegalityList();

	LPCTSTR lptszList[] = {
		_T("대지 경계선"), _T("실사용 대지 면적"), _T("제외 면적선"),
		_T("도로선"), _T("도로 중심선"), _T("건축선"),
		_T("건물 외곽 중심선"), _T("건물 외곽선"), _T("공개공지 면적"),
		_T("건축선과 이격거리"), _T("인접대지경계선과 이격거리"), _T("조경 면적"),
		_T("층별(바닥) 면적")
	};

	for(int i=0; i < sizeof(lptszList) / sizeof(LPTSTR); i++)
		AddList(&m_report_legality, lptszList[i]);
}

void CLegalPaletteDlg::ShowLegalMenu()
{
	CMenu menu;
	CMenu *pSubmenu;
	CPoint pos;
	RECT rt;

	GetWindowRect(&rt);

	menu.LoadMenu(IDR_MENU_LEGAL);
	pSubmenu = menu.GetSubMenu(0);
	GetCursorPos(&pos);
	pSubmenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, /*pos.x*/rt.right, pos.y, this);
	menu.DestroyMenu();
}

void CLegalPaletteDlg::OnBnClickedBtnTools()
{
	ShowLegalMenu();
}

void CLegalPaletteDlg::OnMenuStdManage()
{
	ExecuteCommand(_T("_StdLayerMgr"));
}

void CLegalPaletteDlg::OnStdlayerChange()
{
	ExecuteCommand(_T("_StdLayerChange"));
}

void CLegalPaletteDlg::OnStdcheck()
{
	ExecuteCommand(_T("_StdDwgInspection"));
}

void CLegalPaletteDlg::OnStdmake()
{
	ExecuteCommand(_T("_StdLayerMake"));
}

void CLegalPaletteDlg::OnEntlayerChange()
{
	ExecuteCommand(_T("_StdLayerEnt"));
}

void CLegalPaletteDlg::OnCurlayerChange()
{
	ExecuteCommand(_T("_StdLayerCur"));
}

bool CLegalPaletteDlg::ExecuteCommand(CString cmdText)
{
	if(!acdbCurDwg() || !curDoc()) return false; //----- by JGKang 20120619

	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	icedPostCommand(_T("CANCELCMD"));
	icedPostCommand(cmdText);
	return true;
}

void CLegalPaletteDlg::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	if( nIDCtl == IDC_LIST_STD || nIDCtl == IDC_LIST_LEGALITY )
	{
		lpMeasureItemStruct->itemHeight += 8;
	}
	
	CDialog::OnMeasureItem(nIDCtl, lpMeasureItemStruct);
}

void CLegalPaletteDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	
	ResizeControls();
	ResizeColumns();
}

void CLegalPaletteDlg::ResizeControls()
{
	CWnd* pWnd = NULL;
	CRect crtClient;
	CRect crtTools, crtStdList, crtLegalityList, crtAttReport;
	CRect crtGroupStd, crtGroupLegality, crtGroupAtt;
	CRect crtBtnInspect, crtBtnRemove, crtBtnCheck;
	
	GetClientRect(&crtClient);
	// 표준화 도구 버튼 배치 (리소스 에디터의 위치를 그대로 사용하고 크기만 조절)
	if( IsWindow(m_btn_tools.GetSafeHwnd()) )
	{
		m_btn_tools.GetWindowRect(&crtTools);
		ScreenToClient(&crtTools);
		crtTools.SetRect(crtTools.left, crtTools.top, crtClient.right - 7, crtTools.top + 21);
		m_btn_tools.MoveWindow(&crtTools);
	}
	// 표준화 작성 그룹 (표준화 도구 버튼으로부터 상대거리 계산)
	pWnd = GetDlgItem(IDC_GROUP_STD);
	if( pWnd != NULL )
	{
		crtGroupStd.SetRect(crtTools.left, crtTools.bottom + 10, crtClient.right - 7, (crtClient.bottom / 3) - 5);
		pWnd->MoveWindow(&crtGroupStd);
		pWnd = NULL;
	}
	// 표준화 작성 리스트 (표준화 작성 그룹으로부터 상대거리 계산)
	if( IsWindow(m_report_std.GetSafeHwnd()) )
	{
		crtStdList.SetRect(crtGroupStd.left + 7, crtGroupStd.top + 21, crtGroupStd.right - 7, crtGroupStd.bottom - 7);
		m_report_std.MoveWindow(&crtStdList);
	}
	// 적법성 검토 그룹 (표준화 작성 그룹으로부터 상대거리 계산)
	pWnd = GetDlgItem(IDC_GROUP_LEGALITY);
	if( pWnd != NULL )
	{
		crtGroupLegality.SetRect(crtGroupStd.left, crtGroupStd.bottom + 10, crtClient.right - 7, crtClient.bottom -  7);
		pWnd->MoveWindow(&crtGroupLegality);
		pWnd = NULL;
	}
	// 속성 그룹 (적법성 검토 그룹으로 부터 고정 크기)
	pWnd = GetDlgItem(IDC_GROUP_ATT);
	if( pWnd != NULL )
	{
		crtGroupAtt.SetRect(crtGroupLegality.left + 7, crtGroupLegality.bottom - 130, crtGroupLegality.right - 7, crtGroupLegality.bottom - 7);
		pWnd->MoveWindow(&crtGroupAtt);
		pWnd = NULL;
	}
	// 도면요소 검토 버튼
	if( IsWindow(m_btn_inspect.GetSafeHwnd()) )
	{
		crtBtnInspect.SetRect(crtGroupLegality.left + 85, crtGroupLegality.top - 5, crtGroupLegality.right, crtGroupLegality.top + 15);
		m_btn_inspect.MoveWindow(&crtBtnInspect);
	}
	// 적법성 검토 리스트 (적법성 그룹 및 속성 그룹으로부터 상대거리 계산)
	if( IsWindow(m_report_legality.GetSafeHwnd()) )
	{
		crtLegalityList.SetRect(crtGroupLegality.left + 7, crtGroupLegality.top + 21, crtGroupLegality.right - 7, crtGroupAtt.top - 43);
		m_report_legality.MoveWindow(&crtLegalityList);
	}
	// 요소 확인 버튼 (적법성 검토 리스트로 부터 상대거리 계산)
	if( IsWindow(m_btn_check.GetSafeHwnd()) )
	{
		crtBtnCheck.SetRect(crtLegalityList.left, crtLegalityList.bottom + 7, crtLegalityList.right / 2 , crtLegalityList.bottom + 28);
		m_btn_check.MoveWindow(&crtBtnCheck);
	}
	// 속성 제거 버튼 (요소 확인 버튼과 적법성 검토 리스트로 부터 상대거리 계산)
	if( IsWindow(m_btn_remove.GetSafeHwnd()) )
	{
		crtBtnRemove.SetRect(crtBtnCheck.right + 10, crtBtnCheck.top, (crtLegalityList.right / 2) * 2, crtBtnCheck.bottom);
		m_btn_remove.MoveWindow(&crtBtnRemove);
	}
	// 속성 그리드 (속성 그룹으로 부터 상대거리)
	if( IsWindow(m_gridCtrl.GetSafeHwnd()) )
	{
		crtAttReport.SetRect(crtGroupAtt.left + 7, crtGroupAtt.top + 14, crtGroupAtt.right - 7, crtGroupAtt.bottom - 7);
		m_gridCtrl.MoveWindow(&crtAttReport);
	}
}

void CLegalPaletteDlg::ResizeColumns()
{
	CRect crtStdControl, crtLegalityContorl, crtGridControl;
	// 표준화 작성 리스트 열
	m_report_std.GetWindowRect(&crtStdControl);
	ScreenToClient(&crtStdControl);
	m_report_std.SetColumnWidth(0, crtStdControl.Width()-21);
	// 적법성 검토 리스트 열
	m_report_legality.GetWindowRect(&crtLegalityContorl);
	ScreenToClient(&crtLegalityContorl);
	m_report_legality.SetColumnWidth(0, crtLegalityContorl.Width()-21);
	// 속성 그리드 열
	m_gridCtrl.GetWindowRect(&crtGridControl);
	ScreenToClient(&crtGridControl);

	double gridwidth = crtGridControl.Width();
	double colwidth = gridwidth/2;
	m_gridCtrl.SetColumnWidth(0, colwidth);
	m_gridCtrl.SetColumnWidth(1, gridwidth-colwidth-21);
}

void CLegalPaletteDlg::OnNMDblclkListStd(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);

	ExecuteStdDraw(GetStdCurSel());

	*pResult = 0;
}

void CLegalPaletteDlg::OnNMDblclkListLegality(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	
	ExecuteLegalityDraw(GetLegalityCurSel());

	*pResult = 0;
}


bool CLegalPaletteDlg::ExecuteStdDraw(int nIndex)
{
	if( nIndex < 0 ) return false;

	switch( nIndex )
	{
	case 0:  // 시트 그리기
		ExecuteCommand(_T("_CreateStdSheet"));
		break;
	case 1:  // 시트 수정
		ExecuteCommand(_T("_ModifyStdSheet"));
		break;
	case 2: // 도면명 표시 그리기
		ExecuteCommand(_T("_RepSignName"));
		break;
	case 3: // 실명 표시 그리기
		ExecuteCommand(_T("_RepSignRoom"));
		break;
	case 4: // 평면-단면-입면-전개 표시 그리기
		ExecuteCommand(_T("_RepSignSpread"));
		break;
	case 5: // 창호부호 표시 그리기
		ExecuteCommand(_T("_RepSignWindow"));
		break;
	case 6: // 구름개정 표시 그리기
		ExecuteCommand(_T("_DrawCloude"));
		break;
	default:
		return false;
	}
	return true;
}

bool CLegalPaletteDlg::ExecuteLegalityDraw(int nIndex)
{
	if( nIndex < 0 ) return false;

	switch( nIndex )
	{
	case 0:
		ExecuteCommand(_T("_DrawLandBorder"));
		break;
	case 1:
		ExecuteCommand(_T("_DrawRealLandArea"));
		break;
	case 2:
		ExecuteCommand(_T("_DrawExceptedArea"));
		break;
	case 3:
		ExecuteCommand(_T("_DrawRoad"));
		break;
	case 4:
		ExecuteCommand(_T("_DrawCenterRoad"));
		break;
	case 5:
		ExecuteCommand(_T("_DrawArch"));
		break;
	case 6:
		ExecuteCommand(_T("_DrawCenterOutline"));
		break;
	case 7:
		ExecuteCommand(_T("_DrawOutline"));
		break;
	case 8:
		ExecuteCommand(_T("_DrawPublicArea"));
		break;
	case 9:
		ExecuteCommand(_T("_DrawDistToArch"));
		break;
	case 10:
		ExecuteCommand(_T("_DrawDistToLandBorder"));
		break;
	case 11:
		ExecuteCommand(_T("_DrawLandscapeArea"));
		break;
	case 12:
		ExecuteCommand(_T("_DrawFloorArea"));
		break;
	default:
		return false;
	}
	return true;
}

void CLegalPaletteDlg::OnBnClickedBtnRemove()
{
	ExecuteCommand(_T("_RemoveAttribute"));
}

void CLegalPaletteDlg::OnBnClickedBtnCheck()
{
	int nIndex = GetLegalityCurSel();

	if( nIndex < 0 ) return;

	switch( nIndex )
	{
	case 0:
		ExecuteCommand(_T("_CheckLandBorder"));
		break;
	case 1:
		ExecuteCommand(_T("_CheckRealLandArea"));
		break;
	case 2:
		ExecuteCommand(_T("_CheckExceptedArea"));
		break;
	case 3:
		ExecuteCommand(_T("_CheckRoad"));
		break;
	case 4:
		ExecuteCommand(_T("_CheckCenterRoad"));
		break;
	case 5:
		ExecuteCommand(_T("_CheckArch"));
		break;
	case 6:
		ExecuteCommand(_T("_CheckCenterOutline"));
		break;
	case 7:
		ExecuteCommand(_T("_CheckOutline"));
		break;
	case 8:
		ExecuteCommand(_T("_CheckPublicArea"));
		break;
	case 9:
		ExecuteCommand(_T("_CheckDistToArch"));
		break;
	case 10:
		ExecuteCommand(_T("_CheckDistToLandBorder"));
		break;
	case 11:
		ExecuteCommand(_T("_CheckLandscapeArea"));
		break;
	case 12:
		ExecuteCommand(_T("_CheckFloorArea"));
		break;
	default:
		return;
	}
}

void CLegalPaletteDlg::OnBnClickedBtnInspect()
{
	ExecuteCommand(_T("_InspectLegalDWG"));
}

void CLegalPaletteDlg::OnNMClickListStd(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);

	m_drawMode = 0;

	*pResult = 0;
}

void CLegalPaletteDlg::OnNMClickListLegality(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);

	m_drawMode = 1;

	*pResult = 0;
}

int CLegalPaletteDlg::GetStdCurSel()
{
	return m_report_std.GetNextItem( -1, LVNI_SELECTED );
}

int CLegalPaletteDlg::GetLegalityCurSel()
{
	return m_report_legality.GetNextItem( -1, LVNI_SELECTED );
}

LRESULT CLegalPaletteDlg::OnSelChangeMessage(WPARAM wParam/* =0 */, LPARAM lParam/* =0 */)
{
	UpdatePaletteAtt();
	return 1;
}

void CLegalPaletteDlg::UpdatePaletteAtt()
{
	if(!acdbCurDwg() || !curDoc()) return;
		
	switch( GetSelectionStat() )
	{
	case kNone:
		m_gridCtrl.SetItemText(0,1,_T("-"));
		m_gridCtrl.SetItemText(1,1,_T("-"));
		m_gridCtrl.SetItemText(2,1,_T("-"));
		m_gridCtrl.SetItemBkColour(2, 1, CLR_DEFAULT);
		m_gridCtrl.SetItemText(3,1,_T("-"));
		m_gridCtrl.SetItemText(4,1,_T("-"));
		break;
	case kSingle:
		UpdateAtt();
		break;
	case kMultiple:
		m_gridCtrl.SetItemText(0,1,_T("* 다양함 *"));
		m_gridCtrl.SetItemText(1,1,_T("* 다양함 *"));
		m_gridCtrl.SetItemText(2,1,_T("* 다양함 *"));
		m_gridCtrl.SetItemBkColour(2, 1, CLR_DEFAULT);
		m_gridCtrl.SetItemText(3,1,_T("* 다양함 *"));
		m_gridCtrl.SetItemText(4,1,_T("* 다양함 *"));
		break;
	default:
		break;
	}
	// 열 다시 그림
	m_gridCtrl.RedrawColumn(1);
}

void CLegalPaletteDlg::UpdateAtt()
{
	AcDbObjectIdArray idArr;
	if( rg_getCSSEntity(idArr, PLW_TYPE) )
	{
		int idLen = idArr.length();

		for(int i=0; i < idLen; i++)
		{
			AcDbEntity* pEnt = rg_OpenEntity(idArr[i],FALSE);

			if( pEnt != NULL )
			{
				TCHAR* pLayerName = pEnt->layer();
				CString layerName = pLayerName;
				CString layerDesc = CLegalLayerName::GetStdLayerDesc(pLayerName);
				AcDbObjectId layerID = pEnt->layerId();
				
				acutDelString(pLayerName);
				pLayerName = NULL;

				if( layerDesc.IsEmpty() )
				{
					pEnt->close();
					continue;
				}
				// 요소명
				m_gridCtrl.SetItemText(0, 1, layerDesc);
				// 레이어
				m_gridCtrl.SetItemText(1, 1, layerName);
				// 색상 및 색상명(레이어)
				AcDbLayerTableRecord* pRecord = (AcDbLayerTableRecord*)rg_OpenSymbolTableRecord(layerID, FALSE);
				if( pRecord != NULL )
				{
					AcCmColor layerColor = pRecord->color();
					int nColorIndex = layerColor.colorIndex();
					CString strIndex = _T("");

					COLORREF rgb = AcadRgb(nColorIndex);
					strIndex.Format(_T("%d"), nColorIndex);
					m_gridCtrl.SetItemBkColour(2, 1, rgb);
					m_gridCtrl.SetItemFgColour(2, 1, CompleRgb(rgb));
					m_gridCtrl.SetItemText(2, 1, strIndex);

					pRecord->close();
				}
				// 면적 또는 길이
				AcDbPolyline* pLine = dynamic_cast<AcDbPolyline*>(pEnt);
				if( pLine != NULL )
				{
					bool bClosed = pLine->isClosed() ? true : false;
					CString strValue = _T("");

					if( bClosed )
					{
						double dArea = 0.0000;
						if( pLine->getArea(dArea) == Acad::eOk )
							strValue.Format(_T("%.3f m2"),dArea / 1000000);		
					}
					else
					{
						double nparam = 0.0000;
						double dist = 0.0000;
						pLine->getEndParam(nparam);
						pLine->getDistAtParam(nparam,dist);
						strValue.Format(_T("%.f mm"), dist);

					}
					m_gridCtrl.SetItemText(3, 1, strValue);
				}
				// 요소 속성
				CString strDesc = _T("");
				if( layerName == CLegalLayerName::LandscapeAreaName() )
				{
					RgXdata xdata(idArr[i], _T("UAIS_INFO"));
					if( xdata.IsExistXdata() )
					{
						CString strData = _T("");

						xdata.GetIntTagData(1010, strData);

						switch( strData.GetAt(0) )
						{
						case 'F':
							strDesc = _T("지상 조경");
							break;
						case 'R':
							strDesc = _T("옥상 조경");
							break;
						case 'P':
							strDesc = _T("피로티 등 조경");
							break;
						default:
							strDesc = _T("-");
							break;
						}
					}
				}
				else if( layerName == CLegalLayerName::FloorName() )
				{
					RgXdata xdata(idArr[i], _T("UAIS_INFO"));
					if( xdata.IsExistXdata() )
					{
						CString strData = _T("");

						xdata.GetIntTagData(1006, strData);

						switch( strData.GetAt(0) )
						{
						case 'A':
							strDesc = _T("바닥 면적");
							break;
						case 'R':
							strDesc = _T("제외 면적");
							break;
						default:
							strDesc = _T("-");
							break;
						}
					}
				}
				else
					strDesc = _T("-");
				
				m_gridCtrl.SetItemText(4, 1, strDesc);
			}
			pEnt->close();
		}
	}
}

CLegalPaletteDlg::SELECTION_STAT CLegalPaletteDlg::GetSelectionStat()
{
	AcDbObjectIdArray idArr;
	if( rg_getCSSEntity(idArr, PLW_TYPE) )
	{
		if( idArr.length() <= 0 ) return kNone;
		if( idArr.length() == 1 ) return kSingle;
	
		return kMultiple;
	}
	return kNone;
}

BOOL CLegalPaletteDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
