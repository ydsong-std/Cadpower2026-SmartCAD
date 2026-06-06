#ifndef _PLOTDATA_H_
#define _PLOTDATA_H_

/*
class CPlotNode : public CObject
{
public:
	CString		m_strId;
	CString		m_strPid;
	CString		m_strName;
	int			m_nMode;			// 0: 폴더, 1:플롯설정

	void		AddItem(CPlotData* pData){ m_itemList.Add(pData);};
private:
	CObList		m_itemList;
};

*/

#pragma warning (disable : 4786)

#include <map>
#include <vector>




extern LPCTSTR BooleanArray[];
extern LPCTSTR PlotTypeArray[];
extern LPCTSTR PlotRotationArray[];

struct PlotScaleTag
{
	const TCHAR *szScale;  // Unicode 2006.05	
	double dUnits;
	double dMediaUnits;
};
extern PlotScaleTag PlotScaleArray[];

#define STRING_POWER_PLOT_VIEW_TAG _T("Power_Plot_View")		// Power_Plot_View_001, .....  // Unicode 2006.05	




typedef struct
{	
	int			nItemState;		// 아이템의 (체크) 상태 저장..
	CString		strFileName;	// 파일명(경로포함)

	CString		strDevice;		// 장치명
	CString		strMediaName;	// 용지크기

	CString		strPlotType;	// 플롯타입.. 탐지...???	: 기호로 구분.	: : :

	BOOL		bScaleToFit;	// 용지에 맞춤
	CString		strScale;		// 축척	
	BOOL		bLineWeight;	// 선가중치 축척

	CString		strPlotStyle;	// 플롯유형				: 기호로 구분.	acad.ctb:acad.stb

	BOOL		bCenter;		// 플롯의 중심
	double		dOffsetX;		// 플롯 간격 띄우기(X)
	double		dOffsetY;		// 플롯 간격 띄우기(Y)

	int			nRotation;		// 회전

	int			nCopies;		// 플롯 매수

} PLOTITEM;


typedef std::map<HTREEITEM,CString> CTreeIdMap;
typedef CTreeIdMap::iterator		CTreeIdMapIter;

typedef std::vector<PLOTITEM*>	CPlotItemList;
typedef CPlotItemList::iterator	CPlotItemListIter;

//////////////////////////////////////////////////////////////////////////


double GetStrUnitScale(const PLOTITEM& rItem);
double GetStrMediaScale(const PLOTITEM& rItem);
CString GetStrCTB(const PLOTITEM& rItem);
CString GetStrSTB(const PLOTITEM& rItem);

bool IsStdScaleType(const PLOTITEM& rItem, AcDbPlotSettings::StdScaleType& eType);
int GetExPlotType(const PLOTITEM& rItem);
AcDbPlotSettings::PlotType GetPlotType(const PLOTITEM& rItem);
CString GetPlotTypeDetail(const PLOTITEM& rItem);


//////////////////////////////////////////////////////////////////////////



class CPlotDatabase
{
public:
	CPlotDatabase();
	~CPlotDatabase();
		
	BOOL	Load(LPCTSTR strPath,LPCTSTR strFile);
	void	ShowData(CTreeCtrl* pTree);
	void	ShowNodeData(CTreeCtrl* pTree,HTREEITEM hParent,CXMLDOMNode& pNode);
	BOOL	GetPlotItemList(HTREEITEM hItem,CPlotItemList& itemList);
	BOOL	DeleteNode(HTREEITEM hItem);
	BOOL	AddNode(HTREEITEM hParent,HTREEITEM hItem,LPCTSTR lpszTitle,int mode);
	BOOL	RenameNode(HTREEITEM hItem, LPCTSTR lpszText);

	BOOL	Save(HTREEITEM hItem, CPlotItemList& itemList);

private:
	CXMLDOMDocument2	m_doc;
	CTreeIdMap			m_tidMap;
	CString				m_strPath; // xml파일이 있는 경로
	CString				m_strFile; // xml파일(plot.xml)
	
	int					m_nMaxGroupId;
	int					m_nMaxPlotId;

	BOOL	ReadPlotItemFile(CString strFile, CPlotItemList& itemList);
	BOOL	SavePlotItemFile(CString strFile, CPlotItemList& itemList);

	void	GetFilePlotSetting(TCHAR* szLine,PLOTITEM* pItem);  // Unicode 2006.05	
};

  






#endif