#ifndef _IMAGEJIG_H_
#define _IMAGEJIG_H_

class AsdkRect : public AcDbEntity
{
public:
    AsdkRect(AcGePoint3d& sp, double width, double height);
    virtual Adesk::Boolean subworldDraw(AcGiWorldDraw* mode);
    void setRect(double, double);
	void setAngle(double);
private:
    AcGePoint3d m_StartPoint;
    double m_Width;
	double m_Height;
	double m_Angle;
};

class AsdkRectJig : public AcEdJig
{
public:
    AsdkRectJig(const AcGePoint3d&, double, double);
    virtual ~AsdkRectJig();
    void doIt();
    virtual DragStatus sampler();
    virtual Adesk::Boolean update();
    virtual AcDbEntity* entity() const;
	double Scale() { return m_Dist; }
	double Rotate() { return m_Angle; }

private:
    AsdkRect *m_pRect;
//    AcDbPolyline *m_pDbRect;
    AcGePoint3d m_StartPoint;
    double m_Width;
	double m_Height;
	double m_Dist;
	double m_Angle;
	BOOL m_IsDist;
};

#endif // _IMAGEJIG_H_