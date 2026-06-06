// CamferDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ChamferDlg.h"
#include "RG_FileCtrl.h"
#include <io.h>

// CamferDlg dialog

IMPLEMENT_DYNAMIC(ChamferDlg, CDialog)


#define ROUND(a)    ((a>0)? floor(a+0.5): ceil(a-0.5))
#define ROUNDN(a,n) (n ? ROUND(a*pow((double)10,(double)n))/pow((double)10,(double)n) : ROUND(a))		// 0.57 -> 0.6  소수점 반올림

void rg_strsplit(CString sdata, CStringArray& slist, TCHAR split, BOOL bTrim)
{
	int ipos;
	CString stok = _T("");
	slist.RemoveAll();
	while(true){
		ipos = sdata.Find(split);
		if (ipos==-1)
			break;
		stok = sdata.Left(ipos);
		if (bTrim)
			stok.TrimLeft();
		slist.Add(stok);
		sdata = sdata.Right( sdata.GetLength()-ipos-1 );
	}
	slist.Add(sdata);
}

BOOL rg_ExistFile(LPCTSTR sFilePath)
{
	WIN32_FIND_DATA fd;
	HANDLE hFind = FindFirstFile( sFilePath, &fd );
	if ( hFind != INVALID_HANDLE_VALUE )
		FindClose( hFind );
	return hFind != INVALID_HANDLE_VALUE;
}

double rg_atof(LPCTSTR sval)
{
	if (_tcslen(sval)==0)
		return 0;

	TCHAR* sp = (TCHAR*)sval;
	if (sval[0]==_T('-'))
		return(-1*_tstof(sp+1));
	else
		return(_tstof(sp));
}

ChamferDlg::ChamferDlg(double InnerAng, CWnd* pParent /*=NULL*/)
	: CDialog(ChamferDlg::IDD, pParent)
	, m_OptUnit(FALSE)
	, m_ApLtscale(FALSE)
{
	m_InnerAng = InnerAng;
	m_Cornerlen = 0;
	m_OptVal = 1;
}

ChamferDlg::~ChamferDlg()
{
}

void ChamferDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_OPT_UNIT, m_OptUnit);
	DDX_Check(pDX, IDC_CHK_LTSCALE, m_ApLtscale);
}


BEGIN_MESSAGE_MAP(ChamferDlg, CDialog)
	ON_CBN_SELCHANGE(IDC_CB_WIDTH1, OnCbnSelchangeCbWidth1)
	ON_CBN_SELCHANGE(IDC_CB_WIDTH2, OnCbnSelchangeCbWidth2)
	ON_BN_CLICKED(IDC_OPT_UNIT, &ChamferDlg::OnBnClickedOptUnit)
	ON_BN_CLICKED(IDC_OPT_UNIT1, &ChamferDlg::OnBnClickedOptUnit1)
	ON_BN_CLICKED(IDC_CHK_LTSCALE, &ChamferDlg::OnBnClickedChkLtscale)
END_MESSAGE_MAP()

BOOL ChamferDlg::LoadCFList(CString sFilePath)
{
	int in = 0;
	RgFileCtrl file;
	CString sTemp;
	CStringArray sTempList;
	if(!rg_ExistFile(sFilePath)){
		return FALSE;
	}

	ChamferDatList tempCFList;
	tempCFList.clear();

	file.readOpen(sFilePath);
	file.getString(sTemp);
	if(sTemp != _T("@_STD_CHAMFERCORNER_@"))
		return FALSE;

	while(file.getString(sTemp))
	{	
		rg_strsplit(sTemp, sTempList, _T('|'), false);
		if(sTempList.GetCount() != 5)
			continue;

		tempCFList.Append(rg_atof(sTempList[0]),
						rg_atof(sTempList[1]),
						rg_atof(sTempList[2]),
						rg_atof(sTempList[3]),
						rg_atof(sTempList[4]));		
	}

	file.fileClose();

	m_CFList.SetList(tempCFList);	

	if(m_CFList.GetCount()<1)
		return FALSE;

	return TRUE;
}

BOOL ChamferDlg::SaveCFList(CString sFilePath)
{
	int in = 0;
	RgFileCtrl file;
	CString str;

	file.writeOpen(sFilePath);
		
	file.putString(_T("@_STD_CHAMFERCORNER_@\n"));
	
	for(int in=0; in<m_CFList.GetCount(); in++)
	{
		ChamferDat* pData = m_CFList.GetData(in);
		if(pData){
			file.putStringf(_T("%.f|%.f|%.f|%.f|%.f\n"), 
				pData->m_minAng, pData->m_maxAng, pData->m_w1, pData->m_w2, pData->m_len);
		}
	}
		
	file.fileClose();
	
	return TRUE;
}

// CamferDlg message handlers

