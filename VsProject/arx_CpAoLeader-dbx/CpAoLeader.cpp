//////////////////////////////////////////////////////////////////////////////
// CpAoLeader custom object, created by  [8/30/2002], , 

#include "StdAfx.h"
#include "LeaderDisplay.h"

#define	PROGID_CPAOLEADER	L"ComLeader.ComCpAoLeader"
#define VERSION_CPAOLEADER 1

//{{AFX_ARX_MACRO
ACRX_DXF_DEFINE_MEMBERS(CpAoLeader, AcDbCurve, //CpAoEntity,
						AcDb::kDHL_CURRENT, AcDb::kMReleaseCurrent,
                        AcDbProxyEntity::kNoOperation,
						CPAOLEADER, CpAoLeader);
//}}AFX_ARX_MACRO

int getStrArray(const CpAoLeader* pLeader, CStringArray& strArr)
{
	TCHAR* szAnnot = pLeader->annotation();	//-- by iknow... 2003.06.24 --//   
	CString annot = szAnnot;
	CString delim = _T("\r\n");  
	if(szAnnot)
		free(szAnnot);
	return split(annot, delim, strArr);
}

// Constructor / Destructor

CpAoLeader::CpAoLeader()
{
	//{{AFX_ARX_DATA_INIT(CpAoLeader)
	//}}AFX_ARX_DATA_INIT
	m_annotation = NULL;
	m_ptPos = AcGePoint3d();
	m_vtDir1 = AcGeVector3d();
	m_vtDir2 = AcGeVector3d();
	m_normal = AcGeVector3d(0,0,1);
	m_idDimSty = AcDbObjectId::kNull ;
	m_type = TypeBreak;
	m_Array = AcGeDoubleArray();
	dimStyleDefaultSet();
}

CpAoLeader::CpAoLeader(const CpAoLeader& leader)
{
	copy(leader);
}


CpAoLeader::~CpAoLeader()
{
	m_idDimSty = AcDbObjectId::kNull;
}


CpAoLeader& CpAoLeader::operator=(const CpAoLeader& leader)
{
	copy(leader);
	return *this;
}

void CpAoLeader::copy(const CpAoLeader& leader)
{
	m_ptPos = leader.m_ptPos;
	m_vtDir1 = leader.m_vtDir1;
	m_vtDir2 = leader.m_vtDir2;
	m_normal = leader.m_normal;
	m_type = leader.m_type;
	m_Array = leader.m_Array;
	m_idDimSty = leader.m_idDimSty;

	if(m_annotation)
		free(m_annotation);
	m_annotation = _tcsdup(leader.m_annotation);  
}

void CpAoLeader::setData(const CpAoLeader* pLeader)
{
	m_ptPos = pLeader->m_ptPos;
	m_vtDir1 = pLeader->m_vtDir1;
	m_vtDir2 = pLeader->m_vtDir2;
	m_normal = pLeader->m_normal;
	m_type = pLeader->m_type;
	m_Array = pLeader->m_Array;
	m_idDimSty = pLeader->m_idDimSty;

	if(m_annotation)
		free(m_annotation);
	m_annotation = _tcsdup(pLeader->m_annotation);  
}


//-----------------------------------------------------------------------------
int CpAoLeader::addArrow(const AcGePoint3d pnt)
{
/*
	assertWriteEnabled();
	AcGeVector3d vec = AcGeVector3d(pnt - ptPos());
	if(!vec.isCodirectionalTo(vtDir1()))
		return -1;
	return addArrow(vec.length());
*/
	assertWriteEnabled();
	AcGePlane pln(ptPos(), normal());
	AcGeVector3d vec;

	vec = AcGeVector3d(pnt - ptPos());
	if(vec.isCodirectionalTo(vtDir1()))
		return addArrow(vec.length());
	vec = AcGeVector3d(pnt.orthoProject(pln) - ptPos());
	if(vec.isCodirectionalTo(vtDir1()))
		return addArrow(vec.length());
	return -1;	
}
int CpAoLeader::addArrow(const double dist)
{
	assertWriteEnabled();
	if (!isValidArrowDist(dist))
		return -1;
	if (m_Array.contains(dist))
		return -1;
	return m_Array.append(dist);
}
bool CpAoLeader::removeArrow(const AcGePoint3d pnt)
{
	assertWriteEnabled();
	AcGeVector3d vec = AcGeVector3d(pnt - ptPos());
	if(!vec.isCodirectionalTo(vtDir1()))
		return false;
	return removeArrow(vec.length());
}
bool CpAoLeader::removeArrow(const double dist)
{
	assertWriteEnabled();
	return m_Array.remove(dist);
}
//-----------------------------------------------------------------------------
//	화살을 실제 표현범위내 제외하고 정리..
//	나중에. 같은점 삭제하기.. 소트하기 추가할것..
void CpAoLeader::remInvalidArrowArray()
{
	assertWriteEnabled();
	int num = m_Array.length();
	if (num==0)
		return;
	if (ldrType() == TypeSpline) {
		m_Array.setLogicalLength(0);
		return;
	}		
	for (int i=0;i<num;i++) {
		if (!isValidArrowDist(m_Array.at(i))) {
			m_Array.removeAt(i);
			--i;
		}
	}
}
Acad::ErrorStatus CpAoLeader::moveGripArrow(const AcDbIntArray& indices,
											const AcGeVector3d& offset)
{
	assertWriteEnabled();
	AcGeVector3d off = offset.orthoProject(normal().crossProduct(vtDir1()));
	int index = indices[0] - 3;
	int real = getRealIndex(index);

	AcGePoint3d opt = AcGePoint3d(ptPos() + vtDir1().normalize()*m_Array[real]);
	AcGePoint3d npt = AcGePoint3d(opt + off);
	if (externPt1(ptPos(), ptPos()+vtDir1(), npt)
		||externPt1(ptPos()+vtDir1(), ptPos(), npt))
		return Acad::eNotApplicable;
	
	double dist = ptPos().distanceTo(npt);
	m_Array.setAt(real, dist);
	return Acad::eOk;
}

