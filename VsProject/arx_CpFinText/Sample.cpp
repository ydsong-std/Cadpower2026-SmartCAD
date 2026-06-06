// Sample.cpp : implementation file
//

#include "stdafx.h"
#include "textdlg.h"
#include "Sample.h"

//#include "Cpversion.h"


const TCHAR* SAMPLE_FILE_NAME = _T("Material.smp");		//-- by iknow... 2003.06.26 --//	


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSample dialog


CSample::CSample(CWnd* pParent /*=NULL*/)
	: CDialog(CSample::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSample)
	m_Title = _T("");
	//}}AFX_DATA_INIT
}


void CSample::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSample)
	DDX_Control(pDX, IDC_LIST, m_ListCtrl);
	DDX_Text(pDX, IDC_STATIC_TITLE, m_Title);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSample, CDialog)
	//{{AFX_MSG_MAP(CSample)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST, OnEndlabeleditList)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	ON_NOTIFY(NM_CLICK, IDC_LIST, OnClickList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSample message handlers

void CSample::InitializeSample(const int Part, const TCHAR* Title)	
{
	m_Part = Part;
	m_Title =  Title;	
}

void CSample::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if (m_SampleHead) delete m_SampleHead;
	if (m_ImageList) delete m_ImageList;
	m_SampleList.Close();
	
	
}

BOOL CSample::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_SampleHead = new tSAMPLEHEAD;
//-- by iknow... 2003.06.26 --//	arx 경로에 생성 되는 오류.. 수정.
//	char *appname = ads_getappname();
//	char drive[_MAX_DRIVE], dir[_MAX_DIR];
//	char fname[_MAX_FNAME], ext[_MAX_EXT];	
//	_splitpath(appname, drive, dir, fname, ext);
//	_makepath(m_Path, drive, dir, "Material", ".smp");
	_stprintf(m_Path, _T("%s\\%s"), acpxDataLocation(8), SAMPLE_FILE_NAME);	

	m_AddMode = false;
	m_CurId = -1;

	//이미지 리스트를 컨트롤 클래스에 등록
	//글자 줄 간격을 13에서 16으로 하기위한 편법
	m_ImageList = new CImageList;
	m_ImageList->Create(1, 16, ILC_COLOR32, 2, 2); 
	CBitmap cBit;
	cBit.LoadBitmap(_T("DUMMY"));	
	m_ImageList->Add(&cBit, RGB(0, 0, 0));
	cBit.DeleteObject();
	m_ListCtrl.SetImageList(m_ImageList, LVSIL_SMALL);

	// List control Head Title
	LV_COLUMN col;
	col.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	col.fmt = LVCFMT_LEFT;
	col.pszText = _T("내용");	
	col.iSubItem =0;
	col.cx = 400;
	m_ListCtrl.InsertColumn(0, &col);


	m_SampleList.Open(m_Path, OPEN_ALWAYS, sizeof(tSAMPLEHEAD));

	if (m_SampleList.GetLastRecordNo() == 0) {
		for (int i = 0; i <= IDM_REMARK; i++) m_SampleHead->code[i] = -1;
		m_SampleList.SaveHead(m_SampleHead);
	}
	else m_SampleList.ReadHead(m_SampleHead);

	m_SampleList.IndexMake(m_SampleHead->code[m_Part]);
	m_ListCtrl.SetFullRowSel(true);

	InitDataListBox();

	return TRUE;

}

void CSample::InitDataListBox()
{
	LV_ITEM item;
	m_ListCtrl.DeleteAllItems();

	tSAMPLERECORD* data;
	data = m_SampleList.Top();
	if (!data) return;

	while (data) {
		item.mask = LVIF_TEXT | LVIF_IMAGE;
		item.iItem = m_SampleList.CurNo();
		item.iSubItem = 0;
		item.pszText = CA2T(data->Text);	//-- by iknow... 2006.7.4 --// 유니코드 호환 처리..
		item.iImage = 1;
		m_ListCtrl.InsertItem(&item);
		data = m_SampleList.Next();
	}

	if (m_CurId == -1) return;
	//리스트 콘트롤의 index item에 Focus설정.
	LV_ITEM lvi;
	lvi.mask = LVIF_IMAGE | LVIF_STATE;
	lvi.iItem = m_CurId;
	lvi.iSubItem = 0;
	lvi.stateMask = 0xFFFF;		// get all state flags
	m_ListCtrl.GetItem(&lvi);
	lvi.state = LVIS_SELECTED | LVIS_FOCUSED;
	m_ListCtrl.SetItem(&lvi);

}

