#include "stdafx.h"
#include "InspectDlg.h"

IMPLEMENT_DYNAMIC(CInspectDlg, CDialog)

CInspectDlg::CInspectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CInspectDlg::IDD, pParent)
{
	
}

CInspectDlg::~CInspectDlg()
{
}

void CInspectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_REPORT, m_report);
	DDX_Control(pDX, IDC_BTN_ZOOM, m_btn_zoom);
	DDX_Control(pDX, IDC_BTN_CHECK, m_btn_check);
}

BEGIN_MESSAGE_MAP(CInspectDlg, CDialog)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_REPORT, OnNMDblclkReport)
	ON_BN_CLICKED(IDOK, &CInspectDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_ZOOM, &CInspectDlg::OnBnClickedBtnZoom)
	ON_BN_CLICKED(IDC_BTN_CHECK, &CInspectDlg::OnBnClickedBtnCheck)
	ON_WM_CLOSE()
END_MESSAGE_MAP()

BOOL CInspectDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_checkImageList.Create(20,20,ILC_COLOR32 | ILC_MASK, 0, 1);

	CBitmap bm1, bm2;
	
	bm1.LoadBitmap(IDB_BITMAP_GOOD);
	m_checkImageList.Add(&bm1,RGB(255,0,255));
	bm2.LoadBitmap(IDB_BITMAP_NOGOOD);
	m_checkImageList.Add(&bm2,RGB(255,0,255));
	m_report.SetImageList(&m_checkImageList);

	LoadStdLayersList();
	LoadClosedLayersList();
	LoadXDATALayerList();

	InitContol();

	return TRUE;
}

void CInspectDlg::LoadStdLayersList()
{
	CStringArray stdLayeArr;
	CLegalLayerName::GetStdLayerList(stdLayeArr);

	for(int i=0; i < stdLayeArr.GetCount(); i++)
		m_stdLayerArr.Append(stdLayeArr[i]);
}

void CInspectDlg::LoadClosedLayersList()
{
	if( !m_closedLayerArr.IsEmpty() )		m_closedLayerArr.RemoveAll();
	/** @TODO 여기에 폐곡선인 레이어명을 추가해줍니다.<br>
	여기에 없는 레이어는 개곡선으로 취급되게 됩니다
    */
	m_closedLayerArr.Append(CLegalLayerName::LandBorderName());
	m_closedLayerArr.Append(CLegalLayerName::RealLandAreaName());
	m_closedLayerArr.Append(CLegalLayerName::CenterOutlineName());
	m_closedLayerArr.Append(CLegalLayerName::PublicAreaName());
	m_closedLayerArr.Append(CLegalLayerName::LandscapeAreaName());
	m_closedLayerArr.Append(CLegalLayerName::FloorName());
}

void CInspectDlg::LoadXDATALayerList()
{
	m_xdataLayerArr.Append(CLegalLayerName::LandscapeAreaName());
	m_xdataLayerArr.Append(CLegalLayerName::FloorName());
}

void CInspectDlg::InitContol()
{
	CRect rect;
	m_report.GetClientRect(&rect);

	int nColWid[] = {
                     (int)((rect.Width() - 16)*0.08), (int)((rect.Width() - 16)*0.13),
                     (int)((rect.Width() - 16)*0.15), (int)((rect.Width() - 16)*0.15),
                     (int)((rect.Width() - 16)*0.13), (int)((rect.Width() - 16)*0.13),
					 (int)((rect.Width() - 16)*0.25)
	                };

	m_report.InsertColumn(0, _T("상태"), LVCFMT_CENTER, nColWid[0]);
	m_report.InsertColumn(1, _T("객체 핸들"), LVCFMT_LEFT, nColWid[1]);
	m_report.InsertColumn(2, _T("표준 레이어 명"), LVCFMT_LEFT, nColWid[2]);
	m_report.InsertColumn(3, _T("도면 요소"), LVCFMT_LEFT, nColWid[3]);
	m_report.InsertColumn(4, _T("폐곡선 여부"), LVCFMT_LEFT, nColWid[4]);
	m_report.InsertColumn(5, _T("면적(m2)"), LVCFMT_LEFT, nColWid[5]);
	m_report.InsertColumn(6, _T("비 고"), LVCFMT_LEFT, nColWid[6]);
	m_report.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_report.SetSortable(FALSE);
}

