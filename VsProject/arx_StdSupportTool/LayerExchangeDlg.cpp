// LayerExchangeDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LayerExchangeDlg.h"

#include "StepDlg1.h"
#include "StepDlg2.h"
#include "StepDlg3.h"

// LayerExchangeDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(LayerExchangeDlg, CDialog)

LayerExchangeDlg::LayerExchangeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(LayerExchangeDlg::IDD, pParent)
{
	m_curSubDlg = 0;
	m_stdLayList.clear();
	m_selectLayList.clear();
	//m_pProcessWnd = NULL;
	m_pWndProgress = NULL;
}

LayerExchangeDlg::~LayerExchangeDlg()
{
	int cnt = m_dlgArray.GetCount();
	for(int in=0; in<cnt; in++)
	{
		CDialog* deldlg = m_dlgArray.GetAt(in);
		if(deldlg)
			delete deldlg;
	}

	m_dlgArray.RemoveAll();

	if(m_pWndProgress){
		EndProgressWnd();
	}
}


void LayerExchangeDlg::StartProgressWnd(int total, CString title, CString message)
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

void LayerExchangeDlg::SetProgressMessage(CString message)
{
	m_pWndProgress->SetText(message);
}
	
void LayerExchangeDlg::EndProgressWnd()
{
	if(m_pWndProgress)
	{
		m_pWndProgress->DestroyWindow();
		delete m_pWndProgress;
		m_pWndProgress = NULL;
	}
}


void LayerExchangeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TABCTRL, m_TabCtrl);

}


