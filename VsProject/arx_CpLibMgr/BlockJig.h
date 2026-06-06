#ifndef _BLOCKJIG_H_
#define _BLOCKJIG_H_

class AcBlockJig : public AcEdJig
{
public:
	AcBlockJig(const AcGePoint3d&, LPCWSTR blkName, bool xBase);
    virtual ~AcBlockJig();
    void doIt();
    virtual DragStatus sampler();
    virtual Adesk::Boolean update();
    virtual AcDbEntity* entity() const;

private:
	AcDbBlockReference * mpBref;
	AcDbObjectId mBtrID;
    AcGePoint3d mCenterPt;
	AcGePoint3d mDistPt;
	AcGeVector3d mNormal;

	double mRotation;
	int mPromptCounter;

	double m_Dist;
	double m_width;
	double m_height;
	bool m_bXbase;
};

#endif // _BLOCKJIG_H_