// StdTree.cpp : implementation file
//

#include "StdAfx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "StdTree.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStdTree

CStdTree::CStdTree()
{
}

CStdTree::~CStdTree()
{
}


BEGIN_MESSAGE_MAP(CStdTree, CTreeCtrl)
	//{{AFX_MSG_MAP(CStdTree)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStdTree message handlers


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지... 
void CStdTree::Load(LPCTSTR lpctDPNE)
{
	CFileFind ff;
	if(ff.FindFile(lpctDPNE) <= 0) return;

	char buf[255]={0}, tmp[255]={0};
	FILE *fp;
	fp = _tfopen(lpctDPNE, _T("r"));
	while(!feof(fp))
	{
		stdData data;
		memset(buf, 0, sizeof(buf)); 
		fgets(buf, 255, fp); 

		if (strlen(buf)==0 || buf[0]==' ')		break;	//-- by iknow... 2006.6.8 --// 	공백으로 리스트가 잘못표시되는 문제수정

		PopChar2(buf, tmp);
		data.sClass1=CA2T(tmp);		 //data.sClass1.Format(_T("%s"), tmp); 

		PopChar2(buf, tmp);
		data.sClass2=CA2T(tmp);		 //data.sClass2.Format(_T("%s"), tmp);

		PopChar2(buf, tmp);
		data.sCompanyName=CA2T(tmp);		 //data.sCompanyName.Format(_T("%s"), tmp); 

		PopChar2(buf, tmp);
		data.sProductName=CA2T(tmp);		 //data.sProductName.Format(_T("%s"), tmp); 

		PopChar2(buf, tmp);
		data.sStandard=CA2T(tmp);		 //data.sStandard.Format(_T("%s"), tmp); 

		PopChar2(buf, tmp);
		data.sDescription=CA2T(tmp);		 //data.sDescription.Format(_T("%s"), tmp); 

		PopChar2(buf, tmp);
		data.sNote=CA2T(tmp);		 //data.sNote.Format(_T("%s"), tmp); 

		// 제약조건
		if(data.sClass1.IsEmpty() || data.sClass2.IsEmpty() || data.sStandard.IsEmpty())
			continue;

		m_list.AddTail(data);
	}
	fclose(fp);

	UpdateTree();
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
bool CStdTree::PopChar2(char str[], char ret[])
{
	int len=(int)strlen(str); 
	if(len<1)return false;
	int index=-1;
	bool bPop=false;

	char temp[255] = {0};
	memset(temp, 0, sizeof(temp));	//-- by iknow... 2006.5.25 --//	strset(temp, _T('\0'));

	for(int i=0; i<len; i++)
	{
		if(str[i] != _T(',')  && str[i] != '\x00A')
		{ 
			temp[++index] = str[i];
			bPop=true;
		}
		else
			if(bPop){
				strcpy(ret, temp);
				// Trim Source String.
				memset(temp, 0, sizeof(temp));	//-- by iknow... 2006.5.25 --// strset(temp, _T('\0'));
				memcpy(temp, &str[i], len-i);
				strcpy(str, temp);
				return true;
			}
	}
	if(temp[0] != _T('\0'))
	{ 
		strcpy(ret, temp); 
		return true;
	}
	return false;
}

void CStdTree::UpdateTree()
{
	DeleteAllItems();
	
	CTreeCtrl &tc = *(CTreeCtrl*) this;

	// Set tree control styles
	LONG_PTR style = GetWindowLongPtr(tc.m_hWnd,GWL_STYLE);	//-- by iknow... 2007.5.2 --// x64 Migration
	style |= (TVS_HASLINES | TVS_LINESATROOT | TVS_HASBUTTONS | 
			TVS_SHOWSELALWAYS | TVS_DISABLEDRAGDROP);
	SetWindowLongPtr(tc.m_hWnd,GWL_STYLE,style);	//-- by iknow... 2007.5.2 --// x64 Migration

	// List정보를 Tree에 설정한다.
	// 1. Root Node 추가
	HTREEITEM hC1, hC2, hC3;
	HTREEITEM h = tc.InsertItem(_T("철골부재")); 

	// 2. 1차 Tree생성
	POSITION pos  = m_list.GetHeadPosition();
	if(!pos) return;
	while(pos){
		stdData *pData = &(stdData&) m_list.GetNext(pos);
		hC1=hC2=hC3=NULL;
		hC1 = Inset_Item(h, *pData, 1);
		if(hC1 == NULL) return;
		hC2 = Inset_Item(hC1, *pData, 2);
		if(hC2 == NULL) return;
		hC3 = Inset_Item(hC2, *pData, 3);
		if(hC3 == NULL) return;
	}
}

// Tree의 하부 Node에 없으면 추가한다.
HTREEITEM CStdTree::Inset_Item(HTREEITEM hParent, stdData &data, int nth)
{
	int nIcon=0;
	int nIconTerm=0;
	HTREEITEM hRet;
	CTreeCtrl &tc = *(CTreeCtrl*) this;
	LPCTSTR lpName;
	if(nth == 1){		// 형강
		lpName = data.sClass1.GetBuffer(0);
		if(data.sClass1.CompareNoCase(_T("H형강")) ==0) 
			nIcon = 1;
		else if(data.sClass1.CompareNoCase(_T("I형강")) ==0) 
			nIcon = 2;
		else if(data.sClass1.CompareNoCase(_T("LH형강")) ==0) 
			nIcon = 3;
//-- by iknow... 2005.11.28 --//
		//else
		//	nIcon = 4;
//
	}
	nIconTerm = 4;
	if(nth == 2){		// KS/JS/AS
		lpName = data.sClass2.GetBuffer(0);
		if(data.sClass2.CompareNoCase(_T("KS")) ==0) 
			nIcon = 1+nIconTerm;
		else if(data.sClass2.CompareNoCase(_T("JS")) ==0) 
			nIcon = 2+nIconTerm;
		else if(data.sClass2.CompareNoCase(_T("AS")) ==0) 
			nIcon = 3+nIconTerm;
//-- by iknow... 2005.11.28 --//
		//else
		//	nIcon = 4+nIconTerm;
//
	}
	nIconTerm = 8;
	if(nth == 3){		// 회사
		lpName = data.sCompanyName.GetBuffer(0);
			nIcon = 1+nIconTerm;
	}

	// 아무것도 존재하지 않으면 바로 추가한다.
	if(!tc.ItemHasChildren(hParent)){
		hRet =tc.InsertItem(TVIF_IMAGE |TVIF_SELECTEDIMAGE | TVIF_TEXT | TVIF_PARAM,
		lpName, nIcon, nIcon, 0, 0, nth==3?1:0, hParent, NULL);
		if(hParent == GetRootItem())
			tc.Expand(hParent,TVE_EXPAND);
		return hRet;
	}
	// 모두 검색했는데 같은게 없다면 신규로 추가한다.
	if (!IsContain(hParent, lpName, hRet)){
		hRet =tc.InsertItem(TVIF_IMAGE |TVIF_SELECTEDIMAGE | TVIF_TEXT | TVIF_PARAM,
			lpName, nIcon, nIcon, 0, 0, nth==3?1:0, hParent, NULL);
		//tc.Expand(hParent,TVE_EXPAND);
		return hRet;
	}
	return hRet;
}

bool CStdTree::IsContain(HTREEITEM hItem, LPCTSTR lpctName)
{
	HTREEITEM hCurItem;
	return IsContain(hItem, lpctName, hCurItem);
}

bool CStdTree::IsContain(HTREEITEM hItem, LPCTSTR lpctName, HTREEITEM &hCurItem)
{
	CTreeCtrl &tc = *(CTreeCtrl*) this;
	if(!tc.ItemHasChildren(hItem)) return false;

	HTREEITEM hChildItem = tc.GetChildItem(hItem);
	HTREEITEM hTempItem;
	// 맨처음 한번 해야 된다.
	if(GetItemText(hChildItem).CompareNoCase(lpctName) == 0){
		hCurItem = hChildItem;
		return true;
	}
	while(hChildItem != NULL){
		hTempItem = tc.GetNextItem(hChildItem, TVGN_NEXT);
		if(GetItemText(hTempItem).CompareNoCase(lpctName) == 0){
			hCurItem = hChildItem;
			return true;
		}
		hChildItem = hTempItem;
	}

	hCurItem = NULL;
	return false;
}
