// ModuleSetupDlg.cpp : implementation file
//

#include "stdafx.h"
#include "adslib.h"
#include "adsdlg.h"
#include "aced.h"
#include "resource.h"
#include "ModuleSetupDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CModuleSetupDlg dialog

CModuleSetupDlg::CModuleSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CModuleSetupDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CModuleSetupDlg)
	m_length = 6.0;
	m_diameter = 6.0;
	m_fix = FALSE;
	m_pos = 0.0;
	//}}AFX_DATA_INIT
	m_layercolor = 256; //BYLAYER

//	m_layer = _getLayerName("C21");
	TCHAR strbuf[50];	
	Check_Layer(_T("C21"), strbuf);	
	m_layer = strbuf;
}


void CModuleSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModuleSetupDlg)
	DDX_Control(pDX, IDC_LAYER_COMBO, m_layercombo);
	DDX_Text(pDX, IDC_LENGTH, m_length);
	DDX_Text(pDX, IDC_RADIUS, m_diameter);
	DDX_Check(pDX, IDC_FIX_CHECK, m_fix);
	DDX_Text(pDX, IDC_POS, m_pos);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CModuleSetupDlg, CDialog)
	//{{AFX_MSG_MAP(CModuleSetupDlg)
	ON_BN_CLICKED(IDC_COLOR_BTN, OnColorBtn)
	ON_CBN_SELCHANGE(IDC_LAYER_COMBO, OnSelchangeLayerCombo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModuleSetupDlg message handlers

BOOL CModuleSetupDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	LoadProfile();
	UpdateData(FALSE);
	
	m_colorbtn.Attach(IDC_COLOR_BTN, this);
	//m_infobtn.SetInfo(IDC_INFORMATION, this, IDB_INFORMATION, true);

	m_layercombo.Initialize(m_layer);
	int index = m_layercombo.FindString(-1, _T("DEFPOINTS"));	
	if (index != CB_ERR) m_layercombo.DeleteString(index);
	COLORREF color = GetRGBColor(m_layercolor);
	m_colorbtn.SetBkColor(color);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CModuleSetupDlg::OnColorBtn() 
{
	// TODO: Add your control notification handler code here
	COLORREF color;
	int nColor = m_layercolor;
	CString layer;
	int index = m_layercombo.GetCurSel();
	Adesk::Boolean State;
	layer.Empty();
	if (index == CB_ERR) 
		State = Adesk::kFalse;
	else {
		State = Adesk::kTrue;
		m_layercombo.GetLBText(index, layer);
	}
	if (acedSetColorDialog(nColor, State, 
		getLayerColor(layer.GetBuffer(layer.GetLength()))) == Adesk::kTrue) {
		color = GetRGBColor(nColor);
		m_colorbtn.SetBkColor(color);
		m_layercolor = nColor;
	}
}

void CModuleSetupDlg::OnOK() 
{
	UpdateData(TRUE);
	int index = m_layercombo.GetCurSel();
	if (index != CB_ERR) 
		m_layercombo.GetLBText(m_layercombo.GetCurSel(), m_layer);
	else m_layer.Empty();
	if (m_diameter == 0.0 || m_length == 0.0) {
		AfxMessageBox(_T("두 값중 어느 하나라도 0일수는 없습니다."), MB_ICONWARNING);	
		return;
	}
	
	SaveProfile();

	CDialog::OnOK();
}

COLORREF CModuleSetupDlg::GetRGBColor(int nColor)
{
	COLORREF color;
	CString layer;
	int index = m_layercombo.GetCurSel();
	layer.Empty();
	if (index != CB_ERR)
		m_layercombo.GetLBText(index, layer);
	int layercolor;
	if (layer.IsEmpty()) layercolor = 1;
	else layercolor = getLayerColor(layer.GetBuffer(layer.GetLength()));

	if (nColor == 0 || nColor == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layercolor); //layer color로 구하기....
	else color = AcadRgb(nColor);
	return color;
}

void CModuleSetupDlg::MakeModuleBlock()
{
	TCHAR BLOCKNAME[7][10] = {_T("Z_CL"), _T("Z_CR"), _T("Z_C"), _T("Z_HL"), _T("Z_HR"), _T("Z_HLL"), _T("Z_HRR")};	
	struct resbuf *ent;
	int state;

	for (int i=0; i<7; i++) {
		ent = ads_tblsearch(_T("BLOCK"), BLOCKNAME[i], 0);	
		if (ent) {
			ads_relrb(ent);
			state = UpdateModuleBlock(i, BLOCKNAME[i]);
		} else state = CreateModuleBlock(i, BLOCKNAME[i]);
		if (state != RTNORM) return;
	}
}

int CModuleSetupDlg::CreateModuleBlock(int N, _TCHAR * blockname)
{
	TCHAR LAYER[50];	
	struct resbuf *ent;
	ads_point p0, p1;
	ads_point p210;

	if (m_layer.IsEmpty()) _stprintf(LAYER, _T("0\0"));	
	else _stprintf(LAYER, _T("%s"),  m_layer);	
	p210[X] = p210[Y] = 0.0; p210[Z] = 1.0;

	p0[X] = p0[Y] = p0[Z] = 0;
	ads_point_set(p0, p1);

	ent = ads_buildlist(RTDXF0, _T("BLOCK"), 2, blockname, 8, LAYER,	
			10, p0, 70, 0, RTNONE);
	if (ent == NULL) {
		ads_fail(_T(" Unable to create block list.\n"));	
		return RTERROR;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_fail(_T(" Unable to create block entity.\n"));	
		return RTERROR;
	}
	//Make Line
	switch (N) {
	case 0 : case 5 :          //  좌측 꺽여진선
		p1[Y] = m_length / 2;
		ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER, 10, p0, 11, p1,	
			62, m_layercolor, 210, p210, 0);
		if (ent) ads_entmake(ent);
		ads_point_set(p1, p0);
		p1[X] = -m_diameter / 2;
		ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER, 10, p0, 11, p1,	
			62, m_layercolor, 210, p210, 0);
		if (ent) ads_entmake(ent);
		ads_point_set(p1, p0);
		p1[Y] = (N==0) ? m_length : m_length + m_diameter;
		ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER, 10, p0, 11, p1,	
			62, m_layercolor, 210, p210, 0);
		if (ent) ads_entmake(ent);
		ads_point_set(p1, p0);
		break;
	case 1 : case 6 :		// 우측 꺽여진선
		p1[Y] = m_length / 2;
		ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER, 10, p0, 11, p1,	
			62, m_layercolor, 210, p210, 0);
		if (ent) ads_entmake(ent);
		ads_point_set(p1, p0);
		p1[X] = m_diameter / 2;
		ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER, 10, p0, 11, p1,	
			62, m_layercolor, 210, p210, 0);
		if (ent) ads_entmake(ent);
		ads_point_set(p1, p0);
		p1[Y] = (N==1) ? m_length : m_length + m_diameter;
		ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER, 10, p0, 11, p1,	
			62, m_layercolor, 210, p210, 0);
		if (ent) ads_entmake(ent);
		ads_point_set(p1, p0);
		break;
	case 2 : case 3 : case 4 :
		p1[Y] = (N==2) ? m_length : m_length + m_diameter;
		ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER, 10, p0, 11, p1,	
			62, m_layercolor, 210, p210, 0);
		if (ent) ads_entmake(ent);
		ads_point_set(p1, p0);
		break;
	}
	//Make Circle
	switch (N) {
	case 0 : case 1 : case 2 : p0[Y] += m_diameter/2; break;
	default : p0[Y] -= m_diameter/2; break;
	}
	switch (N) {
	case 0 : case 1 : case 2 : //Circle
		ent = ads_buildlist(RTDXF0, _T("CIRCLE"), 8, LAYER, 10, p0, 40, m_diameter/2,	
			62, m_layercolor, RTNONE);
		if (ent) ads_entmake(ent);
		break;
	case 3 : case 5 : //left half circle
		ent = ads_buildlist(RTDXF0, _T("ARC"), 8, LAYER, 10, p0, 40, m_diameter/2,	
			50, DTR(270), 51, DTR(90),
			62, m_layercolor, RTNONE);
		if (ent) ads_entmake(ent);
		break;
	case 4 : case 6 : //right half circle
		ent = ads_buildlist(RTDXF0, _T("ARC"), 8, LAYER, 10, p0, 40, m_diameter/2,	
			50, DTR(90), 51, DTR(270),
			62, m_layercolor, RTNONE);
		if (ent) ads_entmake(ent);
		break;
	}
	ent = ads_buildlist(RTDXF0, _T("ENDBLK"), RTNONE);	
	if (!ent || ads_entmake(ent) != RTKWORD) {
			ads_fail(_T(" Unable to close block entities.\n"));	
			return RTERROR;
	}
	return RTNORM;
}

