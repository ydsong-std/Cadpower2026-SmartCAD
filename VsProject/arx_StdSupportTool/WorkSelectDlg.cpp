// WorkSelectDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "WorkSelectDlg.h"
#include "AcadColor.h"

// WorkSelectDlg 대화 상자입니다.

void showRectang(const ads_point pt1, const ads_point pt3, int clr, int hi)
{
	ads_point pt2, pt4;
	pt2[0] = pt3[0];
	pt2[1] = pt1[1];
	pt4[0] = pt1[0];
	pt4[1] = pt3[1];
	ads_grdraw(pt1, pt2, clr, hi);
	ads_grdraw(pt2, pt3, clr, hi);
	ads_grdraw(pt3, pt4, clr, hi);
	ads_grdraw(pt4, pt1, clr, hi);
}

void showPoint(const ads_point pnt, int clr, int hi)
{
	ads_point pt1, pt2, pt3, pt4;
	double size;
	struct resbuf view;
	if(ads_getvar(_T("viewsize"), &view)!=RTNORM)  // Unicode 2006.05	
		view.resval.rreal = 297.0;
	size = view.resval.rreal / 80.0;

	pt1[0] = pnt[0] - size;
	pt1[1] = pnt[1] + size;
	pt2[0] = pnt[0] + size;
	pt2[1] = pnt[1] + size;
	pt3[0] = pnt[0] + size;
	pt3[1] = pnt[1] - size;
	pt4[0] = pnt[0] - size;
	pt4[1] = pnt[1] - size;

	ads_grdraw(pt1, pt3, clr, hi);
	ads_grdraw(pt2, pt4, clr, hi);
}

///////////////////////////////////////////////////////////////////
// pt를 중심점으로 폭과 높이로 Zoom 한다.
void ArxZoom(ads_point pt, double width, double height)
{
	AcDbViewTableRecord view;
	struct resbuf rb;
	struct resbuf wcs, dcs, ccs; // acedTrans coord system flags
	ads_point vpDir;
	ads_point ptmax;
	AcGeVector3d viewDir;
	AcGePoint2d cenPt;
	ads_real lenslength, viewtwist, frontz, backz;
	ads_point target;
	int /*viewmode,*/tilemode, cvport; // Get window to zoom to:
	double mgnf = width > height ? width : height;

	wcs.restype = RTSHORT; // WORLD coord system flag
	wcs.resval.rint = 0;
	ccs.restype = RTSHORT; // CURRENT coord system flag
	ccs.resval.rint = 1;
	dcs.restype = RTSHORT; // DEVICE coord system flag
	dcs.resval.rint = 2; // Get the 'VPOINT' direction vector

	acedGetVar(_T("VIEWDIR"), &rb);
	acedTrans(rb.resval.rpoint, &ccs, &wcs, 0, vpDir);
	viewDir.set(vpDir[X], vpDir[Y], vpDir[Z]);
	acedTrans(pt, &ccs, &dcs, 0, ptmax);

	// set center point of view
	cenPt[X] = ptmax[X];
	cenPt[Y] = ptmax[Y];
	view.setCenterPoint(cenPt);
	view.setHeight(mgnf*1.2);
	view.setWidth(mgnf*1.2);
	view.setViewDirection(viewDir);

	// get and set other properties
	acedGetVar(_T("LENSLENGTH"), &rb);
	lenslength = rb.resval.rreal;
	view.setLensLength(lenslength);

	acedGetVar(_T("VIEWTWIST"), &rb);
	viewtwist = rb.resval.rreal;
	view.setViewTwist(viewtwist);

	acedGetVar(_T("FRONTZ"), &rb);
	frontz = rb.resval.rreal;

	acedGetVar(_T("BACKZ"), &rb);
	backz = rb.resval.rreal;

	view.setPerspectiveEnabled(false);
	view.setFrontClipEnabled(false);
	view.setBackClipEnabled(false);
	view.setFrontClipAtEye(false);

	acedGetVar(_T("TILEMODE"), &rb);
	tilemode = rb.resval.rint;

	acedGetVar(_T("CVPORT"), &rb);
	cvport = rb.resval.rint;

	// Paperspace flag
	bool paperspace = ((tilemode == 0) && (cvport == 1)) ? Adesk::kTrue :Adesk::kFalse;
	view.setIsPaperspaceView(paperspace);
	if (Adesk::kFalse == paperspace) {
		view.setFrontClipDistance(frontz);
		view.setBackClipDistance(backz);
	}
	else {
		view.setFrontClipDistance(0.0);
		view.setBackClipDistance(0.0);
	}

	acedGetVar(_T("TARGET"), &rb);
	acedTrans(rb.resval.rpoint, &ccs, &wcs, 0, target);
	view.setTarget(AcGePoint3d(target[X], target[Y], target[Z]));

	// update view
	acedSetCurrentView( &view, NULL );
}

IMPLEMENT_DYNAMIC(WorkSelectDlg, CDialog)

