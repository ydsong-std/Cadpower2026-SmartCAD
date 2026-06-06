#ifndef __FINTEXT_H__
#define __FINTEXT_H__

#include "stdafx.h"
#include <adslib.h>

/////////////////////////////////////////////////////////////////////////////
class CMemberPoint : public CObject
{
public:
	CMemberPoint() {};
	AcGePoint3d p10;
	AcGePoint3d p11;
	AcGePoint3d t10;
	AcGePoint3d t11;
};

/////////////

class CFinText
{
public:
	
	int					m_Order;
	int					m_DataRecordId;
	CString				m_Text;

	AcGePoint3dArray	m_PList;			// user defined point array
	AcGePoint3dArray	m_AList;            // Arrow point array
	CObList				m_LeaderList;		// leader line point list
	CObList				m_BoxList;			// text rectangle point list
	CMemberPoint		m_LeadHead;			// leader start point
	CMemberPoint		m_Arrow;			// Arrow start point
	
	AcGePoint3d			m_PBase;
	double				m_ArrowAng;
	double				m_LeaderAng;
	double				m_LeaderLen;
	double				m_LeaderSpc;
	double				m_HeaderAng;

	int					m_ArrowLeaderCon; 
	int					m_ArrowOrtho;
	double				m_Scale;

	int					m_ScanCount;

public:
	CFinText(); 
	~CFinText();
	
	void DoOrderFinText(const int Order,
						const int DataRecordId,
						CString csMaterial);
	
	BOOL DoOrderStretch();
	BOOL DoStretchEntity();

	BOOL DoOrderModify(AcDbObjectId objectId,
					   const int Order, 
					   const int DataRecordId,
					   CString csMaterial);

	BOOL ArrowPointInit(const AcDbObjectId blockId, 
						const AcGePoint3d insertPt,
						CString& OldString);
	BOOL MakeTextEnt();
	

protected:
	BOOL GetUserDefinePoint();
	void GetArrowList();
	BOOL GenerateDraging();
	void GetArrowValue (const AcGePoint3dArray plist,
						double& llen,
						double& lang,
						double& vang,
						double& textang,
						AcDb::TextHorzMode& TextHorzMode);

	BOOL DrawArrow(AcDbBlockTableRecord*& newBlkRec, const AcGePoint3d startPt);
	void SortPointArray(const AcGePoint3d sPt, AcGePoint3dArray& pArray);


};

extern class CFinText pFINTEXT;

//////////////

#endif //__FINTEXT_H__

