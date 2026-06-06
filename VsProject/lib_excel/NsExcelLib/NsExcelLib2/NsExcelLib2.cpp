// NsExcelLib2.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "NsExcelLib2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define CheckHR(hr, label)		\
	{							\
		if(BG_CheckError((hr)))	\
			goto label;			\
	}
BOOL	BG_CheckError(const HRESULT hr);
CString GetNumberFormatLocal(int index);

void DispMessageBox(LPCSTR smsg, UINT ntype=MB_ICONEXCLAMATION)
{
	CWnd* pWnd = ::AfxGetMainWnd();
	::MessageBox(pWnd->m_hWnd, smsg, "Excel", MB_ICONEXCLAMATION);
}


//////////////////////////////////////////////////////////////////////////
// NsXlsSheet Class

NsXlsSheet::NsXlsSheet(LPCSTR sName, COLORREF bakClr, double fontSize, LPCSTR fontName, NsXPAGE* pPageSetup)
{
	m_sName = sName;
	m_bakColor = bakClr;
	m_fontSize = fontSize;
	m_fontName = fontName;
	m_bPageSetup = (pPageSetup?true:false);
	if (pPageSetup)
		m_page.set(pPageSetup);
}

void NsXlsSheet::Write(_Application& app, _Worksheet& sheet)
{
	VARIANT	varOptional;
	VariantInit(&varOptional);
	varOptional.vt		= VT_ERROR;
	varOptional.scode	= (long)DISP_E_PARAMNOTFOUND;

	Window	wnd;

	sheet.SetName(m_sName);

	if (m_bakColor!=-1 || m_fontSize!=-1 || !m_fontName.IsEmpty())
	{
		Range range = sheet.GetCells();
		range.Select();

		if (m_bakColor!=-1)
		{
			Interior inter = range.GetInterior();
			inter.SetColor(COleVariant((long)m_bakColor));
		}
		if (m_fontSize!=-1 || !m_fontName.IsEmpty())
		{
			Font fnt = range.GetFont();
			fnt.SetSize(COleVariant(m_fontSize));
			if (!m_fontName.IsEmpty())
				fnt.SetName(COleVariant(m_fontName));
//			range = sheet.GetRange(COleVariant("A1"), COleVariant(varOptional));
//			range.Select();
		}
	} 

	_Application sheetApp = sheet.GetApplication();
	wnd = sheetApp.GetActiveWindow();
//		wnd.SetDisplayGridlines(FALSE);

	// Page Setting	- Page Setting Time이 너무 오래 걸린다.
	if (m_bPageSetup)
	{
		m_page.PageSetup(app, sheet.GetPageSetup());
	}

//#ifndef _DEBUG
	app.SetScreenUpdating(FALSE);			// 릴리즈 작업시 FALSE로한다.
//#endif

	CString sCell1, sCell2;
	POSITION pos = GetHeadPosition();
	while(pos)
	{
		NsXlsCell* pCell = GetNext(pos);
		sCell1 = pCell->m_range.GetCellName(0);
		sCell2 = pCell->m_range.GetCellName(1);

		if (pCell->m_colSize!=-1)
		{
			Range ran = sheet.GetRange(COleVariant(sCell1), COleVariant(sCell2));
			ran.SetColumnWidth(COleVariant(pCell->m_colSize));
		}
		if (pCell->m_rowSize!=-1)
		{
			Range ran = sheet.GetRange(COleVariant(sCell1), COleVariant(sCell2));
			ran.SetRowHeight(COleVariant(pCell->m_rowSize));
		}

		if (pCell->m_pData)
		{
			Range ran = sheet.GetRange(COleVariant(sCell1), COleVariant(varOptional));
			ran.SetNumberFormatLocal(COleVariant(GetNumberFormatLocal(pCell->m_pData->format)));
			// Align
			ran.SetHorizontalAlignment(COleVariant(long(pCell->m_pData->AlignHor)));
			ran.SetVerticalAlignment(COleVariant(long(pCell->m_pData->AlignVer)));
			// Value
			ran.SetValue(COleVariant((LPCTSTR)pCell->m_pData->string));
			// Font
			pCell->m_pData->font.SetValue(ran);
			// 테두리
			NsXBorder* pBorder = pCell->m_pData->pBorder;
			if (pBorder)
				pBorder->SetValue(ran);
		}

		Range range = sheet.GetRange(COleVariant(sCell1), COleVariant(sCell2));
		// inter Color
		if (pCell->m_color!=-1)
		{
			Interior inter = range.GetInterior();
			inter.SetColor(COleVariant((long)pCell->m_color));
		}

		// Borders Line Set
		if (pCell->m_pBorder)
			pCell->m_pBorder->SetValue(range);

		// Cell Font
		if (pCell->m_pFont)
			pCell->m_pFont->SetValue(range);

		// Cell Merge
		if (pCell->m_bMerge)
		{
			Range ran = sheet.GetRange(COleVariant(sCell1), COleVariant(varOptional));
			VARIANT varMerge = range.Select();
			range.SetMergeCells(varMerge);
			VARIANT varHAlign = ran.GetHorizontalAlignment();
			VARIANT varVAlign = ran.GetVerticalAlignment();
			range.SetHorizontalAlignment(varHAlign);
			range.SetVerticalAlignment(varVAlign);
		}
	}

	Range range = sheet.GetRange(COleVariant("A1"), COleVariant(varOptional));
	range.Select();

	COleVariant vOpt((long)DISP_E_PARAMNOTFOUND, VT_ERROR);
	app.SetScreenUpdating(TRUE);
	wnd.SetDisplayGridlines(TRUE);
}

