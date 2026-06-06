//----------------------------------------------------------------
//
//  CommonClass.cpp
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.12
//  Description : 
//
//----------------------------------------------------------------

#include "stdafx.h"
#include "adesk.h"

#include "CommonClass.h"

//----------------------------------------------------------------
// CpLayerColor Class member functions
//----------------------------------------------------------------
// 레어어명을 리턴한다.
CString
CpLayerColor::getLayer() const
{
	return m_strLayer;
}

// 레이어명을 설정한다.
void
CpLayerColor::setLayer(const CString strLayer)
{
	m_strLayer = strLayer;
}

// 색상을 리턴한다.
Adesk::UInt16
CpLayerColor::getColor() const
{
	return m_nColor;
}

// 색상을 설정한다.
void
CpLayerColor::setColor(const Adesk::UInt16 nColor)
{
	m_nColor = nColor;
}


//----------------------------------------------------------------
// CpTextStyle Class member functions
//----------------------------------------------------------------
// 문자 유형을 리턴한다.
CString
CpTextStyle::getStyle() const
{
	return m_strStyle;
}

// 문자 유형을 설정한다.
void
CpTextStyle::setStyle(const CString strStyle)
{
	m_strStyle = strStyle;
}

// 문자 높이를 리턴한다.
Adesk::UInt16
CpTextStyle::getHeight() const
{
	return m_nHeight;
}

// 문자 높이를 설정한다.
void
CpTextStyle::setHeight(const Adesk::UInt16 nHeight)
{
	m_nHeight = nHeight;
}
