#if !defined(__NS_EXCELLIB_H__)
#define __NS_EXCELLIB_H__

#include "excel9.h"
#include "NsExcel.h"

typedef CList <NsXlsCell *,NsXlsCell *> NsXlsCellList;
/////////////////////////////////////////////////////////
///
class NsExcelLib : public NsXlsCellList
{
public:
	NsExcelLib(NsXPAGE* pPageSetup=NULL);
	~NsExcelLib();

public:
	bool			m_bPageSetup;
	NsXPAGE			m_page;						// Page Setting 관련
	CString			m_sheetName;				// Sheet Name
	COLORREF		m_bakColor;					// 바탕색
	double			m_fontSize;					// 기본폰트 크기
	CString			m_fontName;					// 기본폰트명
	CString			m_defFilePath;				// default file path

public:
	void		clear() { _CLEAR_LIST_ }
	BOOL		Export(LPCSTR lpsFile = NULL);
	BOOL		Import(LPCSTR lpsFile);
	void		WriteSheet(_Application& app, _Worksheet& sheet);

	BOOL		GetValue(VARIANT& value, CString& str);
	void		SetBackColor(COLORREF col) { m_bakColor=col; }
	void		SetDefFont(LPCSTR sfName, double size) { m_fontName=sfName; m_fontSize=size; }
	void		SetDefFilePath(LPCSTR sfPath) { m_defFilePath=sfPath; }

	NsXlsCell*	GetXlsCell(NsXRange& range)
	{
		POSITION pos = GetHeadPosition();
		while(pos)
		{
			NsXlsCell* pCell = GetNext(pos);
			if (pCell->m_range==range)
				return pCell;
		}
		return NULL;
	}
	NsXlsCell*	GetXlsCell(int col1, int row1, int col2, int row2)
	{
		NsXRange range;
		range.set(col1,row1,col2,row2);
		return GetXlsCell(range);
	}

	NsXlsCell*	NewXlsCell(NsXRange& range)
	{
		NsXlsCell* pCell = GetXlsCell(range);
		if (!pCell)
		{
			pCell = new NsXlsCell(range);
			AddTail(pCell);
		}
		return pCell;
	}
	NsXlsCell*	NewXlsCell(int col1, int row1, int col2, int row2)
	{
		NsXRange range;
		range.set(col1,row1,col2,row2);
		return NewXlsCell(range);
	}
	NsXlsCell*	NewXlsCell(int col, int row)
	{
		return NewXlsCell(col, row, col, row);
	}
	NsXlsCell*	AddSize(int type, int start, int end, double value)
	{
		NsXRange range;
		if (type==0)  range.set(start,1,end,1);		// column 폭
		else          range.set(1,start,1,end);		// row 높이

		NsXlsCell*	pCell = NewXlsCell(range);
		pCell->SetSize(type, value);
		return pCell;
	}
	NsXlsCell*	AddData(int col, int row, LPCSTR str, int size=10, int Ahor=DA_CENTER, int Aver=DA_CENTER, int format=NF_NONE)
	{
		NsXlsCell* pCell = NewXlsCell(col,row,col,row);
		pCell->SetData(str, size, Ahor, Aver, format);
		return pCell;
	}
	NsXlsCell*	AddInColor(NsXRange& range, int color)
	{
		NsXlsCell* pCell = NewXlsCell(range);
		pCell->m_color = color;
		return pCell;
	}
	NsXlsCell*	AddBorder(NsXRange& range, UINT type=BD_LEFT|BD_RIGHT|BD_TOP|BD_BOTTOM, int clr=XL_BLACK, int style=LS_CON, int wt=LW_THIN)
	{
		NsXlsCell* pCell = NewXlsCell(range);
		pCell->SetBorder(type, clr, style, wt);
		return pCell;
	}
	NsXlsCell*	AddMerge(NsXRange& range)
	{
		NsXlsCell* pCell = NewXlsCell(range);
		pCell->m_bMerge = true;
		return pCell;
	}

	int GetMaxDataRow()
	{
		int maxRow=-1;
		POSITION pos = GetHeadPosition();
		while(pos)
		{
			NsXlsCell* pCell = GetNext(pos);
			if (pCell->m_pData)
				maxRow = __max(maxRow, pCell->m_range.row1);
		}
		return maxRow;
	}

	void GetDataList(int row, NsXlsCellList& list)
	{
		while(list.GetCount())
			list.RemoveHead();

		POSITION pos = GetHeadPosition();
		while(pos)
		{
			NsXlsCell* pCell = GetNext(pos);
			if (pCell->m_pData && pCell->m_range.row1==row)
				list.AddTail(pCell);
		}
	}

	// AddSize(,,)에서 넣은값 얻어낼때
	double GetSize(int type, int index)
	{
		POSITION pos = GetHeadPosition();
		while(pos)
		{
			NsXlsCell* pCell = GetNext(pos);
			if (type==TYP_COL && pCell->m_colSize!=-1 && (index >= pCell->m_range.col1 && index <= pCell->m_range.col2))
				return pCell->m_colSize;
			else if (type==TYP_ROW && pCell->m_rowSize!=-1 && (index >= pCell->m_range.row1 && index <= pCell->m_range.row2))
				return pCell->m_rowSize;
		}
		return 10.0;
	}
};

#endif

