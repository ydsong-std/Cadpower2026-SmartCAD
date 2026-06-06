#include "StdAfx.h"
#include "WorkPaletteMan.h"
#include "WorkSelectDlg.h"
#include "WorkHistoryDlg.h"
#include "WorkLayerDlg.h"
#include "LegalPaletteDlg.h"

#define	RESENTFILE	_T("WorkPanel.info")   

WorkPaletteSet* WorkPaletteMan::_pWorkPalSet = NULL;
WorkPaletteList* WorkPaletteMan::_pWorkPalList = NULL;;
//WorkPaletteMan WorkPaletteMan::Instance;
CStringList WorkPaletteMan::_lstResentFiles;

WorkPaletteMan::WorkPaletteMan()	
{

}

WorkPaletteMan::~WorkPaletteMan()	
{
	
}

void WorkPaletteMan::Clear()
{
	//팔레트 셋 삭제
	if(_pWorkPalSet){
		delete _pWorkPalSet;
		_pWorkPalSet = NULL;
	}

	//팔레트 리스트 삭제
	if(_pWorkPalList){
		_pWorkPalList->clear();	
		delete _pWorkPalList;
		_pWorkPalList = NULL;
	}
}

//////////////////////////////////////////////////////////////////////////
//작업 팔레트 보이기
void WorkPaletteMan::Show(int iTab)
{
	if(_pWorkPalSet == NULL)
	{
		//최근 작업 팔레트에 사용될 파일 리스트 로드
		LoadResentFile();

		//팔레트 셋 정보 로드
		TCHAR szPath[_MAX_PATH];  
		_tcscpy(szPath, acpxDataLocation(8) + _T("\\"));  
		_tcscat(szPath, RESENTFILE);  

		BOOL bIsFloating, bAutoRollup;
		int nOpacity, nActiveTab, nBarLoc;
		DWORD dwDockStyle;
		CRect rcRect;
		_LoadPro(_T("PaletteSetInfo"), _T("bIsFloating"), bIsFloating, FALSE, szPath);
		_LoadPro(_T("PaletteSetInfo"), _T("rcRect"), rcRect, _T("(0,0,200,300)"), szPath);	
		_LoadPro(_T("PaletteSetInfo"), _T("bAutoRollup"), bAutoRollup, FALSE, szPath);
		_LoadPro(_T("PaletteSetInfo"), _T("nOpacity"), nOpacity, 100, szPath);
		_LoadPro(_T("PaletteSetInfo"), _T("nActiveTab"), nActiveTab, 0, szPath);
		_LoadPro(_T("PaletteSetInfo"), _T("dwDockStyle"), dwDockStyle, CBRS_ALIGN_LEFT|CBRS_ALIGN_RIGHT, szPath);
		_LoadPro(_T("PaletteSetInfo"), _T("nBarLoc"), nBarLoc, 0, szPath);

		if(rcRect.Width() < 100 || rcRect.Width() > 1000){
			rcRect = CRect(0, 0, 200, 300);
		}		

		//팔레트 셋 생성
		_pWorkPalSet = new WorkPaletteSet(_T("작업 팔레트"), rcRect);
		//팔레트 리스트 생성
		if(_pWorkPalList == NULL)
			_pWorkPalList = new WorkPaletteList();

		//팔레트 셋 정보 설정
		_pWorkPalSet->m_pPaletteSet->SetAutoRollup(bAutoRollup);
		_pWorkPalSet->m_pPaletteSet->SetOpacity(nOpacity);

		//팔레트 생성 및 추가
		_pWorkPalList->Append(WorkHistoryDlg::IDD, new WorkHistoryDlg, _T("작업 내역"), _pWorkPalSet);
		_pWorkPalList->Append(WorkSelectDlg::IDD, new WorkSelectDlg, _T("선택 툴"), _pWorkPalSet);
		_pWorkPalList->Append(WorkLayerDlg::IDD, new WorkLayerDlg, _T("레이어 관리"), _pWorkPalSet);
		_pWorkPalList->Append(CLegalPaletteDlg::IDD, new CLegalPaletteDlg, _T("건축행정"), _pWorkPalSet);

		_pWorkPalSet->m_pPaletteSet->SetActivePalette(nActiveTab);

		_pWorkPalSet->EnableDocking(dwDockStyle);
		_pWorkPalSet->RestoreControlBar();
		
		if (bIsFloating)
		{
			CRuntimeClass* pCurrentFloatingFrameClass=AdUiSetFloatingFrameClass(AdUiGetRegisteredPaletteSetFloatingFrameClass());
			acedGetAcadFrame()->FloatControlBar(_pWorkPalSet->m_pPaletteSet, rcRect.TopLeft());
			AdUiSetFloatingFrameClass(pCurrentFloatingFrameClass);

			_pWorkPalSet->m_pPaletteSet->SetTitleBarLocation((CAdUiPaletteSet::AdUiTitleBarLocation)nBarLoc);
		}
	}

	//팔레트 셋 보이기
	if(0 <= iTab && iTab < _pWorkPalList->GetCount()){
		_pWorkPalSet->m_pPaletteSet->SetActivePalette(iTab);
	}
		
	acedGetAcadFrame()->ShowControlBar(_pWorkPalSet->m_pPaletteSet, TRUE, FALSE);
}