WorkSelectDlg::WorkSelectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(WorkSelectDlg::IDD, pParent)
	, m_optReNew(FALSE)
	, m_chkLayer(FALSE)
	, m_chkColor(FALSE)
	, m_chkLinetype(FALSE)
	, m_chkEntity(FALSE)
	, m_chkBlock(FALSE)
	, m_chkDimension(FALSE)
	, m_chkText(FALSE)
	, m_chkRevers(FALSE)
	, m_chkSelect(FALSE)
{
	// Entity 리스트 초기화
	m_EntityTypeList.Append(_T("ARC"));
	m_EntityTypeList.Append(_T("CIRCLE"));
	m_EntityTypeList.Append(_T("LINE"));
	m_EntityTypeList.Append(_T("POLYLINE"));
	m_EntityTypeList.Append(_T("LWPOLYLINE"));
	m_EntityTypeList.Append(_T("TEXT"));
	m_EntityTypeList.Append(_T("DIMENSION"));
	m_EntityTypeList.Append(_T("INSERT"));
	m_EntityTypeList.Append(_T("HATCH"));
	m_EntityTypeList.Append(_T("IMAGE"));
	m_EntityTypeList.Append(_T("ELLIPSE"));
	m_EntityTypeList.Append(_T("LEADER"));
	m_EntityTypeList.Append(_T("SPLINE"));
	m_EntityTypeList.Append(_T("POINT"));
	m_EntityTypeList.Append(_T("SOLID"));
	m_EntityTypeList.Append(_T("MLINE"));
	m_EntityTypeList.Append(_T("MTEXT"));
	m_EntityTypeList.Append(_T("ARCALIGNEDTEXT"));
	m_EntityTypeList.Append(_T("RAY"));
	m_EntityTypeList.Append(_T("3DFACE"));
	m_EntityTypeList.Append(_T("3DSOLID"));
	m_EntityTypeList.Append(_T("BODY"));
	m_EntityTypeList.Append(_T("ACAD_PROXY_ENTITY"));
	m_EntityTypeList.Append(_T("REGION"));
	m_EntityTypeList.Append(_T("SEQEND"));
	m_EntityTypeList.Append(_T("SHAPE"));
	m_EntityTypeList.Append(_T("TRACE"));
	m_EntityTypeList.Append(_T("VIEWPORT"));
	m_EntityTypeList.Append(_T("OLEFRAME"));
	m_EntityTypeList.Append(_T("OLE2FRAME"));
	m_EntityTypeList.Append(_T("ATTDEF"));
	m_EntityTypeList.Append(_T("ATTRIB"));
	m_EntityTypeList.Append(_T("TOLERANCE"));
	m_EntityTypeList.Append(_T("WIPEOUT"));
	m_EntityTypeList.Append(_T("XLINE"));
	//m_EntityTypeList.Append(_T("VERTEX"));

	m_iApplyRg = 2; //적용범위 : 0=현재도면, 1=현재 모델/레이아웃, 2=선택된 객체
	m_iColor = 7;	//색상 index
	m_iEntity = 0;  //선택된 Entity 리스트 인덱스
}

WorkSelectDlg::~WorkSelectDlg()
{
}

void WorkSelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SELECTLIST, m_SelectListCtrl);
	DDX_Control(pDX, IDC_BTN_COLOR, m_BtnColor);
	DDX_Radio(pDX, IDC_RAD_RENEW1, m_optReNew);
	DDX_Check(pDX, IDC_CHK_LAYER, m_chkLayer);
	DDX_Check(pDX, IDC_CHK_COLOR, m_chkColor);
	DDX_Check(pDX, IDC_CHK_LINE, m_chkLinetype);
	DDX_Check(pDX, IDC_CHK_ENTITY, m_chkEntity);
	DDX_Check(pDX, IDC_CHK_BLOCK, m_chkBlock);
	DDX_Check(pDX, IDC_CHK_DIM, m_chkDimension);
	DDX_Check(pDX, IDC_CHK_TEXT, m_chkText);
	DDX_Check(pDX, IDC_CHK_REVERS, m_chkRevers);
	DDX_Check(pDX, IDC_CHK_SELECT, m_chkSelect);
	DDX_CBIndex(pDX, IDC_CB_APRG, m_iApplyRg);
	DDX_CBIndex(pDX, IDC_CB_ENTITY, m_iEntity);
}


BEGIN_MESSAGE_MAP(WorkSelectDlg, CDialog)
	ON_WM_SIZE()
	ON_MESSAGE(DWG_CHANGE_MESSAGE, OnDwgChangeMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_SELECTLIST, OnNMDblclkListSelect)
	ON_BN_CLICKED(IDC_RAD_RENEW1, OnBnClickedRadRenew1)
	ON_BN_CLICKED(IDC_RAD_RENEW2, OnBnClickedRadRenew2)
	ON_BN_CLICKED(IDC_BTN_RENEW, OnBnClickedBtnRenew)
	ON_BN_CLICKED(IDC_BTN_SELECT, OnBnClickedBtnSelect)
	ON_BN_CLICKED(IDC_BTN_COLOR, OnBnClickedBtnColor)
	ON_BN_CLICKED(IDC_CHK_ENTITY, OnBnClickedChkEntity)
	ON_CBN_SELCHANGE(IDC_CB_ENTITY, OnCbnSelchangeCbEntity)
	ON_BN_CLICKED(IDC_CHK_LAYER, OnBnClickedChkLayer)
	ON_BN_CLICKED(IDC_CHK_COLOR, OnBnClickedChkColor)
	ON_BN_CLICKED(IDC_CHK_LINE, OnBnClickedChkLine)
	ON_BN_CLICKED(IDC_CHK_BLOCK, OnBnClickedChkBlock)
	ON_BN_CLICKED(IDC_CHK_DIM, OnBnClickedChkDim)
	ON_BN_CLICKED(IDC_CHK_TEXT, OnBnClickedChkText)
	ON_BN_CLICKED(IDC_CHK_SELECT, OnBnClickedChkSelect)
	ON_BN_CLICKED(IDC_BTN_OPTION, OnBnClickedBtnOption)
END_MESSAGE_MAP()

///////////////////////////////////////////////////////////////////
// 도면이 바뀌었을때 옵션 리스트 갱신
LRESULT WorkSelectDlg::OnDwgChangeMessage(WPARAM wParam, LPARAM lParam)
{
	UpdateData(true);

	if(m_optReNew==TRUE)
		return 0;

	OnBnClickedBtnRenew();
	return 1;
}

///////////////////////////////////////////////////////////////////
// 레이어 콤보 초기화
void WorkSelectDlg::initLayer()
{
	rg_SetComboList(this, IDC_CB_LAYER);

	if(acdbCurDwg() == NULL)
		return;

	CString slayer;
	RgStringArray layers = rg_GetSymbolTableNameList(_T("LAYER"));
	if(layers.Length()){
		for(int in=0; in<layers.Length(); in++){
			slayer = layers[in].MakeUpper();
			rg_SetCombo(this, IDC_CB_LAYER, slayer);
		}
	}
}

