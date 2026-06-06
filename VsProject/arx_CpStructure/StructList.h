// StructList.h: interface for the CStructList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_STRUCTLIST_H__8CC186C9_5431_462F_8824_BE9AB43D622D__INCLUDED_)
#define AFX_STRUCTLIST_H__8CC186C9_5431_462F_8824_BE9AB43D622D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define PI   3.14159265358979323846

class CStructList  
{
public:
	CStructList();
	virtual ~CStructList();

	// 여기에서 이 가상함수를 순수 가상(pure virtual)으로 잡을 경우 이 class에서 파생되는 
	// 모든(!) class에 그 대응하는 가상 함수가 존재해야 한다. 그래서 어쩔 수 없이...
	virtual void Draw(ads_point fp, ads_point lp) {}
	virtual void WatchType(CString temp) {}
	virtual bool CalcRatio(double width, double height) { return true; }

	void Run();	
	void Parse(LPCTSTR data);
	void DrawBox(ads_point fp, ads_point lp, short color = 257);
	void ArrayLine(ads_point pt, int dir, ads_real length, int count, ads_real gap);
	AcDbLine* OffsetLine(AcDbLine *pLine, int hor, int ver, ads_real gap);
	void DrawTrace(ads_point pt1, ads_point pt2, ads_real width);
	Acad::ErrorStatus GetTextStyleId(AcDbObjectId& oId);
	Acad::ErrorStatus GetDimStyleId(AcDbObjectId& oId);
	void DrawText(ads_point pt, const TCHAR *, double height, short color = 257); 
	void DrawText(AcGePoint3d insPt, const TCHAR * , double height, short color = 257); 
	void DrawMText(AcGePoint3d insPt, const TCHAR * , double height, double width); 
	void SetDimstyle(ads_point fp, ads_point lp);
	Acad::ErrorStatus PostToDb(AcDbEntity *pEnt);
	Acad::ErrorStatus PostToDb(AcDbEntity *pEnt, short color);

	int GetCount() { return m_nCount; }
	void SetCount(int nCount) { m_nCount = nCount; }
	int GetRow() { return m_nRow; }
	void SetRow(int nRow) { m_nRow = nRow; }
	int GetColumn() { return m_nCol; }
	void SetColumn(int nCol) { m_nCol = nCol; }
	CString GetFontStyle() { return m_strFontStyle; }
	void SetFontStyle(LPCTSTR strFontStyle) { m_strFontStyle = strFontStyle; }
//	double GetFontSize() { return m_dFontSize; }
//	void SetFontSize(double dFontSize) { m_dFontSize = dFontSize; }
	CString GetDimStyle() { return m_strDimStyle; }
	void SetDimStyle(LPCTSTR strDimStyle) { m_strDimStyle = strDimStyle; }
	CString GetLayer() { return m_strLayer; }
	void SetLayer(LPCTSTR strLayer) { m_strLayer = strLayer; }

//	AcDbObjectId recordId;

protected: 
	int m_nCount;
	int m_nRow, m_nCol;
	CString m_strFontStyle;
//	double m_dFontSize;
	CString m_strDimStyle;
	CString m_strLayer;
	//CString m_Item[30]; // 임의의 record 하나에 있는 각각의 field data의 array. - A-type
	CStringArray m_Item; // 임의의 record 하나에 있는 각각의 field data의 array. - B-type
	CStringArray m_Type; // type만을 저장하는 array. 

	CString m_strINIFile; // list data file
	CString m_strDwgPath; // dwg file path - no trailing backslash
};

#endif // !defined(AFX_STRUCTLIST_H__8CC186C9_5431_462F_8824_BE9AB43D622D__INCLUDED_)
