// RG_TreeCtrlExt.cpp : implementation file
//
#include "stdafx.h"
//#include "RG_TreeCtrlExt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// NsTreeCtrlExt

RgTreeCtrlExt::RgTreeCtrlExt()
{
}

RgTreeCtrlExt::~RgTreeCtrlExt()
{
}


BEGIN_MESSAGE_MAP(RgTreeCtrlExt, CTreeCtrl)
	//{{AFX_MSG_MAP(RgTreeCtrlExt)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NsTreeCtrlExt message handlers

//---------------------------------------
//--- 트리를 만든다
//---------------------------------------
HTREEITEM RgTreeCtrlExt::makeTree(LPCTSTR pszPost, LPCTSTR pszText, int image, int selimage, BOOL child)
{
	TV_ITEM tvItem;
	tvItem.cchTextMax = 50;
	tvItem.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
	TV_INSERTSTRUCT tvInsert;
	tvInsert.item = tvItem;

	return makeTree(tvInsert, pszPost, pszText, image, selimage, child);
}

HTREEITEM RgTreeCtrlExt::makeTree(TV_INSERTSTRUCT &tvInsert, 
							LPCTSTR pszPost, LPCTSTR pszText, int image, int selimage, BOOL child)
{
	tvInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
	if (child){
		tvInsert.item.mask |= TVIF_CHILDREN;
		tvInsert.item.cChildren = 1;
		}

	tvInsert.item.iImage = image;
	tvInsert.item.iSelectedImage = selimage;

	int ilen = _tcslen(pszPost);
	tvInsert.hInsertAfter = TVI_LAST;
	if (ilen==1) //----- ROOT 일때
		tvInsert.hParent = TVI_ROOT;
	else
		tvInsert.hParent = GetIndexItem(pszPost, ilen-1);
	tvInsert.item.pszText = (TCHAR *)pszText;

	return InsertItem(&tvInsert);
}

//-------------------------------------------------------------------------
//--- 위치 정보부터 최종 아이템을 알아낸다.
//---
HTREEITEM RgTreeCtrlExt::GetIndexItem(LPCTSTR pszPost, int ilen)
{
	int num;
	int icnt = _tcslen(pszPost);
	if (ilen!=-1)
		icnt = ilen;

	HTREEITEM hitem = GetRootItem();
	for (int in=1; in<=icnt; in++){
		if (in>1)
			hitem = GetChildItem(hitem);
		CString str = pszPost[in-1];
		num = rg_atoi(str);
		for (int i=1; i<num; i++)
			hitem = GetNextItem(hitem, TVGN_NEXT);
		}

	return hitem;
}

//-------------------------------------------------------------------------
//--- 루트에서부터 아이템의 전체경로 Path를 알아낸다.
//---
int RgTreeCtrlExt::GetPath(HTREEITEM hitem, CString &sPath, TCHAR split)
{
	CString stmp1, stmp2;
	sPath="";
	int iroot=0;

	while(TRUE){
		iroot++;
		stmp1 = GetItemText(hitem);
		stmp2 = sPath;
		sPath.Format(_T("%c%s%s"), split, stmp1, stmp2);

		hitem = GetNextItem(hitem, TVGN_PARENT);  //--- 부모로 이동
		if (hitem==NULL)
			break;
		}

	int len = sPath.GetLength();
	sPath = sPath.Right(len-1);
	return iroot;
}

//-------------------------------------------------------------------------
//--- 주어진 위치정보로 부터 전체 경로를 알아낸다.
//---
CString RgTreeCtrlExt::GetPath(LPCTSTR pszPost)
{
	//---- "111"의 위치로부터 해당 아이템을 얻는다.
	HTREEITEM hitem = GetIndexItem(pszPost);

	CString sPath;
	GetPath(hitem, sPath);
	return sPath;
}

