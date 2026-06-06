// CpAoLeaderDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
//#include "CpVersion.h"
//#include "profilefunc.h"
#include "Dlg_InputBox1.h"
#include "CpAoLeaderDlg.h"
#include "DimstyleFunc.h"

extern HINSTANCE m_hInstanceOld;
//extern void invokeTextStyleDialog(AcDbDatabase*, CString*);
extern CAcExtensionModule CpAoLeaderUiDLL;


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpAoLeaderDlg dialog

CpAoLeaderDlg::CpAoLeaderDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpAoLeaderDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpAoLeaderDlg)
	//}}AFX_DATA_INIT
	m_pDimData = new AcDbDimStyleTableRecord;
	m_bMod = false;

	m_LeaderId = AcDbObjectId::kNull;
	m_ldrType = 2;
	m_layer = _T("");
	m_Annot = _T("");
	m_dimstyle = _T("");
	m_dimtxt = 0.0;
	m_dimscale = 0.0;
	m_dimgap = 0.0;
	m_dimasz = 0.0;

	m_DimstyleCmbo.setTable(AcDbDimStyleTableRecord::desc());
	m_DimTxstyCmbo.setTable(AcDbTextStyleTableRecord::desc());
	m_LayerCombo.setTable(AcDbLayerTableRecord::desc());
}

CpAoLeaderDlg::~CpAoLeaderDlg()		//-- by iknow... 2003.06.24 --//
{
	//-- by iknow... 2006.6.15 --// 프리뷰 클래스 업데이트
	m_GsPreview.erasePreview();
	m_GsPreview.clearAll();

	if (m_pDimData)
		delete m_pDimData;

	// 객체를 뷰에추가 사용후 바로 삭제시 copyfrom 에러 발생???
	// 종료시 모아서 삭제..
	for(int i = 0; i < m_TempEnts.length(); i++)
	{		
		AcDbEntity *pEnt = AcDbEntity::cast((AcRxObject*)m_TempEnts[i]);
		if (pEnt)
			delete pEnt;
		else
			ads_printf(_T("\n%ld-error occurred!!"));
	}

}

void CpAoLeaderDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpAoLeaderDlg)
	DDX_Control(pDX, IDC_LAYER_CMBO, m_LayerCombo);
	DDX_Control(pDX, IDC_DIMSTYLE_CMBO, m_DimstyleCmbo);
	DDX_Control(pDX, IDC_DIMLDRBLK_CMBO, m_DimldrblkCmbo);
	DDX_Control(pDX, IDC_DIMCLRD_CMBO, m_DimclrdCmbo);
	DDX_Control(pDX, IDC_DIMCLRT_CMBO, m_DimclrtCmbo);
	DDX_Control(pDX, IDC_DIMTXSTY_CMBO, m_DimTxstyCmbo);
	DDX_Control(pDX, IDC_ANNOTITEM_CMBO, m_AnnotCmbo);
	DDX_Text(pDX, IDC_DIMTXT_EDIT, m_dimtxt);
	DDX_Text(pDX, IDC_DIMSCALE_EDIT, m_dimscale);
	DDX_Text(pDX, IDC_DIMGAP_EDIT, m_dimgap);
	DDX_Text(pDX, IDC_DIMASZ_EDIT, m_dimasz);
	DDX_Text(pDX, IDC_ANNOT_EDIT, m_Annot);
	DDX_Radio(pDX, IDC_TYPE_RADIO1, m_ldrType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpAoLeaderDlg, CDialog)
	//{{AFX_MSG_MAP(CpAoLeaderDlg)
	ON_BN_CLICKED(IDC_APPLY_BUTN, OnApplyButn)
	ON_BN_CLICKED(IDC_DIMSTYLE_BUTN, OnDimstyleButn)
	ON_BN_CLICKED(IDC_DIMSTYLE_ADD, OnDimstyleAdd)
	ON_BN_CLICKED(IDC_DIMSTYLE_DEL, OnDimstyleDel)
	ON_BN_CLICKED(IDC_DIMSTYLE_REN, OnDimstyleRen)
	ON_BN_CLICKED(IDC_DIMTXSTY_BUTN, OnDimtxstyButn)
	ON_BN_CLICKED(IDC_MODARROW_BUTN, OnModArrowButn)
	ON_BN_CLICKED(IDC_ADDITEM_BUTN, OnAdditemButn)
	ON_BN_CLICKED(IDC_REMITEM_BUTN, OnRemitemButn)
	ON_BN_CLICKED(IDC_ITEMUP_BUTN, OnItemupButn)
	ON_BN_CLICKED(IDC_ITEMDOWN_BUTN, OnItemdownButn)
	ON_CBN_SELCHANGE(IDC_ANNOTITEM_CMBO, OnSelchangeAnnotitemCmbo)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_TYPE_RADIO1, OnRadio)
	ON_BN_CLICKED(IDC_TYPE_RADIO2, OnRadio)
	ON_BN_CLICKED(IDC_TYPE_RADIO3, OnRadio)
	ON_BN_CLICKED(IDC_TYPE_RADIO4, OnRadio)
	ON_EN_CHANGE(IDC_DIMTXT_EDIT, OnEditBoxChange)
	ON_EN_CHANGE(IDC_DIMSCALE_EDIT, OnEditBoxChange)
	ON_EN_CHANGE(IDC_DIMGAP_EDIT, OnEditBoxChange)
	ON_EN_CHANGE(IDC_DIMASZ_EDIT, OnEditBoxChange)
	ON_MESSAGE(WM_UIARROW_COMBO_SELCHANGE, OnSelchangeCmbo)
	ON_MESSAGE(WM_UICOLOR_COMBO_SELCHANGE, OnSelchangeCmbo)
	ON_MESSAGE(WM_SYMBOLTABLE_COMBO_SELCHANGE, OnSelchangeCmbo)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpAoLeaderDlg message handlers