///////////////////////////////////////////////////////////////////
// 색상 버튼에 색상 설정
void WorkSelectDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}

///////////////////////////////////////////////////////////////////
// 선 종류 콤보 초기화
void WorkSelectDlg::initLineType()
{
	rg_SetComboList(this, IDC_CB_LINE);

	if(acdbCurDwg() == NULL)
		return;

	CString sltype;
	RgStringArray linetypes = rg_GetSymbolTableNameList(_T("LINETYPE"));
	if(linetypes.Length()){
		for(int in=0; in<linetypes.Length(); in++){
			sltype = linetypes[in].MakeUpper();
			if(sltype == _T("BYLAYER") || sltype == _T("BYBLOCK"))
				continue;

			rg_SetCombo(this, IDC_CB_LINE, linetypes[in]);
		}
	}
}

///////////////////////////////////////////////////////////////////
// 객체 종류 콤보 초기화 
void WorkSelectDlg::initObjectType()
{
	rg_SetComboList(this, IDC_CB_ENTITY);

	if(acdbCurDwg() == NULL)
		return;

	for(int in=0; in<m_EntityTypeList.Length(); in++)
		rg_SetCombo(this, IDC_CB_ENTITY, m_EntityTypeList[in]);
	
	((CComboBox*)GetDlgItem(IDC_CB_ENTITY))->SetCurSel(0);
}

///////////////////////////////////////////////////////////////////
// 블럭 종류 콤보 초기화
void WorkSelectDlg::initBlockType()
{
	rg_SetComboList(this, IDC_CB_BLOCK);

	if(acdbCurDwg() == NULL)
		return;

	CString sBlock;
	RgStringArray blocks = rg_GetSymbolTableNameList(_T("BLOCK"));
	if(blocks.Length()){
		for(int in=0; in<blocks.Length(); in++){
			sBlock = blocks[in].MakeUpper();
			if(sBlock.GetAt(0) == _T('*'))
				continue;
			rg_SetCombo(this, IDC_CB_BLOCK, sBlock);
		}
	}
}

///////////////////////////////////////////////////////////////////
// 치수 스타일 콤보 초기화
void WorkSelectDlg::initDimType()
{
	rg_SetComboList(this, IDC_CB_DIM);

	if(acdbCurDwg() == NULL)
		return;

	CString sDim;
	RgStringArray dimstyles = rg_GetSymbolTableNameList(_T("DIMSTYLE"));
	if(dimstyles.Length()){
		for(int in=0; in<dimstyles.Length(); in++){
			sDim = dimstyles[in].MakeUpper();
			rg_SetCombo(this, IDC_CB_DIM, sDim);
		}
	}
}

///////////////////////////////////////////////////////////////////
// 문자 스타일 콤보 초기화
void WorkSelectDlg::initTextType()
{
	rg_SetComboList(this, IDC_CB_TEXT);
	
	if(acdbCurDwg() == NULL)
		return;

	CString sText;
	RgStringArray textstyles = rg_GetSymbolTableNameList(_T("TEXTSTYLE"));
	if(textstyles.Length()){
		for(int in=0; in<textstyles.Length(); in++){
			sText =  textstyles[in].MakeUpper();
			rg_SetCombo(this, IDC_CB_TEXT, sText);
		}
	}
}

///////////////////////////////////////////////////////////////////
// History Load
BOOL WorkSelectDlg::load()
{
	TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SELECT_TOOL_PALETTE");	
	_stprintf(inifile, _T("%s\\SELTOOL.info"), acpxDataLocation(8));	

	_LoadPro(section, _T("B_OPTRENEW"), m_optReNew, m_optReNew, inifile);	      //갱신 옵션
	_LoadPro(section, _T("I_APPLYRANGE"), m_iApplyRg, m_iApplyRg, inifile);		  //적용 범위
	_LoadPro(section, _T("B_CHKLAYER"), m_chkLayer, m_chkLayer, inifile);	      //도면층 체크
	_LoadPro(section, _T("B_CHKCOLOR"), m_chkColor, m_chkColor, inifile);         //색상 체크
	_LoadPro(section, _T("I_COLOR"), m_iColor, m_iColor, inifile);                //색상 index
	_LoadPro(section, _T("B_CHKLINETYPE"), m_chkLinetype, m_chkLinetype, inifile);//선 타입 체크
	_LoadPro(section, _T("B_CHKENTITY"), m_chkEntity, m_chkEntity, inifile);	  //객체 종류 체크
	_LoadPro(section, _T("I_ENTITY"), m_iEntity, m_iEntity, inifile);	          //객체 index
	_LoadPro(section, _T("B_CHKBLOCK"), m_chkBlock, m_chkBlock, inifile);         //블럭 종류 체크
	_LoadPro(section, _T("B_CHKDIM"), m_chkDimension, m_chkDimension, inifile);	  //치수 스타일 체크
	_LoadPro(section, _T("B_CHKTEXT"), m_chkText, m_chkText, inifile);	          //문자 스타일 체크
	_LoadPro(section, _T("B_CHKREVERS"), m_chkRevers, m_chkRevers, inifile);	  //반전 체크
	_LoadPro(section, _T("B_CHKRESULT"), m_chkSelect, m_chkSelect, inifile);	  //결과 체크

	return TRUE;
}