void NsXlsSheet::Read(_Application& app, _Worksheet& sheet)
{
	Range			range;
	VARIANT			ret;
	COleVariant		VOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	range = sheet.GetUsedRange();
	ret = range.GetValue();

	//Create the SAFEARRAY from the VARIANT ret.
	COleSafeArray sa(ret);

	//Determine the array's dimensions.
	long lNumRows;
	long lNumCols;
	sa.GetUBound(1, &lNumRows);
	sa.GetUBound(2, &lNumCols);

	//Display the elements in the SAFEARRAY.
	CString str;
	long index[2];
	VARIANT val;
	for (int r=1; r<=lNumRows; r++)
	{
		for (int c=1; c<=lNumCols; c++)
		{
			index[0]=r;
			index[1]=c;
			sa.GetElement(index, &val);
			if (GetValue(val, str))
				AddData(c, r, str);
			if (r==1) // 각 컬럼의 크기를 보관한다.
			{
				NsXRange rg; rg.set(c,1);
				CString stmp = rg.GetCellName(0);
				Range ran = sheet.GetRange(COleVariant(stmp), COleVariant(stmp));
				VARIANT	siz = ran.GetColumnWidth();
				if (siz.vt==VT_R8)
					AddSize(TYP_COL, c, c, siz.dblVal);
			}
		}
	}
}

extern CString uds_strFtos(double value);

BOOL NsXlsSheet::GetValue(VARIANT& value, CString& str)
{
	str.Empty();
	switch(value.vt)
	{
	case VT_R8:
		str = uds_strFtos(value.dblVal);
		break;
	case VT_BSTR:
		str = (CString)value.bstrVal;
		break;
	case VT_EMPTY:
		return false;
		break;
	}

	return true;
}


//////////////////////////////////////////////////////////////////////////
// NsExcelLib2 Class

NsExcelLib2::NsExcelLib2()
{
	m_SheetPos = NULL;
}

NsExcelLib2::~NsExcelLib2()
{
	clear();
}



