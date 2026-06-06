// AreaScheduleKindRoomDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "AreaScheduleKindRoomDlg.h"

// AreaScheduleKindRoomDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(AreaScheduleKindRoomDlg, CDialog)

AreaScheduleKindRoomDlg::AreaScheduleKindRoomDlg(UpdData* pData, CWnd* pParent /*=NULL*/)
	: CDialog(AreaScheduleKindRoomDlg::IDD, pParent)
{
	m_pData = pData;
}

AreaScheduleKindRoomDlg::~AreaScheduleKindRoomDlg()
{
}

void AreaScheduleKindRoomDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_AC_LIST, m_AcList);
	DDX_Control(pDX, IDC_CB_SN_NAME, m_RoomNameCombo);
	DDX_Text(pDX, IDC_EDIT_AC_NAME, m_AS_Name);
	DDX_Text(pDX, IDC_EDIT_AC_AREA1, m_AS_Area1);
	DDX_Text(pDX, IDC_EDIT_AC_AREA2, m_AS_Area2);
	DDX_Text(pDX, IDC_EDIT_SN_NAME, m_SN_Name);
	DDX_Control(pDX, IDC_CB_TTYPE, m_TextStyleCombo);
	DDX_Text(pDX, IDC_EDIT_TSIZE, m_TSize);
	DDX_Text(pDX, IDC_EDIT_TPCS, m_TPCS);
	DDX_Text(pDX, IDC_EDIT_SSIZE_W, m_SSizeW);
	DDX_Text(pDX, IDC_EDIT_SSIZE_H, m_SSizeH);
	DDX_Control(pDX, IDC_CB_TLAYER, m_TLayerCombo);
	DDX_Control(pDX, IDC_CB_SLAYER, m_SLayerCombo);
	DDX_Radio(pDX, IDC_RAD_TYPE1, m_Type);
}


BEGIN_MESSAGE_MAP(AreaScheduleKindRoomDlg, CDialog)
	ON_NOTIFY(NM_CLICK, IDC_AC_LIST, OnNMClickAcList)
	ON_BN_CLICKED(IDC_BTN_AC_ADD, OnBnClickedBtnAcAdd)
	ON_BN_CLICKED(IDC_BTN_AC_MOD, OnBnClickedBtnAcMod)
	ON_BN_CLICKED(IDC_BTN_AC_DEL, OnBnClickedBtnAcDel)
	ON_BN_CLICKED(IDC_BTN_AC_GET, OnBnClickedBtnAcGet)
	ON_CBN_SELCHANGE(IDC_CB_SN_NAME, OnCbnSelchangeCbSnName)
	ON_BN_CLICKED(IDC_BTN_SN_ADD, OnBnClickedBtnSnAdd)
	ON_BN_CLICKED(IDC_BTN_SN_MOD, OnBnClickedBtnSnMod)
	ON_BN_CLICKED(IDC_BTN_SN_DEL, OnBnClickedBtnSnDel)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TSIZE, OnDeltaposSpinTsize)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SSIZE_W, OnDeltaposSpinSsizeW)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SSIZE_H, OnDeltaposSpinSsizeH)
	ON_BN_CLICKED(IDC_RAD_TYPE1, OnBnClickedRadType1)
	ON_BN_CLICKED(IDC_RAD_TYPE2, OnBnClickedRadType2)
	ON_BN_CLICKED(IDOK, &AreaScheduleKindRoomDlg::OnBnClickedOk)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TPCS, &AreaScheduleKindRoomDlg::OnDeltaposSpinTpcs)
END_MESSAGE_MAP()


// AreaScheduleKindRoomDlg 메시지 처리기입니다.

BOOL AreaScheduleKindRoomDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InitAreaList();
	LoadAreaList();
	LoadRoomNameList();
	InitTextStyle();
	InitLayer();

	SetData();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void AreaScheduleKindRoomDlg::InitAreaList()
{
	m_AcList.InsertColumn(0, _T("실명"), LVCFMT_LEFT, 75);
	m_AcList.InsertColumn(1, _T("면적(㎡)"), LVCFMT_LEFT, 70);
	m_AcList.InsertColumn(2, _T("면적(평)"), LVCFMT_LEFT, 70);

	m_AcList.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	
}

void AreaScheduleKindRoomDlg::LoadAreaList()
{
	FILE *fp;
	CString sPath = acpxDataLocation(8) + _T("\\unit_tmp.dat");
	
    if ((fp = _tfopen(sPath, _T("r"))) == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 'UNIT_TMP.DAT' 파일을 열 수  없습니다."));
		return;
    }

	CString str;
	char sbuffer[1024] = {0};
	while(TRUE){
		fgets(sbuffer, 1024, fp);
		if(feof(fp)) break;

		*(sbuffer+strlen(sbuffer)-1) = '\0';

#ifdef _UNICODE
		str = CA2T(sbuffer);
#else
		str = sbuffer;
#endif	
	
		RgStringArray strList;
		rg_strsplit(str, strList, _T('\t'), false);
		if(strList.Length() != 3) continue;
		
		int row = m_AcList.InsertItem(m_AcList.GetItemCount(), strList[0]);
		m_AcList.SetItemText(row, 1, strList[1]);
		m_AcList.SetItemText(row, 2, strList[2]);
	}

    fclose(fp);
}

void AreaScheduleKindRoomDlg::SaveAreaList()
{
	FILE *fp;
	CString sPath = acpxDataLocation(8) + _T("\\unit_tmp.dat");
	
    if ((fp = _tfopen(sPath, _T("w"))) == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 'UNIT_TMP.DAT' 파일을 열 수  없습니다."));
		return;
    }

	int CNT = m_AcList.GetItemCount();
	for(int in=0; in<CNT; in++)
	{
		CString s1, s2, s3;
		s1 = m_AcList.GetItemText(in, 0);
		s2 = m_AcList.GetItemText(in, 1);
		s3 = m_AcList.GetItemText(in, 2);

		char sName[255] = {0}, sArea1[255] = {0}, sArea2[255] = {0};
		strcpy(sName, CT2A((LPCTSTR)s1.GetBuffer(s1.GetLength()-1)));
		strcpy(sArea1, CT2A((LPCTSTR)s2.GetBuffer(s2.GetLength()-1)));
		strcpy(sArea2, CT2A((LPCTSTR)s3.GetBuffer(s3.GetLength()-1)));
		fprintf(fp, "%s\t%s\t%s\n", sName, sArea1, sArea2);
	}
	
	fclose(fp);
}

void AreaScheduleKindRoomDlg::LoadRoomNameList()
{
	FILE *fp;
	CString sPath = acpxDataLocation(8) + _T("\\unit.dat");
	
    if ((fp = _tfopen(sPath, _T("r"))) == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 'UNIT_TMP.DAT' 파일을 열 수  없습니다."));
		return;
    }

	CString str;
	char sbuffer[1024] = {0};
	while(TRUE){
		fgets(sbuffer, 1024, fp);
		if(feof(fp)) break;

		*(sbuffer+strlen(sbuffer)-1) = '\0';

#ifdef _UNICODE
		str = CA2T(sbuffer);
#else
		str = sbuffer;
#endif	

		if(!str.IsEmpty()){
			int index = m_RoomNameCombo.FindStringExact(0, str);
			if (index==-1){
				m_RoomNameCombo.AddString(str);
			}
		}
		
	}

	m_RoomNameCombo.SetCurSel(m_RoomNameCombo.GetCount()-1);

    fclose(fp);
}

