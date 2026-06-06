#include "stdafx.h"
//#include "RgEhBlock.h"

RgEhBlock::RgEhBlock(void)
:RgEhObject()
{
	m_pRubObject = NULL;	
	m_nEventOption = REHM_BASEPOINT;
	m_nCurEventMode = REHM_BASEPOINT;
	m_nBaseLineMode = 0;
	m_offsetBaseLine = 0;
	m_bSticked = false;
	m_baseLineTolerance = 0;
	m_nRotationMode = 0;
	m_nMirrorMode=0;
	m_nBaseLineModeColor = 241;
	m_rotAngle = 0;
}

RgEhBlock::~RgEhBlock(void)
{
}


void RgEhBlock::SetBaseLineType(RgIntArray& entTypes,RgStringArray& layers,double tolDist)
{
	m_baseLineTypes.Append(entTypes);
	m_baseLineLayers.Append(layers);

	m_baseLineTolerance = tolDist;
}


bool RgEhBlock::IsOnEventMode(UINT nMode)
{
	if(m_nEventOption&nMode) return true;

	return false;
}

void RgEhBlock::SetCurEventMode(UINT nMode)
{	
	if(!IsOnEventMode(nMode)) return;

	m_nCurEventMode = nMode;

	if(m_nCurEventMode==REHM_ROTATION)
	{
		Erase();
		Draw(m_insertPoint);
	}
	else
	{
		Erase(true);
	}	
}



void RgEhBlock::OnKeyDown(UINT nChar)
{
	if(m_pRubObject==NULL) return;

	if(nChar==VK_CONTROL)
	{		
		ChangeOptioinMode();			
	}
	else if(nChar == VK_TAB)
	{
		ChangeBasePoint();		
	}
}


void RgEhBlock::ChangeOptioinMode()
{

	switch(m_nCurEventMode)
	{
	case REHM_BASEPOINT: ChangeBasePointOption();	break;					
	case REHM_BASELINE:	 ChangeBaseLineOption();	break;		
	case REHM_ROTATION:	 ChangeRotationOption();	break;		
	case REHM_MIRRORING: break;
	}
}

void RgEhBlock::ChangeBasePointOption()
{
	if(!IsOnEventMode(REHM_ROTATION)) return;

	m_nRotationMode++;
	if(m_nRotationMode>=4) m_nRotationMode = 0;

	Erase(true);
}

void RgEhBlock::ChangeBaseLineOption()
{
	if(!IsOnEventMode(REHM_BASELINE)) return;

	if(IsOnEventMode(REHM_MIRRORING))
	{
		m_nBaseLineMode++;
	}
	else
	{
		m_nBaseLineMode+=2;
	}

	if(m_nBaseLineMode>3)
	{
		m_nBaseLineMode = 0;
	}

	Erase(true);	
}

void RgEhBlock::ChangeRotationOption()
{
	if(!IsOnEventMode(REHM_MIRRORING)) return;

	m_nMirrorMode++;
	if(m_nMirrorMode>=2) m_nMirrorMode= 0;
	Erase(true);
}



void RgEhBlock::ChangeBasePoint()
{

	switch(m_nCurEventMode)
	{
	case REHM_BASEPOINT:
		m_pRubObject->NextBasePoint(); 
		Erase(true);		
		break;		

	case REHM_BASELINE:	 

		break;
	case REHM_ROTATION:	 break;
	case REHM_MIRRORING: break;
	}
}



void RgEhBlock::GetBaseLineModeState(double& angle,bool& bMirror)
{
	switch(m_nBaseLineMode)
	{
	case 0: angle = 0;		  bMirror = false; break;
	case 1: angle = 0;		  bMirror = true;  break;
	case 2: angle = DTR(180); bMirror = false; break;
	case 3: angle = DTR(180); bMirror = true; break;
	}	
}


void RgEhBlock::Draw(const AcGePoint3d& pt)
{	
	if(m_pRubObject==NULL) return;

	switch(CurEventMode())
	{
	case REHM_BASEPOINT: DrawBasePointMode(pt); break;
	case REHM_BASELINE:	 DrawBaseLineMode(pt); break;
	case REHM_ROTATION:	 DrawRotationMode(pt); break;
	case REHM_MIRRORING: DrawMirroringMode(pt); break;
	}	
}

void RgEhBlock::DrawBasePointMode(const AcGePoint3d& pt)
{

	AcGeMatrix3d mat;

	mat = GetBasePointTransform(pt);

	/*
	AcGePoint3d bpt = m_pRubObject->CurBasePoint();
	AcGeVector3d vec = pt - bpt;

	AcGeMatrix3d mat,tmat,rmat;

	double angle = m_nRotationMode*DTR(90);

	tmat.setTranslation(vec);
	rmat.setToRotation(angle,AcGeVector3d::kZAxis,bpt);

	mat = tmat*rmat;	
	*/

	m_transform = mat;

	m_pRubObject->Draw(mat);
}