BOOL ChamferDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString strIni = acpxDataLocation(8) + _T("\\") + _T("Chamfer.info");
	_LoadPro(_T("CHAMFERCORNER"), _T("B_OPTUNIT"), m_OptUnit, false, strIni);
	_LoadPro(_T("CHAMFERCORNER"), _T("B_LTSCALE"), m_ApLtscale, false, strIni);

	initChamferLen();

	CString str;
	strIni = acpxDataLocation(8) + _T("\\") + _T("ChamferBase.info");
	LoadCFList(strIni);

	TCHAR szBuf[_MAX_PATH] = {0};
	_stprintf(szBuf, _T("%f"), RTD(m_InnerAng));
	SetWndData(this, IDC_EDIT_INANG, szBuf);

	SetWidth1Combo();
	OnCbnSelchangeCbWidth1();

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void ChamferDlg::SetWidth1Combo()
{
	CString str;

	InitCombo(this, IDC_CB_WIDTH1);
	
	for(int in=0; in<m_CFList.GetCount(); in++)
	{
		ChamferDat* pData = m_CFList.GetData(in);
		if(pData){
			double minA = pData->m_minAng;
			double maxA = pData->m_maxAng;
			if(minA <= RTD(m_InnerAng) && RTD(m_InnerAng) <= maxA){
				str.Format(_T("%.f"), pData->m_w1*m_OptVal);
				if(!HasCombo(this, IDC_CB_WIDTH1, str))
					SetComboSel(this, IDC_CB_WIDTH1, str);
			}
		}
	}	
}
	
void ChamferDlg::SetWidth2Combo()
{
	CString str1, str2;
	CString width1 = GetComboSel(this, IDC_CB_WIDTH1);

	InitCombo(this, IDC_CB_WIDTH2);
	
	for(int in=0; in<m_CFList.GetCount(); in++)
	{
		ChamferDat* pData = m_CFList.GetData(in);
		if(pData){
			double minA = pData->m_minAng;
			double maxA = pData->m_maxAng;
			if(minA <= RTD(m_InnerAng) && RTD(m_InnerAng) <= maxA){
				str1.Format(_T("%.f"), pData->m_w1*m_OptVal);
				str2.Format(_T("%.f"), pData->m_w2*m_OptVal);
				if(str1 == width1 && !HasCombo(this, IDC_CB_WIDTH2, str2))
					SetComboSel(this, IDC_CB_WIDTH2, str2);
			}
		}
	}
}

double ChamferDlg::GetChamferLen()
{
	CString str1, str2;
	CString width1 = GetComboSel(this, IDC_CB_WIDTH1);
	CString width2 = GetComboSel(this, IDC_CB_WIDTH2);

	for(int in=0; in<m_CFList.GetCount(); in++)
	{
		ChamferDat* pData = m_CFList.GetData(in);
		if(pData){
			double minA = pData->m_minAng;
			double maxA = pData->m_maxAng;
			if(minA <= RTD(m_InnerAng) && RTD(m_InnerAng) <= maxA){
				str1.Format(_T("%.f"), pData->m_w1*m_OptVal);
				str2.Format(_T("%.f"), pData->m_w2*m_OptVal);
				if(str1 == width1 && str2 == width2)
					return pData->m_len*m_OptVal;
			}
		}
	}	

	return 0;
}

void ChamferDlg::OnCbnSelchangeCbWidth1()
{
	SetWidth2Combo();

	double len = GetChamferLen();
	TCHAR szBuf[_MAX_PATH] = {0};
	_stprintf(szBuf, _T("%.f"), len);

	SetWndData(this, IDC_EDIT_CLEN, szBuf);
}

void ChamferDlg::OnCbnSelchangeCbWidth2()
{
	double len = GetChamferLen();
	TCHAR szBuf[_MAX_PATH] = {0};
	_stprintf(szBuf, _T("%.f"), len);

	SetWndData(this, IDC_EDIT_CLEN, szBuf);
}


void ChamferDlg::OnBnClickedOptUnit()
{

}

void ChamferDlg::OnBnClickedOptUnit1()
{
	
}

void ChamferDlg::OnBnClickedChkLtscale()
{

}

void ChamferDlg::OnOK()
{
	UpdateData(true);

	GetWndData(this, IDC_EDIT_CLEN, m_Cornerlen);
	
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("Chamfer.info");
	_SavePro(_T("CHAMFERCORNER"), _T("B_OPTUNIT"), m_OptUnit, strIni);
	_SavePro(_T("CHAMFERCORNER"), _T("B_LTSCALE"), m_ApLtscale, strIni);

	CDialog::OnOK();
}

