//----------------------------------------------------------------
//
//  CommonClass.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.12
//  Description : 
//
//----------------------------------------------------------------



#ifndef __CP8_COMMONCLASS_H_INCLUDED
#define __CP8_COMMONCLASS_H_INCLUDED

//----------------------------------------------------------------
// CpLayerColor Class 
//----------------------------------------------------------------
class CpLayerColor {
private:
	CString				m_strLayer;
	Adesk::UInt16		m_nColor;

public:
	// 레어어명을 리턴한다.
	CString				getLayer() const;
	// 레이어명을 설정한다.
	void				setLayer(const CString strLayer);

	// 색상을 리턴한다.
	Adesk::UInt16		getColor() const;
	// 색상을 설정한다.
	void				setColor(const Adesk::UInt16 nColor);
};

//----------------------------------------------------------------
// CpTextStyle Class 
//----------------------------------------------------------------
class CpTextStyle {
private:
	CString				m_strStyle;
	Adesk::UInt16		m_nHeight;

public:
	// 문자 유형을 리턴한다.
	CString				getStyle() const;
	// 문자 유형을 설정한다.
	void				setStyle(const CString strStyle);

	// 문자 높이를 리턴한다.
	Adesk::UInt16		getHeight() const;
	// 문자 높이를 설정한다.
	void				setHeight(const Adesk::UInt16 nHeight);
};

#endif // __CP8_COMMONCLASS_H_INCLUDED