//-------------------------------------------------------------------------
//--- 주어진 위치정보로 부터 해당 아이템의 문자를 알아낸다.
//---
CString RgTreeCtrlExt::GetName(LPCTSTR pszPost)
{
	//---- "111"의 위치로부터 해당 아이템을 얻는다.
	HTREEITEM hitem = GetIndexItem(pszPost);

	CString sName;
	sName = GetItemText(hitem);
	return sName;
}

//-------------------------------------------------------------------------
//--- hitem 으로부터 루트에서부터 전체경로 위치를 알아낸다.
//---
void RgTreeCtrlExt::GetPosition(HTREEITEM hitem, CString &sPost)
{
	CString stemp;
	int num;
	sPost="";

	while(TRUE){
		num = GetBrotherIndex(hitem);
		stemp = sPost;
		sPost.Format(_T("%s%s"), rg_itoa(num), stemp);

		hitem = GetNextItem(hitem, TVGN_PARENT);  //--- 부모로 이동
		if (hitem==NULL)
			break;
		}
}

//-------------------------------------------------------------------------
//---   주어진 이름의 자식 아이템을 얻는다. 
//---   ROOT : TVI_ROOT
int RgTreeCtrlExt::GetChildItemCount(HTREEITEM hParent)
{
	int index=0;
	HTREEITEM hitem = GetChildItem(hParent);
	if (!hitem)
		return 0;

	while(hitem)
	{
		index++;
		hitem = GetNextItem(hitem, TVGN_NEXT);
	}
	return index;
}


//-------------------------------------------------------------------------
//---   주어진 이름의 자식 아이템을 얻는다. 
//---
HTREEITEM RgTreeCtrlExt::GetChildItemFrom(HTREEITEM hitem, LPCTSTR sName)
{
	//---- 첫번째 자식 
	hitem = GetChildItem(hitem);

	CString str;
	CString strName = sName;
	strName.MakeLower();

	while(hitem){
		str = GetItemText(hitem);
		str.MakeLower();
		if (str==strName)
			break;
		hitem = GetNextItem(hitem, TVGN_NEXT);
		}

	return hitem;
}


//-------------------------------------------------------------------------
//--- 제일 위에 있는 부모를 알아낸다.
//
HTREEITEM RgTreeCtrlExt::GetRootBrother(HTREEITEM hitem)
{
	while(TRUE){
		HTREEITEM parent = GetNextItem(hitem, TVGN_PARENT);   //--- 부모
		if (!parent)
			return hitem;
		hitem = parent;
		}
}


//-------------------------------------------------------------------------
//--- 같은 형제중 첫번째 형제를 알아낸다.
//---
HTREEITEM RgTreeCtrlExt::GetFirstBrother(HTREEITEM hitem)
{
	HTREEITEM parent = GetNextItem(hitem, TVGN_PARENT);   //--- 부모
	HTREEITEM brother = GetNextItem(parent, TVGN_CHILD);  //--- 첫번째 형제

	return brother;
}

//-------------------------------------------------------------------------
//--- 같은 형제중 몇번째인지를 알아낸다.
//--- 1 base number
int RgTreeCtrlExt::GetBrotherIndex(HTREEITEM hitem)
{
	HTREEITEM brother = GetFirstBrother(hitem);

	int num;
	for (num=1; TRUE ; num++){
		if (brother==hitem)
			break;
		brother = GetNextItem(brother, TVGN_NEXT);
		}
	return num;
}

//-------------------------------------------------------------------------
//--- 지정하는 index번째의 형제를 얻는다.
//---
HTREEITEM RgTreeCtrlExt::GetBrotherItem(HTREEITEM parent, int index)
{
	HTREEITEM brother = GetNextItem(parent, TVGN_CHILD);   //--- 첫번째 형제

	for (int in=1; in<index; in++){
		brother = GetNextItem(brother, TVGN_NEXT);
		if (!brother)
			return NULL;
		}
	return brother;
}


