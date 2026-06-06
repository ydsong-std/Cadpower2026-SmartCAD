// CpOsMode.h: interface for the CpOsmode class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPOSMODE_H__A15C4452_1FE8_4D7D_A621_9145FD166157__INCLUDED_)
#define AFX_CPOSMODE_H__A15C4452_1FE8_4D7D_A621_9145FD166157__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//===========================================================================================
//
//  FILE:       CpOsMode.h
//
//  PROJECT:    CpWindow
//
//  COMPONENT:  CpOsMode
//
//  AUTHOR:     iknow
//
//  COMMENTS:   함수 수행전 오스냅 값을 특정값으로 일괄 지정, 수행후 이전값으로 복원하는
//				기존의 오스냅 처리방식에 사용자들의 불만이 있어서 작성하게됨.
//				필요한 오스냅 비트값만 추가해서 사용가능하고, 추가한 값만 삭제가능.
//              참고 사항 - R14 오스냅값이 도면에 저장됨. 2000부터 세션별 유일값을 가짐.
//
//  DATE:       2003.11.25   - new 로 생성하는 대신 static의 참조를 리턴함.
//
//===========================================================================================

class CpOsMode
{
public:
	enum OsMode	{	kNone	= 0,
					kEnd	= 1,	
					kMid	= 2,
					kCen	= 4,
					kNode	= 8,
					kQuad	= 0x10,
					kInt	= 0x20,
					kIns	= 0x40,
					kPerp	= 0x80,
					kTan	= 0x100,
					kNear	= 0x200,
					kQuick	= 0x400,
					kApint	= 0x800,
					kBITALL	= 0xfff,
					kExt	= 0x1000,	// 14및 LT 사용 불가
					kPar	= 0x2000,	// 14및 LT 사용 불가
					kMODEOFF= 0x4000	// 오스냅 모드 끄기, LT도 가능. (비트가 있을때. 꺼져 있는상태)
	};

	static	CpOsMode* GetPtr();
	int		initialize();
	int		restore();
	int		justRecover();

	int		setMask(int nAdd, int nSub);	
	int		addMask(int nAdd)	{return setMask(nAdd, 0); }
	int		subMask(int nSub)	{return setMask(0, nSub); }

private:

	CpOsMode();
	int		getOsMode();
	bool	setOsMode(int nVal);

	int		m_nOrigin;
	int		m_nCurrent;
	int		m_nAdd, m_nSubtract;
};

inline CpOsMode* CpOsModePtr() { return CpOsMode::GetPtr(); }
#define OsModePtr CpOsModePtr()

#endif // !defined(AFX_CPOSMODE_H__A15C4452_1FE8_4D7D_A621_9145FD166157__INCLUDED_)