//표현 범위 밖이라 제외된것을 포함, 실제 몇번째이지 리턴.
int CpAoLeader::getRealIndex(int index) const
{
	assertReadEnabled();
	int count = -1;

	int i;	//-- by iknow... 2006.7.3 --// vc8 for scpoe...
	for (i=0;i<m_Array.length();i++) {
		if (isValidArrowDist(m_Array.at(i))) // 점이 내부에 있을때 마다 1씩 증가.
			++count;
		if (index == count)
			return i;			
	}
	return i;
}


Adesk::UInt16 CpAoLeader::realDimclrd() const
{
	assertReadEnabled();
	static Adesk::UInt16 tmpclrd;
	Adesk::UInt16 rclr, clr;
	rclr = clr = dimclrd();
	if (tmpclrd != clr) { // 다르면. 색저장..
		tmpclrd = clr;
		rclr = getRealClr(clr); // 설정별 색 교정.
	}
	return rclr;
}

Adesk::UInt16 CpAoLeader::realDimclrt() const
{
	assertReadEnabled();
	static Adesk::UInt16 tmpclrt;
	Adesk::UInt16 rclr, clr;
	rclr = clr = dimclrt();
	if (tmpclrt != clr) { // 다르면. 색저장..
		tmpclrt = clr;
		rclr = getRealClr(clr); // 설정별 색 교정.
	}
	return rclr;
}

Adesk::UInt16 CpAoLeader::getRealClr(Adesk::UInt16 clr) const
{
// 색상 보정... 오토 캐드 표준에 맞춤.
// byblock은 기본 7
// bylayer(256)는 엔티티가 포함된 레이어 색과 직결.
// byblock(0)은 엔티티의 색 설정. 을 따른다.(  -> 엔티티색 -> 
// byblock에 byblock이면. 7
	assertReadEnabled();
	Adesk::UInt16 layClr, entClr = this->colorIndex();

	AcDbLayerTableRecord* pRec;
	if (acdbOpenObject(pRec, this->layerId(), AcDb::kForRead) != Acad::eOk)		return clr;

	layClr = (pRec->color()).colorIndex();
	pRec->close();

	if (clr == 256) // 최우선.. 
		return layClr;

	else if (clr == 0) {
		if (entClr == 256)
			return layClr;
		return entClr;
	}
	else	// 색이 정해진 경우.
		return clr;
}

AcGePoint3dArray CpAoLeader::validArrowPtArray() const //실제 표현범위내 표현.
{
	assertReadEnabled();
	AcGePoint3d pnt;
	AcGePoint3dArray arr;
	for (int i=0;i<m_Array.length();i++) {
		if (isValidArrowDist(m_Array[i])) {
			pnt = ptPos() + vtDir1().normalize() * m_Array[i];
			arr.append(pnt);
		}
	}
	return arr;
}

