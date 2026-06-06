// GfxCategoryManager.h: interface for the CGfxCategoryManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GFXCATEGORYMANAGER_H__F2CEE8B3_014D_11D2_83E4_0000B43382FE__INCLUDED_)
#define AFX_GFXCATEGORYMANAGER_H__F2CEE8B3_014D_11D2_83E4_0000B43382FE__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

enum { 
	fcFixedTextCategory = 0, 
	fcUserCategory, 
	fcTimeCategory, 
	fcVariableTextCategory, 
	fcNumericCategory 
};

class CGfxListCtrl;
class CGfxCategoryManager;

class CGfxCategoryManager  
{
public:
	class CGfxCategory
	{
	public:
		void Clear();
		void Init(const TCHAR *_cText, const double _dbMin, const double _dbMax);
		void Init(const TCHAR *_cText, const CTime _tmFrom, const CTime _tmTo);
		void Init(const TCHAR *_cText, const TCHAR *_cCategory);

		TCHAR	*cText;
		LONG_PTR	*pItems;	//-- by iknow... 2007.5.2 --// x64 Migration
		LONG_PTR	iItems;
		LONG_PTR	lKind;
		bool	bExpanded;

		TCHAR	*cCategory;
		double	dbMin;
		double	dbMax;
		CTime	tmFrom;
		CTime	tmTo;
	};

public:
	//-- by iknow... 2007.5.2 --// x64 Migration
	int  InsertNewItem(CGfxListCtrl *pList, const LONG_PTR lData);
	void RemoveCategoryItems(const int iCat, const int iIdx, CGfxListCtrl *pList);
	void FillCategoryItems(const int iCat, const int iIdx, CGfxListCtrl *pList);
	void InsertCategoryInList(CGfxListCtrl * const pList);
	int  IsListItemACategory(DWORD_PTR dwData);		//-- by iknow... 2007.5.2 --// x64 Migration
	void ResetList(CGfxListCtrl *pList);
	void SetupList(CGfxListCtrl *pList);
	void AddItemToCategory(const int _iCategory, const LONG_PTR dwData);
	//-- by iknow... 2006.5.9 --//
	int  AddCategory(const TCHAR *cText, const double dbMin, const double dbMax);
	//int  AddCategory(const TCHAR *cText, const dbMin, const dbMax);
	int  AddCategory(const TCHAR *cText, const CTime tmFrom, const CTime tmTo);
	int  AddCategory(const TCHAR *cText, const TCHAR *cCategory);
	int  FindCategory(const double dbVal);
	int  FindCategory(const CTime tmTime);
	int  FindCategory(const TCHAR *cText);

	//-- by iknow... 2007.5.2 --// x64 Migration
	void (CWnd::*m_fpCategoryFun)(CGfxCategoryManager * , LONG_PTR &);
	void (CWnd::*m_fpDaoCategoryFun)(CGfxCategoryManager *);

	//-- by iknow... 2007.5.2 --// x64 Migration
	void SetCategoryCallback(void (CWnd::*fpCategoryFun)(CGfxCategoryManager * , LONG_PTR &)) { m_fpCategoryFun = fpCategoryFun; };
	void SetDaoCategoryCallback(void (CWnd::*fpDaoCategoryFun)(CGfxCategoryManager *)) { m_fpDaoCategoryFun = fpDaoCategoryFun; };

	//	int		(__cdecl *m_fpCompareFun)(const void *elem1, const void *elem2);
	//	void	SetCompareCallback(int (__cdecl *fpCompareFun)(const void *, const void *)) { m_fpCompareFun = fpCompareFun; };

	CGfxCategoryManager();
	virtual ~CGfxCategoryManager();

	long iCategory;
	long lMode;
	LONG_PTR *pItems;	//-- by iknow... 2007.5.2 --// x64 Migration
	long iItems;

	CGfxCategory *pCategory;

	CWnd *pCallBackOwner;

};

#endif // !defined(AFX_GFXCATEGORYMANAGER_H__F2CEE8B3_014D_11D2_83E4_0000B43382FE__INCLUDED_)