///////////////////////////////////////////////////////////////////
// History Save
BOOL WorkSelectDlg::save()
{
	TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SELECT_TOOL_PALETTE");	
	_stprintf(inifile, _T("%s\\SELTOOL.info"), acpxDataLocation(8));	

	_SavePro(section, _T("B_OPTRENEW"), m_optReNew, inifile);	
	_SavePro(section, _T("I_APPLYRANGE"), m_iApplyRg, inifile);		
	_SavePro(section, _T("B_CHKLAYER"), m_chkLayer, inifile);	
	_SavePro(section, _T("B_CHKCOLOR"), m_chkColor, inifile);
	_SavePro(section, _T("I_COLOR"), m_iColor, inifile);
	_SavePro(section, _T("B_CHKLINETYPE"), m_chkLinetype, inifile);	
	_SavePro(section, _T("B_CHKENTITY"), m_chkEntity, inifile);	
	_SavePro(section, _T("I_ENTITY"), m_iEntity, inifile);	
	_SavePro(section, _T("B_CHKBLOCK"), m_chkBlock, inifile);
	_SavePro(section, _T("B_CHKDIM"), m_chkDimension, inifile);	
	_SavePro(section, _T("B_CHKTEXT"), m_chkText, inifile);	
	_SavePro(section, _T("B_CHKREVERS"), m_chkRevers, inifile);	
	_SavePro(section, _T("B_CHKRESULT"), m_chkSelect, inifile);
	
	return TRUE;
}

///////////////////////////////////////////////////////////////////
// Dialog 초기화 
BOOL WorkSelectDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	load(); //Histroy load
	
	// 적용 범위 콤보 초기화
	rg_SetCombo(this, IDC_CB_APRG, _T("현재 도면")); 
	rg_SetCombo(this, IDC_CB_APRG, _T("현재 모델/배치"));
	rg_SetCombo(this, IDC_CB_APRG, _T("선택된 객체"));
 
	// 옵션 선택 초기화
	initOptions();

	UpdateData(false);
	
	if(m_optReNew)
		OnBnClickedRadRenew2();
	else
		OnBnClickedRadRenew1();

	// load된 데이터로 UI 초기화
	OnBnClickedChkLayer();
	OnBnClickedChkColor();
	OnBnClickedChkLine();
	OnBnClickedChkEntity();
	OnBnClickedChkBlock();
	OnBnClickedChkDim();
	OnBnClickedChkText();
	OnBnClickedChkSelect();

	OnCbnSelchangeCbEntity();

	// 결과 리스트 컨트롤 초기화
	InitList();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