//////////////////////////////////////////////////////////////////////////
//작업 팔레트 숨기기
void WorkPaletteMan::SaveInfo()
{
	//if (_pWorkPalSet==NULL || _pWorkPalSet->m_pPaletteSet==NULL) return;
	
	//최근 작업 팔레트에 사용될 파일 리스트 저장
	SaveResentFile();

	////작업 팔레트 셋 정보 저장
	//TCHAR szPath[_MAX_PATH];  
	//_tcscpy(szPath, acpxDataLocation(8) + _T("\\"));  
	//_tcscat(szPath, RESENTFILE);  

	//BOOL bIsFloating = _pWorkPalSet->m_pPaletteSet->IsFloating();
	//CRect rect;
	//if (bIsFloating)
	//	_pWorkPalSet->m_pPaletteSet->GetFloatingRect(&rect);
	//else
	//	_pWorkPalSet->m_pPaletteSet->GetWindowRect(&rect);

	//_SavePro(_T("PaletteSetInfo"), _T("bIsFloating"), bIsFloating, szPath);
	//_SavePro(_T("PaletteSetInfo"), _T("rcRect"), rect, szPath);
	//_SavePro(_T("PaletteSetInfo"), _T("bAutoRollup"), _pWorkPalSet->GetAutoRollup(), szPath);
	//_SavePro(_T("PaletteSetInfo"), _T("nOpacity"), _pWorkPalSet->GetOpacity(), szPath);
	//_SavePro(_T("PaletteSetInfo"), _T("nActiveTab"), _pWorkPalSet->GetActivePaletteTabIndex(), szPath);
	//_SavePro(_T("PaletteSetInfo"), _T("dwDockStyle"), _pWorkPalSet->GetDockStyle(), szPath);
	//_SavePro(_T("PaletteSetInfo"), _T("nBarLoc"), (int)_pWorkPalSet->TitleBarLocation(), szPath);

	//팔레트 셋 숨기기
	//acedGetAcadFrame()->ShowControlBar(_pWorkPalSet->m_pPaletteSet, FALSE, FALSE); 
}

