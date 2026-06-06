// PlotSettingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "PlotSettingDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



int MessageLoop(HANDLE* lphObjects, int cObjects)
{
	while (TRUE) 
	{
		DWORD result;
		MSG msg;
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) 
		{
			if (msg.message == WM_QUIT) return 1;
			DispatchMessage(&msg);
		}
		result = MsgWaitForMultipleObjects(cObjects, lphObjects, FALSE, INFINITE, QS_ALLINPUT);
		if (result == (WAIT_OBJECT_0 + cObjects))
			continue;
		else
			break;
	}
	return 1;
}

BOOL ExecuteApp(LPCTSTR pszAppPath)
{
	STARTUPINFO stInfo;
	PROCESS_INFORMATION prInfo;
	//memset(&stInfo, 0, sizeof(STARTUPINFO));
	::ZeroMemory(&stInfo, sizeof(STARTUPINFO));
	stInfo.cb = sizeof(STARTUPINFO);
	stInfo.dwFlags=STARTF_USESHOWWINDOW;
	stInfo.wShowWindow=SW_SHOWNORMAL;

	// CreateProcess...
	CString strPath = pszAppPath;
	BOOL bResult = ::CreateProcess(NULL, strPath.GetBuffer(1024), NULL, NULL, FALSE,	
		NORMAL_PRIORITY_CLASS, NULL, NULL, &stInfo, &prInfo);
	strPath.ReleaseBuffer();

	if (bResult)	 // 실행한 후 해당 process가 종료될 때까지 기다린다.
	{
		::CloseHandle (prInfo.hThread);
		MessageLoop(&prInfo.hProcess, 1);
//		::WaitForSingleObject (prInfo.hProcess, INFINITE);
		::CloseHandle (prInfo.hProcess);
	}
	return bResult;
}



/////////////////////////////////////////////////////////////////////////////
// CPlotSettingDlg dialog


CPlotSettingDlg::CPlotSettingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPlotSettingDlg::IDD, pParent)
	, m_strCopies(_T("1"))
	, m_strOffsetX(_T("0"))
	, m_strOffsetY(_T("0"))
	, m_bCenter(1)
	, m_bSc2Fit(1)
	, m_bLWeight(1)
	, m_strScUnits(_T(""))
	, m_strScMUnits(_T(""))
	, m_strTypeDetail(_T(""))
{
	//{{AFX_DATA_INIT(CPlotSettingDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_hAcadWnd =NULL;
	m_pItemList = NULL;
}

void CPlotSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlotSettingDlg)
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_COMBO_DEVICE, m_comboDevice);
	DDX_Control(pDX, IDC_COMBO_MEDIA, m_comboMedia);
	DDX_Control(pDX, IDC_COMBO_CTB, m_comboCTB);
	DDX_Control(pDX, IDC_COMBO_STB, m_comboSTB);

	DDX_Control(pDX, IDC_COMBO_TYPE, m_comboType);
	DDX_Text(pDX, IDC_EDIT_TYPE, m_strTypeDetail);

	DDX_Text(pDX, IDC_EDIT_COPIES, m_strCopies);
	DDX_Control(pDX, IDC_COMBO_ROTATION, m_comboRotation);

	DDX_Check(pDX, IDC_CHECK_SC2FIT, m_bSc2Fit);
	DDX_Control(pDX, IDC_COMBO_SCALE, m_comboScale);	
	DDX_Text(pDX, IDC_EDIT_SC_UNITS, m_strScUnits);
	DDX_Text(pDX, IDC_EDIT_SC_MUNITS, m_strScMUnits);
	DDX_Check(pDX, IDC_CHECK_LWEIGHT, m_bLWeight);	

	DDX_Check(pDX, IDC_CHECK_PLOT2CEN, m_bCenter);
	DDX_Text(pDX, IDC_EDIT_OFF_X, m_strOffsetX);
	DDX_Text(pDX, IDC_EDIT_OFF_Y, m_strOffsetY);
}

BEGIN_MESSAGE_MAP(CPlotSettingDlg, CDialog)
	//{{AFX_MSG_MAP(CPlotSettingDlg)
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_COMBO_DEVICE, OnCbnSelchangeComboDevice)
	ON_CBN_SELCHANGE(IDC_COMBO_MEDIA, OnCbnSelchangeComboMedia)	
	ON_BN_CLICKED(IDC_BUTTON_CTB, OnBnClickedButtonCtb)
	ON_BN_CLICKED(IDC_BUTTON_STB, OnBnClickedButtonStb)
	ON_BN_CLICKED(IDC_BUTTON_PC3, OnBnClickedButtonPc3)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_CHECK_SC2FIT, OnBnClickedCheckSc2fit)
	ON_BN_CLICKED(IDC_CHECK_PLOT2CEN, OnBnClickedCheckPlot2cen)
	ON_CBN_SELCHANGE(IDC_COMBO_ROTATION, OnCbnSelchangeComboRotation)
	ON_CBN_SELCHANGE(IDC_COMBO_TYPE, OnCbnSelchangeComboType)
	ON_EN_KILLFOCUS(IDC_EDIT_SC_MUNITS, OnEnKillfocusEditScMunits)
	ON_EN_KILLFOCUS(IDC_EDIT_SC_UNITS, OnEnKillfocusEditScUnits)
	ON_CBN_SELCHANGE(IDC_COMBO_SCALE, OnCbnSelchangeComboScale)
	ON_BN_CLICKED(IDC_BUTTON_ADDPC3, OnBnClickedButtonAddpc3)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPlotSettingDlg message handlers


