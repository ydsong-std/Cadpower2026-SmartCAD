#include "StdAfx.h"
#include "StdArx.h"
#include "BlockJig.h"

static ads_real oldScale = 1.0;
static ads_real oldAngle = 0.0;

///////////////////////////////////////////////////////////////////////////////
// Implementation of AcBlockJig 

AcBlockJig::AcBlockJig(const AcGePoint3d& pt, LPCWSTR blkname, bool xBase)
	: mCenterPt(pt),
	mRotation(0.0),
	mPromptCounter(0),
	m_bXbase(xBase)
{
	m_Dist = oldScale;
	AcDbDatabase *pDB = acdbHostApplicationServices()->workingDatabase();
	AcDbBlockTable *pBT = NULL;
	Acad::ErrorStatus es;
	es = pDB->getBlockTable(pBT, AcDb::kForRead);
	es = pBT->getAt(blkname, mBtrID);
	if (es != Acad::eOk)
		acutPrintf(L"\nBlock %s not found. This won't work.", blkname);
	pBT->close();
}

AcBlockJig::~AcBlockJig()
{
}

void AcBlockJig::doIt()
{
	if (mBtrID.isNull())
	{
		acutPrintf(L"\nNo Block ID!");
		return;
	}
	mpBref = new AcDbBlockReference();
	mpBref->setBlockTableRecord(mBtrID);

	{
		AcDbExtents bds;
		if (Acad::eOk == mpBref->getGeomExtents(bds))
		{
			m_height = fabs(bds.maxPoint().y - bds.minPoint().y);
			m_width = fabs(bds.maxPoint().x - bds.minPoint().x);

			CString strFormat;
			strFormat.Format(L"Size  %f, %f", m_width, m_height);
			::OutputDebugString(strFormat);
		}
	}

	AcGeMatrix3d move, rot;
	move.setTranslation(mCenterPt.asVector());
	rot.setToRotation(mRotation, AcGeVector3d::kZAxis);
	AcGeMatrix3d trans(move * rot);
	mpBref->setBlockTransform(trans);

	// Get the insertion point
	// At this time, mPromptCounter == 0
	//
	setDispPrompt(_T("\n배치 기준점: "));
	AcEdJig::DragStatus stat = drag();

	mPromptCounter++;   // now == 1
	if (m_bXbase == false)
		setDispPrompt(_T("\n화면상에 축적지정: "));
	else
		setDispPrompt(_T("\n단일축적: "));
	stat = drag();

	// Get the rotation
	//
	if (m_bXbase)
	{
		mPromptCounter++;   // now == 1
		setDispPrompt(_T("\n각도: "));
		stat = drag();
	}

	// Now add the BREF to the database's current space.
	//
	append();
}