void AreaScheduleKindRoomDlg::SaveRoomNameList()
{
	FILE *fp;
	CString sPath = acpxDataLocation(8) + _T("\\unit.dat");
	
    if ((fp = _tfopen(sPath, _T("w"))) == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수  없습니다."));
		return;
    }


	int CNT = m_RoomNameCombo.GetCount();
	for(int in=0; in<CNT; in++)
	{
		CString s1;
		m_RoomNameCombo.GetLBText(in, s1);

		char sName[255] = {0};
		strcpy(sName, CT2A((LPCTSTR)s1.GetBuffer(s1.GetLength()-1)));
		fprintf(fp, "%s\n", sName);
	}
	
	fclose(fp);
}

void AreaScheduleKindRoomDlg::InitTextStyle()
{
	AcDbDatabase* pDb = acdbCurDwg();

	AcDbSymbolTable* textTbl;
	if (pDb->getTextStyleTable(textTbl, AcDb::kForRead)==Acad::eOk){
		
		AcDbSymbolTableIterator *pIterator;
		textTbl->newIterator(pIterator);

		for( ; !pIterator->done(); pIterator->step())
		{
			AcDbSymbolTableRecord *pTableRecord;
			pIterator->getRecord(pTableRecord, AcDb::kForRead);

			TCHAR* sName;
			pTableRecord->getName(sName);
			
			m_TextStyleCombo.AddString(sName);

			pTableRecord->close();
		}

		delete pIterator; 
		textTbl->close();
	}

	m_TextStyleCombo.SetCurSel(m_TextStyleCombo.GetCount()-1);
}

void AreaScheduleKindRoomDlg::InitLayer()
{
	AcDbDatabase* pDb = acdbCurDwg();

	AcDbSymbolTable* layerTbl;
	if (pDb->getLayerTable(layerTbl, AcDb::kForRead)==Acad::eOk){
		
		AcDbSymbolTableIterator *pIterator;
		layerTbl->newIterator(pIterator);

		for( ; !pIterator->done(); pIterator->step())
		{
			AcDbSymbolTableRecord *pTableRecord;
			pIterator->getRecord(pTableRecord, AcDb::kForRead);

			TCHAR* sName;
			pTableRecord->getName(sName);
			
			m_TLayerCombo.AddString(sName);
			m_SLayerCombo.AddString(sName);

			pTableRecord->close();
		}

		delete pIterator; 
		layerTbl->close();
	}

	m_TLayerCombo.SetCurSel(m_TLayerCombo.GetCount()-1);
	m_SLayerCombo.SetCurSel(m_SLayerCombo.GetCount()-1);
}

void AreaScheduleKindRoomDlg::SetData()
{
	int index;
	
	m_TPCS = rg_itoa(m_pData->m_TPCS);
	m_Type = m_pData->m_Type;

	int CNT = m_AcList.GetItemCount();
	for(int in=0; in<CNT; in++){
		CString sName = m_AcList.GetItemText(in,0);
		if(sName == m_pData->m_AS_Name){
			m_AcList.SetItemState(in, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);		
			break;
		}
	}
	m_AS_Name = m_pData->m_AS_Name;

	m_AS_Area1 = rg_strFtos(m_pData->m_AS_Area1, rg_atoi(m_TPCS));
	m_AS_Area2 = rg_strFtos(m_pData->m_AS_Area2, rg_atoi(m_TPCS));

	index = m_RoomNameCombo.FindStringExact(0, m_pData->m_SN_Name);
	if (index!=-1) m_RoomNameCombo.SetCurSel(index);
	m_SN_Name = m_pData->m_SN_Name;

	m_TSize.Format(_T("%.2f"), m_pData->m_TSize);
	index = m_TextStyleCombo.FindStringExact(0, m_pData->m_TStyle);
	if (index!=-1) m_TextStyleCombo.SetCurSel(index);
	index = m_TLayerCombo.FindStringExact(0, m_pData->m_TLayer);
	if (index!=-1) m_TLayerCombo.SetCurSel(index);
	m_TPCS.Format(_T("%d"), m_pData->m_TPCS);

	m_SSizeW.Format(_T("%.2f"), m_pData->m_SSizeW);
	m_SSizeH.Format(_T("%.2f"), m_pData->m_SSizeH);
	index = m_SLayerCombo.FindStringExact(0, m_pData->m_SLayer);
	if (index!=-1) m_SLayerCombo.SetCurSel(index);

	TypeChange(m_Type);

	UpdateData(false);
}