AcDbObjectId CPlotSettingDlg::GetLayoutId(void)
{
	AcDbLayoutManager *pLayoutManager = acdbHostApplicationServices()->layoutManager(); 
	AcDbObjectId btrId = pLayoutManager->getActiveLayoutBTRId();

	AcDbBlockTableRecord *pBTR;
	AcDbObjectId layoutId;
	if (acdbOpenObject(pBTR, btrId, AcDb::kForRead)==Acad::eOk) {
		layoutId = pBTR->getLayoutId();
		pBTR->close();
	}

	return layoutId;
}

bool CPlotSettingDlg::FillDevice(void)
{
	acDocManager->lockDocument(acDocManager->curDocument(), AcAp::kWrite);

	AcArray<const TCHAR*> tArray;  // Unicode 2006.05	

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();

//-- by iknow... 2007.2.6 --// 리스트 갱신...
	AcDbPlotSettings *pPlotSet = NULL;	
	if (acdbOpenObject(pPlotSet, GetLayoutId(), AcDb::kForWrite)==Acad::eOk) {
		pPSV->refreshLists(pPlotSet);
		pPlotSet->close();
	}
//
	pPSV->plotDeviceList(tArray);

	m_comboDevice.ResetContent();
	for(int i=1;i<tArray.length();i++)	// 1부터 시작...2000 에서 쓰레기값 들어가는 현상. + none 추가 방지...
	{
		m_comboDevice.AddString(tArray[i]);
	}
	acDocManager->unlockDocument(acDocManager->curDocument());

	return true;
}

bool CPlotSettingDlg::FillMedia(void)
{
	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);	

	AcArray<const TCHAR*> tArray;  // Unicode 2006.05	

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();

	AcDbPlotSettings *pPlotSet = NULL;
	if (acdbOpenObject(pPlotSet, GetLayoutId(), AcDb::kForRead)==Acad::eOk) {
		pPSV->canonicalMediaNameList(pPlotSet,tArray);
		pPlotSet->close();
	}

	m_comboMedia.ResetContent();
	for(int i=0;i<tArray.length();i++)
	{
		const TCHAR* pszLocale = NULL;
//		m_arrMediaName.Add(tArray[i]);
		pPSV->getLocaleMediaName(pPlotSet, i, pszLocale);
		m_comboMedia.AddString(pszLocale);
	}

	acDocManager->unlockDocument(acDocManager->curDocument());

	if (m_comboMedia.SelectString(0, m_strMediaTemp)==-1)
		m_comboMedia.SetCurSel(0);
	pPlotSet->close();

	return true;
}

bool CPlotSettingDlg::FillCtbStb(void)
{
	// 2004 등.. 버전별. PSTYLEPOLICY 값에 따라 ctb, stb 한가지만 읽혀지는 버전이 있어 폴더 검색으로 수정..
	//AcArray<const char*> tArray;
	//m_comboCTB.ResetContent();
	//m_comboSTB.ResetContent();
	//acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kRead);
	//AcDbPlotSettingsValidator* pPSV = NULL;
	//pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();
	//if (pPSV)
	//	pPSV->plotStyleSheetList(tArray);
	//acDocManager->unlockDocument(acDocManager->curDocument());
	//for(int i=0;i<tArray.length();i++)
	//{
	//	if (strstr(tArray[i], ".ctb") || strstr(tArray[i], ".CTB") )
	//		m_comboCTB.AddString(tArray[i]);
	//	else
	//		m_comboSTB.AddString(tArray[i]);
	//}

//-- by iknow... 2007.2.6 --// ADT, 혹은 경로 수정시 찾기 지원...	
	TCHAR szBuf[_MAX_PATH] = {0};
	if (acedGetEnv(_T("PrinterStyleSheetDir"), szBuf)!=RTNORM)
	{
		AfxMessageBox(_T("플롯스타일 경로 찾기 실패!"));
		return false;
	}
	CString strFilePath = szBuf;
	strFilePath += _T("\\*.*");
	//RegKey reg;
	//CString strFilePath;	
	//if (CPX::r15==AcInfoRelease())
	//{
	//	strFilePath = AcInfoLocation() + _T("\\");
	//}
	//else
	//{
	//	reg.Open(acrxProductKey(), HKEY_CURRENT_USER, TRUE);
	//	strFilePath = reg.GetString(_T("RoamableRootFolder"));  // Unicode 2006.05	
	//	reg.Close();
	//}
	//strFilePath += _T("Plot Styles\\*.*");
//

	CFileFind find;
	BOOL bFind = find.FindFile(strFilePath);
	while (bFind)
	{
		bFind = find.FindNextFile();
		CString strFile = find.GetFileName();
		if (0==strFile.Right(4).CompareNoCase(_T(".ctb")))  // Unicode 2006.05	
			m_comboCTB.AddString(strFile);
		else if (0==strFile.Right(4).CompareNoCase(_T(".stb")))  // Unicode 2006.05	
			m_comboSTB.AddString(strFile);
	}

	return true;
}