//////////////////////////////////////////////////////////////////////////
//작업 내역 WorkHistoryDlg 팔레트에 파일 추가
bool WorkPaletteMan::RegResentFile(const TCHAR* pszFileName, int index)  
{
	if (_tcsstr(pszFileName, _T("\\")) == NULL) return false;                   

	POSITION pos = _lstResentFiles.GetHeadPosition();
	while (pos) {
		POSITION oldPos = pos;
		if (_tcsicmp(pszFileName, _lstResentFiles.GetNext(pos)) == 0)  
			_lstResentFiles.RemoveAt(oldPos);
	}

	if(index == SM_HEAD)
		_lstResentFiles.AddHead(pszFileName);
	else if(index == SM_TAIL)
		_lstResentFiles.AddTail(pszFileName);
	else
	{
		if(index < 0 || index >= _lstResentFiles.GetCount())
			return false;

		POSITION pos = _lstResentFiles.FindIndex(index);
		_lstResentFiles.InsertBefore(pos, pszFileName);
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////
//작업 내역 WorkHistoryDlg 팔레트에 파일 삭제
bool WorkPaletteMan::DelResentFile(const TCHAR* pszFileName)
{
	if (_tcsstr(pszFileName, _T("\\")) == NULL) return false;                   

	POSITION pos = _lstResentFiles.GetHeadPosition();
	while (pos) {
		POSITION oldPos = pos;
		if (_tcsicmp(pszFileName, _lstResentFiles.GetNext(pos)) == 0)  
			_lstResentFiles.RemoveAt(oldPos);
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////
//작업 내역 WorkHistoryDlg 팔레트에 파일 리스트 가져오기
bool WorkPaletteMan::GetResentFile(CStringList& lstFiles)
{
	lstFiles.RemoveAll();

	lstFiles.AddTail(&_lstResentFiles);

	return true;
}

//////////////////////////////////////////////////////////////////////////
//작업 내역 WorkHistoryDlg 팔레트에 파일 리스트 읽기
bool WorkPaletteMan::LoadResentFile()
{
	_lstResentFiles.RemoveAll();

	TCHAR szPath[_MAX_PATH];  
	_tcscpy(szPath, acpxDataLocation(8) + _T("\\"));  
	_tcscat(szPath, RESENTFILE);  

	int nCount;
	_LoadPro(_T("RecentFiles"), _T("count"), nCount, 0, szPath); 

	TCHAR key[8], buf[_MAX_PATH];  
	for (int i=0; i<nCount; i++) {
		_stprintf(key, _T("data%d"), i+1);   
		_LoadPro(_T("RecentFiles"), key, buf, _T(""), szPath);   
		if (_tcslen(buf)>0) _lstResentFiles.AddTail(buf); 
		//ads_printf(_T("%s"), buf);
	}  
	//ads_printf(_T("%d"), _lstResentFiles.GetCount());

	return true;
}

//////////////////////////////////////////////////////////////////////////
//작업 내역 WorkHistoryDlg 팔레트에 파일 리스트 저장
bool WorkPaletteMan::SaveResentFile()
{
	int nCount = _lstResentFiles.GetCount();
	if (nCount < 1) return false;

	TCHAR szPath[_MAX_PATH]; 
	_tcscpy(szPath, acpxDataLocation(8) + _T("\\")); 
	_tcscat(szPath, RESENTFILE); 

	_SavePro(_T("RecentFiles"), _T("count"), nCount, szPath); 

	int i=0;
	TCHAR key[8]; 
	POSITION pos = _lstResentFiles.GetHeadPosition();
	while (pos) {
		_stprintf(key, _T("data%d"), i+1); 
		CString temp = _lstResentFiles.GetNext(pos); 
		_SavePro(_T("RecentFiles"), key, temp, szPath);
		i++;
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////
//작업 내역 WorkHistoryDlg 팔레트에서 선택된 파일 열기
bool WorkPaletteMan::OpenDoc(LPCTSTR lpctDPNE)
{
    AcApDocumentIterator* pDocIter = acDocManager->newAcApDocumentIterator();
	if (pDocIter) {
		AcApDocument* pDoc;
		for ( ; !pDocIter->done(); pDocIter->step()) {
			pDoc = pDocIter->document();
			if (_tcsicmp(lpctDPNE, pDoc->fileName()) == 0) {   
				acDocManager->activateDocument(pDoc);
				delete pDocIter;
				return true;
			}
		}

		delete pDocIter;
	}

    Acad::ErrorStatus st = acDocManager->appContextOpenDocument(lpctDPNE);

	return true;
}

//////////////////////////////////////////////////////////////////////////
//팔레트에 메시지 보내기 index : 팔레트 리스트의 index
void WorkPaletteMan::PostMessagePalette(int index, UINT message, WPARAM wParam, LPARAM lParam)
{
	if(_pWorkPalSet != NULL)
	{
		if(_pWorkPalList->GetCount() >= index+1){
			_pWorkPalList->PostPaletteMessage(index, message, wParam, lParam);
		}
	}
}

//////////////////////////////////////////////////////////////////////////
//AutoCAD에서 레이어 정보가 수정 되었을때 레이어 관리 팔레트 수정
void WorkPaletteMan::ModifyLayerToLayerDlg(const AcDbObject* dbObj)
{
	if(_pWorkPalSet != NULL)
	{
		if(_pWorkPalList->GetCount() >= 3){
			POSITION pos = _pWorkPalList->FindIndex(2);
			if(pos){
				WorkPalette* pWP = _pWorkPalList->GetAt(pos);
				if(pWP && pWP->m_pPalette && pWP->m_pPalette->m_pDlg)
					((WorkLayerDlg*)pWP->m_pPalette->m_pDlg)->ModifyLayerMessage(dbObj);
			}
		}
	}
}