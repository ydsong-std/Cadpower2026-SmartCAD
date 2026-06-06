#include "stdafx.h"
#include "CusWalljig.h"
//#include "cadMath.h"
#include "dbents.h"
#include "dbsymtb.h"
//#include "postToDb.h"
#include "ads.h"

/////////////////////////Global Variable///////////////////
double g_LastAngle;
///////////////////////////////////////////////////////////

CCusWallJig::CCusWallJig(
	CCusWall *pWall,
    const AcGePoint3d& pt,
    const AcGeVector3d& normal)
: msPt(pt), mtempPt(pt),
  mNormal(normal)
{ 
	mWall = pWall;
	mLastAng = g_LastAngle;
	mIsArc = FALSE;
	mAlignment = 1;
	mUserPos = 0;
}

void CCusWallJig::doIt()
{
	if (!mWall) return;

	mWall->setNormal(mNormal);
	mWall->setLastAngle(mLastAng);
	mWall->vertexAppend(msPt, mIsArc);
	mWall->vertexSetAlignment(mAlignment);
	mWall->vertexSetUserPos(mUserPos);
	mWall->setPoint(msPt); //처음 클릭한 경우 끝점은 첫점과 같아야 함.(preview 정상)

	AcEdJig::DragStatus stat;
    do {
		if (mIsArc) 
		{
			if (mWall->vertexCount() > 2)
				setDispPrompt(_T("\n선(L)/정정(U)/정렬(J)/닫기(C)/<다음점>: ")); 
			else 
				setDispPrompt(_T("\n선(L)/정정(U)/정렬(J)/<다음점>: ")); 
		} else {
			if (mWall->vertexCount() > 2)
				setDispPrompt(_T("\n호(A)/정정(U)/정렬(J)/닫기(C)/<다음점>: ")); 
			else
				setDispPrompt(_T("\n호(A)/정정(U)/정렬(J)/<다음점>: ")); 
		}
		
		stat = drag();
		//NoChange 가 정상적인 입력이 종료된 상황을 가리킨다???
		//sampler() 함수가 동작하는 과정에서 kNormal이라 의미는 마우스의 좌표가
		//정상적으로 변하고 있다는 얘기이고,
		//kNoChange란 얘기는 마우스 클릭으로 좌표가 변화가 없음을 의미한다.
		//따라서 실제로 입력이 발생한 시점은 kNoChange로 처리해야 하고
		//kNormal 값으로 Key 값을 처리해야 한다.
		//return 된 stat 값으로 하지 않는 이유는 kNoChange는 kNormal로 변경되어
		//돌아온다. 이유는 모른다.
		if (stat == AcEdJig::kNormal) {
			mWall->vertexAppend(mePt, mIsArc, mAlignment, mUserPos);
			msPt = mePt;
		}
	} while (stat == AcEdJig::kNormal || 
		stat == AcEdJig::kKW1 || //'A' or 'L' option
		stat == AcEdJig::kKW2 || //'U' option
		stat == AcEdJig::kKW3);	 //'J' option

	switch (stat) {
	case AcEdJig::kNull : //User <Enter> with no data
		g_LastAngle = mWall->lastAngle();
		break;
	case AcEdJig::kCancel :
		mWall->cancel();
		break;
	}
}

// This function is called by the drag function in order to
// aquire a sample input
//
AcEdJig::DragStatus
CCusWallJig::sampler()
{
    DragStatus stat;

	// set the special cursor type. If no cursor type is 
    // specified then acquireXXX method selects one for you.
    // 선이 나타나지 않도록 하는 함수
    //setSpecialCursorType(AcEdJig::kCrosshair); 

	if (mIsArc) {
		if (mWall->vertexCount() > 2)
			setKeywordList(_T("L U J C")); 
		else setKeywordList(_T("L U J")); 
	} else {
		if (mWall->vertexCount() > 2)
			setKeywordList(_T("A U J C")); 
		else setKeywordList(_T("A U J")); 
	}

    setUserInputControls((UserInputControls)
	                 (kNullResponseAccepted|kAccept3dCoordinates |
	                  kDontUpdateLastPoint));
						//kAnyBlankTerminatesInput
    stat = acquirePoint(mePt, msPt);
	switch (stat) {
	case AcEdJig::kNormal :
		if (mtempPt != mePt) {
			mtempPt = mePt;
			mWall->setPoint(mePt);
		} else stat = AcEdJig::kNoChange;
		break;
	case AcEdJig::kKW1 : //Option 'A' 
		mIsArc = !mIsArc;
		mWall->vertexSetArcLast(mIsArc);	
		break;
	case AcEdJig::kKW2 : //Option 'U'
		mWall->vertexRemoveLast(msPt, mIsArc, mAlignment);
		break;
	case AcEdJig::kKW3 : //Option 'J'
		{ //정렬 설정
			ads_initget(RSG_OTHER, _T("T B M U")); 
			TCHAR Key[10] = {0};
			ads_printf(_T("\n상단(T)/중간(M)/하단(B)/사용자(U) - ")); 
			switch (mAlignment) {
	case 0 : ads_printf(_T("<상단>: ")); break; 
	case 1 : ads_printf(_T("<중간>: ")); break; 
	case 2 : ads_printf(_T("<하단>: ")); break; 
	case 3 : ads_printf(_T("<사용자(%.2lf)>: "), mUserPos); break; 
			}
			int status = ads_getstring(0, NULL, Key);
			double dist;
			if (status == RTNORM && Key[0]) {
				switch (Key[0]) {
				case _T('t') : case _T('T') : 
					mWall->vertexSetAlignment(0);
					mAlignment = 0;
					break;
				case _T('b') : case _T('B') : 
					mWall->vertexSetAlignment(2);
					mAlignment = 2;
					break;
				case _T('m') : case _T('M') : 
					mWall->vertexSetAlignment(1);
					mAlignment = 1;
					break;
				case _T('u') : case _T('U') : 
					ads_printf(_T("\n현재 위치 : %.3lf"), mUserPos); 
					status = ads_getreal(_T("\n거리: "), &dist); 
					if (status == RTNORM) {
						mUserPos = dist;
						mWall->vertexSetUserPos(mUserPos);
					}
					mWall->vertexSetAlignment(3);
					mAlignment = 3;
					break;
				}
			} 
		}
		break;
	case AcEdJig::kKW4 : //Option 'C'
		//close 처리
		mWall->vertexClose(mIsArc);
		stat = AcEdJig::kNull;
		break;
	}

    return stat;
}

Adesk::Boolean
CCusWallJig::update()
{
    return Adesk::kTrue;
}

// This function must be implemented to return a pointer to
// the entity being manipulated by the jig.
//
AcDbEntity*
CCusWallJig::entity() const
{
    return mWall;
}

void CCusWallJig::setAlignment(int align)
{
	mAlignment = align;
}

void CCusWallJig::setUserPos(double userpos)
{
	mUserPos = userpos;
}