BOOL CPlotSettingDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.11.1 --// 아이콘 추가.

	for (int i=0;PlotTypeArray[i];i++)
		m_comboType.AddString(PlotTypeArray[i]);

	for (int i=0;PlotRotationArray[i];i++)
		m_comboRotation.AddString(PlotRotationArray[i]);

	for (PlotScaleTag* pTag=PlotScaleArray;pTag->szScale;pTag++)
		m_comboScale.AddString(pTag->szScale);


	FillDevice();
//	FillMedia();		//	FillDevice 에서 호출함..

	FillCtbStb();

	LoadPlotItemData();

	//OnCbnSelchangeComboDevice();
	//OnCbnSelchangeComboMedia();

	OnCbnSelchangeComboScale();

	OnBnClickedCheckPlot2cen();
	OnCbnSelchangeComboType();
	OnBnClickedCheckSc2fit();

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPlotSettingDlg::PreTranslateMessage(MSG* pMsg) 
{	
	return CDialog::PreTranslateMessage(pMsg);
}

void CPlotSettingDlg::OnCbnSelchangeComboDevice()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int nCurSel = m_comboDevice.GetCurSel();
	if (nCurSel==-1)	return;

	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();

	AcDbPlotSettings *pPlotSet = NULL;
	if (acdbOpenObject(pPlotSet, GetLayoutId(), AcDb::kForWrite)==Acad::eOk)
	{
		CString device;
//-- by iknow... 2006.10.23 --//
		m_comboDevice.GetLBText(nCurSel, device);
		//m_comboDevice.GetLBText(m_comboDevice.GetCurSel(), device);
//
		pPSV->setPlotCfgName(pPlotSet, device);
		// Update the media for this device...
		pPSV->refreshLists(pPlotSet);
		pPlotSet->close();
	}

	acDocManager->unlockDocument(acDocManager->curDocument());
	FillMedia();	// Media refresh...
}

void CPlotSettingDlg::OnCbnSelchangeComboMedia()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_comboMedia.GetLBText(m_comboMedia.GetCurSel(), m_strMediaTemp);
}

void CPlotSettingDlg::OnBnClickedButtonPc3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// 최상위 버전의 pc3exe 실행..

	CString strFile;
	int nSel = m_comboDevice.GetCurSel();
	if (nSel<0)		return;
	m_comboDevice.GetLBText(nSel, strFile);
	if (strFile.Right(4).CompareNoCase(_T(".pc3"))!=0)	return;  // Unicode 2006.05	

	CStringArray arrApp;
	AcSupportProductList(arrApp);
	if (arrApp.GetSize()<1)		return;

//-- by iknow... 2007.2.6 --// ADT, 혹은 경로 수정시 찾기 지원...	
	TCHAR szBuf[_MAX_PATH] = {0};
	if (acedGetEnv(_T("PrinterConfigDir"), szBuf)!=RTNORM)
	{
		AfxMessageBox(_T("플롯장치 경로 찾기 실패!"));
		return;
	}
	CString strFilePath = szBuf;
	strFilePath += _T("\\") + strFile;
	//RegKey reg;
	//CString strFilePath;
	//if (CPX::r15==AcInfoRelease())
	//{
	//	strFilePath = AcInfoLocation() + _T("\\");
	//}
	//else
	//{
	//	reg.Open(acrxProductKey(), HKEY_CURRENT_USER, TRUE);
	//	strFilePath = reg.GetString(_T("RoamableRootFolder"));  // Unicode 2006.05	
	//	reg.Close();
	//}
	//strFilePath += _T("Plotters\\");
	//strFilePath += strFile;
//	
	//-- by iknow... 2005.9.14 --//
	CpAcInfo ac(arrApp[0]);
	::ShellExecute(NULL, NULL, _T("pc3exe.exe"), strFilePath, ac.Location(), SW_SHOWNORMAL);  // Unicode 2006.05	
	//CString strCmd;
	//CpAcInfo ac(arrApp[0]);
	//strCmd.Format(_T("\"%s\\pc3exe.exe\" \"%s\""), ac.Location(), strFilePath);
	//ExecuteApp(strCmd);
}