BOOL CpAoLeaderDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	if (!m_GsPreview.SubclassDlgItem(IDC_GS_PREVIEW, this))	 return FALSE;
	m_GsPreview.init(CpAoLeaderUiDLL.ModuleResourceInstance(),true);		//-- by iknow... 2006.6.15 --//
	UpdateGsPreview();	// 업데이트 관계로 맨 먼저 초기화.

	loadAnnotItem();
	reloadAnnotItemCmbo();
	OnSelchangeAnnotitemCmbo();
	loadBitmap();
	loadProfile();	// 일반 설정 불러오기..
	GetDlgItem(IDC_MODARROW_BUTN)->ShowWindow(FALSE);		//-- by iknow... 2003.06.24 --//

	if (m_LeaderId)
	{
		CpAoLeader *pLed;
		if(acdbOpenObject(pLed, m_LeaderId, AcDb::kForRead)==Acad::eOk)
		{
			symbolIdToName(pLed->dimensionStyle(), m_dimstyle);
			SetWindowText(_T("캐드파워 지시선 편집")); 
			GetDlgItem(IDC_MODARROW_BUTN)->ShowWindow(TRUE);
			m_Annot = pLed->annotation();
			m_ldrType = pLed->ldrType();
			pLed->close();
		}
	}
	GetDlgItem(IDC_ANNOT_EDIT)->SetWindowText(m_Annot);	// 편집 추가 사항.
	m_LayerCombo.Init(m_layer);
	m_DimTxstyCmbo.Init();
	m_DimstyleCmbo.Init(m_dimstyle);	// 지정된 유형으로 셋.
	OnSelchangeCmbo((WPARAM)IDC_DIMSTYLE_CMBO, (LPARAM)0);
	m_bMod = false;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpAoLeaderDlg::UpdateGsPreview()
{
	UpdateData(TRUE);

	double fac = ((m_dimscale==0.0)?1:m_dimscale) * ((m_dimtxt==0.0)?1:m_dimtxt);
	double Hor = fac * 6;
	double Ver = fac * 16;
	double fld = fac * 30;

	AcGeVector3d v1(Hor, Ver, 0), v2(Hor, 0, 0);
	AcGePoint3d pos, cen, ori(0.0,0.0,0.0);
	pos = ori + AcGeVector3d(-Hor*2, -Ver*0.5, 0);

	CpAoLeader *pLed = new CpAoLeader;
	AcDbObjectId objId;
	nameToSymbolId(AcDbDimStyleTableRecord::desc(), m_dimstyle, objId);
	pLed->setDimensionStyle(objId);
	pLed->setPtPos(pos);
	pLed->setVtDir1(v1);
	pLed->setVtDir2(v2);
	pLed->setAnnotation(m_Annot);
	pLed->setLdrType(m_ldrType);

//-- by iknow... 2006.7.3 --//
	AcGsView *pView = m_GsPreview.view();
	pView->eraseAll();
	pView->setView(AcGePoint3d(0.0, 0.0, 1.0), ori, AcGeVector3d(0.0, 1.0, 0.0), fld, fld);
	pView->add(pLed, m_GsPreview.model());
	pView->invalidate();
	pView->update();
	m_TempEnts.append(pLed);	// 포인터 저장후 종료시 삭제..

}