void RgEhBlock::DrawBaseLineMode(const AcGePoint3d& pt)
{
	double rang,sang;
	bool bMirror;
	AcGeVector3d vec;
	AcGePoint3d ipt,tpt,bpt;

	bpt = m_pRubObject->CurBasePoint();

	GetBaseLineModeState(rang,bMirror);
	sang = m_rotAngle + rang;

	ipt = rg_polar(m_insertPoint,sang+DTR(90),m_offsetBaseLine);
	tpt = rg_polar(m_insertPoint,sang,100);	

	vec = ipt - bpt;

	AcGeMatrix3d mat,tmat,rmat,mmat;	

	rmat.setToRotation(sang,AcGeVector3d::kZAxis,bpt);

	tmat.setToTranslation(vec);

	if(bMirror)
	{
		mmat.setToMirroring(AcGeLine3d(m_insertPoint,tpt));
	}	

	mat = mmat*tmat*rmat;

	m_transform = mat;

	m_pRubObject->Draw(mat,m_nBaseLineModeColor);
}


void RgEhBlock::DrawRotationMode(const AcGePoint3d& pt)
{
	double angle = rg_angle(m_insertPoint,pt);

	AcGeMatrix3d mat;
	mat = GetRotationTransform(angle);

	m_transform = mat;

	m_pRubObject->Draw(mat);
}

AcGeMatrix3d RgEhBlock::GetBasePointTransform(const AcGePoint3d& pt)
{
	AcGePoint3d bpt = m_pRubObject->CurBasePoint();
	AcGeVector3d vec = pt - bpt;

	AcGeMatrix3d mat,tmat,rmat;

	double angle = m_nRotationMode*DTR(90);

	tmat.setTranslation(vec);
	rmat.setToRotation(angle,AcGeVector3d::kZAxis,bpt);

	mat = tmat*rmat;
	
	m_rotAngle = angle;

	return mat;	
}

AcGeMatrix3d RgEhBlock::GetRotationTransform(double angle)
{
	AcGePoint3d bpt = m_pRubObject->CurBasePoint();
	AcGeVector3d vec = m_insertPoint - bpt;

	AcGePoint3d tpt = rg_polar(m_insertPoint,angle,100);

	AcGeMatrix3d mat,tmat,rmat,mmat;	

	rmat.setToRotation(angle,AcGeVector3d::kZAxis,bpt);
	tmat.setTranslation(vec);	

	if(m_nMirrorMode==1)
	{
		mmat.setToMirroring(AcGeLine3d(m_insertPoint,tpt));
	}	

	mat = mmat*tmat*rmat;

	return mat;
}


void RgEhBlock::SetRotationAngle(double angle)
{
	m_rotAngle = angle;

	/*
	if(CurEventMode()==REHM_ROTATION)
	{
		m_transform = GetRotationTransform(angle);
	}
	*/
}

AcGeMatrix3d RgEhBlock::GetObjectTransform() 
{
	AcGeMatrix3d mat = m_transform;
	switch(CurEventMode())
	{
	case REHM_BASEPOINT: mat = GetBasePointTransform(m_insertPoint);break;	
	case REHM_ROTATION:	 mat = GetRotationTransform(m_rotAngle);	break;	
	}	

	return mat;
}


void RgEhBlock::DrawMirroringMode(const AcGePoint3d& pt)
{	
}


void RgEhBlock::OnMouseMove(UINT nFlag, const AcGePoint3d& pt)
{	
	Erase();	

	AcGePoint3d ptMouse = pt;

	if(m_pRubObject!=NULL)
	{
		UINT nEventMode = CurEventMode();
		if(IsOnEventMode(REHM_BASELINE) && (nEventMode==REHM_BASEPOINT || nEventMode==REHM_BASELINE))
		{
			AcGePoint3d ptOn;
			double angle;
			AcDbObjectId bid;		

			if(CheckBaseLine(ptMouse,bid,ptOn,angle))
			{			
				m_insertPoint = ptOn;
				m_baseLineId  = bid;

				if(!m_bSticked)
				{
					m_rotAngle = angle;
				}
				m_bSticked = true;			

				SetCurEventMode(REHM_BASELINE);
			}
			else
			{
				//m_rotAngle = 0;
				m_bSticked = false;
				SetCurEventMode(REHM_BASEPOINT);			

			}
		}
		else if(nEventMode==REHM_ROTATION && IsOrthoMode())
		{
			CalcOrthoPoint(pt,m_insertPoint,ptMouse);
		}
	}

	Draw(ptMouse);	
}

bool RgEhBlock::CheckBaseLine(const AcGePoint3d& pt,AcDbObjectId& baseLineId,AcGePoint3d& ptOn,double& angle)
{	
	AcGePoint3d pt1,pt2;

	pt1 = pt + AcGeVector3d(m_baseLineTolerance,m_baseLineTolerance,0);
	pt2 = pt - AcGeVector3d(m_baseLineTolerance,m_baseLineTolerance,0);

	AcDbObjectIdArray objIdArr;
	rg_getEntList(objIdArr, pt1,pt2, _T('C'), m_baseLineTypes,m_baseLineLayers);
	
	if(objIdArr.length()<1)  return false;

	AcDbCurve* pCurve= AcDbCurve::cast(rg_OpenObject(objIdArr.first(), false, false));
	if(pCurve == NULL) return false;


	AcGePoint3d opt,tpt;
	if(pCurve->getClosestPointTo(pt,opt)!=Acad::eOk)
	{
		pCurve->close();
		return false;
	}

	AcGeVector3d dvec;

	if(pCurve->getFirstDeriv(opt,dvec)!=Acad::eOk)
	{		
		pCurve->close();
		return false;
	}

	tpt = opt + dvec;

	angle = rg_angle(opt,tpt);
	ptOn = opt;
	baseLineId = pCurve->objectId();

	pCurve->close();

	return true;
}