void CPlotSettingDlg::OnBnClickedButtonCtb()
{
	//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strFile;
	int nSel = m_comboCTB.GetCurSel();
	if (nSel<0)		return;
	m_comboCTB.GetLBText(nSel, strFile);

	CStringArray arrApp;
	AcSupportProductList(arrApp);
	if (arrApp.GetSize()<1)		return;

//-- by iknow... 2007.2.6 --// ADT, 혹은 경로 수정시 찾기 지원...	
	TCHAR szBuf[_MAX_PATH] = {0};
	if (acedGetEnv(_T("PrinterStyleSheetDir"), szBuf)!=RTNORM)
	{
		AfxMessageBox(_T("플롯장치 경로 찾기 실패!"));
		return;
	}
	CString strFilePath = szBuf;
	strFilePath += _T("\\") + strFile;
	//RegKey reg;
	//CString strFilePath;
	//if (CPX::r15==AcInfoRelease())
	//{
	//	strFilePath = AcInfoLocation() + _T("\\");
	//}
	//else
	//{
	//	reg.Open(acrxProductKey(), HKEY_CURRENT_USER, TRUE);
	//	strFilePath = reg.GetString(_T("RoamableRootFolder"));  // Unicode 2006.05	
	//	reg.Close();
	//}
	//strFilePath += _T("Plot Styles\\");
	//strFilePath += strFile;
//

	//-- by iknow... 2005.9.14 --//
	CpAcInfo ac(arrApp[0]);
	::ShellExecute(NULL, NULL, _T("styexe.exe"), strFilePath, ac.Location(), SW_SHOWNORMAL);  // Unicode 2006.05	
	//CString strCmd;
	//CpAcInfo ac(arrApp[0]);
	//strCmd.Format(_T("\"%s\\styexe.exe\" \"%s\""), ac.Location(), strFilePath);
	//ExecuteApp(strCmd);
}

void CPlotSettingDlg::OnBnClickedButtonStb()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strFile;
	int nSel = m_comboSTB.GetCurSel();
	if (nSel<0)		return;
	m_comboSTB.GetLBText(nSel, strFile);

	CStringArray arrApp;
	AcSupportProductList(arrApp);
	if (arrApp.GetSize()<1)		return;

//-- by iknow... 2007.2.6 --// ADT, 혹은 경로 수정시 찾기 지원...	
	TCHAR szBuf[_MAX_PATH] = {0};
	if (acedGetEnv(_T("PrinterStyleSheetDir"), szBuf)!=RTNORM)
	{
		AfxMessageBox(_T("플롯장치 경로 찾기 실패!"));
		return;
	}
	CString strFilePath = szBuf;
	strFilePath += _T("\\") + strFile;
	//RegKey reg;
	//CString strFilePath;
	//if (CPX::r15==AcInfoRelease())
	//{
	//	strFilePath = AcInfoLocation() + _T("\\");
	//}
	//else
	//{
	//	reg.Open(acrxProductKey(), HKEY_CURRENT_USER, TRUE);
	//	strFilePath = reg.GetString(_T("RoamableRootFolder"));  // Unicode 2006.05	
	//	reg.Close();
	//}
	//strFilePath += _T("Plot Styles\\");
	//strFilePath += strFile;
//

	//-- by iknow... 2005.9.14 --//
	CpAcInfo ac(arrApp[0]);
	::ShellExecute(NULL, NULL, _T("styexe.exe"), strFilePath, ac.Location(), SW_SHOWNORMAL);  // Unicode 2006.05	
	//CString strCmd;
	//CpAcInfo ac(arrApp[0]);
	//strCmd.Format(_T("\"%s\\styexe.exe\" \"%s\""), ac.Location(), strFilePath);
	//ExecuteApp(strCmd);
}

void CPlotSettingDlg::SetPlotItemList(CPlotItemList* pItemList)
{
	m_pItemList = pItemList;
}

void CPlotSettingDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SavePlotItemData();

	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;  // Unicode 2006.05	

	CString strDevice;
	m_comboDevice.GetLBText(m_comboDevice.GetCurSel(), strDevice);
	_SavePro(_T("PLOTITEM"), _T("Device"), strDevice, strIni);  // Unicode 2006.05	

	CString strMedia;
	m_comboMedia.GetLBText(m_comboMedia.GetCurSel(), strMedia);
	_SavePro(_T("PLOTITEM"), _T("Media"), strMedia, strIni);  // Unicode 2006.05	

	CString strCTB, strSTB;
	m_comboCTB.GetLBText(m_comboCTB.GetCurSel(), strCTB);
	m_comboSTB.GetLBText(m_comboSTB.GetCurSel(), strSTB);
	_SavePro(_T("PLOTITEM"), _T("CTBSTB"), strCTB + _T(":") + strSTB, strIni);  // Unicode 2006.05	

	CString strRotation;
	m_comboRotation.GetLBText(m_comboRotation.GetCurSel(), strRotation);
	_SavePro(_T("PLOTITEM"), _T("Rotation"), strRotation, strIni);  // Unicode 2006.05	

	_SavePro(_T("PLOTITEM"), _T("ScaleToFit"), BooleanArray[m_bSc2Fit], strIni);  // Unicode 2006.05	

	if (m_bSc2Fit)
		_SavePro(_T("PLOTITEM"), _T("Scale"), _T(""), strIni);  // Unicode 2006.05	
	else
	{
		CString strScale;
		int nScale = m_comboScale.GetCurSel();
		if (nScale==0)
		{
			strScale.Format(_T("%f:%f"), m_strScUnits, m_strScMUnits);  // Unicode 2006.05	
			_SavePro(_T("PLOTITEM"), _T("Scale"), strScale, strIni);  // Unicode 2006.05	
		}
		else
		{
			m_comboScale.GetLBText(nScale, strScale);
			_SavePro(_T("PLOTITEM"), _T("Scale"), strScale, strIni);  // Unicode 2006.05	
		}
	}		
	_SavePro(_T("PLOTITEM"), _T("LineWeight"), BooleanArray[m_bLWeight], strIni);  // Unicode 2006.05	

	CString strType;
	m_comboType.GetLBText(m_comboType.GetCurSel(), strType);
	_SavePro(_T("PLOTITEM"), _T("TypeAll"), strType + _T(":") + m_strTypeDetail, strIni);  // Unicode 2006.05	

	_SavePro(_T("PLOTITEM"), _T("Center"), BooleanArray[m_bCenter], strIni);  // Unicode 2006.05	
	_SavePro(_T("PLOTITEM"), _T("OffsetX"), m_strOffsetX, strIni);  // Unicode 2006.05	
	_SavePro(_T("PLOTITEM"), _T("OffsetY"), m_strOffsetY, strIni);  // Unicode 2006.05	

	_SavePro(_T("PLOTITEM"), _T("Copies"), m_strCopies, strIni);  // Unicode 2006.05		

	OnOK();
}


void CPlotSettingDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	m_pItemList = NULL;
}

