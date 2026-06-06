// LeaderJig.h: interface for the LeaderJig class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEADERJIG_H__039F4D38_EB7F_49C1_8B7F_CF4EA37976D5__INCLUDED_)
#define AFX_LEADERJIG_H__039F4D38_EB7F_49C1_8B7F_CF4EA37976D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CpAoLeader;

const double TXT_SIZE = 2.5;
const int OFF_FACTOR = 5;			// m_vtDir2 지정전 거리비율.  임시거리 == dimtxt * OFFFAC


class LeaderJig : public AcEdJig  
{
public:
	LeaderJig();
	virtual ~LeaderJig();

    virtual AcDbObjectId	doIt();
    virtual DragStatus		sampler();
    virtual Adesk::Boolean	update();

    virtual AcDbEntity*		entity() const			{ return m_pLeader; }
	virtual double			getTempEptOff() const;

	virtual void setPtPos(const AcGePoint3d& pnt)	{ m_ptPos = pnt; }
	virtual void setAnnot(LPCTSTR annot)			{ m_Annot = annot; }
	virtual void setDimStyleId(AcDbObjectId dimId)	{ m_idDimsty = dimId; }
	virtual void setLeaderType(kLeaderType type)	{ m_type = type; }
	virtual void setLayer(LPCTSTR lpLayer)			{ m_layer = lpLayer; }

protected:

    CpAoLeader*		m_pLeader;
	kLeaderType		m_type;
    int				m_nCounter;
	AcGePoint3d		m_ptPos, m_ptMid, m_ptEnd;
	CString			m_Annot;
	CString			m_layer;	//layer
	AcDbObjectId	m_idDimsty;
};

extern LeaderJig* NewLeaderJig(int nType);

#endif // !defined(AFX_LEADERJIG_H__039F4D38_EB7F_49C1_8B7F_CF4EA37976D5__INCLUDED_)