void CpAoLeaderDlg::loadBitmap()
{
	UINT nID[2][4] = {  {IDC_TYPE_RADIO1, IDC_TYPE_RADIO2, IDC_TYPE_RADIO3, IDC_TYPE_RADIO4},
						{IDB_TYPENORMAL, IDB_TYPEBREAK, IDB_TYPEEXTEND, IDB_TYPESPLINE}};

	for(int i=0;i<4;i++)
	{
		m_TypeButn[i].Attach(nID[0][i], this);
		m_TypeButn[i].LoadBitmap(nID[1][i], true);
	}
}


LRESULT CpAoLeaderDlg::OnSelchangeCmbo(WPARAM wParam, LPARAM lParam)
{
	// TODO: Add your control notification handler code here
	m_dimstyle=m_DimstyleCmbo.getCurSelName();
	if(m_pDimData==NULL)	return 0L;
	
	AcDbDimStyleTableRecord *pRec;
	pRec = (AcDbDimStyleTableRecord*)openSymbolTableRecord(
		AcDbDimStyleTableRecord::desc(), m_dimstyle, AcDb::kForRead);
	if(pRec==NULL)			return 0L;

	switch(WPARAM(wParam)) {
	case IDC_DIMSTYLE_CMBO:
		m_bMod = false;		
		Dimstyle2Dlg();
		copyDimstyle(pRec, m_pDimData);			// m_pDimData에 백업...
		break;
	case IDC_DIMCLRD_CMBO:
		m_bMod = true;
		pRec->upgradeOpen();
		pRec->setDimclrd(m_DimclrdCmbo.getCurAcCmColor());
		break;
	case IDC_DIMCLRT_CMBO:
		m_bMod = true;
		pRec->upgradeOpen();
		pRec->setDimclrt(m_DimclrtCmbo.getCurAcCmColor());
		break;
	case IDC_DIMLDRBLK_CMBO:
		m_bMod = true;
		pRec->upgradeOpen();
		pRec->setDimldrblk(m_DimldrblkCmbo.getCurSelArrow());
		break;
	case IDC_DIMTXSTY_CMBO:
		m_bMod = true;
		pRec->upgradeOpen();
		pRec->setDimtxsty(m_DimTxstyCmbo.getCurSelId());
		break;			
	case IDC_LAYER_CMBO:
		m_layer = m_LayerCombo.getCurSelName();
		break;
	}
	pRec->close();
	UpdateGsPreview();
	return 1L;
}

void CpAoLeaderDlg::OnApplyButn() 
{
	// TODO: Add your control notification handler code here
	saveProfile();
	UpdateGsPreview();
	m_bMod = false;
}

void CpAoLeaderDlg::OnOK()
{
	// TODO: Add extra validation here
	if(m_bMod)
	{
		UINT ret = AfxMessageBox(_T("변경된 값을 스타일에 적용하시겠습니까?"), MB_OKCANCEL);  
		if(ret!=IDOK && m_pDimData!=NULL)
		{			
			AcDbDimStyleTableRecord *pRec;
			pRec = (AcDbDimStyleTableRecord*)openSymbolTableRecord(					// 복구.
				AcDbDimStyleTableRecord::desc(), m_dimstyle, AcDb::kForWrite);
			if(pRec)
			{
				copyDimstyle(m_pDimData, pRec);
				pRec->close();				
			}
		}
	}
	saveProfile();
	saveAnnotItem();
	UpdateGraphics(CpAoLeader::desc());
	CDialog::OnOK();
}

void CpAoLeaderDlg::OnModArrowButn()
{
	CDialog::OnOK();
	LeaderArrowAdd(m_LeaderId);
}

void CpAoLeaderDlg::OnEditBoxChange()
{
	UpdateData(TRUE);
	m_bMod = true;
	m_dimstyle=m_DimstyleCmbo.getCurSelName();

	AcDbDimStyleTableRecord *pRec;
	pRec = (AcDbDimStyleTableRecord*)openSymbolTableRecord(
		AcDbDimStyleTableRecord::desc(), m_dimstyle, AcDb::kForWrite);
	if(pRec)
	{
		pRec->setDimtxt(m_dimtxt);
		pRec->setDimscale(m_dimscale);
		pRec->setDimgap(m_dimgap);
		pRec->setDimasz(m_dimasz);
		pRec->close();
	}
	UpdateGsPreview();
}

