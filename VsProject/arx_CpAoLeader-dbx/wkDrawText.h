// wkDrawText.h: interface for the wkDrawText class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WKDRAWTEXT_H__68D53C22_C710_4925_9217_36FA860B8283__INCLUDED_)
#define AFX_WKDRAWTEXT_H__68D53C22_C710_4925_9217_36FA860B8283__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//  modified by kwangsik, CellAlignment¿Í µ¿ÀÏ

enum eTxtAlign {
	kTxtTopLeft	= 1,
	kTxtTopCenter,
	kTxtTopRight,
	kTxtMiddleLeft,
	kTxtMiddleCenter,
	kTxtMiddleRight,
	kTxtBottomLeft,
	kTxtBottomCenter,
	kTxtBottomRight
};




  



#include "wkDrawLine.h"



class wkDrawText : public wkDrawLine  
{
public:
	wkDrawText();
	virtual ~wkDrawText();

	virtual bool draw(const AcGePoint3d& opt, const TCHAR* str); 

	virtual void setJustify(eTxtAlign jst)	{ m_jst = jst; }
	virtual void setSize(double size)		{ m_size = size; }

	virtual void setDirection(const AcGeVector3d& dir) { m_dir = dir; }
	virtual void setDirection(const AcGeVector3d& normal, const AcGeVector3d& orient) {
							  AcGeVector3d dir = orient.crossProduct(normal);
							  setDirection(dir); }
	virtual void setTextstyle(const TCHAR* styname); 
	virtual void setTextstyle(AcDbObjectId styleId);
	virtual void setAcGiStyle();
	virtual double	calcRotation();
	virtual void	calcDrawPoint(const AcGePoint3d& opt, AcGePoint3d& npt, const TCHAR* str); 



protected:

	AcGiTextStyle	m_AcGiText;
	AcGeVector3d	m_dir;
	AcDbObjectId	m_txtSty;
	eTxtAlign		m_jst;
	double			m_size;
};

#endif // !defined(AFX_WKDRAWTEXT_H__68D53C22_C710_4925_9217_36FA860B8283__INCLUDED_)
