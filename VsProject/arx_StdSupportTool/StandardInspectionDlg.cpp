// StandardInspectionDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "StandardInspectionDlg.h"

IMPLEMENT_DYNAMIC(StandardInspectionDlg, CDialog)

StandardInspectionDlg::StandardInspectionDlg(CWnd* pParent /*=NULL*/)
	: CDialog(StandardInspectionDlg::IDD, pParent)
	, m_FileOpt(0)
	, m_FilePath(_T(""))
	, m_chkLayer(TRUE)
	, m_chkSymbol(TRUE)
{
	m_pWndProgress = NULL;
}

StandardInspectionDlg::~StandardInspectionDlg()
{

}

void StandardInspectionDlg::StartProgressWnd(int total, CString title, CString message)
{
	if(m_pWndProgress){
		EndProgressWnd();
	}

	m_pWndProgress = new RgProgressWnd(this, title);
	m_pWndProgress->GoModal();
	m_pWndProgress->SetRange(0, total);
	m_pWndProgress->SetText(message);

	CRect rc, thisrc;
	GetWindowRect(thisrc);
	m_pWndProgress->GetWindowRect(rc);
	ScreenToClient(&rc);
	m_pWndProgress->SetWindowPos(NULL, thisrc.right-rc.Width(), thisrc.bottom-rc.Height(), 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);

}

void StandardInspectionDlg::SetProgressMessage(CString message)
{
	m_pWndProgress->SetText(message);
}
	
void StandardInspectionDlg::EndProgressWnd()
{
	if(m_pWndProgress)
	{
		m_pWndProgress->DestroyWindow();
		delete m_pWndProgress;
	}
}

void StandardInspectionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_FILE, m_BtnFile);
	DDX_Text(pDX, IDC_EDIT_FILE, m_FilePath);
	DDX_Radio(pDX, IDC_OPT1, m_FileOpt);
	DDX_Control(pDX, IDC_LIST_FILE, m_DwgListCtrl);
	DDX_Check(pDX, IDC_CHECK_LAYER, m_chkLayer);
	DDX_Check(pDX, IDC_CHECK_SYMBOL, m_chkSymbol);
}


BEGIN_MESSAGE_MAP(StandardInspectionDlg, CDialog)
	ON_BN_CLICKED(IDC_OPT1, OnBnClickedOpt1)
	ON_BN_CLICKED(IDC_OPT2, OnBnClickedOpt2)
	ON_BN_CLICKED(IDC_OPT3, OnBnClickedOpt3)
	ON_BN_CLICKED(IDC_BTN_FILE, OnBnClickedBtnFile)
END_MESSAGE_MAP()

// StandardInspectionDlg 메시지 처리기입니다.

