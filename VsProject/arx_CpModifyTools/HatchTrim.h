#pragma once

class CHatchTrim
{
public:
	CHatchTrim(void) { };
	~CHatchTrim(void) { };

	void Run();
	static BOOL Hatch2Boundary( AcDbObjectId idHatch, AcDbObjectIdArray& rArrayBoundary );

	AcDbObjectId MakeProcess(AcGePoint3d ptBase, AcDbObjectId idOldHatch);
};