int CModuleSetupDlg::UpdateModuleBlock(int N, _TCHAR * blockname)
{
	TCHAR LAYER[50];	
	struct resbuf *block, *ls, *sbuf;
	ads_name subname;
	ads_point p0, p1;
	if (m_layer.IsEmpty()) _stprintf(LAYER, _T("0\0"));	
	else _stprintf(LAYER, _T("%s"),  m_layer);	

	block = ads_tblsearch(_T("BLOCK"), blockname, 0);	
	if (!block) return RTERROR;
	ls = dxf(block, 8); //get layer
	if (ls) _tcscpy(ls->resval.rstring, LAYER);	
	ls = dxf(block, -2); //get sub entity name
	ads_name_set(ls->resval.rlname, subname);

	p0[X] = p0[Y] = p0[Z] = 0;
	ads_point_set(p0, p1);

	//Update Line
	switch (N) {
	case 0 : case 5 :          //  좌측 꺽여진선
		p1[Y] = m_length / 2;
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 8); //layer
		if (ls) _tcscpy(ls->resval.rstring, LAYER);	
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = m_layercolor;
		ls = dxf(sbuf, 11); //끝점
		if (ls) ads_point_set(p1, ls->resval.rpoint);
		ads_entmod(sbuf);
		ads_point_set(p1, p0);

		ads_entnext(subname, subname);
		p1[X] = -m_diameter / 2;
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 8); //layer
		if (ls) _tcscpy(ls->resval.rstring, LAYER);	
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = m_layercolor;
		ls = dxf(sbuf, 10); //시작점
		if (ls) ads_point_set(p0, ls->resval.rpoint);
		ls = dxf(sbuf, 11); //끝점
		if (ls) ads_point_set(p1, ls->resval.rpoint);
		ads_entmod(sbuf);
		ads_point_set(p1, p0);

		ads_entnext(subname, subname);
		p1[Y] = (N==0) ? m_length : m_length + m_diameter;
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 8); //layer
		if (ls) _tcscpy(ls->resval.rstring, LAYER);	
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = m_layercolor;
		ls = dxf(sbuf, 10); //시작점
		if (ls) ads_point_set(p0, ls->resval.rpoint);
		ls = dxf(sbuf, 11); //끝점
		if (ls) ads_point_set(p1, ls->resval.rpoint);
		ads_entmod(sbuf);
		ads_point_set(p1, p0);
		break;
	case 1 : case 6 :		// 우측 꺽여진선
		p1[Y] = m_length / 2;
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 8); //layer
		if (ls) _tcscpy(ls->resval.rstring, LAYER);	
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = m_layercolor;
		ls = dxf(sbuf, 11); //끝점
		if (ls) ads_point_set(p1, ls->resval.rpoint);
		ads_entmod(sbuf);
		ads_point_set(p1, p0);

		ads_entnext(subname, subname);
		p1[X] = m_diameter / 2;
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 8); //layer
		if (ls) _tcscpy(ls->resval.rstring, LAYER);	
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = m_layercolor;
		ls = dxf(sbuf, 10); //시작점
		if (ls) ads_point_set(p0, ls->resval.rpoint);
		ls = dxf(sbuf, 11); //끝점
		if (ls) ads_point_set(p1, ls->resval.rpoint);
		ads_entmod(sbuf);
		ads_point_set(p1, p0);

		ads_entnext(subname, subname);
		p1[Y] = (N==1) ? m_length : m_length + m_diameter;
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 8); //layer
		if (ls) _tcscpy(ls->resval.rstring, LAYER);	
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = m_layercolor;
		ls = dxf(sbuf, 10); //시작점
		if (ls) ads_point_set(p0, ls->resval.rpoint);
		ls = dxf(sbuf, 11); //끝점
		if (ls) ads_point_set(p1, ls->resval.rpoint);
		ads_entmod(sbuf);
		ads_point_set(p1, p0);
		break;
	case 2 : case 3 : case 4 :
		p1[Y] = (N==2) ? m_length : m_length + m_diameter;
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 8); //layer
		if (ls) _tcscpy(ls->resval.rstring, LAYER);	
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = m_layercolor;
		ls = dxf(sbuf, 11); //끝점
		if (ls) ads_point_set(p1, ls->resval.rpoint);
		ads_entmod(sbuf);
		ads_point_set(p1, p0);
		break;
	}
	//Update Circle & Half Circle
	switch (N) {
	case 0 : case 1 : case 2 : p0[Y] += m_diameter/2; break;
	default : p0[Y] -= m_diameter/2; break;
	}
	ads_entnext(subname, subname);
	sbuf = ads_entget(subname);
	ls = dxf(sbuf, 8); //layer
	if (ls) _tcscpy(ls->resval.rstring, LAYER);	
	ls = dxf(sbuf, 62); //color
	if (ls) ls->resval.rint = m_layercolor;
	ls = dxf(sbuf, 10); //중심점
	if (ls) ads_point_set(p0, ls->resval.rpoint);
	ls = dxf(sbuf, 40); //반지름
	if (ls) ls->resval.rreal = m_diameter/2;
	ads_entmod(sbuf);
	
	ads_relrb(block);
	return RTNORM;
}

