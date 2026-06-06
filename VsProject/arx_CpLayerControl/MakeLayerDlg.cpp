// MakeLayerDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MakeLayerDlg.h"

#include "tLayer.h"
#include <fstream>	//-- by iknow... 2006.5.15 --//	//#include <fstream.h>



//LayerconvertDlg.cpp내부의 함수들.////////////////////
extern void SpliteDefaultLahString(TCHAR *SourceStr, tLAYER *pLayer, BOOL getINFO);	


// CMakeLayerDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMakeLayerDlg, CDialog)
CMakeLayerDlg::CMakeLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMakeLayerDlg::IDD, pParent)
	, m_bUpdate(FALSE)
{
}

CMakeLayerDlg::~CMakeLayerDlg()
{
}

void CMakeLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_ML_CHECK_UPDATE, m_bUpdate);
	DDX_Control(pDX, IDC_ML_COMBO_LAH, m_LahCombo);
	DDX_Control(pDX, IDC_ML_LIST_LAYER, m_LayerList);
}


BEGIN_MESSAGE_MAP(CMakeLayerDlg, CDialog)
	ON_CBN_SELCHANGE(IDC_ML_COMBO_LAH, OnCbnSelchangeMlComboLah)
	ON_BN_CLICKED(IDC_ML_BUTTON_ADD, OnBnClickedMlButtonAdd)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_NOTIFY(NM_DBLCLK, IDC_ML_LIST_LAYER, OnNMDblclkMlListLayer)
END_MESSAGE_MAP()


// CMakeLayerDlg 메시지 처리기입니다.


void CMakeLayerDlg::InitCombo()
{
	m_LahCombo.ResetContent();
	CString path;
	path.Format(_T("%s\\*.lah"), acpxDataLocation(8));	

	CString filename;
	CFileFind ff;
	BOOL bOk = ff.FindFile(path);
	while (bOk)	
	{
		bOk = ff.FindNextFile();
		filename = ff.GetFileTitle();
		filename.MakeUpper();
		if (!filename.IsEmpty())
			m_LahCombo.AddString(filename);
	}
	ff.Close();

	// 환경값 저장후.. 로딩..
	CpCoVariable lah(_T("MakeLayer\\Lah"));	
	CString strLah = (lah.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)lah:_T("");	
	int nSel = m_LahCombo.FindString(0, strLah);
	m_LahCombo.SetCurSel(nSel!=-1?nSel:0);
}

void CMakeLayerDlg::InitListCtrl(CXListCtrl& list)
{
	// set column width according to window rect
	CRect rect;
	list.GetWindowRect(&rect);

	int w = rect.Width() - 2;
	int colwidths[5] = {5, 22, 8, 5, 13};
	TCHAR *	lpszHeaders[] = { _T(""),
		_T("설명"),
		_T("도면층"),
		_T("색"),
		_T("선유형"),
		NULL };
	int i;
	int total_cx = 0;
	LV_COLUMN lvcolumn;
	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// add columns
	for (i=0; ; i++)
	{
		if (lpszHeaders[i] == NULL)		break;

		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
		lvcolumn.fmt = (i==0||i==3)?LVCFMT_CENTER:LVCFMT_LEFT;
		lvcolumn.pszText = lpszHeaders[i];
		lvcolumn.iSubItem = i;
		lvcolumn.cx = (lpszHeaders[i+1] == NULL) ? w - total_cx - 2 : (w * colwidths[i]) / 55;
		total_cx += lvcolumn.cx;
		list.InsertColumn(i, &lvcolumn);
	}

	// create the image list from bitmap resource
	VERIFY(list.m_cImageList.Create(IDB_ML_CHECKBOXES, 16, 3, RGB(255, 0, 255)));
	list.m_HeaderCtrl.SetImageList(&list.m_cImageList);

	// iterate through header items and attach the image list
	HDITEM hditem;
	for (i = 0; i < list.m_HeaderCtrl.GetItemCount(); i++)
	{
		hditem.mask = HDI_IMAGE | HDI_FORMAT;
		list.m_HeaderCtrl.GetItem(i, &hditem);
		hditem.fmt |=  HDF_IMAGE;
		if (i == 0)
			hditem.iImage = XHEADERCTRL_UNCHECKED_IMAGE;
		else
			hditem.iImage = XHEADERCTRL_NO_IMAGE;
		list.m_HeaderCtrl.SetItem(i, &hditem);
	}

	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// set the format again - must do this twice or first column does not get set
	for (i = 0; ; i++)
	{
		if (lpszHeaders[i] == NULL)
			break;
		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM;
		lvcolumn.fmt = (i==0||i==3)?LVCFMT_CENTER:LVCFMT_LEFT;
		lvcolumn.iSubItem = i;
		list.SetColumn(i, &lvcolumn);
	}
}