BEGIN_MESSAGE_MAP(LayerExchangeDlg, CDialog)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TABCTRL, LayerExchangeDlg::OnTcnSelchangeTabctrl)
	ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL LayerExchangeDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN){
		if(pMsg->wParam == VK_ESCAPE)
		{
			CDialog::OnCancel();
			return TRUE;
		}
		else if(pMsg->wParam == VK_RETURN)
		{
			//OnOK();
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

// LayerExchangeDlg 메시지 처리기입니다.

BOOL LayerExchangeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	if(!InitStdLayerList()){
		return FALSE;
	}

	CDialog* dlg = NULL;
	dlg = new StepDlg1(this);
	ASSERT(dlg);
	((StepDlg1*)dlg)->m_pStdLayList.clear();
	((StepDlg1*)dlg)->m_pStdLayList.Append(m_stdLayList);
	m_dlgArray.Add(dlg);
	VERIFY(dlg->Create(IDD_STEP_DLG1, this));
	m_TabCtrl.InsertItem(0, _T("STEP1 : 레이어 설정 ▶"));

	dlg = new StepDlg2(this);
	ASSERT(dlg);
	((StepDlg2*)dlg)->m_stdLayList.clear();
	((StepDlg2*)dlg)->m_stdLayList.Append(m_stdLayList);
	((StepDlg2*)dlg)->m_pSelLayList.clear();
	((StepDlg2*)dlg)->m_pSelLayList.Append(m_selectLayList);
	m_dlgArray.Add(dlg);
	VERIFY(dlg->Create(IDD_STEP_DLG2, this));
	m_TabCtrl.InsertItem(1, _T("STEP2 : 레이어 맵핑▶"));

	dlg = new StepDlg3(this);
	ASSERT(dlg);
	((StepDlg3*)dlg)->m_stdLayList.clear();
	((StepDlg3*)dlg)->m_stdLayList.Append(m_stdLayList);
	m_dlgArray.Add(dlg);
	VERIFY(dlg->Create(IDD_STEP_DLG3, this));
	m_TabCtrl.InsertItem(2, _T("STEP3 : 맵핑 속성 변경●"));

	//--- 윈도우 위치고정
	CRect rc;
	GetDlgItem(IDC_CLIENT)->GetWindowRect(&rc);
	ScreenToClient(&rc);

	int num = m_dlgArray.GetSize();

	//--- 위치 수정
	for (int i = 0; i < num; i++)
	{
		dlg = m_dlgArray[i];
		dlg->ModifyStyle(WS_CAPTION, 0);
		dlg->SendMessage(WM_NCACTIVATE, TRUE);
		dlg->SetWindowPos(NULL, rc.left, rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
		if (i==m_curSubDlg)
			dlg->EnableWindow(true);
		else
		{
			dlg->EnableWindow(false);
			dlg->ShowWindow(SW_HIDE);
		}
	}
	
	GetDlgItem(IDOK)->EnableWindow(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void LayerExchangeDlg::OnTcnSelchangeTabctrl(NMHDR *pNMHDR, LRESULT *pResult)
{
	int index = m_TabCtrl.GetCurSel();

	if (m_curSubDlg==index)
		return;

	CDialog* dlg1 = m_dlgArray[m_curSubDlg];
	CDialog* dlg2 = m_dlgArray[index];

	try{
		if(m_curSubDlg == 0 && index == 1)
		{
			((StepDlg1*)dlg1)->GetSelectLayerList(&m_selectLayList);
			if(((StepDlg1*)dlg1)->GetDwgPathList(&m_sDwgPathList) == 0){
				m_TabCtrl.SetCurSel(m_curSubDlg);
				return;
			}

			((StepDlg2*)dlg2)->m_DwgPathList.RemoveAll();	
			((StepDlg2*)dlg2)->m_DwgPathList.Append(m_sDwgPathList);
			if(((StepDlg2*)dlg2)->SetCurListData() != TRUE){
				m_TabCtrl.SetCurSel(m_curSubDlg);
				return;
			}

			((StepDlg2*)dlg2)->m_pSelLayList.clear();
			((StepDlg2*)dlg2)->m_pSelLayList.Append(m_selectLayList);
			((StepDlg2*)dlg2)->SetSelListData();
		}
		
		if(m_curSubDlg == 1 && index == 2)
		{
			((StepDlg2*)dlg1)->GetLayerMapList(&m_sMapLayList);
			
			((StepDlg3*)dlg2)->m_LayMapList.clear();
			((StepDlg3*)dlg2)->m_LayMapList.Append(m_sMapLayList);
			((StepDlg3*)dlg2)->m_DwgPathList.Append(m_sDwgPathList);
			if(((StepDlg3*)dlg2)->SetMapListData() != TRUE){
				m_TabCtrl.SetCurSel(m_curSubDlg);
				return;
			}
			if(((StepDlg3*)dlg2)->SetLineTypeListData() != TRUE){
				m_TabCtrl.SetCurSel(m_curSubDlg);
				return;
			}
		}

		if(index == 2)
		{
			GetDlgItem(IDOK)->EnableWindow(true);
		}
		else
		{
			GetDlgItem(IDOK)->EnableWindow(false);
		}
		
		dlg1->EnableWindow(false);
		dlg1->ShowWindow(SW_HIDE);

		dlg2->EnableWindow(true);
		dlg2->ShowWindow(SW_SHOW);

		m_curSubDlg = index;
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("Selchange Tab error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}

	*pResult = 0;
}

BOOL LayerExchangeDlg::InitStdLayerList()
{
	CString strmap = acpxDataLocation(8) + _T("\\") + _T("std_layer.map");
	return m_stdLayList.Load(strmap);
}

BOOL LayerExchangeDlg::ChangeLayerStart()
{
	RgStringArray DwgPathList, LineTypePathList;
	CReportCtrl* pMappingList;
	int total = 0, index = 0, in = 0;;
	CString message = _T(""), str = _T("");

	CDialog* dlg = m_dlgArray[2];
	
	DwgPathList.Append(((StepDlg3*)dlg)->m_DwgPathList);
	LineTypePathList.Append(((StepDlg3*)dlg)->m_ltypePathList);
	pMappingList = &((StepDlg3*)dlg)->m_MapListCtrl;
	
	if(!pMappingList->GetItemCount())
		return FALSE;

	total += DwgPathList.Length();
	message = _T("도면의 레이어를 변환하고 있습니다.");
	StartProgressWnd(total, _T("도면 레이어 변환"), message);

	for(in=0; in<DwgPathList.Length(); in++)
	{	
		RgStringArray slist;
		rg_strsplit(DwgPathList[in], slist, _T(';'), false);
		
		message.Format(_T("%s\n 도면의 레이어를 변환하고 있습니다."), slist[0]);		
		SetProgressMessage(message);

		m_pWndProgress->step();

		if(rg_ExistFile(slist[0]))
		{	
			CString curfile = rg_getCurDwgFile();
			AcDbDatabase* pDataBase = NULL;

			Acad::ErrorStatus es;
			if(curfile == slist[0])
			{
				pDataBase = acdbCurDwg();
			}
			else
			{
				pDataBase = new AcDbDatabase(false, true);
				if(pDataBase == NULL){
					str.Format(_T("도면 메모리 생성 실패 : %s"), rg_getFileName(slist[0]));
					EndProgressWnd();
					AfxMessageBox(str);
					return FALSE;
				}

				if((es = pDataBase->readDwgFile(slist[0], (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare)) != Acad::eOk){
					str.Format(_T("도면 읽기 실패 : %s"), rg_getFileName(slist[0]));
					EndProgressWnd();
					AfxMessageBox(str);
					pDataBase->closeInput(false);
					delete pDataBase;
					return FALSE;
				}
			}

			int bLockLayCancellation = 0;
			rg_GetButtonCheck(dlg, IDC_CHECK_LOCKLAYER, &bLockLayCancellation);
			for(int i=0; i<pMappingList->GetItemCount(); i++)
			{
				CString sOrgLay = pMappingList->GetItemText(i, 0);
				CString sNewLay = pMappingList->GetItemText(i, 1);
				CString sNewColor  = pMappingList->GetItemText(i, 2); 
				CString sNewLtype  = pMappingList->GetItemText(i, 3); 
				CString sNewLWeight  = pMappingList->GetItemText(i, 4); 
				
				if(rg_HasLayer(pDataBase, sOrgLay.GetBuffer(sOrgLay.GetLength()-1)))
				{
					if(bLockLayCancellation == 1)
						rg_SetLayerLock(pDataBase, sOrgLay.GetBuffer(sOrgLay.GetLength()-1), false);

					if(!rg_HasLayer(pDataBase, sNewLay.GetBuffer(sNewLay.GetLength()-1)))
					{
						if(!ChangeLayer(pDataBase, sOrgLay, sNewLay, sNewColor, 
								sNewLtype, sNewLWeight, LineTypePathList))
						{
							EndProgressWnd();
							if(curfile != slist[0])
							{
								pDataBase->closeInput(false);
								delete pDataBase;
							}
							return FALSE;
						}
					}
				}
			}
			
			int bCByLayer = 0;
			int bLTByLayer = 0;
			int bLWByLayer = 0;
			rg_GetButtonCheck(dlg, IDC_CHECK_COLOR, &bCByLayer);
			rg_GetButtonCheck(dlg, IDC_CHECK_LTYPE, &bLTByLayer);
			rg_GetButtonCheck(dlg, IDC_CHECK_LWEIGHT, &bLWByLayer);

			if(!ChangeDataBaseLayer(pDataBase, pMappingList, LineTypePathList, bCByLayer, bLTByLayer, bLWByLayer))
			{
				str.Format(_T("레이어 변환 실패 : %s"), rg_getFileName(slist[0]));
				EndProgressWnd();
				AfxMessageBox(str);
				if(curfile != slist[0])
				{
					pDataBase->closeInput(false);
					delete pDataBase;
				}
				return FALSE;
			}
			
			rg_PurgeLayer(pDataBase);
			
			pDataBase->saveAs(slist[1]);
			if(curfile != slist[0])
			{
				pDataBase->closeInput(false);
				delete pDataBase;
			}
		}
	}

	message.Format(_T("도면 레이어 변환을 완료 했습니다."));		
	SetProgressMessage(message);
	
	EndProgressWnd();

	return TRUE;
}

BOOL LayerExchangeDlg::ChangeDataBaseLayer(AcDbDatabase* pDB, CReportCtrl* pMappingList, RgStringArray& LineTypePathList,
										   int bCByLayer, int bLTByLayer, int bLWByLayer)
{
	try{
		AcDbBlockTable* pB_Table  = (AcDbBlockTable*)rg_OpenSymbolTable(pDB, _T("BLOCK"), TRUE);
		AcDbBlockTableIterator *pB_Iterator = NULL;
		
		pB_Table->newIterator(pB_Iterator);
		for( ; !pB_Iterator->done(); pB_Iterator->step())
		{
			AcDbBlockTableRecord *pB_TableRecord;
			pB_Iterator->getRecord(pB_TableRecord, AcDb::kForRead);
			
			pB_TableRecord->upgradeOpen();
			if(!ChangeBlockTableLayer(pB_TableRecord, pMappingList, LineTypePathList, pDB, bCByLayer, bLTByLayer, bLWByLayer))
			{
				pB_TableRecord->close();
				return FALSE;
			}

			pB_TableRecord->close();
		}

		if(pB_Iterator)
			delete pB_Iterator;

		pB_Table->close();
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("Change DataBase Layer error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}

	return TRUE;
}

BOOL LayerExchangeDlg::ChangeBlockTableLayer(AcDbBlockTableRecord* pBTR, CReportCtrl* pMappingList, 
											 RgStringArray& LineTypePathList, AcDbDatabase* pDB,
											 int bCByLayer, int bLTByLayer, int bLWByLayer)
{
	try{
		AcDbBlockTableRecordIterator *pBR_Iterator = NULL;
		pBTR->newIterator(pBR_Iterator);
		for( ; !pBR_Iterator->done(); pBR_Iterator->step())
		{
			AcDbEntity* pEntity = NULL;
			pBR_Iterator->getEntity(pEntity, AcDb::kForWrite);
			if(!pEntity)
				continue;

			CString sCurLay = pEntity->layer();
		    
			int irow = 0;
			int CNT = pMappingList->GetItemCount();
			for(irow=0; irow<CNT; irow++)
			{
				CString sOldLay = pMappingList->GetItemText(irow, 0);
				CString sNewLay = pMappingList->GetItemText(irow, 1);
				if(sCurLay == sOldLay || sCurLay == sNewLay) // 레이어 테이블을 바꾸면 Entity는 이미 바뀌어 있기때문에.
				{
					CString sNewColor = pMappingList->GetItemText(irow, 2);
					CString sNewLt = pMappingList->GetItemText(irow, 3);
					CString sNewLw = pMappingList->GetItemText(irow, 4);

					pEntity->setLayer(sNewLay);
					if(bCByLayer == 1)
						pEntity->setColorIndex(AcCmEntityColor::kACIbyLayer);
					else{
						pEntity->setColorIndex((Adesk::UInt16)rg_atoi(sNewColor));
					}

					if(bLTByLayer == 1)
						pEntity->setLinetype(_T("ByLayer"));
					else{
						pEntity->setLinetype(sNewLt.GetBuffer(sNewLt.GetLength()-1));
					}

					if(bLWByLayer == 1)
						pEntity->setLineWeight(AcDb::kLnWtByLayer);
					else{	
						pEntity->setLineWeight(rg_GetLineWiehgt(sNewLw));
					}

				}
			}

			pEntity->close();
		}

		if(pBR_Iterator)
			delete pBR_Iterator; 
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("Change BlockTable Layer error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}

	return TRUE;
}

BOOL LayerExchangeDlg::ChangeLayer(AcDbDatabase* pDb, CString layname, CString newlayname, CString newcolor, 
							CString newlinetype, CString newlineweight, RgStringArray& LineTypePathList)
{
	try{
		Acad::ErrorStatus   es;

		AcDbLayerTable* pLT;

		if((es = pDb->getLayerTable(pLT, AcDb::kForRead)) != Acad::eOk) 
		{
			ads_alert(_T("레이어 테이블 가져오기 실패"));
			return FALSE;
		}
		
		AcDbLayerTableRecord* pLTR;
		if((es = pLT->getAt(layname.GetBuffer(layname.GetLength()-1), pLTR, AcDb::kForRead)) != Acad::eOk)
		{
			ads_alert(_T("레이어 테이블 레코드 가져오기 실패"));
			pLT->close();
			return FALSE;
		}

		es = pLTR->upgradeOpen();
	    
		if((es = pLTR->setName(newlayname.GetBuffer(newlayname.GetLength()-1))) != Acad::eOk)
		{
			acutPrintf (_T("레이어 이름 변환 실패"));  
			pLTR->close();
			pLT->close();
			return FALSE;
		}
		
		
		AcCmColor acol;
		acol.setColorIndex((Adesk::UInt16)rg_atoi(newcolor));
		pLTR->setColor(acol);
		
		AcDbObjectId linetypeId = rg_LoadLineType(pDb, newlinetype.GetBuffer(newlinetype.GetLength()-1), LineTypePathList);
		if(linetypeId != NULL)
			pLTR->setLinetypeObjectId(linetypeId);

		if(rg_isDigit(newlineweight))
			pLTR->setLineWeight((AcDb::LineWeight)(int)(rg_atof(newlineweight)*100));
		else
			pLTR->setLineWeight(AcDb::kLnWtByLwDefault);

		
		pLTR->close();
		pLT->close();
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("Change Layer error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}

	return TRUE;
}

void LayerExchangeDlg::OnOK()
{
	try{
		if(!ChangeLayerStart())
			return;
	}
	catch(TCHAR* szCause)
	{
		CString smessage = _T("Change Layer Start error\n\n");
		smessage += szCause;
		AfxMessageBox(smessage);
	}
	
	AfxMessageBox(_T("레이어를 변환했습니다. 생성경로에서 도면을 확인하세요"));

	CDialog::OnOK();
}

void LayerExchangeDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
}


