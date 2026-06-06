#ifndef __WORKPALETTE_MANAGER_H__
#define __WORKPALETTE_MANAGER_H__

#include "resource.h"
#include "WorkPalette.h"
#include "WorkPaletteSet.h"

//작업 팔레트 리스트 
class WorkPaletteList : public CList<WorkPalette*, WorkPalette*>
{
public:
	WorkPaletteList() { }
	~WorkPaletteList() { clear(); }
	
	//팔레트 추가
	void Append(UINT uId, CDialog* pDlg, CString _sName, WorkPaletteSet* pPalSet){
		WorkPalette* newWP = new WorkPalette();
		newWP->CreateNew(uId, pDlg, _sName, pPalSet);
		AddTail(newWP);
	}
	
	//팔레트에 메세지 전송
	void PostPaletteMessage(int index, UINT message, WPARAM wParam, LPARAM lParam)
	{
		POSITION pos = FindIndex(index);
		WorkPalette* pPalette = GetNext(pos);
		if(pPalette){
			pPalette->PostPaletteMessage(message, wParam, lParam);
		}
	}

	//팔레트 리스트 clear
	void clear(){
		// CustPalette와 해당 diallog는 PaletteSet이 삭제될때 ObjectARX가 삭제해줌 
		//POSITION pos = GetHeadPosition();
		//while(pos){
		//	WorkPalette* deldata = GetNext(pos);
		//	if(deldata)
		//		delete deldata;
		//}
		RemoveAll();
	}
};

class WorkPaletteMan
{
public:
	static WorkPaletteSet* _pWorkPalSet;  //작업 팔레트 셋
	static WorkPaletteList* _pWorkPalList;//작업 팔레트 리스트
	//static WorkPaletteMan Instance;       //작업 팔레트 관리자 인스턴스

	static CStringList _lstResentFiles;   //최근작업 팔레트에 사용되는 파일리스트
	
	enum SMODE{SM_HEAD=-1, SM_TAIL=-2};   //최근작업 팔레트에 사용되는 삽입 방법
public:
	WorkPaletteMan();
	~WorkPaletteMan();

public:
	static void Show(int iTab = -1); 
	static void SaveInfo(); 
	static void Clear();

public:
	//최근작업 팔레트에 파일 추가
	static bool RegResentFile(const TCHAR* pszFileName, int index = SM_HEAD);
	//최근 작업 팔레트에 파일 삭제
	static bool DelResentFile(const TCHAR* pszFileName); 
	//최근 작업 팔레트에 파일 리스트 가져오기
	static bool GetResentFile(CStringList& lstFiles); 
	//최근 작업 팔레트에 사용되는 파일 리스트 로드
	static bool LoadResentFile(); 
	//최근 작업 팔레트에 사용되는 파일 리스트 저장
	static bool SaveResentFile(); 
	//최근작업 팔레트에 선택된 파일 열기
	static bool OpenDoc(LPCTSTR lpctDPNE); 
	
	//팔레트에 메세지 보내기
	static void PostMessagePalette(int index, UINT message, WPARAM wParam=0, LPARAM lParam=0);
	//레이어 관리 팔레트에 레이어가 수정된것을 알리는 함수
	static void ModifyLayerToLayerDlg(const AcDbObject* db);
};

#endif 