//---------------------------------------------------------------
//	 엑셀로 저장
//
BOOL NsExcelLib2::Export(LPCSTR lpszFileName)
{
	COleException		*pOleException = (COleException *)NULL;
	HRESULT				hr;
	VARIANT				varOptional;
	long				lTreeWidth			= 0;
	long				nItemCount			= 0;
	BOOL				bRet				= FALSE;

	//	Checking global data.
	pOleException = new COleException;
	if(pOleException == (COleException *)NULL)
	{
		CString str;
		str.Format(_T("Not enough memory to perform this operation. Try to close other applications and try again."));
		DispMessageBox(str);
		goto _Exit_;
	}
	hr = OleInitialize(NULL);
	if (hr != S_FALSE)
		CheckHR(hr, _error);

	try
	{
		_Application	app;
		Workbooks		workbooks;
		_Workbook		workbook;
		Sheets			sheets;
		_Worksheet		sheet;

		if(!app.CreateDispatch((LPCTSTR)_T("Excel.Application"), pOleException))
		{
			DispMessageBox("Excel is not installed.");
			throw pOleException;
			goto _Exit_;
		}
		app.SetVisible(true); // FALSE);

//		if (m_fontSize!=-1)
//			app.SetStandardFontSize(11);
//		if (!m_fontName.IsEmpty())
//			app.SetStandardFont(m_fontName);
//		app.SetCaption("LG-CivilBAS");
//		if (!m_defFilePath.IsEmpty())
//			app.SetDefaultFilePath(m_defFilePath);

		workbooks	= app.GetWorkbooks();
 
		VariantInit(&varOptional);
		varOptional.vt		= VT_ERROR;
		varOptional.scode	= (long)DISP_E_PARAMNOTFOUND;
	
		workbook = workbooks.Add(COleVariant(varOptional));
		sheets = workbook.GetSheets();

		// sheet에 데이타를 설정한다.
		POSITION pos = GetTailPosition();
		while(pos)
		{
			NsXlsSheet* pSheet = GetPrev(pos);
			sheet = sheets.Add(COleVariant(varOptional),COleVariant(varOptional),COleVariant((long)1),COleVariant(varOptional));
			pSheet->Write(app, sheet);
		}

		//--- 저장한다.
		if (lpszFileName)
		{
			workbook.SaveAs(COleVariant(CString(lpszFileName)), COleVariant(varOptional), COleVariant(varOptional), 
				COleVariant(varOptional), COleVariant(varOptional), COleVariant(varOptional), 
				(long)0, 
				COleVariant(varOptional), COleVariant(varOptional), COleVariant(varOptional), COleVariant(varOptional));
		}
		bRet = true;
//		workbook.Close(COleVariant((long)0), COleVariant(varOptional), COleVariant(varOptional));
//		app.Quit();
	}
	catch(COleException *_pOleException)
	{
		if(_pOleException != (COleException *)NULL)
		{
//			_pOleException->ReportError();
			_pOleException->Delete();
		}
	}

_error:
_Exit_:
	if(pOleException != (COleException *)NULL)
	{
		pOleException->Delete();
	}
	OleUninitialize();

	return bRet;
}





//---------------------------------------------------------------
//	 엑셀에서 읽기
//
BOOL NsExcelLib2::Import(LPCSTR lpszFileName)
{
	COleException		*pOleException = (COleException *)NULL;
	HRESULT				hr;
	BOOL				bRet = FALSE;

	//	Checking global data.
	pOleException = new COleException;
	if (pOleException == (COleException *)NULL)
	{
		CString str;
		str.Format(_T("Not enough memory to perform this operation. Try to close other applications and try again."));
		DispMessageBox( str );
		goto _Exit_;
	}
	hr = OleInitialize(NULL);
	if(hr != S_FALSE)
		CheckHR(hr, _error);

	try
	{
		_Application	app;
		Workbooks		workbooks;
		_Workbook		workbook;
		Sheets			sheets;
		_Worksheet		sheet;
		Range			range;
		COleVariant		VOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

		if (!app.CreateDispatch("Excel.Application"))
		{
			DispMessageBox("Excel is not installed.");
			throw pOleException;
		}
		app.SetVisible(false); //true); // FALSE);

		workbooks = app.GetWorkbooks();
		workbook = workbooks.Open((LPSTR)lpszFileName,
				VOptional, VOptional, VOptional, VOptional,
				VOptional, VOptional, VOptional, VOptional,
				VOptional, VOptional, VOptional, VOptional);
		sheets = workbook.GetWorksheets();


		sheet = sheets.GetItem(COleVariant((short)1));
		NsXlsSheet*	pSheet = NewSheet(sheet.GetName());
		pSheet->Read(app, sheet);


		// close Excel
		workbook.Close(COleVariant((short)FALSE), VOptional, VOptional);
		app.Quit();
		bRet = true;
	}
	catch(COleException *_pOleException)
	{
		if(_pOleException != (COleException *)NULL)
		{
			_pOleException->ReportError();
			_pOleException->Delete();
		}
	}

_error:
_Exit_:
	if(pOleException != (COleException *)NULL)
	{
		pOleException->Delete();
	}
	OleUninitialize();

	return bRet;
}