BOOL AreaScheduleKindRoomDlg::GetData(BOOL bMsg)
{
	UpdateData(true);

	int index;
	
	if(!rg_isDigit(m_TPCS)){
		AfxMessageBox(_T("소수점 자리수는 반드시 숫자여야 합니다."));
		return false;
	}
	m_pData->m_TPCS = _tstoi(m_TPCS);
	
	m_pData->m_Type = m_Type;
	
	m_pData->m_AS_Name = m_AS_Name;
	m_pData->m_AS_Area1 = _tstof(m_AS_Area1);
	m_pData->m_AS_Area2 = _tstof(m_AS_Area2);

	index = m_RoomNameCombo.GetCurSel();
	if(index != -1) m_RoomNameCombo.GetLBText(index, m_pData->m_SN_Name);

	if(bMsg && !rg_isDigit(m_TSize)){
		AfxMessageBox(_T("문자 속성의 크기는 반드시 숫자여야 합니다."));
		return false;
	}
	m_pData->m_TSize = _tstof(m_TSize);
	index = m_TextStyleCombo.GetCurSel();
	if(index != -1) m_TextStyleCombo.GetLBText(index, m_pData->m_TStyle);
	index = m_TLayerCombo.GetCurSel();
	if(index != -1) m_TLayerCombo.GetLBText(index, m_pData->m_TLayer);
	
	if(bMsg && !rg_isDigit(m_SSizeW)){
		AfxMessageBox(_T("셀 속성의 가로 크기는 반드시 숫자여야 합니다."));
		return false;
	}
	m_pData->m_SSizeW = _tstof(m_SSizeW);
	if(bMsg && !rg_isDigit(m_SSizeH)){
		AfxMessageBox(_T("셀 속성의 세로 크기는 반드시 숫자여야 합니다."));
		return false;
	}
	m_pData->m_SSizeH = _tstof(m_SSizeH);
	index = m_SLayerCombo.GetCurSel();
	if(index != -1) m_SLayerCombo.GetLBText(index, m_pData->m_SLayer);

	return true;
}

void AreaScheduleKindRoomDlg::TypeChange(BOOL bType)
{
	m_TypeImg.DeleteObject();
	
	if(bType==FALSE){
		GetDlgItem(IDC_LINE_AS)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_LINE_SN)->ShowWindow(SW_HIDE);
		m_TypeImg.LoadBitmap(IDB_AREA_SCHEDULE);
	}else{
		GetDlgItem(IDC_LINE_AS)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_LINE_SN)->ShowWindow(SW_SHOW);
		m_TypeImg.LoadBitmap(IDB_ROOM_NAME);
	}
	
	((CStatic*)GetDlgItem(IDC_ST_BMP))->SetBitmap(m_TypeImg);

	GetDlgItem(IDC_AC_LIST)->EnableWindow(bType==FALSE);
	GetDlgItem(IDC_BTN_AC_ADD)->EnableWindow(bType==FALSE);
	GetDlgItem(IDC_BTN_AC_MOD)->EnableWindow(bType==FALSE);
	GetDlgItem(IDC_BTN_AC_DEL)->EnableWindow(bType==FALSE);
	GetDlgItem(IDC_EDIT_AC_NAME)->EnableWindow(bType==FALSE);
	GetDlgItem(IDC_EDIT_AC_AREA1)->EnableWindow(bType==FALSE);
	GetDlgItem(IDC_EDIT_AC_AREA2)->EnableWindow(bType==FALSE);
	GetDlgItem(IDC_BTN_AC_GET)->EnableWindow(bType==FALSE);
	
	GetDlgItem(IDC_CB_SN_NAME)->EnableWindow(bType==TRUE);
	GetDlgItem(IDC_BTN_SN_ADD)->EnableWindow(bType==TRUE);
	GetDlgItem(IDC_BTN_SN_MOD)->EnableWindow(bType==TRUE);
	GetDlgItem(IDC_BTN_SN_DEL)->EnableWindow(bType==TRUE);
	GetDlgItem(IDC_EDIT_SN_NAME)->EnableWindow(bType==TRUE);

}