BOOL StandardInspectionDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	
	m_BtnFile.SetBitmapMode(IDB_BITMAP_OPEN, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnFile.SetFlat(true);

	SetChangeOption(m_FileOpt);

	SetDWGListData(true);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void StandardInspectionDlg::SetChangeOption(int iOpt)
{	
	if(iOpt == 0)
	{
		rg_SetDlgData(this, IDC_STATIC_FILE, _T("도면 이름 :"));
		((CEdit*)GetDlgItem(IDC_EDIT_FILE))->SetReadOnly(true);

		rg_SetDlgData(this, IDC_EDIT_FILE, rg_getCurDwgFile());

		GetDlgItem(IDC_BTN_FILE)->EnableWindow(false);
		GetDlgItem(IDC_LIST_FILE)->EnableWindow(true);
		m_DwgListCtrl.DeleteAllItems();
				
	}
	else if(iOpt == 1)
	{
		rg_SetDlgData(this, IDC_STATIC_FILE, _T("도면 이름 :"));
		((CEdit*)GetDlgItem(IDC_EDIT_FILE))->SetReadOnly(false);

		rg_SetDlgData(this, IDC_EDIT_FILE, _T(""));

		GetDlgItem(IDC_BTN_FILE)->EnableWindow(true);
		GetDlgItem(IDC_LIST_FILE)->EnableWindow(true);
		m_DwgListCtrl.DeleteAllItems();
	}
	else
	{
		rg_SetDlgData(this, IDC_STATIC_FILE, _T("파일 경로 :"));
		((CEdit*)GetDlgItem(IDC_EDIT_FILE))->SetReadOnly(true);

		rg_SetDlgData(this, IDC_EDIT_FILE, _T(""));

		GetDlgItem(IDC_BTN_FILE)->EnableWindow(true);
		GetDlgItem(IDC_LIST_FILE)->EnableWindow(true);
	}
}

void StandardInspectionDlg::SetDWGListData(BOOL binit)
{
	CRect rect;
	m_DwgListCtrl.GetClientRect(&rect);
	
	int nColWid[] = {(int)((rect.Width() - 16)*0.12), (int)((rect.Width() - 16)*0.88)};
	if(binit)
	{
		m_DwgListCtrl.InsertColumn(0, _T("구분"), LVCFMT_LEFT, nColWid[0]);
		m_DwgListCtrl.InsertColumn(1, _T("도면명"), LVCFMT_LEFT, nColWid[1]);
		m_DwgListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_DwgListCtrl.SetSortable(FALSE);
	}
	else
	{
		m_DwgListCtrl.DeleteAllItems();
	}
}

void StandardInspectionDlg::OnBnClickedOpt1()
{
	UpdateData(TRUE);
	SetChangeOption(m_FileOpt);
}

void StandardInspectionDlg::OnBnClickedOpt2()
{
	UpdateData(TRUE);
	SetChangeOption(m_FileOpt);
}

void StandardInspectionDlg::OnBnClickedOpt3()
{
	UpdateData(TRUE);
	SetChangeOption(m_FileOpt);
}

void StandardInspectionDlg::OnBnClickedBtnFile()
{
	UpdateData(TRUE);

	if(m_FileOpt == 2)
	{
		TCHAR szSelectedFolder[256]=_T("");
		BROWSEINFO bi={0};
		bi.hwndOwner=GetSafeHwnd( );
		bi.lpszTitle=_T("원본도면 디렉토리를 선택하세요");
		bi.ulFlags = BIF_RETURNONLYFSDIRS;
		ITEMIDLIST *pidl=SHBrowseForFolder(&bi);
		if(pidl == NULL)
			return;

		SHGetPathFromIDList(pidl, szSelectedFolder);
		
		m_FilePath = szSelectedFolder;
		UpdateData(FALSE);

		m_DwgListCtrl.DeleteAllItems();

		RgStringArray sDwgList;
		SetFindDwgFile(m_FilePath, &sDwgList);

		for(int in=0; in<sDwgList.Length(); in++)
		{
			m_DwgListCtrl.InsertItem(in, rg_itoa(in+1));
			m_DwgListCtrl.SetItemText(in, 1, sDwgList[in]);
		}
	}
	else if(m_FileOpt == 1)
	{
		TCHAR szFilter[] = _T("AutoCad File Format(.DWG) | *.DWG||");
		CFileDialog dlg(true, _T("DWG"),_T(".dwg"), OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, szFilter);
		
		if(IDOK == dlg.DoModal())
		{
			m_FilePath = dlg.GetPathName();
			UpdateData(FALSE);
		}
	}
}

void StandardInspectionDlg::SetFindDwgFile(CString sPath, RgStringArray* sDwgList)
{
	CFileFind finder;

	sDwgList->RemoveAll();

	rg_setCurWorkPath(sPath);
	BOOL bWorking = finder.FindFile(_T("*.dwg"));
	while (bWorking)
	{
		 bWorking = finder.FindNextFile();
		if( finder.IsDirectory() )
		{
			//if( finder.IsDots() ) ; // '.', '..'은 제외
			//else   SetFindDwgFile(sPath + _T("\\") + finder.GetFileName(), sDwgList);
		}
		else
		{
			sDwgList->Append(finder.GetFileName());
		}
	}
}

BOOL StandardInspectionDlg::Inspection()
{
	UpdateData(TRUE);
	
	if(!m_chkLayer && !m_chkSymbol){
		AfxMessageBox(_T("심볼 또는 레이어 둘중 하나는 체크를 해야합니다."));
		return FALSE;
	}

	CString message = _T(""), str = _T("");
	RgStringArray sFileList;

	int in = 0, total = 0;
	CString sFilePath = _T("");
	if(m_FileOpt==2)
	{
		int iCNT = m_DwgListCtrl.GetItemCount();	
		for(in=0; in<iCNT; in++)
		{
			sFilePath = m_FilePath;
			sFilePath += _T("\\");
			sFilePath += m_DwgListCtrl.GetItemText(in, 1);
			if(rg_ExistFile(sFilePath))
				sFileList.Append(sFilePath);
			else{
				str += sFilePath; str += _T("\n");
			}
		}
	}
	else
	{
		sFilePath = m_FilePath;
		if(rg_ExistFile(sFilePath))
			sFileList.Append(sFilePath);
		else{
			str += sFilePath; str += _T("\n");
		}
			
	}

	if(!str.IsEmpty())
	{
		str += _T("\n");
		str += _T("다음 파일이 존재하지 않습니다. 파일의 존재여부를 확인해 주십시요.");
		AfxMessageBox(str);
		return FALSE;
	}
	
	CString strlog = acpxDataLocation(8) + _T("\\") + _T("std_inspection.log");

	RgFileCtrl file;
	file.writeOpen(strlog);

	total += sFileList.Length();
	message = _T("도면을 점검하고 있습니다.");
	StartProgressWnd(total, _T("도면 점검"), message);

	for(in=0; in<sFileList.Length(); in++)
	{	
		message.Format(_T("%s\n 도면을 점검 하고 있습니다."), sFileList[in]);		
		SetProgressMessage(message);

		m_pWndProgress->step();

		if(rg_ExistFile(sFileList[in]))
		{	
			Acad::ErrorStatus es;
			AcDbDatabase* pDataBase = new AcDbDatabase(false, true);
			if(pDataBase == NULL){
				str.Format(_T("도면 메모리 생성 실패 : %s"), rg_getFileName(sFileList[in]));
				EndProgressWnd();
				AfxMessageBox(str);
				file.fileClose();
				return FALSE;
			}

			if((es = pDataBase->readDwgFile(sFileList[in], (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare)) != Acad::eOk){
				str.Format(_T("도면 읽기 실패 : %s"), rg_getFileName(sFileList[in]));
				EndProgressWnd();
				AfxMessageBox(str);
				pDataBase->closeInput(false);
				delete pDataBase;
				file.fileClose();
				return FALSE;
			}	

			file.putStringf(_T("\n########## %s 점검 ##########\n"), rg_getFileName(sFileList[in]));

			if(!InspectionLayerTable(pDataBase, rg_getFileName(sFileList[in]), file)){
				pDataBase->closeInput(false);
				delete pDataBase;
				file.fileClose();
				return FALSE;
			}

			if(!InspectionBlockTable(pDataBase, rg_getFileName(sFileList[in]), file)){
				pDataBase->closeInput(false);
				delete pDataBase;
				file.fileClose();
				return FALSE;
			}

			if(!InspectionDataBase(pDataBase, rg_getFileName(sFileList[in]), file)){
				pDataBase->closeInput(false);
				delete pDataBase;
				file.fileClose();
				return FALSE;
			}
			
			pDataBase->closeInput(false);
			delete pDataBase;
		}
	}

	file.fileClose();

	AfxMessageBox(_T("도면 점검이 끝났습니다. 로그파일을 확인하세요."));
	rg_ExcuteByShortCut(_T("notepad.exe"), strlog);

	return TRUE;
}

BOOL StandardInspectionDlg::InspectionLayerTable(AcDbDatabase* pDataBase, CString sDwgName, RgFileCtrl& file)
{
	m_InspectLayerList.clear();

	int in = 0;
	RgStringArray LayerNameList = rg_GetSymbolTableNameList(pDataBase, _T("LAYER"));
	for(in=0; in<LayerNameList.Length(); in++)
	{
		if(LayerNameList[in] != _T("0"))
		{
			if(!InspectionLayer(LayerNameList[in])){
				m_InspectLayerList.Append(LayerNameList[in], 0);
			}
		}
	}
	
	return TRUE;
}

BOOL StandardInspectionDlg::InspectionBlockTable(AcDbDatabase* pDataBase, CString sDwgName, RgFileCtrl& file)
{
	m_InspectBlockList.clear();
	
	Acad::ErrorStatus es;
	AcDbBlockTable* pB_Table  = (AcDbBlockTable*)rg_OpenSymbolTable(pDataBase, _T("BLOCK"), TRUE);
	AcDbBlockTableIterator *pB_Iterator;

	if((es = pB_Table->newIterator(pB_Iterator)) != Acad::eOk){
		AfxMessageBox(_T("Block Table Iterator 생성 실패."));
		pB_Table->close();
		return FALSE;
	}

	for( ; !pB_Iterator->done(); pB_Iterator->step())
	{
		AcDbBlockTableRecord *pB_TableRecord;
		pB_Iterator->getRecord(pB_TableRecord, AcDb::kForRead);
		pB_TableRecord->upgradeOpen();
		
		if(!pB_TableRecord->isLayout() && !pB_TableRecord->isAnonymous()){
			TCHAR* sName;
			pB_TableRecord->getName(sName);

			if(!InspectionSymbol(sName))
				m_InspectBlockList.Append(sName, 0);
		}

		pB_TableRecord->close();
	}

	delete pB_Iterator;
	pB_Table->close();
	
	return TRUE;
}

BOOL StandardInspectionDlg::InspectionDataBase(AcDbDatabase* pDataBase, CString sDwgName, RgFileCtrl& file)
{
	Acad::ErrorStatus es;
	AcDbBlockTable* pB_Table  = (AcDbBlockTable*)rg_OpenSymbolTable(pDataBase, _T("BLOCK"), TRUE);
	AcDbBlockTableIterator *pB_Iterator;

	if((es = pB_Table->newIterator(pB_Iterator)) != Acad::eOk){
		AfxMessageBox(_T("Block Table Iterator 생성 실패."));
		pB_Table->close();
		return FALSE;
	}

	for( ; !pB_Iterator->done(); pB_Iterator->step())
	{
		AcDbBlockTableRecord *pB_TableRecord = NULL;
		pB_Iterator->getRecord(pB_TableRecord, AcDb::kForRead);

		if(!pB_TableRecord)
			continue;

		pB_TableRecord->upgradeOpen();
		if(!InspectionEntity(pB_TableRecord, sDwgName, file)){
			pB_TableRecord->close();
			delete pB_Iterator;
			pB_Table->close();
			return FALSE;
		}
		
		pB_TableRecord->close();
	}

	delete pB_Iterator;
	pB_Table->close();
	
	if(m_chkLayer)
	{
		file.putString(_T("\n--- 표준레이어 체계를 벗어난 레이어 ---\n"));
		POSITION pos = m_InspectLayerList.GetHeadPosition();
		while(pos)
		{
			STDI* pData = m_InspectLayerList.GetNext(pos);
			file.putStringf(_T("\n레이어명 : %s, 참조 Entity수 : %ld"), pData->m_sName, pData->m_iCnt);	
		}
		file.putStringf(_T("\n"), sDwgName);
	}

	if(m_chkSymbol)
	{
		file.putString(_T("\n--- 표준심볼 체계를 벗어난 블럭 ---\n"));
		POSITION pos = m_InspectBlockList.GetHeadPosition();
		while(pos)
		{
			STDI* pData = m_InspectBlockList.GetNext(pos);
			file.putStringf(_T("\n블럭명 : %s, 참조 블럭수 : %ld"), pData->m_sName, pData->m_iCnt);	
		}
		file.putStringf(_T("\n"), sDwgName);
	}

	return TRUE;
}

BOOL StandardInspectionDlg::InspectionEntity(AcDbBlockTableRecord* pBTR, CString sDwgName, RgFileCtrl& file)
{
	Acad::ErrorStatus es;
	AcDbBlockTableRecordIterator *pBR_Iterator;

	if((es = pBTR->newIterator(pBR_Iterator)) != Acad::eOk){
		AfxMessageBox(_T("Block Table Iterator 생성 실패."));	
		return FALSE;
	}

	for( ; !pBR_Iterator->done(); pBR_Iterator->step())
	{
		AcDbEntity* pEntity = NULL;
		pBR_Iterator->getEntity(pEntity, AcDb::kForWrite);
		if(!pEntity)
			continue;
		
		if(pEntity->isKindOf(AcDbBlockReference::desc()))
		{
			AcDbBlockReference* blkRef;
			if((blkRef = AcDbBlockReference::cast(pEntity)) != NULL)
			{
				AcDbObjectId blockDefId = blkRef->blockTableRecord(); 
				blkRef->close(); 
				AcDbBlockTableRecord *pBlkRecord; 
				if (Acad::eOk != (es = acdbOpenObject(pBlkRecord, blockDefId,AcDb::kForRead)))
				{
					acutPrintf(_T("\nCannot access block definition.\n"));   
					continue;
				} 
				LPCTSTR pBlkName; 
				es = pBlkRecord->getName(pBlkName); 
				pBlkRecord->close(); 
				if ((Acad::eOk != es) || !pBlkName) 
				{  
					acutPrintf(_T("\nCannot extract block definition name.\n"));
					continue;
				} 

				STDI* pData = m_InspectBlockList.GetData(pBlkName);
				if(pData)
				{
					pData->m_iCnt++;
				}
			}
		}


		STDI* pData = m_InspectLayerList.GetData(pEntity->layer());
		if(pData)
		{
			pData->m_iCnt++;
		}
		
		pEntity->close();
	}

	delete pBR_Iterator; 
	return TRUE;
}

BOOL StandardInspectionDlg::InspectionSymbol(CString sBlock)
{
	int in=0;
	BOOL bCheck = TRUE;

	RgStringArray slist;
	rg_strsplit(sBlock, slist, _T('-'), false);
	if(slist.Length() < 2)
		rg_strsplit(sBlock, slist, _T('_'), false);

	if(slist[0].GetLength() != 7)
		bCheck = FALSE;

	if(bCheck && !rg_isAlpha(slist[0][0], true))
		bCheck = FALSE;

	if(bCheck && !rg_isAlpha(slist[0][1], true))
		bCheck = FALSE;
	
	for(in=2; in<slist[0].GetLength(); in++)
	{
		if(bCheck && !rg_isAlpha(slist[0][in], true) && !rg_isDigit(slist[0][in]))
			bCheck = FALSE;
	}

	return bCheck;
}

BOOL StandardInspectionDlg::InspectionLayer(CString sLayer)
{
	int in=0;
	BOOL bCheck = TRUE;

	RgStringArray slist;
	rg_strsplit(sLayer, slist, _T('-'), false);
	
	if(slist.Length() < 2 || slist.Length() > 4)
		bCheck = FALSE;

	if(bCheck && slist[0].GetLength() != 2)
		bCheck = FALSE;
	if(bCheck && !rg_isAlpha(slist[0][0], true))
		bCheck = FALSE;
	if(bCheck && !rg_isAlpha(slist[0][1], true) && !rg_isDigit(slist[0][1]))
		bCheck = FALSE;

	if(bCheck && slist[1].GetLength() > 4)
		bCheck = FALSE;
	for(in=0; in<slist[1].GetLength(); in++)
	{
		if(bCheck && !rg_isAlpha(slist[1][in], true) && !rg_isDigit(slist[1][in]))
			bCheck = FALSE;
	}

	if(slist.Length() >= 3)
	{
		if(bCheck && slist[2].GetLength() > 4)
			bCheck = FALSE;
		for(in=0; in<slist[2].GetLength(); in++)
		{
			if(bCheck && !rg_isAlpha(slist[2][in], true) && !rg_isDigit(slist[2][in]))
				bCheck = FALSE;
		}
	}

	return bCheck;
}

void StandardInspectionDlg::OnOK()
{
	if(!Inspection()){
		return;
	}

	CDialog::OnOK();
}