bool CpAoLeader::isValidArrowDist(const double dist) const //점이 표현범위내인지.
{
	assertReadEnabled();
	AcGePoint3d ept, ipt;

	CStringArray str;
	int len = getStrArray(this, str);

	ept = ptPos()+vtDir1()+vtDir2();
	ept = ept + getSpacingVec() * (len - 1);

	AcGeLine3d line1, line2;
	line1.set(ptPos(), ptPos()+vtDir1());
	line2.set(ept, ept+vtDir2());
	line1.intersectWith(line2, ipt);

	double limit;
	double val1 = ptPos().distanceTo(ipt);
	double val2 = vtDir1().length();
	(val1 < val2)? limit = val1 : limit = val2;

	if (0 < dist && dist < limit)
		return true;
	return false;
}

Acad::ErrorStatus CpAoLeader::set(const AcGePoint3d ptPos,
								  const AcGeVector3d vtDir1,
								  const AcGeVector3d vtDir2,
								  const kLeaderType ltype)
{
    assertWriteEnabled();
	setPtPos(ptPos);
	setVtDir1(vtDir1);
	setVtDir2(vtDir2);
	setLdrType(ltype);
	return Acad::eOk;
}
Acad::ErrorStatus CpAoLeader::dimStyleDefaultSet()
{
	AcDbObjectId val;
	AcDbDatabase * pDb = acdbHostApplicationServices()->workingDatabase();
	val = pDb->dimstyle();
	return setDimensionStyle(val);
}
//---------------------------------------------------------------------------------
AcGeVector3d CpAoLeader::getSpacingVec() const
{
	AcGeVector3d under = vtDir2().crossProduct(normal()).normalize();
	if ((ptPos()+vtDir1()).x >= (ptPos()+vtDir1()+vtDir2()).x)
		under.negate();

	double tx, gp, sc;
	if ((tx=dimtxt())==0)		tx = 1;
	if ((gp=dimgap())==0)		gp = 1;
	if ((sc=dimscale())==0)		sc = 1;

	double val = tx * 1.8 * gp * sc * 1.6;	  //0.625의 역수
	return under * val;
}
AcGeVector3d CpAoLeader::getGapVec() const
{
	double tx, gp, sc;
	if ((gp=dimgap())==0)		gp = 1;
	if ((tx=dimtxt())==0)		tx = 1;
	if ((sc=dimscale())==0)		sc = 1;

	double val = gp * 1.6 * tx * sc * 0.5;	  //0.625의 역수
	return vtDir2().normalize() * val;
}
AcGePoint3dArray CpAoLeader::getEndPtArray() const
{
	AcGePoint3d tpt = ptPos()+vtDir1()+vtDir2();
	CStringArray str;
	int len = getStrArray(this, str);

	AcGePoint3dArray arr;
	for (int i=0;i<len;i++) { 
		arr.append(tpt);
		tpt = tpt + getSpacingVec();
	}
	return arr;
}
AcGePoint3dArray CpAoLeader::getIntPtArray() const
{
	AcGePoint3dArray arr = getEndPtArray();
	AcGePoint3d lm1, lm2, pt, vpt, ipt;
	lm1 = ptPos();
	lm2 = ptPos()+vtDir1();
	for (int i = 0;i < arr.length();i++) {
		pt = arr.at(i);
		vpt = pt + vtDir2().normalize();
		intersPt(lm1, lm2, pt, vpt, ipt);
		arr.setAt(i, ipt);
	}
	return arr;
}
AcGePoint3dArray CpAoLeader::getTxtPtArray() const
{
	AcGePoint3dArray arr = getEndPtArray();
	for (int i=0;i<arr.length();i++)
		arr.setAt(i, arr.at(i)+getGapVec());
	return arr;
}
AcGePoint3dArray CpAoLeader::getMidPtArray() const
{
	AcGePoint3dArray arr = getEndPtArray();
	for (int i=0;i<arr.length();i++)
		arr.setAt(i, arr.at(i)-vtDir2());
	return arr;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::serialIn(CpUtFiler& filer)
{
	Adesk::UInt16 version;
	filer.ReadItem(version, AcDb::kDxfInt16);
	if (version > VERSION_CPAOLEADER) return Acad::eMakeMeProxy;

	filer.ReadItem(m_idDimSty, AcDb::kDxfHardPointerId);
	filer.ReadItem(m_type, AcDb::kDxfInt8);

	TCHAR buf[1024];  
	filer.ReadItem(buf, AcDb::kDxfText);
	setAnnotation(buf);

	filer.ReadItem(m_normal, AcDb::kDxfXCoord);
	filer.ReadItem(m_ptPos, AcDb::kDxfXCoord+1);
	filer.ReadItem(m_vtDir1, AcDb::kDxfXCoord+2);
	filer.ReadItem(m_vtDir2, AcDb::kDxfXCoord+3);

	Adesk::UInt16 arrNum;
	filer.ReadItem(arrNum, AcDb::kDxfXInt16+1);

	ReadArray(filer, m_Array, AcDb::kDxfXReal);
	return Acad::eOk;
}

Acad::ErrorStatus CpAoLeader::serialOut(CpUtFiler& filer) const
{
	filer.WriteItem((Adesk::UInt16) VERSION_CPAOLEADER, AcDb::kDxfInt16);
	
	filer.WriteItem(m_idDimSty, AcDb::kDxfHardPointerId);
	filer.WriteItem(m_type, AcDb::kDxfInt8);

	filer.WriteItem(m_annotation, AcDb::kDxfText);

	filer.WriteItem(m_normal, AcDb::kDxfXCoord);
	filer.WriteItem(m_ptPos, AcDb::kDxfXCoord+1);
	filer.WriteItem(m_vtDir1, AcDb::kDxfXCoord+2);
	filer.WriteItem(m_vtDir2, AcDb::kDxfXCoord+3);

	Adesk::UInt16 arrNum = m_Array.length();
	filer.WriteItem(arrNum, AcDb::kDxfXInt16+1);

	WriteArray(filer, m_Array, AcDb::kDxfXReal);
	return Acad::eOk;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::dwgInFields(AcDbDwgFiler* pFiler)
{
	assertWriteEnabled();
	Acad::ErrorStatus es;

	if ((es = AcDbCurve::dwgInFields(pFiler)) != Acad::eOk) {
		return es;
	}

	CpUtFiler filer;
	filer.SetDwgFiler(pFiler);
	if ((es = serialIn(filer)) != Acad::eOk) return es;

	return es;
//	return pFiler->filerStatus();
}
//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::dwgOutFields(AcDbDwgFiler* pFiler) const
{
	assertReadEnabled();
	Acad::ErrorStatus es;

	if ((es = AcDbCurve::dwgOutFields(pFiler)) != Acad::eOk) {
		return es;
	}

	CpUtFiler filer;
	filer.SetDwgFiler(pFiler);
	if ((es = serialOut(filer)) != Acad::eOk) return es;

	return es;
//	return pFiler->filerStatus();
}
//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::dxfInFields(AcDbDxfFiler* pFiler)
{
	assertWriteEnabled();
	Acad::ErrorStatus es;

	if ((AcDbCurve::dxfInFields(pFiler) != Acad::eOk) ||
	    //!pFiler->atSubclassData("CpAoEntity"))
		!pFiler->atSubclassData(this->desc()->name())) //???
//		!pFiler->atSubclassData(this->isA()->name()))

		return pFiler->filerStatus();

	CpUtFiler filer;
	filer.SetDxfFiler(pFiler);
	if ((es = serialIn(filer)) != Acad::eOk) return es;

	return es;
//	return pFiler->filerStatus();
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::dxfOutFields(AcDbDxfFiler* pFiler) const
{
	assertReadEnabled();
	Acad::ErrorStatus es;

	if ((es = AcDbCurve::dxfOutFields(pFiler)) != Acad::eOk)
		return es;

	pFiler->writeItem(AcDb::kDxfSubclass, this->desc()->name());
//	pFiler->writeItem(AcDb::kDxfSubclass, this->isA()->name()); 

	CpUtFiler filer;
	filer.SetDxfFiler(pFiler);
	if ((es = serialOut(filer)) != Acad::eOk) return es;

	return es;
//	return pFiler->filerStatus();
}

//-----------------------------------------------------------------------------
AcDbHardPointerId CpAoLeader::dimensionStyle() const
{
	assertReadEnabled();
	return m_idDimSty;
}
Acad::ErrorStatus CpAoLeader::setDimensionStyle(const AcDbHardPointerId dimStyId)
{
	assertWriteEnabled();
	m_idDimSty = dimStyId;
	return Acad::eOk;
}
TCHAR* CpAoLeader::annotation() const 
{
	assertReadEnabled();
	return _tcsdup(m_annotation); 
}
Acad::ErrorStatus CpAoLeader::setAnnotation(const TCHAR* annotation) 
{
	assertWriteEnabled();

	if (m_annotation)
		free(m_annotation);
	m_annotation = _tcsdup(annotation); 

	return Acad::eOk;
}
AcGeVector3d CpAoLeader::normal() const
{
	assertReadEnabled();
	return m_normal;
}
Acad::ErrorStatus CpAoLeader::setNormal(const AcGeVector3d normal)
{
	assertWriteEnabled();
	m_normal = normal;
	return Acad::eOk;
}
Adesk::UInt8 CpAoLeader::ldrType() const
{
	assertReadEnabled();
	return m_type;
}

Acad::ErrorStatus CpAoLeader::setLdrType(Adesk::UInt8 ltype)
{
	assertWriteEnabled();
	m_type = ltype;
	return Acad::eOk;
}
AcGePoint3d CpAoLeader::ptPos() const
{
	assertReadEnabled();
	return m_ptPos;
}
Acad::ErrorStatus CpAoLeader::setPtPos(const AcGePoint3d ptPos)
{
	assertWriteEnabled();
	m_ptPos = ptPos;
	return Acad::eOk;
}
AcGeVector3d CpAoLeader::vtDir1() const
{
	assertReadEnabled();
	return m_vtDir1;
}
Acad::ErrorStatus CpAoLeader::setVtDir1(const AcGeVector3d vtDir1)
{
	assertWriteEnabled();	
	m_vtDir1 = vtDir1.orthoProject(normal());	// 평면위로 보정...
	return Acad::eOk;
}
AcGeVector3d CpAoLeader::vtDir2() const
{
	assertReadEnabled();
	return m_vtDir2;
}
Acad::ErrorStatus CpAoLeader::setVtDir2(const AcGeVector3d vtDir2)
{
	assertWriteEnabled();
	m_vtDir2 = vtDir2.orthoProject(normal());
	return Acad::eOk;
}
AcGeDoubleArray CpAoLeader::arrowArray() const
{
	assertReadEnabled();
	return m_Array;
}
Acad::ErrorStatus CpAoLeader::setArrowArray(const AcGeDoubleArray& arr)
{
	assertWriteEnabled();
	m_Array = arr;
	return Acad::eOk;
}
double CpAoLeader::dimasz() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 2.5;
	val = pRec->dimasz();
	pRec->close();
	return val;
}
Adesk::UInt16 CpAoLeader::dimclrd() const
{
	AcCmColor val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 7;
	val = pRec->dimclrd();
	pRec->close();
	return val.colorIndex();
}
Adesk::UInt16 CpAoLeader::dimclrt() const
{
	AcCmColor val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 7;
	val = pRec->dimclrt();
	pRec->close();
	return val.colorIndex();
}
AcDbObjectId CpAoLeader::dimldrblk() const
{
	AcDbObjectId val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return AcDbObjectId::kNull;
	val = pRec->dimldrblk();
	pRec->close();
	return val;
}
double CpAoLeader::dimscale() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 1.0;
	val = pRec->dimscale();
	pRec->close();
	return val;
}
AcDbObjectId CpAoLeader::dimtxsty() const
{
	AcDbObjectId val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return AcDbObjectId::kNull;
	val = pRec->dimtxsty();
	pRec->close();
	return val;
}
double CpAoLeader::dimtxt() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 2.5;
	val = pRec->dimtxt();
	pRec->close();
	return val;
}
double CpAoLeader::dimgap() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 0.625;
	val = pRec->dimgap();
	pRec->close();
	return val;
}