void AreaScheduleKindRoomDlg::OnBnClickedRadType1()
{
	UpdateData(true);

	TypeChange(m_Type);

	UpdateData(false);
}

void AreaScheduleKindRoomDlg::OnBnClickedRadType2()
{
	UpdateData(true);

	TypeChange(m_Type);

	UpdateData(false);
}


void AreaScheduleKindRoomDlg::OnNMClickAcList(NMHDR *pNMHDR, LRESULT *pResult)
{
	DWORD anSel = -1;
    POSITION pos = m_AcList.GetFirstSelectedItemPosition();
    anSel = m_AcList.GetNextSelectedItem(pos);
	
	if(anSel == -1) return;

	m_AS_Name = m_AcList.GetItemText(anSel,0);
	m_AS_Area1 = m_AcList.GetItemText(anSel,1);
	m_AS_Area2 = m_AcList.GetItemText(anSel,2);

	UpdateData(false);

	*pResult = 0;
}

void AreaScheduleKindRoomDlg::OnBnClickedBtnAcAdd()
{
	UpdateData(true);

	int CNT = m_AcList.GetItemCount();
	for(int in=0; in<CNT; in++){
		CString sName = m_AcList.GetItemText(in,0);
		if(sName == m_AS_Name){
			AfxMessageBox(_T("추가하고자 하는 실명이 이미 존재합니다."));
			return;
		}
	}

	if(!rg_isDigit(m_AS_Area1)){
		AfxMessageBox(_T("면적(m2)은 반드시 숫자여야 합니다."));
		return;
	}

	if(!rg_isDigit(m_AS_Area2)){
		AfxMessageBox(_T("면적(평)은 반드시 숫자여야 합니다."));
		return;
	}

	int row = m_AcList.InsertItem(m_AcList.GetItemCount(), m_AS_Name);
	m_AcList.SetItemText(row, 1, m_AS_Area1);
	m_AcList.SetItemText(row, 2, m_AS_Area2);
	
	SaveAreaList();
}

void AreaScheduleKindRoomDlg::OnBnClickedBtnAcMod()
{
	UpdateData(true);

	DWORD anSel = -1;
    POSITION pos = m_AcList.GetFirstSelectedItemPosition();
    anSel = m_AcList.GetNextSelectedItem(pos);
	if(anSel == -1) return;

	if(!rg_isDigit(m_AS_Area1)){
		AfxMessageBox(_T("면적(m2)은 반드시 숫자여야 합니다."));
		return;
	}

	if(!rg_isDigit(m_AS_Area2)){
		AfxMessageBox(_T("면적(평)은 반드시 숫자여야 합니다."));
		return;
	}

	m_AcList.SetItemText(anSel, 0, m_AS_Name);
	m_AcList.SetItemText(anSel, 1, m_AS_Area1);
	m_AcList.SetItemText(anSel, 2, m_AS_Area2);

	SaveAreaList();
}

void AreaScheduleKindRoomDlg::OnBnClickedBtnAcDel()
{
	DWORD anSel = -1;
    POSITION pos = m_AcList.GetFirstSelectedItemPosition();
    anSel = m_AcList.GetNextSelectedItem(pos);
	if(anSel == -1) return;

	m_AcList.DeleteItem(anSel);

	SaveAreaList();
}

void AreaScheduleKindRoomDlg::OnCbnSelchangeCbSnName()
{
	m_RoomNameCombo.GetWindowText(m_SN_Name);
	UpdateData(false);
}