void ChamferDlg::initChamferLen()
{
	m_CFList.Append(75, 104, 40, 40, 12);
	m_CFList.Append(75, 104, 40, 35, 10);
	m_CFList.Append(75, 104, 40, 30, 10);
	m_CFList.Append(75, 104, 40, 25, 10);
	m_CFList.Append(75, 104, 40, 20, 10);
	m_CFList.Append(75, 104, 40, 15, 8);
	m_CFList.Append(75, 104, 40, 12, 6);

	m_CFList.Append(75, 104, 35, 35, 10);
	m_CFList.Append(75, 104, 35, 30, 10);
	m_CFList.Append(75, 104, 35, 25, 10);
	m_CFList.Append(75, 104, 35, 20, 10);
	m_CFList.Append(75, 104, 35, 15, 8);
	m_CFList.Append(75, 104, 35, 12, 6);

	m_CFList.Append(75, 104, 30, 30, 10);
	m_CFList.Append(75, 104, 30, 25, 10);
	m_CFList.Append(75, 104, 30, 20, 10);
	m_CFList.Append(75, 104, 30, 15, 8);
	m_CFList.Append(75, 104, 30, 12, 6);
	m_CFList.Append(75, 104, 30, 10, 5);

	m_CFList.Append(75, 104, 25, 25, 10);
	m_CFList.Append(75, 104, 25, 20, 10);
	m_CFList.Append(75, 104, 25, 15, 8);
	m_CFList.Append(75, 104, 25, 12, 6);
	m_CFList.Append(75, 104, 25, 10, 5);

	m_CFList.Append(75, 104, 20, 20, 10);
	m_CFList.Append(75, 104, 20, 15, 8);
	m_CFList.Append(75, 104, 20, 12, 6);
	m_CFList.Append(75, 104, 20, 10, 5);
	m_CFList.Append(75, 104, 20, 8, 5);
	m_CFList.Append(75, 104, 20, 6, 5);

	m_CFList.Append(75, 104, 15, 15, 8);
	m_CFList.Append(75, 104, 15, 12, 6);
	m_CFList.Append(75, 104, 15, 10, 5);
	m_CFList.Append(75, 104, 15, 8, 5);
	m_CFList.Append(75, 104, 15, 6, 5);

	m_CFList.Append(75, 104, 12, 12, 6);
	m_CFList.Append(75, 104, 12, 10, 5);
	m_CFList.Append(75, 104, 12, 8, 5);
	m_CFList.Append(75, 104, 12, 6, 5);

	m_CFList.Append(75, 104, 10, 10, 5);
	m_CFList.Append(75, 104, 10, 8, 5);
	m_CFList.Append(75, 104, 10, 6, 5);
	m_CFList.Append(75, 104, 10, 4, 3);

	m_CFList.Append(75, 104, 8, 8, 5);
	m_CFList.Append(75, 104, 8, 6, 5);
	m_CFList.Append(75, 104, 8, 4, 3);

	m_CFList.Append(75, 104, 6, 6, 5);
	m_CFList.Append(75, 104, 6, 4, 3);

	m_CFList.Append(75, 104, 4, 4, 3);
	
	/////////////////////////////////////////////////

	m_CFList.Append(1, 74, 40, 40, 15);
	m_CFList.Append(1, 74, 40, 35, 12);
	m_CFList.Append(1, 74, 40, 30, 12);
	m_CFList.Append(1, 74, 40, 25, 12);
	m_CFList.Append(1, 74, 40, 20, 12);
	m_CFList.Append(1, 74, 40, 15, 10);
	m_CFList.Append(1, 74, 40, 12, 8);
	m_CFList.Append(1, 74, 40, 10, 6);

	m_CFList.Append(1, 74, 35, 35, 12);
	m_CFList.Append(1, 74, 35, 30, 12);
	m_CFList.Append(1, 74, 35, 25, 12);
	m_CFList.Append(1, 74, 35, 20, 12);
	m_CFList.Append(1, 74, 35, 15, 10);
	m_CFList.Append(1, 74, 35, 12, 8);
	m_CFList.Append(1, 74, 35, 10, 6);

	m_CFList.Append(1, 74, 30, 30, 12);
	m_CFList.Append(1, 74, 30, 25, 12);
	m_CFList.Append(1, 74, 30, 20, 12);
	m_CFList.Append(1, 74, 30, 15, 10);
	m_CFList.Append(1, 74, 30, 12, 8);
	m_CFList.Append(1, 74, 30, 10, 6);

	m_CFList.Append(1, 74, 25, 25, 12);
	m_CFList.Append(1, 74, 25, 20, 12);
	m_CFList.Append(1, 74, 25, 15, 10);
	m_CFList.Append(1, 74, 25, 12, 8);
	m_CFList.Append(1, 74, 25, 10, 6);

	m_CFList.Append(1, 74, 20, 20, 12);
	m_CFList.Append(1, 74, 20, 15, 10);
	m_CFList.Append(1, 74, 20, 12, 8);
	m_CFList.Append(1, 74, 20, 10, 6);
	m_CFList.Append(1, 74, 20, 8, 6);
	m_CFList.Append(1, 74, 20, 6, 6);

	m_CFList.Append(1, 74, 15, 15, 10);
	m_CFList.Append(1, 74, 15, 12, 8);
	m_CFList.Append(1, 74, 15, 10, 6);
	m_CFList.Append(1, 74, 15, 8, 6);
	m_CFList.Append(1, 74, 15, 6, 6);

	m_CFList.Append(1, 74, 12, 12, 8);
	m_CFList.Append(1, 74, 12, 10, 6);
	m_CFList.Append(1, 74, 12, 8, 6);
	m_CFList.Append(1, 74, 12, 6, 6);
	m_CFList.Append(1, 74, 12, 4, 4);

	m_CFList.Append(1, 74, 10, 10, 6);
	m_CFList.Append(1, 74, 10, 8, 6);
	m_CFList.Append(1, 74, 10, 6, 6);
	m_CFList.Append(1, 74, 10, 4, 4);

	m_CFList.Append(1, 74, 8, 8, 6);
	m_CFList.Append(1, 74, 8, 6, 6);
	m_CFList.Append(1, 74, 8, 4, 4);

	m_CFList.Append(1, 74, 6, 6, 6);
	m_CFList.Append(1, 74, 6, 4, 4);

	m_CFList.Append(1, 74, 4, 4, 4);

	/////////////////////////////////////

	m_CFList.Append(105, 179, 40, 40, 8);
	m_CFList.Append(105, 179, 40, 35, 8);
	m_CFList.Append(105, 179, 40, 30, 8);
	m_CFList.Append(105, 179, 40, 25, 8);
	m_CFList.Append(105, 179, 40, 20, 8);
	m_CFList.Append(105, 179, 40, 15, 6);
	m_CFList.Append(105, 179, 40, 12, 5);

	m_CFList.Append(105, 179, 35, 35, 8);
	m_CFList.Append(105, 179, 35, 30, 8);
	m_CFList.Append(105, 179, 35, 25, 8);
	m_CFList.Append(105, 179, 35, 20, 8);
	m_CFList.Append(105, 179, 35, 15, 6);
	m_CFList.Append(105, 179, 35, 12, 5);

	m_CFList.Append(105, 179, 30, 30, 8);
	m_CFList.Append(105, 179, 30, 25, 8);
	m_CFList.Append(105, 179, 30, 20, 8);
	m_CFList.Append(105, 179, 30, 15, 6);
	m_CFList.Append(105, 179, 30, 12, 5);
	m_CFList.Append(105, 179, 30, 10, 4);

	m_CFList.Append(105, 179, 25, 25, 8);
	m_CFList.Append(105, 179, 25, 20, 8);
	m_CFList.Append(105, 179, 25, 15, 6);
	m_CFList.Append(105, 179, 25, 12, 5);
	m_CFList.Append(105, 179, 25, 10, 4);

	m_CFList.Append(105, 179, 20, 20, 8);
	m_CFList.Append(105, 179, 20, 15, 6);
	m_CFList.Append(105, 179, 20, 12, 5);
	m_CFList.Append(105, 179, 20, 10, 4);
	m_CFList.Append(105, 179, 20, 8, 4);
	m_CFList.Append(105, 179, 20, 6, 4);

	m_CFList.Append(105, 179, 15, 15, 6);
	m_CFList.Append(105, 179, 15, 12, 5);
	m_CFList.Append(105, 179, 15, 10, 4);
	m_CFList.Append(105, 179, 15, 8, 4);
	m_CFList.Append(105, 179, 15, 6, 4);
	
	m_CFList.Append(105, 179, 12, 12, 5);
	m_CFList.Append(105, 179, 12, 10, 4);
	m_CFList.Append(105, 179, 12, 8, 4);
	m_CFList.Append(105, 179, 12, 6, 4);
	m_CFList.Append(105, 179, 12, 4, 2);

	m_CFList.Append(105, 179, 10, 10, 4);
	m_CFList.Append(105, 179, 10, 8, 4);
	m_CFList.Append(105, 179, 10, 6, 4);
	m_CFList.Append(105, 179, 10, 4, 2);

	m_CFList.Append(105, 179, 8, 8, 4);
	m_CFList.Append(105, 179, 8, 6, 4);
	m_CFList.Append(105, 179, 8, 4, 2);

	m_CFList.Append(105, 179, 6, 6, 4);
	m_CFList.Append(105, 179, 6, 4, 2);

	m_CFList.Append(105, 179, 4, 4, 2);
}