void CpAoLeaderDlg::loadProfile()
{
	TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("CPAOLEADER"); 
	_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8)); 
	_LoadPro(section, _T("LDRTYPE"), m_ldrType, 2, inifile); 
	_LoadPro(section, _T("DIMSTYLE"), m_dimstyle, _T("ISO_25"), inifile); 
	_LoadPro(section, _T("LAYER"), m_layer, _T("0"),inifile); 
}

void CpAoLeaderDlg::saveProfile()
{
	TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("CPAOLEADER"); 
	_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8)); 
	_SavePro(section, _T("LDRTYPE"),  m_ldrType, inifile); 
	_SavePro(section, _T("DIMSTYLE"), m_dimstyle, inifile); 
	_SavePro(section, _T("LAYER"), m_layer, inifile); 
}

void CpAoLeaderDlg::Dimstyle2Dlg()
{
	AcDbDimStyleTableRecord *pRec;
	pRec=(AcDbDimStyleTableRecord*)openSymbolTableRecord(
		  AcDbDimStyleTableRecord::desc(), m_dimstyle, AcDb::kForRead);
	if(pRec)
	{
		CString	ldrblk;
		symbolIdToName(pRec->dimldrblk(), ldrblk);
		m_DimldrblkCmbo.setCurSelArrow(ldrblk);
		m_DimclrdCmbo.setCurColor(pRec->dimclrd().colorIndex());
		m_DimclrtCmbo.setCurColor(pRec->dimclrt().colorIndex());
		m_DimTxstyCmbo.setCurSelId(pRec->dimtxsty());
		m_dimtxt = pRec->dimtxt();
		m_dimscale = pRec->dimscale();
		m_dimgap = pRec->dimgap();
		m_dimasz = pRec->dimasz();
		pRec->close();

		UpdateData(FALSE);
	}
}


void CpAoLeaderDlg::OnDimstyleButn()
{
	// TODO: Add your control notification handler code here
	runByFunctionAddr(_T("ddim")); 
	UpdateGraphics(CpAoLeader::desc());
}

void CpAoLeaderDlg::OnDimtxstyButn()
{
	// TODO: Add your control notification handler code here
	//AcDbObjectId txtStyId = acdbCurDwg()->textstyle();	// db 설정 백업.
 //   AfxSetResourceHandle(m_hInstanceOld);
	//invokeTextStyleDialog(acdbCurDwg(), &m_DimTxstyCmbo.getCurSelName());
 //   AfxSetResourceHandle(_hdllInstance);

	//if(txtStyId.isValid())	// db 설정 복구.
	//	acdbCurDwg()->setTextstyle(txtStyId);

	//UpdateGraphics(CpAoLeader::desc());

	//invokeTextStyleDialog()가 존재하면 AutoCAD 2011에 로드 안됨
}


void CpAoLeaderDlg::reloadAnnotItemCmbo() // 주석 아이템 로드하기.
{
	m_AnnotCmbo.ResetContent();
	int len = m_AnnotItem.GetSize();
	for (int i = 0; i < len ; i++)
		m_AnnotCmbo.AddString((LPCTSTR)m_AnnotItem.GetAt(i));
	m_AnnotCmbo.SetCurSel(0);
}


void CpAoLeaderDlg::OnSelchangeAnnotitemCmbo() 
{
	// TODO: Add your control notification handler code here
	// 선택된 글을 ; 단위로 파싱하여, (\r\n 추가) 에디트 박스로 보낼것..
	// 흐름..   콤보..-> CStringArray -> 파일..	// 
	LPCTSTR lpszOld=_T(";"), lpszNew=_T("\r\n"); 

	int index = m_AnnotCmbo.GetCurSel();
	int len = m_AnnotItem.GetSize();
	if (len == 0 || index == -1)
		m_AnnotCmbo.SetCurSel(0);

	if(index > -1) // 이부분이 없으면 목록이 없을때 다운됨
		m_AnnotCmbo.GetLBText(index, m_Annot);

	m_Annot.Replace(lpszOld, lpszNew);
	UpdateData(FALSE);

	UpdateGsPreview();
}