// 항목별 모두 동일하면. 선택..... 다양하면.. 다양함 추가후. 선택..
void CPlotSettingDlg::LoadPlotItemData()	// m_pItemList 로 부터 읽어 오기..
{
	if (m_pItemList==NULL)	return OnOK();

	BOOL bSameDevice = TRUE;
	BOOL bSameMedia = TRUE;
	BOOL bSameCTB = TRUE;
	BOOL bSameSTB = TRUE;
	BOOL bSameType = TRUE;
	BOOL bSameScaleToFit = TRUE;
	BOOL bSameScale = TRUE;
	BOOL bSameLWeight = TRUE;
	BOOL bSamePlot2Cen = TRUE;
	BOOL bSameOffX = TRUE;
	BOOL bSameOffY = TRUE;
	BOOL bSameRotaion= TRUE;
	BOOL bSameCopies= TRUE;
	
	CPlotItemListIter Iter;
	for(Iter = m_pItemList->begin();Iter!=m_pItemList->end();Iter++)
	{
		PLOTITEM* pItem = *Iter;
		if (bSameDevice)
		{
			if (m_pItemList->at(0)->strDevice!=pItem->strDevice)
			{
				bSameDevice = FALSE;
				bSameMedia = FALSE;
			}
		}
		if (bSameMedia)
		{
			if (m_pItemList->at(0)->strMediaName!=pItem->strMediaName)
				bSameMedia = FALSE;
		}
		if (bSameCTB)
		{
			if (GetStrCTB(*m_pItemList->at(0))!=GetStrCTB(*pItem))
				bSameCTB = FALSE;
		}
		if (bSameSTB)
		{
			if (GetStrSTB(*m_pItemList->at(0))!=GetStrSTB(*pItem))
				bSameSTB = FALSE;
		}
		if (bSameType)
		{
			if (m_pItemList->at(0)->strPlotType!=pItem->strPlotType)
				bSameType = FALSE;
		}
		if (bSameScaleToFit)
		{
			if (m_pItemList->at(0)->bScaleToFit!=pItem->bScaleToFit)
				bSameScaleToFit = FALSE;
		}
		if (bSameScale)
		{
			if (m_pItemList->at(0)->strScale!=pItem->strScale)
				bSameScale = FALSE;
		}
		if (bSameLWeight)
		{
			if (m_pItemList->at(0)->bLineWeight!=pItem->bLineWeight)
				bSameLWeight = FALSE;
		}
		if (bSamePlot2Cen)
		{
			if (m_pItemList->at(0)->bCenter!=pItem->bCenter)
				bSamePlot2Cen = FALSE;
		}	
		if (bSameOffX)
		{
			if (m_pItemList->at(0)->dOffsetX!=pItem->dOffsetX)
				bSameOffX = FALSE;
		}
		if (bSameOffY)
		{
			if (m_pItemList->at(0)->dOffsetY!=pItem->dOffsetY)
				bSameOffY = FALSE;
		}	
		if (bSameRotaion)
		{
			if (m_pItemList->at(0)->nRotation!=pItem->nRotation)
				bSameRotaion = FALSE;
		}	
		if (bSameCopies)
		{
			if (m_pItemList->at(0)->nCopies!=pItem->nCopies)
				bSameCopies = FALSE;
		}
	}

	if (bSameDevice)
		m_comboDevice.SetCurSel(m_comboDevice.FindString(0, m_pItemList->at(0)->strDevice));		
	else
		m_comboDevice.SetCurSel(m_comboDevice.AddString(STRING_VARIES));

	OnCbnSelchangeComboDevice();	// 장치 변경에 따른 미디어 리스트 변경..

	if (bSameMedia)
		m_comboMedia.SetCurSel(m_comboMedia.FindString(0, m_pItemList->at(0)->strMediaName));
	else
		m_comboMedia.SetCurSel(m_comboMedia.AddString(STRING_VARIES));

	if (bSameCTB)
		m_comboCTB.SetCurSel(m_comboCTB.FindString(0, GetStrCTB(*m_pItemList->at(0))));
	else
		m_comboCTB.SetCurSel(m_comboCTB.AddString(STRING_VARIES));

	if (bSameSTB)
		m_comboSTB.SetCurSel(m_comboSTB.FindString(0, GetStrSTB(*m_pItemList->at(0))));
	else
		m_comboSTB.SetCurSel(m_comboSTB.AddString(STRING_VARIES));

	if (bSameType)
	{
		m_comboType.SetCurSel(GetExPlotType(*m_pItemList->at(0)));
		GetDlgItem(IDC_EDIT_TYPE)->SetWindowText(GetPlotTypeDetail(*m_pItemList->at(0)));
	}
	else
	{
		m_comboType.SetCurSel(m_comboType.AddString(STRING_VARIES));
		GetDlgItem(IDC_EDIT_TYPE)->SetWindowText(_T(""));  // Unicode 2006.05	
	}

	if (bSameScaleToFit)
	{
		BOOL bVal = m_pItemList->at(0)->bScaleToFit;
		((CButton*)GetDlgItem(IDC_CHECK_SC2FIT))->SetCheck(bVal);

		if (bVal==BST_CHECKED) 
		{
			GetDlgItem(IDC_COMBO_SCALE)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_SC_UNITS)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_SC_MUNITS)->EnableWindow(FALSE);
		}
		else if (bVal==BST_UNCHECKED)
		{
			GetDlgItem(IDC_COMBO_SCALE)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_SC_UNITS)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_SC_MUNITS)->EnableWindow(TRUE);
		}
	}
	else
	{
		((CButton*)GetDlgItem(IDC_CHECK_SC2FIT))->SetButtonStyle(BS_AUTO3STATE);	
		((CButton*)GetDlgItem(IDC_CHECK_SC2FIT))->SetCheck(BST_INDETERMINATE);
	}

	if (bSameScale)
	{
		AcDbPlotSettings::StdScaleType eType;
		if (IsStdScaleType(*m_pItemList->at(0), eType))
		{
			m_comboScale.SetCurSel(static_cast<int>(eType));
		}
		else
		{
			m_comboScale.SetCurSel(0);
			CString buf;
			buf.Format(_T("%f"), GetStrUnitScale(*m_pItemList->at(0)));  // Unicode 2006.05	
			GetDlgItem(IDC_EDIT_SC_UNITS)->SetWindowText(buf);
			buf.Format(_T("%f"), GetStrMediaScale(*m_pItemList->at(0)));  // Unicode 2006.05	
			GetDlgItem(IDC_EDIT_SC_MUNITS)->SetWindowText(buf);
		}	
	}
	else
		m_comboScale.SetCurSel(m_comboScale.AddString(STRING_VARIES));


	if (bSameLWeight)
	{
		((CButton*)GetDlgItem(IDC_CHECK_LWEIGHT))->SetCheck(m_pItemList->at(0)->bLineWeight);
	}
	else
	{
		((CButton*)GetDlgItem(IDC_CHECK_LWEIGHT))->SetButtonStyle(BS_AUTO3STATE);	
		((CButton*)GetDlgItem(IDC_CHECK_LWEIGHT))->SetCheck(BST_INDETERMINATE);
	}
	
	if (bSamePlot2Cen)
	{
		BOOL bVal = m_pItemList->at(0)->bCenter;
		((CButton*)GetDlgItem(IDC_CHECK_PLOT2CEN))->SetCheck(bVal);
		if (bVal)
		{
			GetDlgItem(IDC_EDIT_OFF_X)->SetWindowText(_T(""));  // Unicode 2006.05	
			GetDlgItem(IDC_EDIT_OFF_Y)->SetWindowText(_T(""));  // Unicode 2006.05	
		}
		else
		{
			CString buf;
			buf.Format(_T("%f"), m_pItemList->at(0)->dOffsetX);  // Unicode 2006.05	
			GetDlgItem(IDC_EDIT_OFF_X)->SetWindowText(buf);
			buf.Format(_T("%f"), m_pItemList->at(0)->dOffsetY);  // Unicode 2006.05	
			GetDlgItem(IDC_EDIT_OFF_Y)->SetWindowText(buf);
		}
	}
	else
	{		
		((CButton*)GetDlgItem(IDC_CHECK_PLOT2CEN))->SetButtonStyle(BS_AUTO3STATE);	
		((CButton*)GetDlgItem(IDC_CHECK_PLOT2CEN))->SetCheck(BST_INDETERMINATE);
		GetDlgItem(IDC_EDIT_OFF_X)->SetWindowText(_T(""));  // Unicode 2006.05	
		GetDlgItem(IDC_EDIT_OFF_Y)->SetWindowText(_T(""));  // Unicode 2006.05	

	}
	GetDlgItem(IDC_EDIT_OFF_X)->EnableWindow(!bSamePlot2Cen);
	GetDlgItem(IDC_EDIT_OFF_Y)->EnableWindow(!bSamePlot2Cen);
	

	if (bSameRotaion)
		m_comboRotation.SetCurSel(m_pItemList->at(0)->nRotation);
	else
		m_comboRotation.SetCurSel(m_comboRotation.AddString(STRING_VARIES));
	
	if (bSameCopies)
	{
		CString buf;
		buf.Format(_T("%d"), m_pItemList->at(0)->nCopies);  // Unicode 2006.05	
		GetDlgItem(IDC_EDIT_COPIES)->SetWindowText(buf);
	}
	else
	{
		GetDlgItem(IDC_EDIT_COPIES)->SetWindowText(_T(""));  // Unicode 2006.05	
	}

	UpdateData(TRUE);
}

