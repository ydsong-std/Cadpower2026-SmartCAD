// RoomFin.cpp : implementation file
//

#include "stdafx.h"
#include "RoomFin.h"
#include "EntMake.h"
#include "ConfigDlg.h"
#include "utility.h"


/////////////////////////////////////////////////////////////////////////////
// CRoomName

CRoomFin::CRoomFin()
{
	m_RecordNo = -1;
	m_RoomNo.Empty();
	m_RoomName.Empty();
	m_Floor1.Empty();
	m_Floor2.Empty();
	m_Base.Empty();
	m_WallExt.Empty();
	m_WallInt.Empty();
	m_WallFin.Empty();
	m_Ceiling1.Empty();
	m_Ceiling2.Empty();
	m_Remark.Empty();
	m_Height = 0;
	m_Area = 0;
}

//////////////////////////////////////////////////////////////////////////////
void CRoomFin::DoOrderRoomFin  (int		Order,
								int		RecordNo,
								CString RoomNo,
								CString RoomName,
								CString Floor1,
								CString Floor2,
								CString Base,
								CString WallExt,
								CString WallInt,
								CString WallFin,
								CString Ceiling1,
								CString Ceiling2,
								CString Remark,
								double  Height,
								double  Area)
{
	
	setSysVarInt(_T("CMDECHO"), 0);	

    AcGePoint3d pt;
	int rc = GetPoint(NULL, _T("실 재료표을 쓸위치에 포인팅하세요: \n"), asDblArray(pt));	
	if (rc != RTNORM) return;

	m_Order = Order;		//작업고유번호
	m_RecordNo = RecordNo;	//DataBase의 RecordNumber
	m_RoomNo = RoomNo;		//실번호
	m_RoomName = RoomName;	//실명
	m_Floor1 = Floor1;		//바닥 바탕재료
	m_Floor2 = Floor2;		//바닥 마감재료
	m_Base = Base;			//걸레받이
	m_WallExt = WallExt;	//외측벽면 바탕재료 
	m_WallInt = WallInt;	//내측벽면 바탕재료 
	m_WallFin = WallFin;	//벽면 마감재료 
	m_Ceiling1 = Ceiling1;	//천정 바탕재료
	m_Ceiling2 = Ceiling2;	//천정 마감재료
	m_Remark = Remark;		//비고
	m_Height = Height;		//천정고(mm)
	m_Area = Area;			//면적(m2)

	m_Scale = getSysVarDouble(_T("LTSCALE"));	

    if (!MakeRoomFin(pt)) return;

	ads_name ename;
    ads_entlast(ename);

	int ortho = getSysVarInt(_T("ORTHOMODE"));	
    setSysVarInt(_T("ORTHOMODE"), 0);	

    ads_command(RTSTR,   _T("_MOVE"),	
                RTENAME, ename,
                RTSTR,   _T(""),	
                RTPOINT, asDblArray(pt),
                RTSTR,   PAUSE,
                0);

    setSysVarInt(_T("ORTHOMODE"), ortho);	


}
//////////////////////////////////////////////////////////////////////////////
BOOL CRoomFin::ModifyRoomFin(ads_name ename, AcDbObjectId blockId,
							 AcGePoint3d InsPt,
							 int		Order,
							 int		RecordNo,
							 CString RoomNo,
							 CString RoomName,
							 CString Floor1,
							 CString Floor2,
							 CString Base,
							 CString WallExt,
							 CString WallInt,
							 CString WallFin,
							 CString Ceiling1,
							 CString Ceiling2,
							 CString Remark,
							 double  Height,
							 double  Area)
{
	
	setSysVarInt(_T("CMDECHO"), 0);	

	m_Order = Order;		//작업고유번호
	m_RecordNo = RecordNo;	//DataBase의 RecordNumber
	m_RoomNo = RoomNo;		//실번호
	m_RoomName = RoomName;	//실명
	m_Floor1 = Floor1;		//바닥 바탕재료
	m_Floor2 = Floor2;		//바닥 마감재료
	m_Base = Base;			//걸레받이
	m_WallExt = WallExt;	//외측벽면 바탕재료 
	m_WallInt = WallInt;	//내측벽면 바탕재료 
	m_WallFin = WallFin;	//벽면 마감재료 
	m_Ceiling1 = Ceiling1;	//천정 바탕재료
	m_Ceiling2 = Ceiling2;	//천정 마감재료
	m_Remark = Remark;		//비고
	m_Height = Height;		//천정고(mm)
	m_Area = Area;			//면적(m2)

	m_Scale = getSysVarDouble(_T("LTSCALE"));	

	if (!IsDataChenged(blockId)) return FALSE; 
	ads_entdel(ename);

    if (!MakeRoomFin(InsPt)) return FALSE;

	return TRUE;

}
//************************************************************************
CString CRoomFin::StringCat(CString string1, CString string2)
{
	CString material;
	material.Empty();
	if (!string1.IsEmpty()) material = string1;
	if (!string2.IsEmpty())
	{
		if (!material.IsEmpty()) material += _T("+");	
		material += string2;
	}
	return(material);
}
//************************************************************************
BOOL CRoomFin::MakeRoomFin (const AcGePoint3d pInsert)
{
    double w1, w2, w3, w4, w5, h1, h2, h3, h4, h5, lw, cw1, cw2;
    AcGePoint3d r11, r12, r21, r22, r31, r32, r41, r42, r51, r52, r61, r62;
    AcGePoint3d r71, r72, r81, r82;
    AcGePoint3d c11, c12, c21, c22, c31, c32, pt, p1;
	CString csText;

    setSysVarInt(_T("OSMODE"), 0);	
    setSysVarInt(_T("BLIPMODE"), 1);	

	double TextHeight = pCFG.getTextHeight() * m_Scale;
	double TextWidth = pCFG.getTextWidth();

	CreateTextStyle(pCFG.getTextUniFont(), pCFG.getTextBigFont());

	GetTextSize(m_RoomNo, TextHeight, TextWidth, w1, h1);
    GetTextSize(m_RoomName, TextHeight, TextWidth, w2, h2);
	
	if (m_Height > 0) csText.Format(_T("CH=%g"), m_Height);	
	else csText = _T("CH=2400");	
    GetTextSize(csText, TextHeight, TextWidth, w3, h3);
    lw = (w1+h1) + (w2+h2) + (w3+h3*2);

    GetTextSize(_T("걸레받이"), TextHeight, TextWidth, w4, h4);	
    cw1 = w4 + h4;
    if ((w1+h1) < cw1) lw = cw1 + (w2+h2) + (w3+h3*2);

    csText = StringCat(m_Floor1, m_Floor2);
    GetTextSize(csText, TextHeight, TextWidth, w5, h5);
    cw2 = w5 + h5;

    GetTextSize(m_Base, TextHeight, TextWidth, w5, h5);
    if ((w5 + h5) > cw2) cw2 = w5 + h5;

    csText = StringCat(m_WallExt, m_WallFin);
    GetTextSize(csText, TextHeight, TextWidth, w5, h5);
    if ((w5 + h5) > cw2) cw2 = w5 + h5;

    csText = StringCat(m_WallInt, m_WallFin);
    GetTextSize(csText, TextHeight, TextWidth, w5, h5);
    if ((w5 + h5) > cw2) cw2 = w5 + h5;

    csText = StringCat(m_Ceiling1, m_Ceiling2);
    GetTextSize(csText, TextHeight, TextWidth, w5, h5);
    if ((w5 + h5) > cw2) cw2 = w5 + h5;

    GetTextSize(m_Remark, TextHeight, TextWidth, w5, h5);
    if ((w5 + h5) > cw2) cw2 = w5 + h5;

    if ((cw1 + cw2) > lw) lw = cw1 + cw2;
    r81.x = r81.y = r81.z = 0.0;
	ads_polar(asDblArray(r81), dtr( 0.0), lw, asDblArray(r82));
    ads_polar(asDblArray(r81), dtr(90.0), h4*2, asDblArray(r71));
    ads_polar(asDblArray(r71), dtr( 0.0), lw, asDblArray(r72));
    ads_polar(asDblArray(r71), dtr(90.0), h4*2, asDblArray(r61));
    ads_polar(asDblArray(r61), dtr( 0.0), lw, asDblArray(r62));
    ads_polar(asDblArray(r61), dtr(90.0), h4*2, asDblArray(r51));
    ads_polar(asDblArray(r51), dtr( 0.0), lw, asDblArray(r52));
    ads_polar(asDblArray(r51), dtr(90.0), h4*2, asDblArray(r41));
    ads_polar(asDblArray(r41), dtr( 0.0), lw, asDblArray(r42));
    ads_polar(asDblArray(r41), dtr(90.0), h4*2, asDblArray(r31));
    ads_polar(asDblArray(r31), dtr( 0.0), lw, asDblArray(r32));
    ads_polar(asDblArray(r31), dtr(90.0), h4*2, asDblArray(r21));
    ads_polar(asDblArray(r21), dtr( 0.0), lw, asDblArray(r22));
    ads_polar(asDblArray(r21), dtr(90.0), h2*2, asDblArray(r11));
    ads_polar(asDblArray(r11), dtr( 0.0), lw, asDblArray(r12));

    if ((w1+h1) > cw1) ads_polar(asDblArray(r11), dtr(0.0), w1*2, asDblArray(c11));
    else ads_polar(asDblArray(r11), dtr(0.0), cw1, asDblArray(c11));

    ads_polar(asDblArray(c11), dtr(270.0), h2*2.0, asDblArray(c12));
    ads_polar(asDblArray(r12), dtr(180.0), w3+h3*2.0, asDblArray(c21));

    ads_polar(asDblArray(c21), dtr(270.0), h2*2.0, asDblArray(c22));
    ads_polar(asDblArray(r21), dtr(  0.0), w4+h4, asDblArray(c31));

    ads_polar(asDblArray(c31), dtr(270.0), h4*12.0, asDblArray(c32));

	AcDbBlockTableRecord* newBlkRec;
	AcDbObjectId newBlkRecId;
	Acad::ErrorStatus es;
	es = defineNewAnonymousBlock(newBlkRec, newBlkRecId);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
	TCHAR *blockname;	
	newBlkRec->getName(blockname);

	CreateLayer(pCFG.getArrowLayer(), pCFG.getArrowColor());

    //HORIZ1
	es = BlockMakeLine(newBlkRec, r11, r12, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //HORIZ2
	es = BlockMakeLine(newBlkRec, r21, r22, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //HORIZ3
	es = BlockMakeLine(newBlkRec, r31, r32, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //HORIZ4
	es = BlockMakeLine(newBlkRec, r41, r42, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //HORIZ5
	es = BlockMakeLine(newBlkRec, r51, r52, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //HORIZ6
	es = BlockMakeLine(newBlkRec, r61, r62, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //HORIZ7
	es = BlockMakeLine(newBlkRec, r71, r72, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //HORIZ8
	es = BlockMakeLine(newBlkRec, r81, r82, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //VERT1
	es = BlockMakeLine(newBlkRec, c11, c12, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //VERT2
	es = BlockMakeLine(newBlkRec, c21, c22, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //VERT3
	es = BlockMakeLine(newBlkRec, c31, c32, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //VERT4
	es = BlockMakeLine(newBlkRec, r11, r81, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}
    //VERT5
	es = BlockMakeLine(newBlkRec, r12, r82, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}

    lw = r11.distanceTo(c11);
	ads_polar(asDblArray(r11), dtr( 0.0), lw/2.0, asDblArray(pt));
    ads_polar(asDblArray(pt),  dtr(270.0), h2, asDblArray(pt));

	CreateLayer(pCFG.getTextLayer(), pCFG.getTextColor());

	es = BlockMakeText(newBlkRec, m_RoomNo, pt, TextHeight, dtr(0), 
					   AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getTextColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}

    lw = c11.distanceTo(c21);
    ads_polar(asDblArray(c11), dtr( 0.0), lw/2.0, asDblArray(pt));
    ads_polar(asDblArray(pt),  dtr(270.0), h2, asDblArray(pt));
	es = BlockMakeText(newBlkRec, m_RoomName, pt, TextHeight, dtr(0),
			AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getTextColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}

	
    if (m_Height > 0) {
		csText.Format(_T("CH=%g"), m_Height);	
        lw = c21.distanceTo(r22);
        ads_polar(asDblArray(c21), dtr( 0.0), lw/2.0, asDblArray(pt));
        ads_polar(asDblArray(pt),  dtr(270.0), h2, asDblArray(pt));
		es = BlockMakeText(newBlkRec, csText, pt, TextHeight, dtr(0),
				AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getTextColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
			return false;
		}
    }

	
	CString csHead;
    lw = r21.distanceTo(c31);
    ads_polar(asDblArray(r21), dtr(0.0), lw/2.0, asDblArray(pt));
    ads_polar(asDblArray(pt),  dtr(270.0), h4, asDblArray(pt));

	for (int i = IDM_FLOOR; i <= IDM_REMARK + 1; i++) 
	{
		if (i == IDO_FLOOR)	{
			csHead = _T("바닥");	
			csText = StringCat(m_Floor1, m_Floor2);
		}
		else if (i == IDO_BASE) {
			csHead = _T("걸레받이");	
			csText = m_Base;
		}
		else if (i == IDO_WALLEXT) {
			csHead = _T("외측벽");	
			csText = StringCat(m_WallExt, m_WallFin);
		}
		else if (i == IDO_WALLINT) {
			csHead = _T("내측벽");	
			csText = StringCat(m_WallInt, m_WallFin);
		}
		else if (i == IDO_CEILING) {
			csHead = _T("천정");	
			csText = StringCat(m_Ceiling1, m_Ceiling2);
		}
		else if (i == IDO_REMARK) {
			csHead = _T("비고");	
			csText = m_Remark;
		}

		//실마감 위치명
		es = BlockMakeText(newBlkRec, csHead, pt, TextHeight, dtr(0), 
				AcDb::kTextMid, AcDb::kTextVertMid, pCFG.getTextColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
			return false;
		}

		//실 마감 재료명
		if (!csText.IsEmpty())
		{
			ads_polar(asDblArray(pt), dtr(0), lw/2+h2/2, asDblArray(p1));
			es = BlockMakeText(newBlkRec, csText, p1, TextHeight, dtr(0), 
					AcDb::kTextLeft, AcDb::kTextVertMid, pCFG.getTextColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
				return false;
			}
		}

		ads_polar(asDblArray(pt), dtr(270), h4*2, asDblArray(pt));

	}
 
    es = newBlkRec->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeRoomFin : %d"), acadErrorStatusText(es));	
		return false;
	}

	CreateLayer(pCFG.getTextLayer(), pCFG.getTextColor());

	//생성된 AnonymousBlock을 insert한다.
	AcDbBlockReference* pBlockRef = new AcDbBlockReference;
	AcDbDatabase* pDb = acdbCurDwg();
	
	pBlockRef->setDatabaseDefaults(pDb);
	pBlockRef->setBlockTableRecord(newBlkRecId);
	pBlockRef->setPosition(pInsert);
	
	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pBlockRef->setNormal(normal);

	pBlockRef->setRotation(0.0);
	AcGeScale3d scalefactor;
	scalefactor.set(1, 1, 1); 
	pBlockRef->setScaleFactors(scalefactor) ;

	// XDATA 목록을 만들어 붙인다.
	ads_regapp(_T("CPFINTEXT"));	
	struct resbuf *xdata = NULL;
	xdata = ads_buildlist(AcDb::kDxfRegAppName,		_T("CPFINTEXT"),	
						  AcDb::kDxfXdAsciiString,	pCFG.getProject(),
						  AcDb::kDxfXdReal,			m_Scale,
						  AcDb::kDxfXdInteger16,	m_RecordNo,
						  AcDb::kDxfXdInteger16,	IDO_ROOMFIN,
						  0);

	if (xdata) pBlockRef->setXData(xdata);

	addToModelSpaceAndClose(pBlockRef);
	if (xdata) ads_relrb(xdata);
		
	return true;



}
//************************************************************************
BOOL CRoomFin::IsDataChenged(const AcDbObjectId blockId)
{
	AcDbBlockTableRecord *pBlockDef;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pBlockDef, blockId, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;

	AcDbBlockTableRecordIterator *pBlockIter;
	pBlockDef->newIterator(pBlockIter);

	int check, tc = 0;
	TCHAR *pStr;	
	CString csText;
	AcDbEntity *pEntity;
	AcDbText *pText;
	int BoxId = pCFG.getBoxId();
	int cn = 0;

	for (pBlockIter->start(); !pBlockIter->done(); pBlockIter->step())
	{
		pBlockIter->getEntity(pEntity, AcDb::kForRead);
		if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue)
		{
			pText = AcDbText::cast(pEntity);
			pStr = pText->textString();
			check = 0;
			if (tc == 0)
			{
				if (cn == 0) check = m_RoomNo.Compare(pStr);
				else if (cn == 1) check = m_RoomName.Compare(pStr);
				else if (cn == 2) {
					csText.Format(_T("CH=%g"), m_Height);	
					check = csText.Compare(pStr);
				}
				cn++;
			}
			if (tc == 3) {
				csText = StringCat(m_Floor1, m_Floor2);
				check = csText.Compare(pStr);
			}
			if (tc == 4) {
				check = m_Base.Compare(pStr);
			}
			if (tc == 5) {
				csText = StringCat(m_WallExt, m_WallFin);
				check = csText.Compare(pStr);
			}
			if (tc == 6) {
				csText = StringCat(m_WallInt, m_WallFin);
				check = csText.Compare(pStr);
			}
			if (tc == 7) {
				csText = StringCat(m_Ceiling1, m_Ceiling2);
				check = csText.Compare(pStr);
			}
			if (tc == 8) {
				check = m_Remark.Compare(pStr);
			}

			if (check != 0) {
				pEntity->close();
				delete pBlockIter;
				pBlockDef->close();
				if (pStr) free(pStr);
				return TRUE; //내용이 바뀌었음.
			}

			if (_tcscmp(pStr, _T("바닥")) == 0) tc = 3;	
			else if (_tcscmp(pStr, _T("걸레받이")) == 0) tc = 4;	
			else if (_tcscmp(pStr, _T("외측벽")) == 0) tc = 5;	
			else if (_tcscmp(pStr, _T("내측벽")) == 0) tc = 6;	
			else if (_tcscmp(pStr, _T("천정")) == 0) tc = 7;	
			else if (_tcscmp(pStr, _T("비고")) == 0) tc = 8;	
			else tc = 0;

			if (pStr) free(pStr);
		}
		pEntity->close();
	}
	delete pBlockIter;
	pBlockDef->close();

	return FALSE;  //내용이 바뀌지 않았음.

}
//***************************************************************************
