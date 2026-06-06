#pragma once

//////////////////////////////////////////////////////////////////////////



typedef AcArray<AcDbExtents> AcDbExtentsArray;

//////////////////////////////////////////////////////////////////////////



class PlotBase
{
public:
	PlotBase(void);
	virtual~ PlotBase(void);

	void SetPlotItem(const PLOTITEM& rItem) { m_pItem = &rItem; }
	HRESULT PlotToWhat(VARIANT_BOOL* result, int nMultiCount = 0);
	BOOL CalcPlotOffset(double& dOffsetLeft, double& dOffsetTop);

	virtual Acad::ErrorStatus Plot(void);
	virtual Acad::ErrorStatus InitProc(void);
	virtual Acad::ErrorStatus MainProc(void);
	virtual Acad::ErrorStatus PostProc(void);

protected:

	const PLOTITEM* m_pItem;

	IAcadApplication* m_pAcad;
	IAcadDocuments* m_pDocs;
	IAcadDocument* m_pDoc;
	IAcadPlot* m_pPlot;

	AcDbDatabase* m_pDB;
	AcDbPlotSettings *m_pPlotSet;
	AcDbObjectId m_layoutId;

};

//////////////////////////////////////////////////////////////////////////


class PlotView : public PlotBase
{
public:
	PlotView(void);
	~PlotView(void);
	Acad::ErrorStatus MainProc(void);
	static Acad::ErrorStatus GetViewNameArray(AcDbDatabase* pDb, LPCTSTR lpszViewName, CStringArray& rArray);
};


//////////////////////////////////////////////////////////////////////////


class PlotLayout : public PlotBase
{
public:
	PlotLayout(void);
	~PlotLayout(void);
	Acad::ErrorStatus MainProc(void);
	static Acad::ErrorStatus GetLayoutIdArray(AcDbDatabase* pDb, LPCTSTR lpszLayoutName, AcDbObjectIdArray& rArray);
};


//////////////////////////////////////////////////////////////////////////


class PlotBlockRef : public PlotBase
{
public:
	PlotBlockRef(void);
	~PlotBlockRef(void);
	Acad::ErrorStatus MainProc(void);
	static Acad::ErrorStatus GetBlockRefExtentsArray(AcDbDatabase* pDb, LPCTSTR lpszBlockName, AcDbExtentsArray& rArray);
};



//////////////////////////////////////////////////////////////////////////

PlotBase* CreatePlotAgent(const PLOTITEM& rItem);

//////////////////////////////////////////////////////////////////////////

bool ExcuteUserCommand(LPCTSTR lpszCmdSet);
bool ExcuteBkgCommand(LPCTSTR lpszFileName, int nChkVal, int nFormat);
bool OpenDwgFile(LPCTSTR lpszFileName);

//////////////////////////////////////////////////////////////////////////

