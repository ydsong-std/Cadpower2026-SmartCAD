// RoomName.cpp : implementation file
//

#include "stdafx.h"
#include "RoomName.h"
#include "EntMake.h"
#include "ConfigDlg.h"
#include "utility.h"


/////////////////////////////////////////////////////////////////////////////
// CRoomName


CRoomName::CRoomName()
{
	m_RecordNo = -1;
	m_RoomNo.Empty();
	m_RoomName.Empty();
	m_Height = 0;
	m_Area = 0;
}

//*******************************************************************
void CRoomName::DoOrderRoomName(int		Order,
								int		RecordNo,
								CString RoomNo,
								CString RoomName,
								double  Height,		
								double  Area)
{

	setSysVarInt(_T("CMDECHO"), 0);	

    AcGePoint3d pt;
	int rc = GetPoint(NULL, _T("실번호,실명을 쓸위치에 포인팅하세요: \n"), asDblArray(pt));	
	if (rc != RTNORM) return;

	m_Order = Order;		//작업고유번호
	m_RecordNo = RecordNo;  //DataBase의 RecordNumber
	m_RoomNo = RoomNo;		//실번호
	m_RoomName = RoomName;	//실명
	m_Height = Height;		//천정고(mm)
	m_Area = Area;			//면적(m2)

	m_Scale = getSysVarDouble(_T("LTSCALE"));	

    if (!MakeRoomName(pt)) return;

	ads_name ename;
    ads_entlast(ename);

	int ortho = getSysVarInt(_T("ORTHOMODE"));	
    setSysVarInt(_T("ORTHOMODE"), 0);	

	rc = ads_command(RTSTR, _T("_MOVE"),	
					 RTENAME, ename, 
					 RTSTR, _T(""),	
					 RTPOINT, asDblArray(pt),
					 RTSTR, PAUSE,
					 RTNONE);
	
    setSysVarInt(_T("ORTHOMODE"), ortho);	

}
/////////////////////////////////////////////////////////////////////////////
BOOL CRoomName::ModifyRoomName(ads_name ename, 
							   AcDbObjectId blockId, 
							   AcGePoint3d insertPt,
							    int		Order,
								int		RecordNo,
								CString RoomNo,
								CString RoomName,
								double  Height,		
								double  Area)
{

	setSysVarInt(_T("CMDECHO"), 0);	

	m_Order = Order;		//작업고유번호
	m_RecordNo = RecordNo;  //DataBase의 RecordNumber
	m_RoomNo = RoomNo;		//실번호
	m_RoomName = RoomName;	//실명
	m_Height = Height;		//천정고(mm)
	m_Area = Area;			//면적(m2)

	m_Scale = getSysVarDouble(_T("LTSCALE"));	

	if (!IsDataChenged(blockId)) return FALSE;
	
	//기존 entity를 지운다.
	ads_entdel(ename);

    if (!MakeRoomName(insertPt)) return FALSE;

	return TRUE;
}
//************************************************************************
BOOL CRoomName::MakeRoomName(const AcGePoint3d pInsert)
{
	double x, h, x1, h1, x2, h2, x3, h3;
	AcGePoint3d p1, p2, p3;
	double spc;
	AcGePoint3d lm, um;

    setSysVarInt(_T("OSMODE"), 0);	
    setSysVarInt(_T("BLIPMODE"), 1);	

	CreateTextStyle(pCFG.getRoomUniFont(), pCFG.getRoomBigFont());

    if (m_RoomNo.GetLength() < 3) 
		 GetTextSize(_T("567"), pCFG.getRoomHeight() * m_Scale,		
					 pCFG.getRoomWidth(), x1, h1);
    else GetTextSize(m_RoomNo, pCFG.getRoomHeight() * m_Scale, 
					 pCFG.getRoomWidth(), x1, h1);

    GetTextSize(m_RoomName, pCFG.getRoomHeight() * m_Scale, 
				pCFG.getRoomWidth(), x2, h2);

	CString string;
    if (m_Height > 0) {
		string.Format(_T("CH=%g"), m_Height);	
		GetTextSize(string, pCFG.getRoomHeight() * m_Scale, 
					pCFG.getRoomWidth(), x3, h3);
	}
    else GetTextSize(_T("2400"), pCFG.getRoomHeight() * m_Scale,	
					 pCFG.getRoomWidth(), x3, h3);

	CString csM2, csPy;

    switch (pCFG.getBoxId())
	{
    case 0: 
		x = 0.0; 
		h = 0.0; 
		break;
    case 1: 
		x = x2 + (h2 * 2.0);      
		h = h2 * pCFG.getBoxHeight(); 
		break;
    case 2: 
		x = x1 + x2 + (h2 * 4.0); 
		h = h2 * pCFG.getBoxHeight(); 
		break;
	case 3: 
		if (m_Area > 0.0) csM2.Format(_T("%g M2"), m_Area);	
		else csM2.Empty();
		x = x2 + (h2 * 2.0);   //실명칸폭

		if (!csM2.IsEmpty()) 
			 GetTextSize(csM2, pCFG.getRoomHeight() * m_Scale, 
						 pCFG.getRoomWidth(), x1, h1);
		else GetTextSize(_T("34.567 M2"), pCFG.getRoomHeight() * m_Scale,	
						 pCFG.getRoomWidth(), x1, h1);
        x1 = x1 + (h1 * 2.0);  //M2면적칸폭
		
		if (x1 > x) x = x1; 
        h = h2 * (pCFG.getBoxHeight() * 2);
        break;
    case 4:
		if (m_Area > 0.0) {
			csM2.Format(_T("%g M2"), m_Area);	
			double area = RoundDn(m_Area * 0.3025, pCFG.getAreaDigitNo());
			csPy.Format(_T("%g 평"), area);		
		}
		else {
			csM2.Empty();
			csPy.Empty();
		}
		x = x2 + (h2 * 2.0);   //실명칸폭
		if (!csM2.IsEmpty()) 
			 GetTextSize(csM2, pCFG.getRoomHeight() * m_Scale, 
						 pCFG.getRoomWidth(), x1, h1);
		else GetTextSize(_T("34.567 M2"), pCFG.getRoomHeight() * m_Scale,	
						 pCFG.getRoomWidth(), x1, h1);

        x1 = x1 + (h1 * 2.0);  //M2면적칸폭
		if (!csPy.IsEmpty()) 
			 GetTextSize(csPy, pCFG.getRoomHeight() * m_Scale, 
						 pCFG.getRoomWidth(), x2, h2);
		else GetTextSize(_T("34.567 평"), pCFG.getRoomHeight() * m_Scale,	
						 pCFG.getRoomWidth(), x2, h2);
        x2 = x2 + (h2 * 2.0);  //평 면적칸폭

		if ((x1 + x2) > x) x = x1 + x2; 
		else {
			x1 = x1 / (x1 + x2) * x;
			x2 = x - x1;
		}
        h = h2 * (pCFG.getBoxHeight() * 2);
        break;
    case 5: 
		x = x2 + (h2 * 2.0);
        if (x < (x1 + x3 + (h2 * 4.0))) x = x1 + x3 + (h2 * 4.0);
        h = h2 * (pCFG.getBoxHeight() * 2);
        break;
    }

	AcGePoint3d ll(0, 0, 0);
	AcGePoint3d lr(x, 0, 0);
	AcGePoint3d ul(0, h, 0);
	AcGePoint3d ur(x, h, 0);

	AcDbBlockTableRecord* newBlkRec;
	AcDbObjectId newBlkRecId;
	Acad::ErrorStatus es;
	es = defineNewAnonymousBlock(newBlkRec, newBlkRecId);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
		return false;
	}
	TCHAR *blockname;	
	newBlkRec->getName(blockname);

	CreateLayer(pCFG.getArrowLayer(), pCFG.getArrowColor());

	if (pCFG.getBoxId() > 0)
	{
		//Box 하부 수평선
		es = BlockMakeLine(newBlkRec, ll, lr, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
		//Box 상부 수평선
		es = BlockMakeLine(newBlkRec, ul, ur, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
		//Box 좌측 수직선
		es = BlockMakeLine(newBlkRec, ll, ul, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
		//Box 우측 수직선
		es = BlockMakeLine(newBlkRec, lr, ur, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
	}

    switch (pCFG.getBoxId())
	{
    case 0:
		CreateLayer(pCFG.getRoomLayer(), pCFG.getRoomColor());
		es = BlockMakeText(newBlkRec, m_RoomName, ll, 
					pCFG.getRoomHeight() * m_Scale, dtr(0), 
					AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
        break;

    case 1:
		CreateLayer(pCFG.getRoomLayer(), pCFG.getRoomColor());
        ads_polar(asDblArray(ul), dtr(0), x / 2.0, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(270), h / 2.0, asDblArray(p1));
		es = BlockMakeText(newBlkRec, m_RoomName, p1, 
					pCFG.getRoomHeight() * m_Scale, dtr(0), 
					AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
        break;

    case 2:
        lm.x = x1 + h2;			lm.y = 0.0;			lm.z = 0.0;
        um.x = x1 + h2;			um.y = h;			um.z = 0.0;
        p1.x = (x1+h2)/2.0;		p1.y =h/2.0;		p1.z = 0.0;
		
		spc = um.distanceTo(ur) / 2.0;
		ads_polar(asDblArray(um), dtr(0), spc, asDblArray(p2));
		ads_polar(asDblArray(p2), dtr(270), h/2.0, asDblArray(p2));

		//Box 중간 수직선
		es = BlockMakeLine(newBlkRec, lm, um, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}

		CreateLayer(pCFG.getRoomLayer(), pCFG.getRoomColor());
		//실번호
		es = BlockMakeText(newBlkRec, m_RoomNo, p1, 
					pCFG.getRoomHeight() * m_Scale, dtr(0), 
					AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
		//실명
		es = BlockMakeText(newBlkRec, m_RoomName, p2, 
							pCFG.getRoomHeight() * m_Scale, dtr(0), 
							AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
        break;

    case 3:
		ads_polar(asDblArray(ul), dtr(270), h/2.0, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(0), x, asDblArray(p2));
		//중간 수평선
		es = BlockMakeLine(newBlkRec, p1, p2, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
        
		CreateLayer(pCFG.getRoomLayer(), pCFG.getRoomColor());

		//실명
        ads_polar(asDblArray(ul), dtr(0.0), x/2.0, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(270.0), h/4.0, asDblArray(p1));
		es = BlockMakeText(newBlkRec, m_RoomName, p1, 
						pCFG.getRoomHeight() * m_Scale, dtr(0), 
						AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}

		//면적
		if (!csM2.IsEmpty()) {
			//M2
			ads_polar(asDblArray(ll), dtr(0), x/2.0, asDblArray(p1));
			ads_polar(asDblArray(p1), dtr(90), h/4.0, asDblArray(p2));
			es = BlockMakeText(newBlkRec, csM2, p2, 
						pCFG.getRoomHeight() * m_Scale, dtr(0), 
						AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
				return false;
			}
		}
        break;

	case 4:
		ads_polar(asDblArray(ul), dtr(270.0), h/2.0, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(0.0), x, asDblArray(p2));
		//중간 수평선
		es = BlockMakeLine(newBlkRec, p1, p2, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
        //하부 수직선 M2와 평 구분선        
		ads_polar(asDblArray(p1), dtr(0), x1, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(270.0), h/2.0, asDblArray(p2));
		es = BlockMakeLine(newBlkRec, p1, p2, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}

		CreateLayer(pCFG.getRoomLayer(), pCFG.getRoomColor());
		//실명
        ads_polar(asDblArray(ul), dtr(0.0), x/2.0, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(270.0), h/4.0, asDblArray(p1));
		es = BlockMakeText(newBlkRec, m_RoomName, p1, 
					pCFG.getRoomHeight() * m_Scale, dtr(0), 
					AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}

		//면적
		if (!csM2.IsEmpty()) {
			//M2
			ads_polar(asDblArray(ll), dtr(0), x1/2.0, asDblArray(p1));
			ads_polar(asDblArray(p1), dtr(90), h/4.0, asDblArray(p2));
			es = BlockMakeText(newBlkRec, csM2, p2, 
						pCFG.getRoomHeight() * m_Scale, dtr(0), 
						AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
				return false;
			}
			//평
			ads_polar(asDblArray(lr), dtr(180), x2/2.0, asDblArray(p1));
			ads_polar(asDblArray(p1), dtr(90), h/4.0, asDblArray(p2));
			es = BlockMakeText(newBlkRec, csPy, p2, 
						pCFG.getRoomHeight() * m_Scale, dtr(0), 
						AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
				return false;
			}
		}

        break;
    case 5:
		//중간 수평선
        ads_polar(asDblArray(ul), dtr(270.0), h/2.0, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(0.0), x, asDblArray(p2));
		es = BlockMakeLine(newBlkRec, p1, p2, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
		//실번호와 천정고 구분 중간 수직선
        ads_polar(asDblArray(p1), dtr(0.0), x1+(h2*2.0), asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(90.0), h/2.0, asDblArray(p2));
		es = BlockMakeLine(newBlkRec, p1, p2, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}

		CreateLayer(pCFG.getRoomLayer(), pCFG.getRoomColor());
		//실번호
		double spc = ul.distanceTo(p2) / 2.0;
        ads_polar(asDblArray(ul), dtr(0.0), spc, asDblArray(p3));
        ads_polar(asDblArray(p3), dtr(270.0), h/4.0, asDblArray(p3));
		es = BlockMakeText(newBlkRec, m_RoomNo, p3, 
					pCFG.getRoomHeight() * m_Scale, dtr(0), 
					AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
		//천정고
		CString sHeight;
		spc = p2.distanceTo(ur) / 2.0;
        ads_polar(asDblArray(p2), dtr(0.0), spc, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(270.0), h/4.0, asDblArray(p1));
		sHeight.Format(_T("CH=%g"), m_Height);	
		es = BlockMakeText(newBlkRec, sHeight, p1, 
					pCFG.getRoomHeight() * m_Scale, dtr(0), 
					AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
		//실명
        ads_polar(asDblArray(ul), dtr(0.0), x/2.0, asDblArray(p1));
        ads_polar(asDblArray(p1), dtr(270.0), h/4.0*3.0, asDblArray(p1));
		es = BlockMakeText(newBlkRec, m_RoomName, p1, 
					pCFG.getRoomHeight() * m_Scale, dtr(0), 
					AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getRoomColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
			return false;
		}
        break;
    }

	es = newBlkRec->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomName : %d"), acadErrorStatusText(es));	
		return false;
	}

	CreateLayer(pCFG.getRoomLayer(), pCFG.getRoomColor());

	//생성된 AnonymousBlock을 insert한다.
	AcDbBlockReference* pBlockRef = new AcDbBlockReference;
	AcDbDatabase* pDb = acdbCurDwg();

	pBlockRef->setDatabaseDefaults(pDb);
	pBlockRef->setBlockTableRecord(newBlkRecId);
	pBlockRef->setPosition(pInsert);

	AcGeVector3d normal;
	AcGeVector3d vx = pDb->pucsxdir();
    AcGeVector3d vy = pDb->pucsydir();
    normal = vx.crossProduct(vy);
    normal.normalize();
	pBlockRef->setNormal(normal);

	pBlockRef->setRotation(0.0);
	AcGeScale3d m_Scalefactor;
	m_Scalefactor.set(1, 1, 1); 
	pBlockRef->setScaleFactors(m_Scalefactor);

	// XDATA 목록을 만들어 붙인다.
	ads_regapp(_T("CPFINTEXT"));	
	struct resbuf *xdata = NULL;
	xdata = ads_buildlist(AcDb::kDxfRegAppName,		_T("CPFINTEXT"),	
						  AcDb::kDxfXdAsciiString,	pCFG.getProject(),
						  AcDb::kDxfXdReal,			m_Scale,
						  AcDb::kDxfXdInteger16,	m_RecordNo,
						  AcDb::kDxfXdInteger16,	IDO_ROOMNAME,
						  AcDb::kDxfXdInteger16,	pCFG.getBoxId(),
						  0);
	if (xdata) pBlockRef->setXData(xdata);

	addToModelSpaceAndClose(pBlockRef);
	if (xdata) ads_relrb(xdata);
		
	return true;

}
//************************************************************************
BOOL CRoomName::IsDataChenged(const AcDbObjectId blockId)
{
	AcDbBlockTableRecord *pBlockDef;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pBlockDef, blockId, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbBlockTableRecordIterator *pBlockIter;
	pBlockDef->newIterator(pBlockIter);

	int check, tc = 0;
	TCHAR *pStr;	
	CString bufs;
	AcDbEntity *pEntity;
	AcDbText *pText;
	int BoxId = pCFG.getBoxId();

	for (pBlockIter->start(); !pBlockIter->done(); pBlockIter->step())
	{
		pBlockIter->getEntity(pEntity, AcDb::kForRead);
		if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue)
		{
			pText = AcDbText::cast(pEntity);
			pStr = pText->textString();
			check = 0;
			if (BoxId == 0) check = m_RoomName.Compare(pStr);
			else if (BoxId == 1) check = m_RoomName.Compare(pStr);
			else if (BoxId == 2) {
				if (tc == 0) check = m_RoomNo.Compare(pStr);
				else if (tc == 1) check = m_RoomName.Compare(pStr);
			}
			else if (BoxId == 3) {
				if (tc == 0) check = m_RoomName.Compare(pStr);
				else if (tc == 1) {
					bufs.Format(_T("%g M2"), m_Area);	
					check = bufs.Compare(pStr);
				}
			}
			else if (BoxId == 4) {
				if (tc == 0) check = m_RoomName.Compare(pStr);
				else if (tc == 1) {
					bufs.Format(_T("%g M2"), m_Area);	
					check = bufs.Compare(pStr);
				}
				else if (tc == 2) {
					double area = RoundDn(m_Area * 0.3025, pCFG.getAreaDigitNo());
					bufs.Format(_T("%g 평"), area);		
					check = bufs.Compare(pStr);
				}
			}
			else if (BoxId == 5) {
				if (tc == 0) check = m_RoomNo.Compare(pStr);
				else if (tc == 1) {
					bufs.Format(_T("CH=%g"), m_Height);	
					check = bufs.Compare(pStr);
				}
				else if (tc == 2) check = m_RoomName.Compare(pStr);
			}
			if (check != 0) {
				pEntity->close();
				delete pBlockIter;
				pBlockDef->close();
				if (pStr) free(pStr);
				return TRUE; //내용이 바뀌었음.
			}
			tc++;
			if (pStr) free(pStr);
		}
		pEntity->close();
	}
	delete pBlockIter;
	pBlockDef->close();

	return FALSE;  //내용이 바뀌지 않았음.

}