void CPlotSettingDlg::SavePlotItemData()	// m_pItemList 에 저장....
{
	UpdateData(TRUE);
	if (m_pItemList==NULL)	return OnOK();

	CPlotItemListIter Iter;
	for(Iter = m_pItemList->begin();Iter != m_pItemList->end();Iter++ )
	{
		PLOTITEM* pItem = *Iter;
		// device....
		CString strDevice;
		m_comboDevice.GetLBText(m_comboDevice.GetCurSel(), strDevice);
		if (!strDevice.IsEmpty() && strDevice!=STRING_VARIES)		
			pItem->strDevice = strDevice;			

		// plotstyle....
		CString strCTB, strSTB;
		m_comboCTB.GetLBText(m_comboCTB.GetCurSel(), strCTB);
		m_comboSTB.GetLBText(m_comboSTB.GetCurSel(), strSTB);
		if (strCTB==STRING_VARIES)
			strCTB = GetStrCTB(*pItem);
		if (strSTB==STRING_VARIES)
			strSTB = GetStrSTB(*pItem);
		if (!strCTB.IsEmpty() && !strSTB.IsEmpty())
			pItem->strPlotStyle = strCTB + _T(":") + strSTB;	

		// media....
		CString strMedia;
		m_comboMedia.GetLBText(m_comboMedia.GetCurSel(), strMedia);
		if (!strMedia.IsEmpty() && strMedia!=STRING_VARIES)		
			pItem->strMediaName = strMedia;

		// type.....
		CString strType;
		int nType = m_comboType.GetCurSel();
		m_comboType.GetLBText(nType, strType);
		GetDlgItem(IDC_EDIT_TYPE)->GetWindowText(m_strTypeDetail);
		if (nType==0||nType==1||nType==2||nType==4||nType==6||nType==7)
			m_strTypeDetail = _T("");
		if (!strType.IsEmpty() && strType!=STRING_VARIES)
			pItem->strPlotType.Format(_T("%s:%s"), PlotTypeArray[nType], m_strTypeDetail);

		// scale to fit....
		if (m_bSc2Fit!=2)
			pItem->bScaleToFit = m_bSc2Fit;

		if (m_bSc2Fit==1) 
		{
			pItem->strScale = _T("");  // Unicode 2006.05	
		}
		else if (m_bSc2Fit==0)
		{
			CString strScale;
			int nSel = m_comboScale.GetCurSel();
			if (nSel==0)
			{
				strScale.Format(_T("%s:%s"), m_strScUnits, m_strScMUnits);  // Unicode 2006.05	
				pItem->strScale = strScale;
			}
			else
			{
				m_comboScale.GetLBText(nSel, strScale);
				if (!strScale.IsEmpty() && strScale!=STRING_VARIES)		
					pItem->strScale = strScale;
			}
		}		

		// scale to fit....
		if (m_bLWeight!=2)	
			pItem->bLineWeight = m_bLWeight;

		// plot to cen...
		if (m_bCenter!=2)	
			pItem->bCenter = m_bCenter;
		if (m_bCenter==0)
		{
			if (!m_strOffsetX.IsEmpty())
				pItem->dOffsetX = _tstof(m_strOffsetX);	// replace  _tstof  for vc6    // Unicode 2006.05	
			if (!m_strOffsetY.IsEmpty())
				pItem->dOffsetY = _tstof(m_strOffsetY);	// replace  _tstof  for vc6    // Unicode 2006.05	
		}
		else if (m_bCenter==1)
		{
			pItem->dOffsetX = 0;
			pItem->dOffsetY = 0;
		}

		// rotaition....
		int nRotation = m_comboRotation.GetCurSel();
		CString strRotaion;
		m_comboRotation.GetLBText(nRotation, strRotaion);
		if (!strRotaion.IsEmpty() && strRotaion!=STRING_VARIES)	
			pItem->nRotation = nRotation;

		// nCopies...
		if (!m_strCopies.IsEmpty())
            pItem->nCopies = _ttoi(m_strCopies);		// replace  _tstoi  for vc6   // Unicode 2006.05	
	}
}