void CpAoLeaderDlg::OnItemupButn() 
{
	// TODO: Add your control notification handler code here
	// 현재의 콤보 선택된 인덱스 찾아서.
	// 해당 인덱스의 아이템을 뽑아두고. 인덱스-1 에 아이템 삽입.
	int index = m_AnnotCmbo.GetCurSel();
	int len = m_AnnotItem.GetSize();
	if (index == 0 || index == -1 || len == 0)
		return;
	CString tmp = m_AnnotItem.GetAt(index);
	m_AnnotItem.RemoveAt(index);
	m_AnnotItem.InsertAt(index - 1, tmp);
	reloadAnnotItemCmbo();
	m_AnnotCmbo.SetCurSel(index - 1);

	saveAnnotItem();
}

void CpAoLeaderDlg::OnItemdownButn() 
{
	// TODO: Add your control notification handler code here

	int index = m_AnnotCmbo.GetCurSel();
	int len = m_AnnotItem.GetSize();
	if (index == len - 1 || index == -1 || len == 0)
		return;
	CString tmp = m_AnnotItem.GetAt(index);
	m_AnnotItem.RemoveAt(index);
	m_AnnotItem.InsertAt(index + 1, tmp);
	reloadAnnotItemCmbo();
	m_AnnotCmbo.SetCurSel(index + 1);

	saveAnnotItem();
}

void CpAoLeaderDlg::OnAdditemButn() 
{
	// TODO: Add your control notification handler code here
	// 에디트 상자의 내용을 \r\n -> ; 로 대체하여 아이템 삽입..
	UpdateData(TRUE);

	CString annot;
	LPCTSTR lpszOld = _T("\r\n"); 
	LPCTSTR lpszNew = _T(";"); 

	annot = m_Annot;
	if (annot.IsEmpty()) {
		AfxMessageBox(_T("추가할 내용이 없습니다!        ")); 
		return;
	}
	annot.TrimRight(_T("\r\n")); // 맨마지막.. 날리기...   
	annot.Replace(lpszOld, lpszNew);

	int index = m_AnnotCmbo.GetCurSel();
	int len = m_AnnotItem.GetSize();
	if (len == 0 || index == -1)
		index = 0;
	m_AnnotItem.InsertAt(index, annot);
	reloadAnnotItemCmbo();

	saveAnnotItem();
}

void CpAoLeaderDlg::OnRemitemButn() 
{
	// TODO: Add your control notification handler code here
	// 해당 인덱스 제거..
	int index = m_AnnotCmbo.GetCurSel();
	int len = m_AnnotItem.GetSize();
	if (len == 0 || index == -1)
		return;

	m_AnnotItem.RemoveAt(index);
	reloadAnnotItemCmbo();
	m_AnnotCmbo.SetCurSel(index);

	saveAnnotItem();
}

void CpAoLeaderDlg::OnDimstyleAdd() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	Dlg_InputBox1 dlg;
	dlg.setTitle(_T("새로운 치수 유형")); 
	dlg.setStatic(_T("치수 유형 이름")); 
	CAcModuleResourceOverride thisResource;
	if(dlg.DoModal()==IDOK)
	{
		CString strRef = m_DimstyleCmbo.getCurSelName();
		CString strNew = dlg.getName();
		
		Acad::ErrorStatus es;
		if((es=addDimstyle(strRef, strNew))!=Acad::eOk)
		{		
			CString msg;
			if(es==Acad::eInvalidInput)
				msg.Format(_T("치수 유형 이름 \"%s\" 은 적합하지 않습니다!       "), strNew); 
			else if(es==Acad::eKeyNotFound)
				msg.Format(_T("참조할 치수 유형 \"%s\" 을 찾지 못했습니다!       "), strRef); 
			else if(es==Acad::eDuplicateRecordName)
				msg.Format(_T("\"%s\" 은 사용중인 치수 유형 이름 입니다!       "), strNew); 
			else
				msg.Format(_T("치수 유형 \"%s\" 을 추가하지 못했습니다!       "), strNew); 
			AfxMessageBox(msg);
			return; // es 별...  msg
		}		
		ads_printf(_T("\n 추가된 치수 유형 : \"%s\""), strNew);
		acedPostCommandPrompt();
		m_DimstyleCmbo.Init(strNew);	
	}
}

void CpAoLeaderDlg::OnDimstyleDel()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CString strSel = m_DimstyleCmbo.getCurSelName();
	Acad::ErrorStatus es;
	if((es=removeSymbol(AcDbDimStyleTableRecord::desc(), strSel))!=Acad::eOk)
	{
		CString msg;
		if(es==Acad::eKeyNotFound)
			msg.Format(_T("삭제할 치수 유형 \"%s\" 을 찾지 못했습니다!       "), strSel); 
		else if(es==Acad::eHandleInUse)	 //  사용중 의미로.. 
			msg.Format(_T("치수 유형 \"%s\" 은 사용중이어서 삭제될수 없습니다!       "), strSel); 
		else
			msg.Format(_T("치수 유형 \"%s\" 을 삭제하지 못했습니다!       "), strSel); 
		AfxMessageBox(msg);
		return;
	}
	ads_printf(_T("\n 삭제된 치수 유형 : \"%s\""), strSel);
	acedPostCommandPrompt();
	m_DimstyleCmbo.Init();
}

