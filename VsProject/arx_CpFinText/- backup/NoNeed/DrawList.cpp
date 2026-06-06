/////////////////////////////////////////////////////////////////////
// DrawList.cpp

#include "stdafx.h"
#include "drawlist.h"


/////////////////////////////////////////////////////////////////////////
void CDrawList::DrawFinTextList()
{
	int osmode = getSysVarInt("OSMODE");
    setSysVarInt("OSMODE", 33);

	int rc;
	rc = ads_getpoint(NULL, "\n도면의 좌측 하단 코너점 point: ", asDblArray(mLL));
    if (rc != RTNORM) {
		setSysVarInt("OSMODE", osmode);
		return;
	}

    rc = ads_getcorner(LL, "\n도면의 우측 상단 코너점 point: ", asDblArray(mUR));
    if (rc != RTNORM) {
		setSysVarInt("OSMODE", osmode);
		return;
	}
	
    rc = ads_ssget("W", asDblArray(mLL), asDblArray(mUR), NULL, ss);
    if (rc == RTNORM) {
		long length;
		ads_sslength(ss, &length);
		ads_ssfree(ss);
		if (length > 0L) {
			CString msg;
			msg.Format("해당 영역에 %ld 개의 entity가 있습니다." \\
				"\n\n그래도 계속 작업 하시겠습니까 ?", length);
			if (AfxMessageBox(msg, MB_YESNO) == IDNO) {
				setSysVarInt("OSMODE", osmode);
				return;
			}
        }
    }

	mSCALE = getSysVarDouble("LTSCALE");
	CalcPaperLimit();	

	m_DataList.Open(m_DataPath, OPEN_ALWAYS, sizeof(tROOMHEAD));
	
	m_DataHead = new tROOMHEAD;
	if (m_DataList.GetLastRecordNo() == 0) {
		m_DataHead->code = -1;
		m_DataList.SaveHead(m_DataHead);
	}
	else m_DataList.ReadHead(m_DataHead);

	m_DataList.IndexMake(m_DataHead->code);


	setSysVarInt("BLIPMODE", 0);



}
//////////////////////////////////////////////////////////////////////////////
void CDrawList::CalcPaperLimit()
{
	double w;

	CreateTextStyle(pCFG.getTextUniFont(), pCFG.getTextBigFont());
	GetTextSize("한글", pCFG.getTextHeight() * mSCALE, pCfg.TextWidth(), &w, &mTH);
    mLS = (mTH * 3) * SCALE;    // line space

    mDX = 10 * mSCALE;    /* x distance from UL */
    mDY = 60 * mSCALE;    /* y distance from UL */
    mTH = 0;

	//Upper Left corner point
    mUL.x = mLL.x;
	mUL.y = mUR.y;
	mUL.z = 0;

    mHL = mUL.distanceTo(mUR) - (mDX * 2.0); //수평선의 길이
    
	mORGPT.x = mUL.x + mDX;
    mORGPT.y = mUL.y - mDY;
    mORGPT.z = 0;

	//도면 한장당 그릴수있는 줄 숫자
    mMAXLINE = (mORGPT.y - mLL.y - mDX) / mLS; 

}
////////////////////////////////////////////////////////////////////
double CDrawList::GetShellWidth(CString string, 
								const double TextHeight, 
								const double TextWidth,
								double width)
{
    double w, h;

	if (string.IsEmpty() == 0) return(width);
    int count = 0;
	char *pStr = string.GetBuffer(string.GetLength());
    char *ps = strtok(string, "\\/+");
    while ((ps != NULL) && (count <= 2)) {
        count++;
		GetTextSize(string, pCFG.getTextHeight() * mSCALE, pCfg.TextWidth(), &w, &h);
        w = w + (h * 2.0);
        if (w > width) width = w;
        ps = strtok(NULL, "\\/+");
    }
    return(width);

}