//--- 읽을때 column의 size를 추가한다.
/*
void NsExcelLib2::AddColSizeList(_Worksheet& sheet, int column)
{
	POSITION pos = sizeList.GetHeadPosition();
	while(pos)
	{
		XSIZE* pSZ = (XSIZE*)sizeList.GetNext(pos);
		if (pSZ->type != TYP_COL)
			continue;
		if (pSZ->start==pSZ->end && pSZ->start==column)	// 기존에 있으면 
			return;
	}

	CString scol = getCellName(column, 1);

	Range ran = sheet.GetRange(COleVariant(scol), COleVariant(scol));
	VARIANT	siz = ran.GetColumnWidth();
	if (siz.vt==VT_R8)
		AddSize(TYP_COL, column, column, siz.dblVal);
}
*/




BOOL BG_CheckError(const HRESULT hr)
{
	HRESULT hrInternal;

	if(FAILED(hr))
	{
		IErrorInfo *pEI = 0;

		hrInternal = GetErrorInfo(0L, &pEI);
		if(SUCCEEDED(hrInternal) && (pEI != (IErrorInfo *)NULL))
		{
			BSTR bstrDescription;

			hrInternal = pEI->GetDescription(&bstrDescription);
			if(SUCCEEDED(hrInternal))
			{
				DispMessageBox(CString(bstrDescription), MB_OK | MB_ICONSTOP);
				SysFreeString(bstrDescription);
			}
			else
			{
				CString strError;
				strError.Format(_T("Excel Automation: cannot get error info."), (long)hr);
				DispMessageBox(strError, MB_OK | MB_ICONSTOP);
			}

			if(pEI)
				pEI->Release();
		}
		else
		{
			CString strError;
			strError.Format(_T("Excel Automation: cannot get error info."), (long)hr);

			DispMessageBox(strError, MB_OK | MB_ICONSTOP);
		}

		return TRUE;
	}
	else
		return FALSE;
}

CString GetNumberFormatLocal(int index)
{
	CString str;

	switch(index)
	{
	case NF_NONE:
		str = "G/표준";
		break;
	case NF_NUMBER:
		str = "0_ ";
		break;
	case NF_CURRENCY:
		str = "\\#,##0";
		break;
	case NF_ACCOUNTS:
		str = "_-\\* #,##0_-;-\\* #,##0_-;_-\\* ""-""_-;_-@_-";
		break;			
	case NF_DATE:
		str = "yyyy-mm-dd";
		break;
	case NF_TIME:
		str = "[$-F400]h:mm:ss AM/PM";
		break;
	case NF_PERCENT:
		str = "0%";
		break;
	case NF_FRACTION:
		str = "# ?/?";
		break;
	case NF_EXPONENT:
		str = "0.E+00";
		break;
	case NF_TEXT:
		str = "@";
		break;
	case NF_ETC:
		str = "000-000";
		break;
	case NF_USER:
		str = "G/표준";
		break;
	}

	return str;
}

