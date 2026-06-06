// GfxColumnManager.h: interface for the CGfxColumnManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GFXCOLUMNMANAGER_H__BA849A59_FED4_11D1_83D4_0000B43382FE__INCLUDED_)
#define AFX_GFXCOLUMNMANAGER_H__BA849A59_FED4_11D1_83D4_0000B43382FE__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

//-- by iknow... 2007.4.20 --// x64 Migration... dao °È¾î³»±â
//#include <afxdao.h> 

class CGfxListCtrl;

class CGfxColumnManager  
{
public:
	CGfxColumnManager();
	CGfxColumnManager(const CGfxColumnManager* p);
	virtual ~CGfxColumnManager();

	int  DefineColumn(const int		iId,					// index number
					  const TCHAR*	cText,					// title text	
					  const TCHAR*	cTextDt = NULL,			// title descript	
					  const int		iAlign = LVCFMT_LEFT,	// format
					  const int		iWidth = 80,			// width
					  DWORD			dwData = 0,				// condition GfxListCtrl.h
					  const int		iImage = -1,			// image
					  const TCHAR*	cDescr = NULL);	

public:
	bool LinkRecordset(const int iId, 
					   CDaoRecordset* ps, 
					   const int iLnk, 
					   const int iTxtLnk);

	bool IsDefColumn(const int iId) const;
	int  FindColumnById(const int iId) const;
	bool CustomizeColumn(CGfxListCtrl* pList, CWnd* pParent = NULL);
	bool SetupColumnData(CGfxListCtrl* pList, const bool bNeedOwnerDraw = false);
	bool RetrieveColumnData(CGfxListCtrl* pList);
	bool DefineDefaultColumns(const int iCount, const int* iCols);
	void ReadFromProfile(HKEY hKey, const TCHAR* pszSubKey);	
	void WriteToProfile(HKEY hKey, const TCHAR* pszSubKey);	

	class CGfxColumn
	{
	public:
		void Clear();
		void Init(const int _iId, 
				  const TCHAR* _cText,	
				  const TCHAR* _cTextDt,	
				  const int _iAlign, 
				  const int _iWidth, 
				  DWORD _dwData, 
				  const int _iImage, 
				  const TCHAR* _cDescr);	

		CGfxColumn();
		virtual ~CGfxColumn();

		int		iId;
		int		iAlign;
		int		iWidth;
		int		iImage;
		DWORD	dwData;
		TCHAR*	cText;	
		TCHAR*	cTextDt;	
		TCHAR*	cDescr;	

		CDaoRecordset*  pSet;
		int				iLinkField;
		int				iTextField;
	};

	int			 iColumnData;
	CGfxColumn*  pColumnData;

	int			 iDefColumn;
	int*		 pDefColumn;

private:
	BOOL SaveRegKeyInt(HKEY hKey_p, LPCTSTR pszSubKey_p, LPCTSTR pszValueName_p,
					   int Value_p);
	int  ReadRegKeyInt(HKEY hKey_p, LPCTSTR pszSubKey_p, LPCTSTR pszValueName_p,
					   int DefaultValue_p);
	BOOL SaveRegKeyStr(HKEY hKey_p, LPCTSTR pszSubKey_p, LPCTSTR pszValueName_p,
					   TCHAR *Value_p);	
	CString ReadRegKeyStr(HKEY hKey_p, LPCTSTR pszSubKey_p, LPCTSTR pszValueName_p,
					   TCHAR *DefaultValue_p);	

};

#endif // !defined(AFX_GFXCOLUMNMANAGER_H__BA849A59_FED4_11D1_83D4_0000B43382FE__INCLUDED_)