void CMakeLayerDlg::LoadListData(CXListCtrl& list)
{
	list.LockWindowUpdate();

	list.DeleteAllItems();
	TCHAR fpath[_MAX_PATH] = {0};	
	_stprintf(fpath, _T("%s\\%s.lah"), acpxDataLocation(8), m_strCurLah); // modified by lado	

	// 정의된 Layer File을 읽고 목록을 만든다.
	ifstream fin;
	fin.open(fpath);
	if (fin.good())
	{
		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
		USES_CONVERSION;
		char buf[100] = {0}, ch;
		bool ok = true;
		int nCount = 0;
		while (ok) {			
			fin.get(buf, 100).get(ch);
			if (strlen(buf) == 0) {
				ok = false;
				break;
			}
			tLAYER *pLayer = new tLAYER;
			SpliteDefaultLahString(CA2T(buf), pLayer, FALSE);
			{
				int nSubItem = 0;
				for (nSubItem = 0; nSubItem < 5; nSubItem++) {
					if (nSubItem == 0) {		// checkbox
						list.InsertItem(nCount, _T(""));
						list.SetCheckbox(nCount, nSubItem, 0);
					}
					else if (nSubItem == 1) {	// 설명
						list.SetItemText(nCount, nSubItem, pLayer->Title);
					}
					else if (nSubItem == 2) {	// 도면층 명
						list.SetItemText(nCount, nSubItem, pLayer->Name);
					}
					else if (nSubItem == 3) {	// 색상
						TCHAR szBuf[8]={0};
						_itot(pLayer->Color, szBuf, 10);
						list.SetItemText(nCount, nSubItem, szBuf);
					}
					else if (nSubItem == 4) {	// 선유형 명
						list.SetItemText(nCount, nSubItem, pLayer->LineType);
					}
				}
			}
			++nCount;
			delete pLayer;
		}
		fin.close();
	}

	list.UnlockWindowUpdate();
}


BOOL CMakeLayerDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CpCoVariable Update(_T("MakeLayer\\bUpdate"));	
	m_bUpdate = (Update.Type()==CpCoVariable::VTINT)?(int)Update:1;
	UpdateData(FALSE);


	m_LayerList.SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
	m_LayerList.EnableToolTips(FALSE);
	InitListCtrl(m_LayerList);
	LoadListData(m_LayerList);
	InitCombo();
	OnCbnSelchangeMlComboLah();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CMakeLayerDlg::OnNMDblclkMlListLayer(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	// 클릭점의 레이어를 추가...

	*pResult = 0;
}

void CMakeLayerDlg::OnCbnSelchangeMlComboLah()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nIndex = m_LahCombo.GetCurSel();
	if (nIndex != CB_ERR)
	{
		m_LahCombo.GetLBText(m_LahCombo.GetCurSel(), m_strCurLah);
		LoadListData(m_LayerList);
	}
}

void CMakeLayerDlg::OnBnClickedMlButtonAdd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CString Key, Val;
	int nCount = m_LayerList.GetItemCount();
	for (int i=0;i<nCount;i++)						// 현 체크 상태 확인후..
	{		
		if (m_LayerList.GetCheckbox(i, 0))			
			MakeLayer(m_LayerList.GetItemText(i,2), _ttoi(m_LayerList.GetItemText(i,3)), m_LayerList.GetItemText(i,4));	
	}	
}

void CMakeLayerDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// 환경값 저장후.. 로딩..
	UpdateData(TRUE);

	CString strLah;
	m_LahCombo.GetLBText(m_LahCombo.GetCurSel(), strLah);
	CpCoVariable lah(_T("MakeLayer\\Lah"));	
	lah = strLah;

	CpCoVariable Update(_T("MakeLayer\\bUpdate"));	
	Update = m_bUpdate;

	OnOK();
}

AcDbObjectId CMakeLayerDlg::GetLinetypeId(CString linetype)
{
	AcDbLinetypeTable *pTable = NULL;
	if (acdbCurDwg()->getLinetypeTable(pTable, AcDb::kForRead) != Acad::eOk) 
		return 0;
	Acad::ErrorStatus es;
	AcDbObjectId linetypeId=0;
	es = pTable->getAt(linetype, linetypeId);
	pTable->close();
	if (es == Acad::eKeyNotFound) {
		TCHAR fpath[_MAX_PATH];	
		CpCoVariable varLineTypeFile(_T("StartUp\\LineTypeFile"));	
		if (!varLineTypeFile.Type()) {
			ads_printf(_T("\n<*ERROR*> 선유형 파일 이름이 유효하지 않습니다"));	
			return false;
		}
		_stprintf(fpath, _T("%s\\%s.lin"), acpxLocation(4), (const TCHAR*)varLineTypeFile);	
		es = acdbLoadLineTypeFile(linetype, fpath, acdbCurDwg());
		if (es == Acad::eOk) 
			pTable->getAt(linetype, linetypeId);
		else 
		{
			ads_printf(_T("\n<*ERROR*> %s가 유효하지 않아 CONTINUOUS로 대체됨"), linetype);	
			pTable->getAt(_T("CONTINUOUS"), linetypeId); //not exist
		}
		pTable->close();
	}
	return linetypeId;
}	

void CMakeLayerDlg::MakeLayer(CString layer, int Color, CString linetype)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// 환경값 저장후.. 로딩..

	AcDbObjectId linetypeId = GetLinetypeId(linetype);
	if (!linetypeId) return;
	AcDbLayerTable *pTable=NULL;
	if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForWrite) != Acad::eOk) return;

	AcCmColor cm;
	cm.setColorIndex(Color);

	AcDbLayerTableRecord *pRecord = NULL;

	// 없으면. 생성..
	// 존재 하고. 덮어쓰기 이면.. 변경..
	if (!pTable->has(layer))
	{
		pRecord = new AcDbLayerTableRecord;
		pRecord->setColor(cm);
		pRecord->setLinetypeObjectId(linetypeId);
		pRecord->setName(layer);
		if (pTable->add(pRecord) != Acad::eOk) {
			pTable->close();
			delete pRecord;
			return;
		}
	}
	else if (m_bUpdate)
	{
		if (pTable->getAt(layer, pRecord, AcDb::kForWrite) != Acad::eOk) {
			pTable->close();
			return;
		}
		pRecord->setColor(cm);
		pRecord->setLinetypeObjectId(linetypeId);
	}
	
	pRecord->close();
	pTable->close();
}