void CSample::OnButtonAdd() 
{
	int id = m_SampleList.Count();
	LV_ITEM iv;
	iv.mask = LVIF_TEXT | LVIF_IMAGE;
	iv.iItem = id;
	iv.iSubItem = 0;
//-- by iknow... 2003.05.31 --//
	iv.pszText = _T("");	
//	iv.pszText = "New";
	iv.iImage = 1;
	int index = m_ListCtrl.InsertItem(&iv);
	m_AddMode = true;
	m_CurId = -1;
	m_ListCtrl.SetFocus();
	m_ListCtrl.EditLabel(index);

}

void CSample::OnEndlabeleditList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM lv = pDispInfo->item;
	if (lv.pszText == NULL) return;

	int id = lv.iItem;
	if (_tcslen(lv.pszText) == 0) {	
		//내용이 없으므로 아이템을 지운다.
		m_ListCtrl.DeleteItem(id);
		*pResult = 0;
		return;
	}
	
	tSAMPLERECORD *sample;
	int TopCode;
	if (m_AddMode == false) {
		sample = m_SampleList.Goto(m_CurId);
		m_SampleList.Delete();
		TopCode = m_SampleList.GetTopCode();
		if (m_SampleHead->code[m_Part] != TopCode) {
			m_SampleHead->code[m_Part] = TopCode;
			m_SampleList.SaveHead(m_SampleHead);
		}
	}

	sample = new tSAMPLERECORD;
	sample->deleted = false;

//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
	strcpy(sample->Text, CT2A(lv.pszText));

	m_SampleList.AddSort(sample, NULL);
	delete sample;

	m_CurId = m_SampleList.CurNo();
	InitDataListBox();
	m_ListCtrl.EnsureVisible(m_CurId, false);


	TopCode = m_SampleList.GetTopCode();
	if (m_SampleHead->code[m_Part] != TopCode) {
		m_SampleHead->code[m_Part] = TopCode;
		m_SampleList.SaveHead(m_SampleHead);
	}
	m_AddMode = false;

	*pResult = 0;

}

void CSample::OnButtonDelete() 
{
	if (m_CurId == -1) return;
	tSAMPLERECORD *data;
	data = m_SampleList.Goto(m_CurId);
	if (!data)	return;		//-- by iknow... 2003.06.11 --// 생성된 빈항목에서 에러처리

	CString strText = CA2T(data->Text);

	CString msg;
	//-- by iknow... 2006.7.4 --// 유니코드 호환 처리..
	msg.Format(_T("[ %s ] 내용을 지우겠습니까.?"), strText);
	if (AfxMessageBox(msg, MB_YESNO) != IDYES) return;

//-- by iknow... 2003.06.11 --// 0번째 아이템을 지울때 에러처리.
	if (!m_SampleList.Delete() && m_CurId!=0) {
		msg = _T("내용을 지우지 못하였습니다.!");	
//	if (!m_SampleList.Delete()) {	
//		msg = "지우기 실폐.!";
		AfxMessageBox(msg);
		return;
	}
	int TopCode = m_SampleList.GetTopCode();
	if (m_SampleHead->code[m_Part] != TopCode) {
		m_SampleHead->code[m_Part] = TopCode;
		m_SampleList.SaveHead(m_SampleHead);
	}

	m_ListCtrl.DeleteItem(m_CurId);
	if (m_SampleList.Count() == 0) {
		m_ListCtrl.DeleteAllItems();
		m_SampleHead->code[m_Part] = -1;
		m_SampleList.SaveHead(m_SampleHead);
		return;
	}
	m_CurId = m_SampleList.CurNo();
	InitDataListBox();
}

void CSample::OnClickList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int id = pNMListView->iItem;
	if (id < 0) return;
	m_CurId = id;
	
	*pResult = 0;
}

void CSample::OnOK() 
{
	if (m_CurId == -1) {
		AfxMessageBox(_T("선택된 항목이 없습니다.!"));	
		return;
	}	
	tSAMPLERECORD *data;
	data = m_SampleList.Goto(m_CurId);

	if (!data)	return;		//-- by iknow... 2003.06.11 --// 생성된 빈항목에서 에러처리	

//-- by iknow... 2006.7.4 --// 유니코드 호환 처리..
	m_Text =  CA2T(data->Text);	

	CDialog::OnOK();
}