//-------------------------------------------------------------------------
//--- 주어진 경로패스로 HTREEITEM을 알아낸다.
//---
HTREEITEM RgTreeCtrlExt::GetItemFromPath(CString sPath)
{
	if (sPath.Right(1)!=_T("\\"))
		sPath += _T("\\");
	HTREEITEM hitem = TVI_ROOT;

	CString sName, spost = _T("");
	for (int in=0; true; in++)
	{
		int ispt = sPath.Find(_T('\\'));
		if (ispt==-1)
			break;
		sName = sPath.Left( ispt );
		sPath = sPath.Right( sPath.GetLength() -ispt -1 );
		hitem = GetChildItemFrom(hitem, sName);
	}
	return hitem;
}


//-------------------------------------------------------------------------
//--- 주어진 경로패스로 Index Position을 알아낸다.
//---
CString RgTreeCtrlExt::GetItemIndexFromPath(CString sPath)
{
	if (sPath.Right(1)!=_T("\\"))
		sPath += _T("\\");
	HTREEITEM hitem = TVI_ROOT;

	CString sName, spost = _T("");
	for (int in=0; true; in++)
	{
		int ispt = sPath.Find(_T('\\'));
		if (ispt==-1)
			break;
		sName = sPath.Left( ispt );
		sPath = sPath.Right( sPath.GetLength() -ispt -1 );
		hitem = GetChildItemFrom(hitem, sName);
		int ipos = GetBrotherIndex(hitem);
		spost.Insert(spost.GetLength()+1, rg_itoa(ipos));
	}

	return spost;
}



//-------------------------------------------------------------------------
//--- 부모 아이템을 Select한다.
//---
HTREEITEM RgTreeCtrlExt::SelectParentItem(HTREEITEM hitem)
{
//	HTREEITEM hitem = GetSelectedItem(); //--- 현재 선택된 아이템

	hitem = GetParentItem(hitem);
	if (hitem)
		SelectItem(hitem);
	return hitem;
}

//-------------------------------------------------------------------------
//--- 지정하는 Position의 아이템을 Select한다.
//---
HTREEITEM RgTreeCtrlExt::SelectIndexItem(LPCTSTR pszPost)
{
	HTREEITEM hitem = GetRootItem();
	int icnt = _tcslen(pszPost);
	int num;
	for (int in=1; in<=icnt; in++){
		if (in>1)
			hitem = GetChildItem(hitem);
		CString str = pszPost[in-1];
		num = rg_atoi(str);
		for (int i=1; i<num; i++)
			hitem = GetNextItem(hitem, TVGN_NEXT);
		Expand(hitem, TVE_EXPAND);
		}

	if (hitem){
		SelectItem(hitem);
		}
	return hitem;
}

//-------------------------------------------------------------------------
//--- 지정하는 경로패스로 아이템을 Select한다.
//---
HTREEITEM RgTreeCtrlExt::SelectPathItem(CString sPath, BOOL bExpand, BOOL bSelect)
{
	if (sPath.Right(1)!=_T("\\"))
		sPath += _T("\\");
	HTREEITEM hitem = TVI_ROOT;

	CString sName, spost = "";
	for (int in=0; true; in++){
		int ispt = sPath.Find('\\');
		if (ispt==-1)
			break;
		sName = sPath.Left( ispt );
		sPath = sPath.Right( sPath.GetLength() -ispt -1 );
		Expand(hitem, TVE_EXPAND);
		hitem = GetChildItemFrom(hitem, sName);
		}

	if (hitem)
	{
		if (bExpand)
			Expand(hitem, TVE_EXPAND);
		if (bSelect)
			SelectItem(hitem);
	}
	return hitem;
}

void RgTreeCtrlExt::EnsureVisibleChildItem(HTREEITEM hitem)
{
	HTREEITEM hChild = GetChildItem(hitem);
	while (hChild != NULL && GetFirstVisibleItem() != hitem)
	{
		EnsureVisible(hChild);
		hChild = GetNextSiblingItem(hChild);
	}
}

void RgTreeCtrlExt::MakeChildrenState(HTREEITEM hitem)
{
	TVITEM item;
	item.hItem = hitem;
	item.mask = TVIF_HANDLE | TVIF_CHILDREN;
	item.cChildren = 1;
	SetItem(&item);
}

