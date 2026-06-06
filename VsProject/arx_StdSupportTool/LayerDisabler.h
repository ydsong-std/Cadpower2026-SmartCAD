#pragma once

#define rg_LockEnable() acDocManager->lockDocument(acDocManager->document(acdbHostApplicationServices()->workingDatabase()))
#define rg_LockDisable() acDocManager->unlockDocument(acDocManager->document(acdbHostApplicationServices()->workingDatabase()))

class CLayerDisabler
{
public:
	CLayerDisabler(int grayColor=251);
	~CLayerDisabler();

	bool	DoApplyArchitectureColor();
	bool	UnDoApplyArchitectureColor();
	bool	Save(CString sBackFilePath);
	bool	Load(CString sBackFilePath);

	void    SetGrayColorIndex(int nColorIndex)   { m_iGrayColor = nColorIndex; }
	void    AddExceptLayer(CString layerName)    { m_sExceptLayers.Append(layerName); }
	void    AddExceptDimStyle(CString styleName) { m_sExceptDimStyles.Append(styleName); }
	int     GetGrayColorIndex() const            { return m_iGrayColor; }
	long    GetCountOfExceptLayers()             { m_sExceptLayers.Length(); }
	long    GetCountOfDimStyles()                { m_sExceptDimStyles.Length(); }
	void    ClearExceptLayers()                  { m_sExceptLayers.RemoveAll(); }
	void    ClearDimStyles()                     { m_sExceptDimStyles.RemoveAll(); }

protected:

	bool	SetAllLayerTableColor();
	bool	SetAllLayerLock(bool bLock);
	bool	SetAllDimStyleColor(int iColorD, int iColorE, int iColorT);
	bool	SetAllEntityColor();
	bool	SetBlockTableRecordColor(AcDbBlockTableRecord* pBlockRecord);

	void    UnlockLayer();
	void    StoreLockedLayer();
	void    RestoreLockedLayer();

	int           m_iGrayColor;
	RgStringArray m_sExceptLayers;
	RgStringArray m_sExceptDimStyles;
	RgStringArray m_sLockedLayers;
	CMemFile      m_memFile;
};