///////////////////////////////////////////////////////////////////
// ESC, ENTER key 입력 무시
BOOL WorkSelectDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN){
		if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
		{
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

///////////////////////////////////////////////////////////////////
// 옵션 초기화
void WorkSelectDlg::initOptions()
{
	initLayer();
	SetColor(m_BtnColor, m_iColor);
	initLineType();
	initObjectType();
	initBlockType();
	initDimType();
	initTextType();
}

///////////////////////////////////////////////////////////////////
// 리스트 컨트롤 초기화
void WorkSelectDlg::InitList()
{
	m_SelectListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_SelectListCtrl.SetSortable(true);
	m_SelectListCtrl.SetTitletipEnable(TRUE);
	m_SelectListCtrl.SetTitletipByLow(TRUE);

	m_SelectListCtrl.InsertColumn(0, _T("NO"), LVCFMT_LEFT);
	m_SelectListCtrl.InsertColumn(1, _T("ENTITY"), LVCFMT_LEFT);
	m_SelectListCtrl.InsertColumn(2, _T("LAYER"), LVCFMT_LEFT);
	m_SelectListCtrl.InsertColumn(3, _T("LAYOUT"), LVCFMT_LEFT);

	//AfxMessageBox(m_SelectListCtrl.GetHeaderText(1));
}

///////////////////////////////////////////////////////////////////
// Size 변동시 모든 컨트롤 Size 변경
void WorkSelectDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	
	int idArr1[] = {IDC_GP_RENEW, IDC_GP_APRG, IDC_GP_OPTION};
	int idArr2[] = {IDC_CB_APRG, IDC_BTN_OPTION, IDC_CB_LAYER,
				IDC_BTN_COLOR, IDC_CB_LINE, IDC_CB_ENTITY, 
				IDC_CB_BLOCK, IDC_CB_DIM, IDC_CB_TEXT};

	int lroffset=7, colwidth;
	CRect cRC, ctrlRC, resRC;

	GetClientRect(&cRC);	
	
	//갱신옵션 그룹박스 적용범위 그룹박스, 선택옵션 그룹박스
	for(int in=0; in<10; in++)
	{
		if(GetDlgItem(idArr1[in])){
			GetDlgItem(idArr1[in])->GetWindowRect(&ctrlRC);
			ScreenToClient(&ctrlRC);
			resRC.SetRect(ctrlRC.left, ctrlRC.top, cRC.right-lroffset, ctrlRC.bottom);
			GetDlgItem(idArr1[in])->MoveWindow(resRC);
		}
	}

	for(int in=0; in<10; in++)
	{
		if(GetDlgItem(idArr2[in])){
			GetDlgItem(idArr2[in])->GetWindowRect(&ctrlRC);
			ScreenToClient(&ctrlRC);
			resRC.SetRect(ctrlRC.left, ctrlRC.top, cRC.right-(lroffset*2), ctrlRC.bottom);
			GetDlgItem(idArr2[in])->MoveWindow(resRC);
		}
	}

	if(GetDlgItem(IDC_BTN_SELECT)){
		GetDlgItem(IDC_BTN_SELECT)->GetWindowRect(&ctrlRC);
		ScreenToClient(&ctrlRC);
		resRC.SetRect(ctrlRC.left, ctrlRC.top, cRC.right-(lroffset), ctrlRC.bottom);
		GetDlgItem(IDC_BTN_SELECT)->MoveWindow(resRC);
	}

	//리스트 박스
	m_SelectListCtrl.GetWindowRect(&ctrlRC);
	ScreenToClient(&ctrlRC);
	resRC.SetRect(ctrlRC.left, ctrlRC.top, cRC.right-lroffset, cRC.bottom);
	m_SelectListCtrl.MoveWindow(resRC);
	colwidth = (int)(resRC.Width()/10);
	m_SelectListCtrl.SetColumnWidth(0, colwidth);
	m_SelectListCtrl.SetColumnWidth(1, colwidth*3);
	m_SelectListCtrl.SetColumnWidth(2, colwidth*3);
	m_SelectListCtrl.SetColumnWidth(3, resRC.Width()-(colwidth*7));
}

///////////////////////////////////////////////////////////////////
// 실시간 갱신 옵션 -> 갱신 버튼 Disable
void WorkSelectDlg::OnBnClickedRadRenew1()
{
	GetDlgItem(IDC_BTN_RENEW)->EnableWindow(false);
}

///////////////////////////////////////////////////////////////////
// 수동 갱신 옵션 -> 갱신 버튼 Enable
void WorkSelectDlg::OnBnClickedRadRenew2()
{
	GetDlgItem(IDC_BTN_RENEW)->EnableWindow(true);
}

///////////////////////////////////////////////////////////////////
// 갱신 버튼 클릭시 옵션 초기화
void WorkSelectDlg::OnBnClickedBtnRenew()
{
	initLayer();
	initLineType();
	initBlockType();
	initDimType();
	initTextType();
}

///////////////////////////////////////////////////////////////////
// 옵션 값들을 선택한 객체로 설정
void WorkSelectDlg::OnBnClickedBtnOption()
{
	UpdateData(true);

	//Focus를 Autocad로 넘김
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	acedPostCommandPrompt();

	//객체 선택
	int retVal = 0;
	CString msg = _T("\n>> 선택 옵션을 설정할 객체를 선택 하세요 : ");	
	AcDbObjectId EntID = rg_getSelectEntity(msg, &retVal);
	while(!EntID.isValid() && retVal == RTERROR){
		EntID = rg_getSelectEntity(msg, &retVal);
	}
	ads_printf(_T("\n>> 선택한 객체로 옵션이 설정되었습니다."));
	acedPostCommandPrompt();

	AcDbEntity *pEntity = rg_OpenEntity(EntID, false);
	if(!pEntity) 
		return;

	//레이어 설정
	CString slayerName = pEntity->layer();	
	if(rg_HasCombo(this, IDC_CB_LAYER, slayerName.MakeUpper())){
		m_chkLayer = true;
		rg_SetCombo(this, IDC_CB_LAYER, slayerName.MakeUpper());
	}else
		m_chkLayer = false;

	int icolor;
	CString sltype;
	rg_GetLayerProp(pEntity->layer(), icolor, sltype);
	
	//색상 설정
	int ientcolor = pEntity->colorIndex();
	if(ientcolor == AcCmEntityColor::kACIbyLayer){
		m_chkColor = true; m_iColor = icolor; SetColor(m_BtnColor, m_iColor);
	}else if(ientcolor == AcCmEntityColor::kACIbyBlock){
		m_chkColor = true; m_iColor = 7; SetColor(m_BtnColor, m_iColor);
	}else if(AcCmEntityColor::kACIbyBlock < ientcolor && ientcolor < AcCmEntityColor::kACIbyLayer){
		m_chkColor = true; m_iColor = ientcolor; SetColor(m_BtnColor, m_iColor);
	}else
		m_chkColor = false;	

	//선 종류 설정
	CString ltName;
	CString entLtype = pEntity->linetype();
	CString sUpLtype = entLtype.MakeUpper();
	if(sUpLtype == _T("BYLAYER")){
		ltName = sltype.MakeUpper();
	}else if(sUpLtype == _T("BYBLOCK")){
		ltName = _T("CONTINUOUS");
	}else{
		ltName = sUpLtype;
	}
	if(rg_HasCombo(this, IDC_CB_LINE, ltName)){
		m_chkLinetype = true; 
		rg_SetCombo(this, IDC_CB_LINE, ltName);
	}else
		m_chkLinetype = false; 
	
	// 객체 종류 체크
	CString dxfName = pEntity->isA()->dxfName();
	if(rg_HasCombo(this, IDC_CB_ENTITY, dxfName.MakeUpper())){
		m_chkEntity = true;
		m_iEntity = ((CComboBox*)GetDlgItem(IDC_CB_ENTITY))->FindStringExact(0, dxfName.MakeUpper());
		//rg_SetCombo(this, IDC_CB_ENTITY, dxfName);
	}else
		m_chkEntity = false;

	// 블록 종류 체크
	if(m_chkEntity && dxfName == _T("INSERT")){
		AcDbBlockReference* pBlkRef = AcDbBlockReference::cast(pEntity);
		if(pBlkRef){
			CString sName = rg_GetSymbolTableRecordName(pBlkRef->blockTableRecord());
			if(rg_HasCombo(this, IDC_CB_BLOCK, sName.MakeUpper())){
				m_chkBlock = true;
				rg_SetCombo(this, IDC_CB_BLOCK, sName.MakeUpper());
			}else
				m_chkBlock = false;
		}else
			m_chkBlock = false;
	}else
		m_chkBlock = false;

	// 치수 스타일 체크
	if(m_chkEntity && dxfName == _T("DIMENSION")){
		AcDbDimension* pDim = AcDbDimension::cast(pEntity);
		if(pDim){
			CString sName = rg_GetSymbolTableRecordName(pDim->dimensionStyle());
			if(rg_HasCombo(this, IDC_CB_DIM, sName.MakeUpper())){
				m_chkDimension = true;
				rg_SetCombo(this, IDC_CB_DIM, sName.MakeUpper());
			}else
				m_chkDimension = false;
		}else
			m_chkDimension = false;
	}else
		m_chkDimension = false;

	// 문자 스타일 체크
	if(m_chkEntity){
		if(dxfName == _T("TEXT")){
			AcDbText* pText = AcDbText::cast(pEntity);
			if(pText){
				CString sName = rg_GetSymbolTableRecordName(pText->textStyle());
				if(rg_HasCombo(this, IDC_CB_TEXT, sName.MakeUpper())){
					m_chkText = true;
					rg_SetCombo(this, IDC_CB_TEXT, sName.MakeUpper());
				}else
					m_chkText = false;
			}else
				m_chkText = false;
		}else if(dxfName == _T("MTEXT")){
			AcDbMText* pMText = AcDbMText::cast(pEntity);
			if(pMText){
				CString sName = rg_GetSymbolTableRecordName(pMText->textStyle());
				if(rg_HasCombo(this, IDC_CB_TEXT, sName.MakeUpper())){
					m_chkText = true;
					rg_SetCombo(this, IDC_CB_TEXT, sName.MakeUpper());
				}else
					m_chkText = false;
			}else
				m_chkText = false;
		}else
			m_chkText = false;
	}else
		m_chkText = false;

	pEntity->close();

	GetDlgItem(IDC_CB_LAYER)->EnableWindow(m_chkLayer);
	GetDlgItem(IDC_BTN_COLOR)->EnableWindow(m_chkColor);
	GetDlgItem(IDC_CB_LINE)->EnableWindow(m_chkLinetype);
	GetDlgItem(IDC_CB_ENTITY)->EnableWindow(m_chkEntity);
	GetDlgItem(IDC_CHK_BLOCK)->EnableWindow(m_chkBlock);
	GetDlgItem(IDC_CB_BLOCK)->EnableWindow(m_chkBlock);	
	GetDlgItem(IDC_CHK_DIM)->EnableWindow(m_chkDimension);
	GetDlgItem(IDC_CB_DIM)->EnableWindow(m_chkDimension);	
	GetDlgItem(IDC_CHK_TEXT)->EnableWindow(m_chkText);
	GetDlgItem(IDC_CB_TEXT)->EnableWindow(m_chkText);

	UpdateData(false);
}

///////////////////////////////////////////////////////////////////
// 선택 버튼 클릭시 - 선택옵션에 따른 Filtering
void WorkSelectDlg::OnBnClickedBtnSelect()
{
	UpdateData(true);

	CString sName;
	int i, entCnt;
	int iApplyRange = -1;
	AcDbObjectIdArray EntIdArr; 
	AcDbObjectId curSpaceID = NULL, tempId = NULL;
	CString selLayer, selLinetype, selEntity, selBlock, selDimension, selText;

	rg_GetCombo(this, IDC_CB_LAYER, selLayer);
	rg_GetCombo(this, IDC_CB_LINE, selLinetype);
	rg_GetCombo(this, IDC_CB_ENTITY, selEntity);
	rg_GetCombo(this, IDC_CB_BLOCK, selBlock);
	rg_GetCombo(this, IDC_CB_DIM, selDimension);
	rg_GetCombo(this, IDC_CB_TEXT, selText);

	//적용 범위에 따른 Entity id 가져오기
	iApplyRange = rg_GetComboIndex(this, IDC_CB_APRG); 
	if(iApplyRange==0){                          // 현재 도면
		rg_getAllEntity(EntIdArr, ENT_TYPE);
	}else if(iApplyRange==1){	                 // 현재 모델/배치
		AcDbDatabase* pDatabase = acdbCurDwg();
		if(!pDatabase) return;
		curSpaceID = pDatabase->currentSpaceId();
		rg_getAllEntity(EntIdArr, ENT_TYPE);	
	}else{                                       // 선택된 객체
		 rg_getCSSEntity(EntIdArr, ENT_TYPE);
		if(EntIdArr.length() <= 0)
			rg_getEntList(EntIdArr, ENT_TYPE);
	}
	entCnt = EntIdArr.length();
	if(entCnt < 1) return;

	m_SelectEntList.removeAll();

	//선택 옵션에 따른 Entity Filtering
	for(i=0; i<entCnt; i++)
	{
		BOOL bSelect = TRUE;

		AcDbEntity* pEnt = rg_OpenEntity(EntIdArr[i], false, false);
		if(!pEnt) continue;
		
		// 현재 모델/배치 적용 범위 일때 체크 
		if(bSelect && iApplyRange==1 && curSpaceID != pEnt->ownerId()){
			bSelect = FALSE; 
		}
			
		// 레이어 체크
		sName = pEnt->layer();
		if(bSelect && m_chkLayer && selLayer != sName.MakeUpper()){ 
			bSelect = FALSE; 
		}
		
		// 색상과 선 스타일 체크
		if(bSelect && (m_chkColor || m_chkLinetype)){
			int icolor;
			CString sltype;

			rg_GetLayerProp(pEnt->layer(), icolor, sltype);

			if(m_chkColor) // 색상
			{				
				int ientcolor = pEnt->colorIndex();
				if(ientcolor == AcCmEntityColor::kACIbyLayer){
					if(icolor != m_iColor){ bSelect = FALSE; }
				}else if(ientcolor == AcCmEntityColor::kACIbyBlock){
					if(7 != m_iColor){ bSelect = FALSE; }
				}else{
					if(ientcolor != m_iColor){ bSelect = FALSE; }
				}
			}

			if(m_chkLinetype) // 선 스타일
			{
				CString entLtype = pEnt->linetype();
				CString sUpLtype = entLtype.MakeUpper();

				if(sUpLtype == _T("BYLAYER")){
					if(selLinetype != sltype.MakeUpper()) { bSelect = FALSE; }
				}else if(sUpLtype == _T("BYBLOCK")){
					if(selLinetype != _T("CONTINUOUS")) { bSelect = FALSE; }
				}else{
					if(selLinetype != sUpLtype) { bSelect = FALSE; }
				}
			}
		}
	
		// 객체 종류 체크
		sName = pEnt->isA()->dxfName();
		if(bSelect && m_chkEntity && selEntity != sName.MakeUpper()){
			bSelect = FALSE; 
		}

		// 객체 종류가 블록일때 블록 종류 체크
		if(bSelect && selEntity == _T("INSERT") && m_chkBlock){
			AcDbBlockReference* pBlkRef = AcDbBlockReference::cast(pEnt);
			if(!pBlkRef){ bSelect = FALSE; }
			sName = rg_GetSymbolTableRecordName(pBlkRef->blockTableRecord());
			if(selBlock != sName.MakeUpper()){ bSelect = FALSE; }
		}

		// 객체 종류가 치수일때 치수 스타일 체크
		if(bSelect && selEntity == _T("DIMENSION") && m_chkDimension){
			AcDbDimension* pDim = AcDbDimension::cast(pEnt);
			if(!pDim){ bSelect = FALSE; }
			sName = rg_GetSymbolTableRecordName(pDim->dimensionStyle());
			if(selDimension != sName.MakeUpper()){ bSelect = FALSE; }
		}

		// 객체 종류가 문자일때 문자 스타일 체크
		if(bSelect && m_chkText){
			if(selEntity == _T("TEXT")){
				AcDbText* pText = AcDbText::cast(pEnt);
				if(!pText){ bSelect = FALSE; }
				sName = rg_GetSymbolTableRecordName(pText->textStyle());
				if(selText != sName.MakeUpper()){ bSelect = FALSE; }
			}else if(selEntity == _T("MTEXT")){
				AcDbMText* pMText = AcDbMText::cast(pEnt);
				if(!pMText){ bSelect = FALSE; }
				sName = rg_GetSymbolTableRecordName(pMText->textStyle());
				if(selText != sName.MakeUpper()){ bSelect = FALSE; }
			}else{
				 bSelect = FALSE; 
			}
		}

		// 선택 반전
		if(m_chkRevers)
			bSelect = !bSelect;
		
		// 최종적으로 Filtering된 Entity 저장
		if(bSelect){
			m_SelectEntList.append(EntIdArr[i]);
		}
		pEnt->close();
	}

	if(m_chkSelect)   //결과 리스트 보기 옵션 선택시 리스트에 추가
		SetSelectList(m_SelectEntList);

	m_SelectListCtrl.UnlockWindowUpdate();

	SelectEntity(m_SelectEntList); //Filtering된 객체 선택


	save(); // History 저장
}

///////////////////////////////////////////////////////////////////
// 객체 선택
void WorkSelectDlg::SelectEntity(AcDbObjectIdArray& SelIDArr)
{
	 int nResult =0;
	 ads_name newSS;
	 newSS[0] = newSS[1] = 0L;

	 acedSSAdd(NULL, NULL, newSS);
	 for(int in=0; in<SelIDArr.length(); in++)
	 {
		ads_name entName;
		entName[0] = entName[1] = 0L;
		if(acdbGetAdsName(entName, SelIDArr[in]) == Acad::eOk)
			acedSSAdd(entName, newSS, newSS);
	 }	 
	
	 nResult = acedSSSetFirst( newSS, NULL );

	 acedSSFree(newSS);

	 if(acedGetAcadDwgView())
		acedGetAcadDwgView()->RedrawWindow();
}

///////////////////////////////////////////////////////////////////
// 리스트 컨트롤에 객체 추가
void WorkSelectDlg::SetSelectList(AcDbObjectIdArray& EntIdArr)
{
	m_SelectListCtrl.DeleteAllItems();
	m_SelectListCtrl.LockWindowUpdate();
	
	for(int in=0; in<EntIdArr.length(); in++)
	{
		AcDbEntity* pEnt = rg_OpenEntity(EntIdArr[in], false, false);
		if(!pEnt) continue;
	
		AcGePoint3d pt;
		CString sData, sName;
		int cntRow = m_SelectListCtrl.GetItemCount();
		int nRow = m_SelectListCtrl.InsertItem(in, rg_itoa(cntRow+1));

		m_SelectListCtrl.SetItemText(nRow, 1, pEnt->isA()->dxfName());
		m_SelectListCtrl.SetItemText(nRow, 2, pEnt->layer());

		sName = rg_GetLayoutName(pEnt);
	
		m_SelectListCtrl.SetItemText(nRow, 3, sName);

		double dArea;
		sData.Format(_T("색상=[%s]"), pEnt->color().colorNameForDisplay());
		sData.Format(_T("%s 라인타입=[%s]"), sData, pEnt->linetype());
		if(pEnt->isKindOf(AcDbCurve::desc()) == Adesk::kTrue){
			AcDbCurve* pCurve = AcDbCurve::cast(pEnt);
			pCurve->getArea(dArea);
			if(dArea > 0) sData.Format(_T("%s 면적=[%.f]"), sData, dArea);
		}else if(pEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue){
			AcDbText* pText = AcDbText::cast(pEnt);
			sData.Format(_T("%s 값=[%s]"), sData, pText->textString());
		}else if(pEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue){
			AcDbMText* pMText = AcDbMText::cast(pEnt);
			sData.Format(_T("%s 값=[%s]"), sData, pMText->contents());
		}else if(pEnt->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue){
			AcDbBlockReference* pBlkRef = AcDbBlockReference::cast(pEnt);
			rg_GetBlock(pBlkRef, pt, sName);
			sData.Format(_T("이름=[%s] %s 위치=[%.f, %.f, %.f]"), 
				sName, sData, pt.x, pt.y, pt.z);
		}
		
		m_SelectListCtrl.SetItemTitletip(nRow, sData);

		pEnt->close();
	}
	
	m_SelectListCtrl.UnlockWindowUpdate();	
}

///////////////////////////////////////////////////////////////////
// 리스트 컨트롤에서 Entity 선택시 Entity로 Zoom
void WorkSelectDlg::OnNMDblclkListSelect(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
		
	DWORD anSelIndexe = -1;
	anSelIndexe = pNMListView->iItem;

	if(anSelIndexe == -1)
		return;
	
	CString sNO = m_SelectListCtrl.GetItemText(anSelIndexe, 0);
	if(sNO.IsEmpty()) return;
	
	long no = rg_atol(sNO.GetBuffer(sNO.GetLength()-1));

	if(no < 1 || m_SelectEntList.length() < no)
		return;

	AcDbObjectId selID = m_SelectEntList[no-1];
	if(!selID.isValid()) return;

	AcDbExtents ext;
	AcDbEntity* pEnt = rg_OpenEntity(selID, false, false);
	if(!pEnt) return;

	pEnt->getGeomExtents(ext);
	
	AcGePoint3d minPT, maxPT, cenPT;
	minPT.set(ext.minPoint().x, ext.minPoint().y, ext.minPoint().z);
	maxPT.set(ext.maxPoint().x, ext.maxPoint().y, ext.maxPoint().z);
	cenPT = rg_dividePoint(minPT, maxPT);
	
	ads_point cpt, mnpt, mxpt;
	rg_Agp2Ap(cenPT, cpt);
	rg_Agp2Ap(minPT, mnpt);
	rg_Agp2Ap(maxPT, mxpt);

	ArxZoom(cpt, abs(maxPT.x-minPT.x), abs(maxPT.y-minPT.y));

	showRectang(mnpt, mxpt, 6, 1);
	showPoint(mnpt, 6, 0);
	showPoint(mxpt, 6, 0);

	pEnt->close();

	if(acedGetAcadDwgView())
		acedGetAcadDwgView()->RedrawWindow();

	*pResult = 0;
}


///////////////////////////////////////////////////////////////////
// 레이어 체크 박스 클릭시 레이어 콤보 Enable 또는 Disable
void WorkSelectDlg::OnBnClickedChkLayer()
{
	UpdateData(true);
	GetDlgItem(IDC_CB_LAYER)->EnableWindow(m_chkLayer);
}

///////////////////////////////////////////////////////////////////
// 색상 체크 박스 클릭시 색상 버튼 Enable 또는 Disable
void WorkSelectDlg::OnBnClickedChkColor()
{
	UpdateData(true);
	GetDlgItem(IDC_BTN_COLOR)->EnableWindow(m_chkColor);	
}

///////////////////////////////////////////////////////////////////
// 색상 버튼 클릭시 색상 Index를 선택
void WorkSelectDlg::OnBnClickedBtnColor()
{
	if (!acedSetColorDialog(m_iColor, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnColor, m_iColor);
}

///////////////////////////////////////////////////////////////////
// 라인 타입 체크 박스 클릭시 라인 타입 콤보 Enable 또는 Disable
void WorkSelectDlg::OnBnClickedChkLine()
{
	UpdateData(true);
	GetDlgItem(IDC_CB_LINE)->EnableWindow(m_chkLinetype);	
}

///////////////////////////////////////////////////////////////////
// 객체 종류 체크 박스 클릭시 
void WorkSelectDlg::OnBnClickedChkEntity()
{
	UpdateData(true);

	// 객체 종류 콤보 Enable 또는 Disable
	GetDlgItem(IDC_CB_ENTITY)->EnableWindow(m_chkEntity);

	// 블록,치수,문자 체크 박스를 동시에 Enable 또는 Disable
	GetDlgItem(IDC_CHK_BLOCK)->EnableWindow(m_chkEntity);
	GetDlgItem(IDC_CHK_DIM)->EnableWindow(m_chkEntity);
	GetDlgItem(IDC_CHK_TEXT)->EnableWindow(m_chkEntity);

	// 객체 종류에 따른 블록 또는 치수 또는 문자 체크박스와 콤보 Enable 또는 Disable
	OnCbnSelchangeCbEntity();
}

///////////////////////////////////////////////////////////////////
// 객체 종류 변경시
void WorkSelectDlg::OnCbnSelchangeCbEntity()
{
	UpdateData(true);

	CString sEnt;
	rg_GetCombo(this, IDC_CB_ENTITY, sEnt);

	m_chkBlock = FALSE;
	m_chkDimension = FALSE;
	m_chkText = FALSE;
	GetDlgItem(IDC_CHK_BLOCK)->EnableWindow(false);
	GetDlgItem(IDC_CHK_DIM)->EnableWindow(false);
	GetDlgItem(IDC_CHK_TEXT)->EnableWindow(false);

	//블록일때 블록 체크박스와 블록 콤보 Enable
	if(m_chkEntity && sEnt == _T("INSERT")){
		m_chkBlock = TRUE;
		GetDlgItem(IDC_CHK_BLOCK)->EnableWindow(true);
	}
	//치수일때 치수 스타일 체크박스와 치수 콤보 Enable
	if(m_chkEntity && sEnt == _T("DIMENSION")){
		m_chkDimension = TRUE;
		GetDlgItem(IDC_CHK_DIM)->EnableWindow(true);
	}
	//문자일때 문자 스타일 체크박스와 문자 콤보 Enable
	if(m_chkEntity && (sEnt == _T("TEXT") || sEnt == _T("MTEXT"))){
		m_chkText = TRUE;
		GetDlgItem(IDC_CHK_TEXT)->EnableWindow(true);
	}

	UpdateData(false);
	
	OnBnClickedChkBlock();
	OnBnClickedChkDim();
	OnBnClickedChkText();
}

///////////////////////////////////////////////////////////////////
// 블록 체크박스 클릭시 블록 콤보 Enable 또는 Disable
void WorkSelectDlg::OnBnClickedChkBlock()
{
	UpdateData(true);
	GetDlgItem(IDC_CB_BLOCK)->EnableWindow(m_chkBlock);	
}

///////////////////////////////////////////////////////////////////
// 치수 스타일 체크박스 클릭시 치수 스타일 콤보 Enable 또는 Disable
void WorkSelectDlg::OnBnClickedChkDim()
{
	UpdateData(true);
	GetDlgItem(IDC_CB_DIM)->EnableWindow(m_chkDimension);			
}

///////////////////////////////////////////////////////////////////
// 문자 스타일 체크박스 클릭시 문자 콤보 Enable 또는 Disable
void WorkSelectDlg::OnBnClickedChkText()
{
	UpdateData(true);
	GetDlgItem(IDC_CB_TEXT)->EnableWindow(m_chkText);		
}

///////////////////////////////////////////////////////////////////
// 결과 체크박스 클릭시 리스트컨트롤 Enable 또는 Disable
void WorkSelectDlg::OnBnClickedChkSelect()
{
	UpdateData(true);

	GetDlgItem(IDC_SELECTLIST)->EnableWindow(m_chkSelect);	
}




