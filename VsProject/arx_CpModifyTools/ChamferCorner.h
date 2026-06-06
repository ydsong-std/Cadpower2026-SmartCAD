#pragma once

class CChamferCorner
{
public:
	CChamferCorner(void) { };
	~CChamferCorner(void) { };

	void	Run();
	BOOL	Chamfer(AcDbObjectId idEnt1, AcDbObjectId idEnt2, double dAngle, double dChamferVal);

	BOOL	GetChamferLen(double dAngle, double dWidthA, double dWidthB, double& dLenVal);
	BOOL	GetSubLinePoint(AcDbObjectId idObject, const AcGePoint3d& rdpt, AcGePoint3d& rspt, AcGePoint3d& rept);
};


