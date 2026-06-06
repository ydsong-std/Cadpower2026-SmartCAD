/////////////////////////////////////////////////////////////////////////////
//
//	DataNaming.h - interface for the 'CDataNaming' class.
//		- made by lado - 2003/05/14
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_DATANAMING_H__ABCA60D8_676A_4E4F_BE38_249176EB3C80__INCLUDED_)
#define AFX_DATANAMING_H__ABCA60D8_676A_4E4F_BE38_249176EB3C80__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDataNaming  
{
public:
	CDataNaming(LPCTSTR lpszINIFile = NULL);
	virtual ~CDataNaming();

	LPCTSTR GetINIFile() const { return m_szINIFile; }
	void SetINIFile(LPCTSTR lpszINIFile) { ::lstrcpy(m_szINIFile, lpszINIFile); }

	BOOL ReadData();

	BOOL GetFromFileName(LPCTSTR lpszFileName,
						CString& view,
						CString& detail,
						CString& class1,
						CString& class2,
						CString& _tmain);	
	CString TranslateCode(LPCTSTR lpszCode);
	CString GenSubPath(LPCTSTR lpszDefaultPath,
						LPCTSTR view,
						LPCTSTR detail,
						LPCTSTR class1,
						LPCTSTR class2); // have trailing backslash...
	CString GenFileName(LPCTSTR lpszDefaultPath,
						LPCTSTR view,
						LPCTSTR detail,
						LPCTSTR class1,
						LPCTSTR class2,
						LPCTSTR _tmain);	
	CString GetSearchName(LPCTSTR view,
						LPCTSTR detail,
						LPCTSTR class1,
						LPCTSTR class2,
						LPCTSTR _tmain);	
	int CheckOpening(LPCTSTR lpszFileName);
	CString GetLayerCode(LPCTSTR lpszFileName);

	CMapStringToString m_mapView;
	CMapStringToString m_mapDetail;
	CMapStringToString m_mapClass1;
	CMapStringToString m_mapClass2;

protected:
	BOOL ResetData();
	BOOL ExtractKeyAndValue(LPCTSTR lpszSource, CString& key, CString& value);
	BOOL ReadCategory(LPCTSTR lpszSection, CMapStringToString& map);
	int Translate2ScanCode(LPTSTR lpszCode, TCHAR key[][16]);

	TCHAR m_szINIFile[_MAX_PATH];

};

#endif // !defined(AFX_DATANAMING_H__ABCA60D8_676A_4E4F_BE38_249176EB3C80__INCLUDED_)