bool CInspectDlg::RefreshData()
{
	m_report.DeleteAllItems();

	for(int i=0; i < m_stdLayerArr.Length(); i++)
	{
		long dummy = 0;
		CString layerName = m_stdLayerArr[i];

		CheckValidate(layerName);
	}
	return true;
}

bool CInspectDlg::CheckValidate(CString layerName)
{
	if (layerName.IsEmpty() || !GetAllObjectID(layerName) )
		return false;

	for(int j=0; j < m_objIDArr.length(); j++)
	{
		bool bIsValid = true;
		bool bIsClosedLayer = false;
		long nIndex   = 0;
		CString strReason = _T("-");
		INSPECT_DATA data;
		AcDbObjectId objID = m_objIDArr[j];
		AcDbPolyline* pLine = (AcDbPolyline*)rg_OpenEntity(objID, FALSE);

		data.strHandle = rg_GetObjHandleStr(objID);
		data.strLayerName = layerName;
		data.strElementName = CLegalLayerName::GetStdLayerDesc(layerName);
		data.bIsClosed = IsClosedLine(pLine); // 라인이 닫혀있는지 판단할때 오차를 감안하도록 수정

		bIsClosedLayer = m_closedLayerArr.Find(layerName,nIndex);

		if( bIsClosedLayer )
		{
			bIsValid = data.bIsClosed ? true : false;

			if ( bIsValid )
			{
				pLine->getArea(data.dArea);
				data.dArea /= 1000000;
			}
			else
			{
				data.dArea = 0.00;
				strReason = _T("객체는 폐곡선이어야 합니다.");
			}
		}
		else
		{
			data.dArea = 0.00;
			bIsValid = true;  // 개곡선 레이어는 라인의 개폐여부 상관없이 TRUE
		}
		// XDATA 점검
		switch( XdataCheck(objID, layerName) )
		{
		case 0: // XDATA가 있어야 되는데 없음 (문제있음)
			bIsValid = false;
			strReason = _T("적법성 검토 객체가 아닙니다.");
			break;
		case 1: // XDATA가 있어야 하고 또한 존재함 (이상없음)
			break;
		default: // XDATA가 없어도 되는 레이어임 (점검이 필요없음)
			break;
		}

		InsertRow(data,bIsValid,strReason);

		pLine->close();
		pLine = NULL;
	}
	
	return true;
}

int CInspectDlg::XdataCheck(AcDbObjectId objID, CString layerName)
{
	long dummy = 0;
	// XDATA 점검 목록에 있으면 점검 실시
	if( m_xdataLayerArr.Find(layerName,dummy) )
	{
		RgXdata xdata(objID,_T("UAIS_INFO"));

		if( xdata.IsExistXdata() )
		{
			int     nTag = 0;
			int     nValue = 0;
			// TODO : 여기 if ~ else 구문에 xdata 구분 항목을 추가해줍니다
			if( xdata.GetIntTagData(1010,nTag) ) // 1010 - 조경면적
			{
				if( layerName == CLegalLayerName::LandscapeAreaName() )
					return 1;
				else
					return 0;
			}
			else if( xdata.GetIntTagData(1000,nValue) ) // 1000 - 층별(바닥) 면적
			{
				if( layerName == CLegalLayerName::FloorName() )
					return 1;
				else
					return 0;
			}
			return 1;
		}
		else
			return 0;
	}
	return 3;
}

void CInspectDlg::InsertRow(INSPECT_DATA data, bool bIsValid, CString strReason)
{
	int     nItemCount = m_report.GetItemCount();
	CString strArea    = _T("");

	m_report.InsertItem(nItemCount, _T(""), bIsValid ? 0 : 1);
	m_report.SetItemText(nItemCount, 0, _T(""));
	m_report.SetItemText(nItemCount, 1, data.strHandle);
	m_report.SetItemText(nItemCount, 2, data.strLayerName);
	m_report.SetItemText(nItemCount, 3, data.strElementName);
	m_report.SetItemText(nItemCount, 4, data.bIsClosed ? _T("예") : _T("아니오"));
	
	strArea.Format(_T("%.3f"),data.dArea);
	m_report.SetItemText(nItemCount, 5, strArea);

	m_report.SetItemText(nItemCount, 6, strReason);

	if( bIsValid )
		m_report.SetItemTextColor(nItemCount,-1,RGB(0,0,255));
	else
		m_report.SetItemTextColor(nItemCount,-1,RGB(255,0,0));
}