void AreaScheduleKindRoomDlg::OnBnClickedBtnSnAdd()
{
	UpdateData(true);

	int index = m_RoomNameCombo.FindStringExact(0, m_SN_Name);
	if (index==-1){
		m_RoomNameCombo.AddString(m_SN_Name);
		m_RoomNameCombo.SetCurSel(m_RoomNameCombo.GetCount()-1);
		OnCbnSelchangeCbSnName();
		SaveRoomNameList();
		return;
	}

	AfxMessageBox(_T("추가하고자 하는 실명이 이미 존재합니다."));
}

void AreaScheduleKindRoomDlg::OnBnClickedBtnSnMod()
{
	UpdateData(true);

	int nSel = m_RoomNameCombo.GetCurSel();
	m_RoomNameCombo.DeleteString(nSel);
	m_RoomNameCombo.InsertString(nSel, m_SN_Name);

	m_RoomNameCombo.SetCurSel(m_RoomNameCombo.GetCount()-1);
	OnCbnSelchangeCbSnName();

	SaveRoomNameList();
}

void AreaScheduleKindRoomDlg::OnBnClickedBtnSnDel()
{
	int nSel = m_RoomNameCombo.GetCurSel();
	m_RoomNameCombo.DeleteString(nSel);

	m_RoomNameCombo.SetCurSel(m_RoomNameCombo.GetCount()-1);
	OnCbnSelchangeCbSnName();

	SaveRoomNameList();
}

void AreaScheduleKindRoomDlg::OnDeltaposSpinTsize(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	UpdateData(true);

	double dSize = _tstof(m_TSize);
    if(pNMUpDown->iDelta > 0) {
	   dSize -= 0.5;
	  if(dSize <= 0.5 ) dSize = 0.5;
	}else{	  
      dSize += 0.5;
	  if(dSize >= 100.0 ) dSize = 100.0;
    }

	m_TSize.Format(_T("%.2f"), dSize);

	UpdateData(false);

	*pResult = 0;
}

void AreaScheduleKindRoomDlg::OnDeltaposSpinSsizeW(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	UpdateData(true);

	double dSize = _tstof(m_SSizeW);
    if(pNMUpDown->iDelta > 0) {
	   dSize -= 0.5;
	  if(dSize <= 0.5 ) dSize = 0.5;
	}else{	  
      dSize += 0.5;
	  if(dSize >= 100000.0 ) dSize = 100000.0;
    }

	m_SSizeW.Format(_T("%.2f"), dSize);

	UpdateData(false);

	*pResult = 0;
}

void AreaScheduleKindRoomDlg::OnDeltaposSpinSsizeH(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	UpdateData(true);

	double dSize = _tstof(m_SSizeH);
    if(pNMUpDown->iDelta > 0) {
	   dSize -= 0.5;
	  if(dSize <= 0.5 ) dSize = 0.5;
	}else{	  
      dSize += 0.5;
	  if(dSize >= 100000.0 ) dSize = 100000.0;
    }

	m_SSizeH.Format(_T("%.2f"), dSize);

	UpdateData(false);

	*pResult = 0;
}

void AreaScheduleKindRoomDlg::OnDeltaposSpinTpcs(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	UpdateData(true);

	int iValue = rg_atoi(m_TPCS);
    if(pNMUpDown->iDelta > 0) {
	   iValue -= 1;
	  if(iValue <= 0 ) iValue = 0;
	}else{	  
      iValue += 1;
	  if(iValue >= 10 ) iValue = 10;
    }

	m_TPCS = rg_itoa(iValue);

	UpdateData(false);

	*pResult = 0;
}


void AreaScheduleKindRoomDlg::OnBnClickedBtnAcGet()
{
	if(!GetData(false))
		return;

	CDialog::EndDialog(100);
}

void AreaScheduleKindRoomDlg::OnBnClickedOk()
{
	if(!GetData(true))
		return;

	OnOK();
}