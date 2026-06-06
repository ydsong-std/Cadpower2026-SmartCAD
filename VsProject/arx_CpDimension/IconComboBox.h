#ifndef __ICONCOMBOBOX_H__
#define __ICONCOMBOBOX_H__


class IconComboBox : public CComboBox
{
public:

	int	AddIcon(const TCHAR* szIcon, const TCHAR* szText);	
	int InsertIcon(int nIndex, UINT nIconID);
	int DeleteIcon(int nIndex);

	const TCHAR* GetCurSelIcon();	
	bool SetCurSelIcon(const TCHAR* szIcon);		

	int  AddString(LPCTSTR lpszString);
	int  InsertString(int nIndex, LPCTSTR lpszString);
	int  DeleteString(int nIndex);

protected:
	//{{AFX_VIRTUAL(IconComboBox)
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void PreSubclassWindow();
	virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
	//}}AFX_VIRTUAL

	//{{AFX_MSG(IconComboBox)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
	DECLARE_DYNAMIC(IconComboBox)
};


//DDX Support
//void DDX_CBIcon(CDataExchange* pDX, int nIDC, UINT& nIconID);


#endif //__ICONCOMBOBOX_H__