void CPlotSettingDlg::OnBnClickedCheckSc2fit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	GetDlgItem(IDC_COMBO_SCALE)->EnableWindow(!m_bSc2Fit);
	GetDlgItem(IDC_EDIT_SC_UNITS)->EnableWindow(!m_bSc2Fit);	 
	GetDlgItem(IDC_EDIT_SC_MUNITS)->EnableWindow(!m_bSc2Fit);
}

void CPlotSettingDlg::OnBnClickedCheckPlot2cen()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	GetDlgItem(IDC_EDIT_OFF_X)->EnableWindow(!m_bCenter);
	GetDlgItem(IDC_EDIT_OFF_Y)->EnableWindow(!m_bCenter);
}

void CPlotSettingDlg::OnCbnSelchangeComboRotation()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CPlotSettingDlg::OnCbnSelchangeComboScale()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int nSel = m_comboScale.GetCurSel();
	if (nSel>0 && (PlotScaleArray[nSel]).szScale)
	{
		CString buf;
		buf.Format(_T("%f"), (PlotScaleArray[nSel]).dUnits);  // Unicode 2006.05	
		GetDlgItem(IDC_EDIT_SC_UNITS)->SetWindowText(buf);
		buf.Format(_T("%f"), (PlotScaleArray[nSel]).dMediaUnits);  // Unicode 2006.05	
		GetDlgItem(IDC_EDIT_SC_MUNITS)->SetWindowText(buf);		
	}        
}

void CPlotSettingDlg::OnCbnSelchangeComboType()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int nType = m_comboType.GetCurSel();
	if (nType==3||nType==5||nType==8)
	{
		GetDlgItem(IDC_EDIT_TYPE)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_EDIT_TYPE)->EnableWindow(FALSE);
	}
}


void CPlotSettingDlg::OnEnKillfocusEditScMunits()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_comboScale.SetCurSel(0);
}

void CPlotSettingDlg::OnEnKillfocusEditScUnits()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_comboScale.SetCurSel(0);
}

//-- by iknow... 2007.2.6 --// 선택시 자유롭게 pc3 추가 가능하도록 기능추가...
void CPlotSettingDlg::OnBnClickedButtonAddpc3()
{
	// TODO: Add your control notification handler code here

	//-- by iknow... 2007.2.6 --// ADT, 혹은 경로 수정시 찾기 지원...	
	TCHAR szBuf[_MAX_PATH] = {0};
	if (acedGetEnv(_T("PrinterConfigDir"), szBuf)!=RTNORM)
	{
		AfxMessageBox(_T("플롯장치 경로 찾기 실패!"));
		return;
	}
	CString strFilePath = szBuf;
	strFilePath += _T("\\");

	CFileFind finder;
	BOOL bWorking = finder.FindFile(acpxDataLocation() + _T("\\pc3\\*.*"));
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		if (finder.IsDots()) continue;
		if (!finder.IsDirectory())
			::CopyFile(finder.GetFilePath(), strFilePath + finder.GetFileName(), FALSE);
	}

	FillDevice();	// 장치 재초기화...

	AfxMessageBox(_T("추가된 *.pc3 는 대화상자 재시작후 적용됩니다."));
}