void CModuleSetupDlg::SaveProfile()  // Testing... by iknow
{
//  modified by iknow
//	CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
//	CString inifile = acpxDataLocation(8) + "\\" + _GetDlgInfoFile(); // modified by lado
	CString fileName = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");	
	CString section = _T("MODULEDLG");	
	_SavePro(section, _T("LENGTH"), m_length, fileName);	
	_SavePro(section, _T("DIAMETER"), m_diameter, fileName);	
	_SavePro(section, _T("COLOR"), m_layercolor, fileName);	
	_SavePro(section, _T("LAYER"), m_layer, fileName);	
	_SavePro(section, _T("FIXCHECK"), (bool)m_fix, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("POS"), m_pos, fileName);	
}

void CModuleSetupDlg::LoadProfile()
{
//  modified by iknow
//	CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
//	CString inifile = acpxDataLocation(8) + "\\" + _GetDlgInfoFile(); // modified by lado
	CString fileName = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");	
	CString section = _T("MODULEDLG");	
	_LoadPro(section, _T("LENGTH"), m_length, m_length, fileName);	
	_LoadPro(section, _T("DIAMETER"), m_diameter, m_diameter, fileName);	
	_LoadPro(section, _T("COLOR"), m_layercolor, m_layercolor, fileName);	
	_LoadPro(section, _T("LAYER"), m_layer, m_layer, fileName);	
	_LoadPro(section, _T("FIXCHECK"), (bool&)m_fix, m_fix, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("POS"), m_pos, m_pos, fileName);	
}

void CModuleSetupDlg::OnSelchangeLayerCombo() 
{
	COLORREF color = GetRGBColor(256);
	m_colorbtn.SetBkColor(color);	
}