bool CInspectDlg::IsClosedLayer(LPCTSTR layerName)
{
	long nIndex = 0;
	return m_closedLayerArr.Find(layerName,nIndex);
}

bool CInspectDlg::IsClosedLine(AcDbPolyline* pPoly)
{
	if( pPoly->isClosed() ) return true;

	int numVerts = pPoly->numVerts();
	AcGePoint2d start, end;

	pPoly->getPointAt(0, start);
	pPoly->getPointAt(numVerts - 1, end);

	if( start.distanceTo(end) < 0.00001 )
		return true;

	return false;
}

bool CInspectDlg::GetAllObjectID(LPCTSTR layerName)
{
	m_objIDArr.removeAll();

	AcDbObjectIdArray idArr;

	if ( rg_getAllEntity(idArr,PLW_TYPE,layerName) )
	{
		if( idArr.length() > 0 )
		{
			m_objIDArr = idArr;
			return true;
		}
	}
	return false;
}

void CInspectDlg::OnNMDblclkReport(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	DWORD dwSelIndex = pNMListView->iItem;

	if(dwSelIndex == -1) 
		return;

	ZoomObject(dwSelIndex);
}

void CInspectDlg::Highlight(AcDbEntity* pEnt)
{
	pEnt->highlight();
	acedRedraw(NULL,NULL);

	m_lastHilightID = pEnt->objectId();
}

void CInspectDlg::UnHighlightLastObject()
{
	if( m_lastHilightID.isNull() || !m_lastHilightID.isValid() )
		return;

	AcDbEntity* pEnt = rg_OpenEntity(m_lastHilightID,FALSE);

	if( pEnt == NULL )
		return;

	pEnt->unhighlight();
	acedRedraw(NULL,NULL);

	pEnt->close();
}

void CInspectDlg::ZoomObject(DWORD dwSelIndex)
{
	CString strHandle = m_report.GetItemText(dwSelIndex,1);

	if( strHandle.IsEmpty() )
		return;

	AcDbObjectId objId = rg_GetObjectId(strHandle);
	AcDbEntity* pEnt = rg_OpenEntity(objId, FALSE);

	if( pEnt == NULL )
		return;

	AcDbExtents ext;
	if( pEnt->getGeomExtents(ext) == Acad::eOk)
	{
		AcGePoint3d ptMin, ptMax, ptCen;
		ptMin = ext.minPoint();
		ptMax = ext.maxPoint();
		ptCen = rg_dividePoint(ptMin, ptMax);

		ads_point adsPT = {ptCen.x, ptCen.y, ptCen.z};

		double dWidth = ptMax.x - ptMin.x;
		double dHeight = ptMax.y - ptMin.y;

		rg_SetZoomView(adsPT, fabs(ptMax.x-ptMin.x) + (dWidth * 0.10), fabs(ptMax.y-ptMin.y) + (dHeight * 0.10));
	}
	// 이전 오브젝트 하이라이트를 끄고 새로운 오브젝트에 하이라이트를 건다
	UnHighlightLastObject();
	Highlight(pEnt);

	pEnt->close();
}

void CInspectDlg::OnBnClickedBtnCheck()
{
	m_btn_check.EnableWindow(FALSE);

	RefreshData();

	m_btn_check.EnableWindow(TRUE);
	m_btn_zoom.EnableWindow(TRUE);
}

void CInspectDlg::OnBnClickedBtnZoom()
{
	POSITION pos = m_report.GetFirstSelectedItemPosition();

	if (pos == NULL)	
		return;

	DWORD nItem = (unsigned long)m_report.GetNextSelectedItem(pos);

	ZoomObject(nItem);
}

void CInspectDlg::OnBnClickedOk()
{
	UnHighlightLastObject();
	OnOK();
}

void CInspectDlg::OnClose()
{
	UnHighlightLastObject();
	CDialog::OnClose();
}

BOOL CInspectDlg::PreTranslateMessage(MSG* pMsg)
{
	if( pMsg->message == WM_KEYDOWN )
	{
		if( pMsg->wParam == VK_ESCAPE)
		{
			OnBnClickedOk();
			return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