#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))

//-----------------------------------------------------------------------------
void CpAoLeader::subList() const
{
	assertReadEnabled();
	AcDbEntity::list();

	AcGePoint3d sp = ptPos();
	AcGePoint3d mp = ptPos()+vtDir1();
	AcGePoint3d ep = ptPos()+vtDir1()+vtDir2();

    acdbEcs2Ucs(asDblArray(sp), asDblArray(sp), asDblArray(m_normal), Adesk::kFalse);
    acdbEcs2Ucs(asDblArray(mp), asDblArray(mp), asDblArray(m_normal), Adesk::kFalse);
    acdbEcs2Ucs(asDblArray(ep), asDblArray(ep), asDblArray(m_normal), Adesk::kFalse);
	acutPrintf(_T("%1s%16s "), _T(""), _T("  Start Point : ")); 
    acutPrintf(_T("X = %-9.16q0, Y = %-9.16q0, Z = %-9.16q0\n"),  
               sp.x, sp.y, sp.z);
	acutPrintf(_T("%1s%16s "), _T(""), _T("  Mid Point : ")); 
    acutPrintf(_T("X = %-9.16q0, Y = %-9.16q0, Z = %-9.16q0\n"),  
               mp.x, mp.y, mp.z);
	acutPrintf(_T("%1s%16s "), _T(""), _T("  End Point : ")); 
    acutPrintf(_T("X = %-9.16q0, Y = %-9.16q0, Z = %-9.16q0\n"),  
               ep.x, ep.y, ep.z);

	AcDbObjectId objId;
	CString name;
	symbolIdToName(dimensionStyle(), name);
	acutPrintf(_T("   dimension style : %s\n"), (LPCTSTR)name); 
	acutPrintf(_T("   DIMSCALE  : %-9.16q0\n"), dimscale()); 
	acutPrintf(_T("   DIMASZ    : %-9.16q0\n"), dimasz()); 

	symbolIdToName(dimldrblk(), name);
	if(name==_T("AcDbObjectId::kNull")) 
		name=_T("_ClosedFilled"); 
	acutPrintf(_T("   DIMLDRBLK : %s\n"), (LPCTSTR)name); 
	acutPrintf(_T("   DIMTXT    : %-9.16q0\n"), dimtxt()); 

	symbolIdToName(dimtxsty(), name);
	acutPrintf(_T("   DIMTXSTY  : %s\n"), (LPCTSTR)name); 
	acutPrintf(_T("   DIMCLRD   : %d\n"), dimclrd()); 
	acutPrintf(_T("   DIMCLRT   : %d\n"), dimclrt()); 
	acutPrintf(_T("   DIMGAP    : %-9.16q0\n"), dimgap()); 
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subTransformBy(const AcGeMatrix3d& xform)
{
	assertWriteEnabled();
	m_normal.transformBy(xform);
	m_ptPos.transformBy(xform);
	m_vtDir1.transformBy(xform);
	m_vtDir2.transformBy(xform);
	return Acad::eOk;
}

//-----------------------------------------------------------------------------
Adesk::Boolean CpAoLeader::subWorldDraw(AcGiWorldDraw* mode)
{
	assertReadEnabled();

	AcGePoint3d ptList[2];
	ptList[0] = ptList[1] = ptPos();
	mode->subEntityTraits().setSelectionMarker(-1);	// 모두 -1
	mode->geometry().polyline(2, ptList);

	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		pDisplay->setDisplayData(this);
		pDisplay->setWorldDraw(mode);
		pDisplay->draw();
		delete pDisplay;
	}
	return Acad::eOk;
}

