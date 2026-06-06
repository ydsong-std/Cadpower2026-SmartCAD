#include "StdAfx.h"
#include "StdArx.h"
#include "ImageJig.h"

static ads_real oldScale = 1.0;
static ads_real oldAngle = 0.0;

///////////////////////////////////////////////////////////////////////////////
// Implementation of AsdkReck

AsdkRect::AsdkRect(AcGePoint3d& sp, double width, double height)
    : m_StartPoint(sp), m_Width(width), m_Height(height)
{
	m_Angle = 0;
}

Adesk::Boolean AsdkRect::subworldDraw(AcGiWorldDraw* pWd)
{
	AcGePoint3d ptArray[5];
	AcGeVector3d z(0,0,1);
	ptArray[0] = m_StartPoint;
	ptArray[1] = m_StartPoint + AcGeVector3d(m_Width,0,0).rotateBy(m_Angle, z);
	ptArray[2] = m_StartPoint + AcGeVector3d(m_Width,m_Height,0).rotateBy(m_Angle, z);
	ptArray[3] = m_StartPoint + AcGeVector3d(0,m_Height,0).rotateBy(m_Angle, z);
	ptArray[4] = m_StartPoint;
	
    pWd->geometry().polyline(5, ptArray);

    return Adesk::kTrue;
}

void AsdkRect::setRect(double width, double height)
{
    m_Width = width;
	m_Height = height;
}

void AsdkRect::setAngle(double angle)
{
	m_Angle = angle;
}

///////////////////////////////////////////////////////////////////////////////
// Implementation of AsdkRectJig 

AsdkRectJig::AsdkRectJig(const AcGePoint3d& sp, double width, double height)
	: m_StartPoint(sp), m_Dist(width), m_Width(width), m_Height(height)//, m_pDbRect(NULL)
{
	m_IsDist = TRUE;
}

AsdkRectJig::~AsdkRectJig()
{
    delete m_pRect;
}

void AsdkRectJig::doIt()
{
    m_pRect = new AsdkRect(m_StartPoint, 1, m_Height/m_Width);

	CString temp;
	temp.Format(_T("\n√‡√¥ <%.2lf>: "), oldScale);	
    setDispPrompt(temp);
    if(drag()==AcEdJig::kCancel) return;
	oldScale = m_Dist;
	m_IsDist = FALSE;

	temp.Format(_T("\n∞¢µµ <%.2lf>: "), oldAngle);	
	setDispPrompt(temp);
	if(drag()==AcEdJig::kCancel) return;
	oldAngle = m_Angle;

//    appendRect();
}

AcEdJig::DragStatus AsdkRectJig::sampler()
{
    DragStatus stat;

    static double TempDist = -1;
	static double TempAngle = 7;

	if(m_IsDist) {
		setUserInputControls((UserInputControls)
	        (AcEdJig::kAccept3dCoordinates
			 | AcEdJig::kNullResponseAccepted
			 | AcEdJig::kNoNegativeResponseAccepted
			 | AcEdJig::kNoZeroResponseAccepted));

		stat = acquireDist(m_Dist, m_StartPoint);
		if (TempDist != m_Dist)
			TempDist = m_Dist;
		else if (stat == AcEdJig::kNormal) 
			return AcEdJig::kNoChange;
		else if (stat == AcEdJig::kNull) {
			m_Dist = oldScale;
			return AcEdJig::kNoChange;
		}
	}
	else {
		setUserInputControls((UserInputControls)
			(AcEdJig::kAccept3dCoordinates
			 | AcEdJig::kNullResponseAccepted));
         
		stat = acquireAngle(m_Angle, m_StartPoint);
		if (TempAngle != m_Angle)
			TempAngle = m_Angle;
		else if (stat == AcEdJig::kNormal) 
			return AcEdJig::kNoChange;
		else if (stat == AcEdJig::kNull) {
			m_Angle = oldAngle;
			return AcEdJig::kNoChange;
		}
	}

    return stat;
}

Adesk::Boolean AsdkRectJig::update()
{
    if(m_IsDist) m_pRect->setRect(m_Dist, m_Dist*m_Height/m_Width);
	else m_pRect->setAngle(m_Angle);

    return Adesk::kTrue;
}

AcDbEntity* AsdkRectJig::entity() const
{
	return m_pRect;
/*
    if (m_pDbRect == NULL)
        return m_pRect;
    else
        return m_pDbRect;
*/
}