AcEdJig::DragStatus AcBlockJig::sampler()
{
	DragStatus stat;

	if (mPromptCounter == 0) {
		setUserInputControls((UserInputControls)
			(AcEdJig::kAccept3dCoordinates
				| AcEdJig::kNoNegativeResponseAccepted
				| AcEdJig::kNoZeroResponseAccepted));
		// Aquire the insertion point
		//
		// If the newly acquired point is the same as it was
		// in the last sample, then we return kNoChange so the
		// AsdkEllipseJig::update() function will not be called and the
		// last update call will be able to finish, thus allowing
		// the ellipse to fully elaborate.
		//
		static AcGePoint3d axisPointTemp;
		stat = acquirePoint(mCenterPt);
		if (axisPointTemp != mCenterPt)
			axisPointTemp = mCenterPt;
		else if (stat == AcEdJig::kNormal)
			return AcEdJig::kNoChange;
	}
	else if (mPromptCounter == 1) {

		if (m_bXbase)
		{
			setUserInputControls((UserInputControls)
				(AcEdJig::kAccept3dCoordinates
					| AcEdJig::kNullResponseAccepted
					//| AcEdJig::kNoNegativeResponseAccepted
					//| AcEdJig::kNoZeroResponseAccepted
					| AcEdJig::kGovernedByOrthoMode | AcEdJig::kDontUpdateLastPoint
					));

			static double TempDist = -1;
			stat = acquireDist(m_Dist, mCenterPt);
			if (TempDist != m_Dist)
				TempDist = m_Dist;
			else if (stat == AcEdJig::kNormal)
				return AcEdJig::kNoChange;
			else if (stat == AcEdJig::kNull) {
				m_Dist = m_width;
				return AcEdJig::kNoChange;
			}
		}
		else
		{
			setUserInputControls((UserInputControls)
				(AcEdJig::kAccept3dCoordinates
					| AcEdJig::kNoNegativeResponseAccepted
					| AcEdJig::kNoZeroResponseAccepted));

			//mDistPt = mCenterPt;
			//mDistPt.x = mCenterPt.x + m_width;
			//mDistPt.y = mCenterPt.y + m_height;
			//mDistPt.z = mCenterPt.z;
			static AcGePoint3d axisDistTemp;
			stat = acquirePoint(mDistPt, mCenterPt);
			if (axisDistTemp != mDistPt)
				axisDistTemp = mDistPt;
			else if (stat == AcEdJig::kNormal)
				return AcEdJig::kNoChange;
		}		
	}
	else if (mPromptCounter == 2) {
		setUserInputControls((UserInputControls)
			(AcEdJig::kAccept3dCoordinates
				| AcEdJig::kNoNegativeResponseAccepted));
		// Aquire the rotation
		//
		// If the newly acquired rotation is the same as it was
		// in the last sample, then we return kNoChange so the
		// AsdkEllipseJig::update() function will not be called and the
		// last update call will be able to finish, thus allowing
		// the ellipse to fully elaborate.
		//
		static double rotTemp = -1;
		stat = acquireAngle(mRotation, mCenterPt);
		if (rotTemp != mRotation)
			rotTemp = mRotation;
		else if (stat == AcEdJig::kNormal)
			return AcEdJig::kNoChange;
	}
	return stat;




 //   static double TempDist = -1;
	//static double TempAngle = 7;

	//if(m_IsDist) {
	//	setUserInputControls((UserInputControls)
	//        (AcEdJig::kAccept3dCoordinates
	//		 | AcEdJig::kNullResponseAccepted
	//		 | AcEdJig::kNoNegativeResponseAccepted
	//		 | AcEdJig::kNoZeroResponseAccepted));

	//	stat = acquireDist(m_Dist, m_StartPoint);
	//	if (TempDist != m_Dist)
	//		TempDist = m_Dist;
	//	else if (stat == AcEdJig::kNormal) 
	//		return AcEdJig::kNoChange;
	//	else if (stat == AcEdJig::kNull) {
	//		m_Dist = oldScale;
	//		return AcEdJig::kNoChange;
	//	}
	//}
	//else {
	//	setUserInputControls((UserInputControls)
	//		(AcEdJig::kAccept3dCoordinates
	//		 | AcEdJig::kNullResponseAccepted));
 //        
	//	stat = acquireAngle(m_Angle, m_StartPoint);
	//	if (TempAngle != m_Angle)
	//		TempAngle = m_Angle;
	//	else if (stat == AcEdJig::kNormal) 
	//		return AcEdJig::kNoChange;
	//	else if (stat == AcEdJig::kNull) {
	//		m_Angle = oldAngle;
	//		return AcEdJig::kNoChange;
	//	}
	//}

    return stat;
}

Adesk::Boolean AcBlockJig::update()
{
	AcGeMatrix3d move, scale, rot;
	move.setTranslation(mCenterPt.asVector());
	AcGeScale3d(1.0, 1.0, 1.0).getMatrix(scale);
	if (mPromptCounter >= 1)
	{
		if (m_bXbase)
		{
			double dist = 0.0;
			dist = m_Dist / m_width;
			AcGeScale3d(dist, dist, 1.0).getMatrix(scale);
		}
		else
		{
			double dWidth = fabs(mDistPt.x - mCenterPt.x);
			double dHeight = fabs(mDistPt.y - mCenterPt.y);
			double xDist = dWidth / m_width;
			double yDist = dHeight / m_height;
			AcGeScale3d(xDist, yDist, 1.0).getMatrix(scale);

			//CString strFormat;
			//strFormat.Format(L"JIG Update Value %f, %f, %f, %f, %f", dWidth, dHeight, xDist, yDist, mRotation);
			//::OutputDebugString(strFormat);
		}
	}
	
	rot.setToRotation(mRotation, AcGeVector3d::kZAxis);

	if (m_bXbase == true)
	{
		AcGeMatrix3d trans(move * scale * rot);
		mpBref->setBlockTransform(trans);
	}		
	else
	{
		AcGeMatrix3d trans(move * scale);
		mpBref->setBlockTransform(trans);
	}
		
	

	//if (m_IsDist)
	//{
	//	AcDbBlockReference br = AcDbBlockReference;

	//	br.Position = pos;

	//	if (br.AttributeCollection.Count != 0)
	//	{
	//		foreach(ObjectId id in br.AttributeCollection)
	//		{
	//			DBObject obj = tr.GetObject(id, OpenMode.ForRead);
	//			AttributeReference ar = obj as AttributeReference;

	//			// Apply block transform to att def position

	//			if (ar != null)
	//			{
	//				ar.UpgradeOpen();
	//				ar.Position = attPos[ar.Tag].TransformBy(br.BlockTransform);
	//				Point3d bpos = br.Position;
	//			}
	//		}
	//	}
	//	return true;
	//}
	//else m_pRect->setAngle(m_Angle);

    return Adesk::kTrue;
}

AcDbEntity* AcBlockJig::entity() const
{
	return mpBref;
/*
    if (m_pDbRect == NULL)
        return m_pRect;
    else
        return m_pDbRect;
*/
}