//---------------------------------------------------------------------------------
void CpAoLeader::subViewportDraw(AcGiViewportDraw* mode)
{
	assertReadEnabled();
	AcDbEntity::subViewportDraw(mode);
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subExplode(AcDbVoidPtrArray& entitySet) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		pDisplay->setDisplayData(this);
		pDisplay->setWorldDraw(NULL);
		pDisplay->draw();
		pDisplay->getExplodeEnt(entitySet); // 이렇게두 되겠지.
		delete pDisplay;
	}
	return Acad::eOk;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subGetOsnapPoints(AcDb::OsnapMode osnapMode,
                                                 int gsSelectionMark,
                                                 const AcGePoint3d& pickPoint,
                                                 const AcGePoint3d& lastPoint,
                                                 const AcGeMatrix3d& viewXform,
                                                 AcGePoint3dArray& snapPoints,
                                                 AcDbIntArray& geomIds) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getOsnapPoints(osnapMode, gsSelectionMark, pickPoint, lastPoint,
									  viewXform, snapPoints, geomIds);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subGetGripPoints(AcGePoint3dArray& gripPoints,
                                                AcDbIntArray& osnapModes,
                                                AcDbIntArray& geomIds) const
{
	assertReadEnabled();

	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getGripPoints(gripPoints, osnapModes, geomIds);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subMoveGripPointsAt(const AcDbIntArray& indices,
											   const AcGeVector3d& offset)
{
	assertWriteEnabled();

    if (indices.length()== 0 || offset.isZeroLength())
        return Acad::eOk;

	if (indices[0] > 2)
		moveGripArrow(indices, offset);// 다중 화살표 처리..

	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->moveGripPointsAt(indices, offset);
		pDisplay->getComputeData(this);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subIntersectWith(const AcDbEntity* pEnt,
                                            AcDb::Intersect intType,
                                            AcGePoint3dArray& points,
                                            int thisGsMarker,
                                            int otherGsMarker) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->intersectWith(pEnt, intType, points, thisGsMarker, otherGsMarker);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subIntersectWith(const AcDbEntity* pEnt,
                                            AcDb::Intersect intType,
                                            const AcGePlane& projPlane,
                                            AcGePoint3dArray& points,
                                            int thisGsMarker,
                                            int otherGsMarker) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->intersectWith(pEnt, intType, projPlane, points, thisGsMarker, otherGsMarker);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subGetClosestPointTo(const AcGePoint3d& givenPnt,
                                                AcGePoint3d& pointOnCurve,
                                                Adesk::Boolean extend) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getClosestPointTo(givenPnt, pointOnCurve, extend);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subGetClosestPointTo(const AcGePoint3d& givenPnt,
                                                const AcGeVector3d& direction,
                                                AcGePoint3d& pointOnCurve,
                                                Adesk::Boolean extend) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getClosestPointTo(givenPnt, direction, pointOnCurve, extend);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subGetTransformedCopy(const AcGeMatrix3d& xform,
                                                     AcDbEntity*& pEnt) const
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpAoLeader::getTransformedCopy() called."));  
#endif // OARXWIZDEBUG

	assertReadEnabled();
	// TODO: implement this function.

	CpAoLeader* pLed = new CpAoLeader;
	if (pLed) {
		pLed->setData(this);
		pLed->transformBy(xform);
		pEnt = CpAoLeader::cast(pLed);
		return Acad::eOk;
	}
	return Acad::eNotApplicable;
//	return AcDbEntity::getTransformedCopy(xform, pEnt);
}

//---------------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::subGetClassID(CLSID* pClsid) const
{
	assertReadEnabled();
	// TODO: implement this function.
	WCHAR buf[32];
	swprintf(buf, L"%s.%d", PROGID_CPAOLEADER, VERSION_CPAOLEADER); // L"CpAoWrap.ComCpAoEntity.1"

	HRESULT hResult = ::CLSIDFromProgID(LPCOLESTR(buf), pClsid);
	if (FAILED(hResult)) return Acad::eNotImplemented;

//	return AcDbEntity::getClassID(pClsid);
	return Acad::eOk;
}

#else

void CpAoLeader::list() const
{
	assertReadEnabled();
	AcDbEntity::list();

	AcGePoint3d sp = ptPos();
	AcGePoint3d mp = ptPos()+vtDir1();
	AcGePoint3d ep = ptPos()+vtDir1()+vtDir2();

    acdbEcs2Ucs(asDblArray(sp), asDblArray(sp), asDblArray(m_normal), Adesk::kFalse);
    acdbEcs2Ucs(asDblArray(mp), asDblArray(mp), asDblArray(m_normal), Adesk::kFalse);
    acdbEcs2Ucs(asDblArray(ep), asDblArray(ep), asDblArray(m_normal), Adesk::kFalse);
	acutPrintf(_T("%1s%16s "), _T(""), _T("  Start Point : ")); 
    acutPrintf(_T("X = %-9.16q0, Y = %-9.16q0, Z = %-9.16q0\n"),  
               sp.x, sp.y, sp.z);
	acutPrintf(_T("%1s%16s "), _T(""), _T("  Mid Point : ")); 
    acutPrintf(_T("X = %-9.16q0, Y = %-9.16q0, Z = %-9.16q0\n"),  
               mp.x, mp.y, mp.z);
	acutPrintf(_T("%1s%16s "), _T(""), _T("  End Point : ")); 
    acutPrintf(_T("X = %-9.16q0, Y = %-9.16q0, Z = %-9.16q0\n"),  
               ep.x, ep.y, ep.z);

	AcDbObjectId objId;
	CString name;
	symbolIdToName(dimensionStyle(), name);
	acutPrintf(_T("   dimension style : %s\n"), (LPCTSTR)name); 
	acutPrintf(_T("   DIMSCALE  : %-9.16q0\n"), dimscale()); 
	acutPrintf(_T("   DIMASZ    : %-9.16q0\n"), dimasz()); 

	symbolIdToName(dimldrblk(), name);
	if(name==_T("AcDbObjectId::kNull")) 
		name=_T("_ClosedFilled"); 
	acutPrintf(_T("   DIMLDRBLK : %s\n"), (LPCTSTR)name); 
	acutPrintf(_T("   DIMTXT    : %-9.16q0\n"), dimtxt()); 

	symbolIdToName(dimtxsty(), name);
	acutPrintf(_T("   DIMTXSTY  : %s\n"), (LPCTSTR)name); 
	acutPrintf(_T("   DIMCLRD   : %d\n"), dimclrd()); 
	acutPrintf(_T("   DIMCLRT   : %d\n"), dimclrt()); 
	acutPrintf(_T("   DIMGAP    : %-9.16q0\n"), dimgap()); 
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::transformBy(const AcGeMatrix3d& xform)
{
	assertWriteEnabled();
	m_normal.transformBy(xform);
	m_ptPos.transformBy(xform);
	m_vtDir1.transformBy(xform);
	m_vtDir2.transformBy(xform);
	return Acad::eOk;
}

//-----------------------------------------------------------------------------
Adesk::Boolean CpAoLeader::worldDraw(AcGiWorldDraw* mode)
{
	assertReadEnabled();

	AcGePoint3d ptList[2];
	ptList[0] = ptList[1] = ptPos();
	mode->subEntityTraits().setSelectionMarker(-1);	// 모두 -1
	mode->geometry().polyline(2, ptList);

	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		pDisplay->setDisplayData(this);
		pDisplay->setWorldDraw(mode);
		pDisplay->draw();
		delete pDisplay;
	}
	return Acad::eOk;
}

//---------------------------------------------------------------------------------
void CpAoLeader::viewportDraw(AcGiViewportDraw* mode)
{
	assertReadEnabled();
	AcDbEntity::viewportDraw(mode);
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::explode(AcDbVoidPtrArray& entitySet) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		pDisplay->setDisplayData(this);
		pDisplay->setWorldDraw(NULL);
		pDisplay->draw();
		pDisplay->getExplodeEnt(entitySet); // 이렇게두 되겠지.
		delete pDisplay;
	}
	return Acad::eOk;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::getOsnapPoints(AcDb::OsnapMode osnapMode,
                                                 int gsSelectionMark,
                                                 const AcGePoint3d& pickPoint,
                                                 const AcGePoint3d& lastPoint,
                                                 const AcGeMatrix3d& viewXform,
                                                 AcGePoint3dArray& snapPoints,
                                                 AcDbIntArray& geomIds) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getOsnapPoints(osnapMode, gsSelectionMark, pickPoint, lastPoint,
									  viewXform, snapPoints, geomIds);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::getGripPoints(AcGePoint3dArray& gripPoints,
                                                AcDbIntArray& osnapModes,
                                                AcDbIntArray& geomIds) const
{
	assertReadEnabled();

	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getGripPoints(gripPoints, osnapModes, geomIds);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::moveGripPointsAt(const AcDbIntArray& indices,
											   const AcGeVector3d& offset)
{
	assertWriteEnabled();

    if (indices.length()== 0 || offset.isZeroLength())
        return Acad::eOk;

	if (indices[0] > 2)
		moveGripArrow(indices, offset);// 다중 화살표 처리..

	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->moveGripPointsAt(indices, offset);
		pDisplay->getComputeData(this);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::intersectWith(const AcDbEntity* pEnt,
                                            AcDb::Intersect intType,
                                            AcGePoint3dArray& points,
                                            int thisGsMarker,
                                            int otherGsMarker) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->intersectWith(pEnt, intType, points, thisGsMarker, otherGsMarker);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::intersectWith(const AcDbEntity* pEnt,
                                            AcDb::Intersect intType,
                                            const AcGePlane& projPlane,
                                            AcGePoint3dArray& points,
                                            int thisGsMarker,
                                            int otherGsMarker) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->intersectWith(pEnt, intType, projPlane, points, thisGsMarker, otherGsMarker);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::getClosestPointTo(const AcGePoint3d& givenPnt,
                                                AcGePoint3d& pointOnCurve,
                                                Adesk::Boolean extend) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getClosestPointTo(givenPnt, pointOnCurve, extend);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::getClosestPointTo(const AcGePoint3d& givenPnt,
                                                const AcGeVector3d& direction,
                                                AcGePoint3d& pointOnCurve,
                                                Adesk::Boolean extend) const
{
	assertReadEnabled();
	LeaderDisplay* pDisplay = NewLeaderDisplay(ldrType());
	if(pDisplay) {
		Acad::ErrorStatus es;
		pDisplay->setDisplayData(this);
		es = pDisplay->getClosestPointTo(givenPnt, direction, pointOnCurve, extend);
		delete pDisplay;
		return es;
	}
	return Acad::eNotApplicable;
}

//-----------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::getTransformedCopy(const AcGeMatrix3d& xform,
                                                     AcDbEntity*& pEnt) const
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpAoLeader::getTransformedCopy() called."));  
#endif // OARXWIZDEBUG

	assertReadEnabled();
	// TODO: implement this function.

	CpAoLeader* pLed = new CpAoLeader;
	if (pLed) {
		pLed->setData(this);
		pLed->transformBy(xform);
		pEnt = CpAoLeader::cast(pLed);
		return Acad::eOk;
	}
	return Acad::eNotApplicable;
//	return AcDbEntity::getTransformedCopy(xform, pEnt);
}

//---------------------------------------------------------------------------------
Acad::ErrorStatus CpAoLeader::getClassID(CLSID* pClsid) const
{
	assertReadEnabled();
	// TODO: implement this function.
	WCHAR buf[32];
	swprintf(buf, L"%s.%d", PROGID_CPAOLEADER, VERSION_CPAOLEADER); // L"CpAoWrap.ComCpAoEntity.1"

	HRESULT hResult = ::CLSIDFromProgID(LPCOLESTR(buf), pClsid);
	if (FAILED(hResult)) return Acad::eNotImplemented;

//	return AcDbEntity::getClassID(pClsid);
	return Acad::eOk;
}

#endif

#undef	PROGID_CPAOLEADER
#undef	VERSION_CPAOLEADER