void CpAoLeaderDlg::OnDimstyleRen() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	Dlg_InputBox1 dlg;
	dlg.setTitle(_T("치수 유형 개명")); 
	dlg.setStatic(_T("새로운 치수유형 이름")); 
	CAcModuleResourceOverride thisResource;
	if(dlg.DoModal()==IDOK)
	{
		CString strSel = m_DimstyleCmbo.getCurSelName();
		CString strNew = dlg.getName();

		Acad::ErrorStatus es;
		if((es=renameSymbol(AcDbDimStyleTableRecord::desc(), strSel, strNew))!=Acad::eOk)
		{
			CString msg;
			if(es==Acad::eInvalidInput)
				msg.Format(_T("치수 유형 이름 \"%s\" 은 적합하지 않습니다!       "), strNew); 
			else if(es==Acad::eKeyNotFound)
				msg.Format(_T("바꾸려는 치수 유형 \"%s\" 을 찾지 못했습니다!       "), strSel); 
			else if(es==Acad::eDuplicateRecordName)
				msg.Format(_T("\"%s\" 은 사용중인 치수 유형 이름 입니다!       "), strNew); 
			else
				msg.Format(_T("\"%s\" 에서 \"%s\" 로 개명하지 못했습니다!       "), strSel, strNew);
			AfxMessageBox(msg);
			return;
		}
		ads_printf(_T("\n 개명된 치수 유형 : \"%s\" -> \"%s\" "), strSel, strNew);
		acedPostCommandPrompt();
		m_DimstyleCmbo.Init(strNew);
	}
}

void CpAoLeaderDlg::OnRadio() 
{
	// TODO: Add your control notification handler code here
	UpdateGsPreview();
}

void CpAoLeaderDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	if(m_bMod && m_pDimData!=NULL)
	{		
		AcDbDimStyleTableRecord *pRec;
		pRec = (AcDbDimStyleTableRecord*)openSymbolTableRecord(						// 복구.
			AcDbDimStyleTableRecord::desc(), m_dimstyle, AcDb::kForWrite);
		if(pRec)
		{
			copyDimstyle(m_pDimData, pRec);
			pRec->close();
		}
	}
	UpdateGraphics(CpAoLeader::desc());
	CDialog::OnCancel();
}

void CpAoLeaderDlg::saveAnnotItem()
{
	TCHAR fullpath[_MAX_PATH]; 
	_stprintf(fullpath, _T("%s\\leadAnot.Dat"), acpxDataLocation(8)); 

	CString msg;
	CStdioFile file;
	if(!file.Open(fullpath, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
	{
		msg.Format(_T("파일을 열수 없습니다! \r\n%s"), fullpath); 
		AfxMessageBox(msg);
		return;
	}

	CString rString;
	int len = m_AnnotItem.GetSize();
	for(int i=0;i<len;i++)
	{
		rString = m_AnnotItem.GetAt(i);
		rString.TrimRight();
		rString += _T("\r\n"); 
		file.WriteString(rString);
	}
}

void CpAoLeaderDlg::loadAnnotItem()
{
	TCHAR fullpath[_MAX_PATH]; 
	_stprintf(fullpath, _T("%s\\leadAnot.Dat"), acpxDataLocation(8)); 
	m_AnnotItem.RemoveAll();

	CString msg;
	CStdioFile file;
	if(!file.Open(fullpath, CFile::modeRead | CFile::typeText))
	{		
		m_AnnotItem.Add(_T("액체방수 2차후 보호몰탈;신축줄눈 (간격:1000);오지기와 잇기(지정색)")); 
		m_AnnotItem.Add(_T("칼라 아스팔트 슁글(지정색);액체방수")); 
		m_AnnotItem.Add(_T("50mm 단열재;THK 80m/m AL-BAR;THK 59mm 복합단열 판넬위 지정벽지 ")); 
		return;
	}

	BOOL status;
	CString rString;
	while(1)
	{
		status = file.ReadString(rString);
		if (!status)	break;
		rString.TrimRight();
		m_AnnotItem.Add(rString);
	}
}