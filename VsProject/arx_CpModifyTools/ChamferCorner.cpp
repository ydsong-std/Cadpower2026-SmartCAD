#include "stdafx.h"
#include "ChamferCorner.h"
//#include "AcSelection.h"
#include "ChamferDlg.h"
// 폴리선, // 
// 가장 근처점을 찾아.
BOOL CChamferCorner::GetSubLinePoint(AcDbObjectId idObject, const AcGePoint3d& rdpt, AcGePoint3d& rspt, AcGePoint3d& rept)
{
	try
	{
		AcDbEntityPointer obj(idObject, AcDb::kForRead);
		EOK(obj.openStatus());

		AcDbLine* pL = AcDbLine::cast(obj.object());
		if (pL!=NULL)
		{
			rspt = pL->startPoint();
			rept = pL->endPoint();
			return TRUE;
		}
		AcDbPolyline* pPl = AcDbPolyline::cast(obj.object());
		if (pPl!=NULL)
		{
			unsigned int i, nNum = pPl->numVerts();
			if (nNum<2)		throw _T("\n<*ERROR*> 폴리선 절점 수 부족...");

			for(i=1;i<nNum;i++)
			{
				pPl->getPointAt(i-1, rspt);
				pPl->getPointAt(i, rept);
			}
			if (xacInLine(rspt, rept, rdpt))	return TRUE;
		}
	}
	catch (LPCTSTR lpszMsg)
	{
		if (_tcslen(lpszMsg)>0)
			acutPrintf(_T("\n<*ERROR*> %s"), lpszMsg);
	}
	return FALSE;	// 폴리선에서 발견되지 않는다면 
}

void CChamferCorner::Run()
{
	ads_name ssname, ename;

	try
	{
		int nRet;
		AcDbObjectId idObject1, idObject2;
		AcGePoint3d tpt1, tpt2, spt1, ept1, spt2, ept2, cpt;
		double ltScale	= acdbCurDwg()->ltscale();

		for (;;)
		{			
			nRet = GetPoint(_T("\n첫 번째 도로선 선택 : "), tpt1);
			if (nRet==RTCAN)		throw _T("");
			else if (nRet!=RTNORM)	continue;
			acedSSGet(NULL, asDblArray(tpt1), NULL, NULL, ssname);

			long nLen;
			acedSSLength(ssname, (Adesk::Int32*)&nLen);
			if (nLen==1)	
			{
				acedSSName(ssname, 0, ename);
				acdbGetObjectId(idObject1, ename);

				if (GetSubLinePoint(idObject1, tpt1, spt1, ept1))	
					break;
				else
					acutPrintf(_T("\n도로선을 찾지 못했습니다. 다시 선택하세요"));			
			}
			else
				acutPrintf(_T("\n하나의 도로선만 선택 하세요. "));			
		}
		if (!ads_name_nil(ssname))		acedSSFree(ssname);

		for (;;)
		{			
			nRet = GetPoint(_T("\n두 번째 도로선 선택 : "), tpt2);
			if (nRet==RTCAN)		throw _T("");
			else if (nRet!=RTNORM)	continue;
			acedSSGet(NULL, asDblArray(tpt2), NULL, NULL, ssname);

			long nLen;
			acedSSLength(ssname, (Adesk::Int32*)&nLen);
			if (nLen==1)	
			{
				acedSSName(ssname, 0, ename);
				acdbGetObjectId(idObject2, ename);

				if (GetSubLinePoint(idObject2, tpt2, spt2, ept2))	
					break;
				else
					acutPrintf(_T("\n도로선을 찾지 못했습니다. 다시 선택하세요"));			
			}
			else
				acutPrintf(_T("\n하나의 도로선만 선택 하세요. "));	
		}
		if (!ads_name_nil(ssname))		acedSSFree(ssname);
		
		nRet = cpgxInters(spt1, ept1, spt2, ept2, 0, cpt);
		if (RTNORM!=nRet)
			throw _T("\n교차점을 찾지 못했습니다.");	

		double dAng1 = cpgxAngle(cpt, tpt1);
		double dAng2 = cpgxAngle(cpt, tpt2);

		double dAngleVal = abs(dAng1 - dAng2);
		if(dAngleVal >= DTR(180.0))
			dAngleVal -= DTR(180.0);

		ChamferDlg dlg(dAngleVal);
		if(dlg.DoModal() == IDOK)
		{
			double cornerlen = dlg.m_Cornerlen;
			
			if (cornerlen <= 0) return;

			if(!dlg.m_OptUnit)
				cornerlen *= 1000;

			if(dlg.m_ApLtscale)
				cornerlen *= ltScale;

			double dVal = cornerlen / sin(dAngleVal/2) * 0.5;
			
			if(spt1.distanceTo(ept1) < dVal || spt2.distanceTo(ept2) < dVal)
				throw _T("\n잘라내는 길이가 도로선 보다 깁니다.");	

			VarSetShort(_T("OSMODE"), 0);
			VarSetReal(_T("CHAMFERA"), dVal);
			VarSetReal(_T("CHAMFERB"), dVal);

			ads_name ename1, ename2;
			acdbGetAdsName(ename1, idObject1);
			acdbGetAdsName(ename2, idObject2);
			ads_command(RTSTR, _T("CHAMFER"), RTENAME, ename1, RTENAME, ename2, RTNONE);

			//Chamfer(idObject1, idObject2, abs(dAng1 - dAng2), dlg.m_Cornerlen);
		}
	}
	catch (LPCTSTR lpszMsg)
	{
		if (_tcslen(lpszMsg)>0)
			acutPrintf(_T("\n<*ERROR*> %s"), lpszMsg);		

		if (!ads_name_nil(ssname))		acedSSFree(ssname);
	}	
}

BOOL CChamferCorner::Chamfer(AcDbObjectId idEnt1, AcDbObjectId idEnt2, double dAngle, double dChamferVal)
{
	double dVal = dChamferVal / sin(dAngle/2) * 0.5;
	
	VarSetShort(_T("OSMODE"), 0);
	VarSetReal(_T("CHAMFERA"), dVal);
	VarSetReal(_T("CHAMFERB"), dVal);

	ads_name ename1, ename2;
	acdbGetAdsName(ename1, idEnt1);
	acdbGetAdsName(ename2, idEnt2);
	
	ads_command(RTSTR, _T("CHAMFER"), RTENAME, ename1, RTENAME, ename2, RTNONE);

	return TRUE;
}