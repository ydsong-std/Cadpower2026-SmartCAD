#include "StdAfx.h"
#include "ApyImp.h"
#include "ApyDlg.h"
				   

ApyImp::ApyImp(void)
{  
	LoadProfile(TRUE);
}

ApyImp::~ApyImp(void)
{
	LoadProfile(FALSE);
}

void ApyImp::LoadProfile(BOOL bLoad)
{
	CString strSec = _T("ApyImp");
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;

	if (bLoad)
	{
	//	m_strLayer = cputStdLayerCheck(_T("AreaPy"), _T("StdLayer1"), _T("AA-XXXX-TEXT"));		
	//	m_strTxtStyle = cputStdStyleCheck(NULL, 0);

		_LoadPro(strSec, _T("nMethod"), m_nMethod, 0, strIni);
			  
		_LoadPro(strSec, _T("bUseM2"), m_bUseM2, 0, strIni);	
		_LoadPro(strSec, _T("bUsePY"), m_bUsePY, 1, strIni);
		_LoadPro(strSec, _T("bUseF2"), m_bUseF2, 0, strIni);	
		_LoadPro(strSec, _T("bUseM1"), m_bUseM1, 0, strIni);	
		_LoadPro(strSec, _T("nPrecM2"), m_nPrecM2, 2, strIni);	
		_LoadPro(strSec, _T("nPrecPY"), m_nPrecPY, 2, strIni);	
		_LoadPro(strSec, _T("nPrecF2"), m_nPrecF2, 2, strIni);	
		_LoadPro(strSec, _T("nPrecM1"), m_nPrecM1, 2, strIni);	
		_LoadPro(strSec, _T("strTagM2"), m_strTagM2, _T(""), strIni);	
		_LoadPro(strSec, _T("strTagPY"), m_strTagPY, _T(""), strIni);	
		_LoadPro(strSec, _T("strTagF2"), m_strTagF2, _T(""), strIni);	
		_LoadPro(strSec, _T("strTagM1"), m_strTagM1, _T(""), strIni);	
		//_LoadPro(strSec, _T("strTagM2"), m_strTagM2, _T("면적(M2) :"), strIni);	
		//_LoadPro(strSec, _T("strTagPY"), m_strTagPY, _T("면적(PY) :"), strIni);	
		//_LoadPro(strSec, _T("strTagF2"), m_strTagF2, _T("면적(ft2) :"), strIni);	
		//_LoadPro(strSec, _T("strTagM1"), m_strTagM1, _T("둘레(M) :"), strIni);	
		_LoadPro(strSec, _T("nColor"), m_nColor, 256, strIni);	
		_LoadPro(strSec, _T("dTxtSize"), m_dTxtSize, 3.0, strIni);	

		//if (!cputStdLayerInUse()) 
		//	_LoadPro(strSec, _T("strLayer"), m_strLayer, m_strLayer, strIni);
		//if (!cputStdStyleInUse())
		//	_LoadPro(strSec, _T("strTxtStyle"), m_strTxtStyle, m_strTxtStyle, strIni);	
		//
		_LoadPro(strSec, _T("strLayer"), m_strLayer, _T("0"), strIni);
		_LoadPro(strSec, _T("strTxtStyle"), m_strTxtStyle, _T("STANDARD"), strIni);	

		_LoadPro(strSec, _T("bFrontNum"), m_bFrontNum, 0, strIni);
	}
	else
	{
		_SavePro(strSec, _T("nMethod"), m_nMethod, strIni);

		_SavePro(strSec, _T("bUseM2"), m_bUseM2, strIni);	
		_SavePro(strSec, _T("bUsePY"), m_bUsePY, strIni);
		_SavePro(strSec, _T("bUseF2"), m_bUseF2, strIni);	
		_SavePro(strSec, _T("bUseM1"), m_bUseM1, strIni);	
		_SavePro(strSec, _T("nPrecM2"), m_nPrecM2, strIni);	
		_SavePro(strSec, _T("nPrecPY"), m_nPrecPY, strIni);	
		_SavePro(strSec, _T("nPrecF2"), m_nPrecF2, strIni);	
		_SavePro(strSec, _T("nPrecM1"), m_nPrecM1, strIni);
		_SavePro(strSec, _T("strTagM2"), m_strTagM2, strIni);	
		_SavePro(strSec, _T("strTagPY"), m_strTagPY, strIni);	
		_SavePro(strSec, _T("strTagF2"), m_strTagF2, strIni);	
		_SavePro(strSec, _T("strTagM1"), m_strTagM1, strIni);	
		_SavePro(strSec, _T("nColor"), m_nColor, strIni);	
		_SavePro(strSec, _T("dTxtSize"), m_dTxtSize, strIni);			
		_SavePro(strSec, _T("strLayer"), m_strLayer, strIni);
		_SavePro(strSec, _T("strTxtStyle"), m_strTxtStyle, strIni);

		_SavePro(strSec, _T("bFrontNum"), m_bFrontNum, strIni);
	}			 
}

void ApyImp::Run()
{
	bool bShowDlg = false;
	for (;;)
	{
		if (bShowDlg)// 대화상자
		{				  
			CAcModuleResourceOverride useThis;
			ApyDlg dlg;
			dlg.SetImp(this);
			dlg.DoModal();
			bShowDlg = false;
			continue;
		}

		if (m_nMethod==0)	// 내부점 지정
		{
			ads_point pt1;
			acedInitGet(RSG_OTHER, _T("p s d u "));
			int nRet = GetPoint(NULL, _T("\n영역 내부 점 지정 또는 [점지정(P)/폴리선선택(S)/대화상자(D)/취소(U)] : "), pt1);
			if (nRet==RTNONE)		break;
			else if (nRet==RTCAN)	break;
			else if (nRet==RTNORM)	
			{
				cpcxUndoBegin();

				cpdxEntLast uzcheck;
				int nRet = ads_command(RTSTR,_T("-boundary"),RTPOINT, pt1, RTSTR, _T(""), RTNONE);

				AcDbObjectId idEdgePoly;	   				
				nRet = uzcheck.Get(idEdgePoly);
				if (nRet==RTNORM)
				{  			
					Draw(idEdgePoly);
					cpdxErase(idEdgePoly);
				}
				else
				{
					acutPrintf(_T("\n<*ERROR*> 경계를 찾을 수가 없습니다."));
				}
		 
				cpcxUndoEnd();			

				continue;
			}

			TCHAR szKwd[10] = {0};			
			if (nRet==RTKWORD && acedGetInput(szKwd)==RTNORM)
			{
				if (_tcsicmp(szKwd, _T("p"))==0)		// 점지정
				{					
					m_nMethod = 1;
					continue;
				}
				if (_tcsicmp(szKwd, _T("s"))==0)		// 선 선택모드
				{					
					m_nMethod = 2;
					continue;
				}
				else if (_tcsicmp(szKwd, _T("d"))==0)	// 대화상자모드
				{
					bShowDlg = true;
					continue;
				}
				else if (_tcsicmp(szKwd, _T("u"))==0)	// 취소 
				{					
					cpcxUndo();
					continue;
				}
			}
		}
		if (m_nMethod==1)	// 점지정
		{
			AcGePoint3dArray ptr;
			ads_point ptStart, ptNext;
			TCHAR szKwd[10] = {0};			

			acedInitGet(RSG_OTHER, _T("i s d u "));
			int nRet = GetPoint(NULL, _T("\n영역 점 지정 또는 [내부점선택(I)/폴리선선택(S)/대화상자(D)/취소(U)] : "), ptStart);
			ptr.append(AcGePoint3d(ptStart[0], ptStart[1], ptStart[2]));

			if(nRet==RTCAN)	
				break;
			
			while(nRet==RTNORM){

				if(ptr.length() > 2){
					acedInitGet(RSG_OTHER, _T("c "));
					nRet = GetPoint(ptStart, _T("\n영역 다음점 지정 [닫기(C)]: "), ptNext);	
				}else{
					nRet = GetPoint(ptStart, _T("\n영역 다음점 지정: "), ptNext);	
				}

				if (nRet==RTNONE)		break;
				else if (nRet==RTCAN)	break;
				else if (nRet==RTKWORD && acedGetInput(szKwd)==RTNORM)
				{
					if (_tcsicmp(szKwd, _T("c"))==0)
					{			
						AcGePoint3d ptFirst = ptr.at(0);
						ptr.append(ptFirst);
					}
				}
				else if (nRet==RTNORM){	
					ptr.append(AcGePoint3d(ptNext[0], ptNext[1], ptNext[2]));
					ptStart[0] = ptNext[0]; 
					ptStart[1] = ptNext[1]; 
					ptStart[2] = ptNext[2];
				}

				acedRedraw(NULL,1);
				for(int i=1; i<ptr.length(); i++){
					ads_point p1, p2;
					p1[0] = ptr.at(i-1).x;
					p1[1] = ptr.at(i-1).y;
					p1[2] = ptr.at(i-1).z;
					p2[0] = ptr.at(i).x;
					p2[1] = ptr.at(i).y;
					p2[2] = ptr.at(i).z;
					acedGrDraw(p1, p2, -1, 0);
				}
			}
				
			if(ptr.length() > 2)
			{
				cpcxUndoBegin();
				
				EntMaker EntM;
				AcDbObjectId idEdgePoly = EntM.Polyline(ptr);
				Draw(idEdgePoly);
				cpdxErase(idEdgePoly);

				cpcxUndoEnd();
			}

			if (nRet==RTKWORD && acedGetInput(szKwd)==RTNORM)
			{
				if (_tcsicmp(szKwd, _T("i"))==0)		// 내부점 지정
				{					
					m_nMethod = 0;
					continue;
				}
				if (_tcsicmp(szKwd, _T("s"))==0)		// 선 선택모드
				{					
					m_nMethod = 2;
					continue;
				}
				else if (_tcsicmp(szKwd, _T("d"))==0)	// 대화상자모드
				{
					bShowDlg = true;
					continue;
				}
				else if (_tcsicmp(szKwd, _T("u"))==0)	// 취소 
				{					
					cpcxUndo();
					continue;
				}
			}
		}
		if (m_nMethod==2)	// 선 선택 방법
		{
			AcDbObjectId idEdgePoly;
			acedInitGet(RSG_OTHER, _T("p i d u "));
			int nRet = EntSel(_T("\n영역 폴리선 선택 또는 [점지정(P)/내부점선택(I)/대화상자(D)/취소(U)] : "), idEdgePoly);
			if (nRet==RTNONE)		break;
			else if (nRet==RTCAN)	break;
			else if (nRet==RTNORM)	
			{
				cpcxUndoBegin();

				Draw(idEdgePoly);

				cpcxUndoEnd();
				continue;
			}

			TCHAR szKwd[10] = {0};			
			if (nRet==RTKWORD && acedGetInput(szKwd)==RTNORM)
			{
				if (_tcsicmp(szKwd, _T("p"))==0)		// 점지정
				{					
					m_nMethod = 1;
					continue;
				}
				if (_tcsicmp(szKwd, _T("i"))==0)		// 내부점지정
				{					
					m_nMethod = 0;
					continue;
				}
				else if (_tcsicmp(szKwd, _T("d"))==0)	// 대화상자모드
				{
					bShowDlg = true;
					continue;
				}
				else if (_tcsicmp(szKwd, _T("u"))==0)	// 취소 
				{					
					cpcxUndo();
					continue;
				}
			}
		}
	} 
}



void ApyImp::Draw(AcDbObjectId idObj)
{	
	if (!Calc(idObj))	return;


	AcGePoint3d pnt;		
	for (;;)
	{  
		int nRet = GetPoint(NULL, _T("\n면적값 문자 위치 지정 : "), asDblArray(pnt));	
		if (nRet == RTCAN)	return;
		if (nRet == RTNORM)	break;
	}

	double dLTSCALE = 1.0;
	VarGetReal(_T("LTSCALE"), dLTSCALE);

	TextDrawer.SetColor(m_nColor);
	TextDrawer.SetLayer(m_strLayer);
	TextDrawer.SetTextStyle(m_strTxtStyle);
	TextDrawer.SetTextHeight(m_dTxtSize * dLTSCALE);

	double dDist = m_dTxtSize * dLTSCALE * 2;
	CString strFmt, strBuf, strOut;
	if (m_bUseM2)
	{	
		TextDrawer.Text(pnt, m_strOutM2);	 
		cpgxPolar(pnt, PI*1.5, dDist, pnt);
	}
	if (m_bUsePY)
	{
		TextDrawer.Text(pnt, m_strOutPY);
		cpgxPolar(pnt, PI*1.5, dDist, pnt);
	}		  
	if (m_bUseF2)
	{
		TextDrawer.Text(pnt, m_strOutF2);
		cpgxPolar(pnt, PI*1.5, dDist, pnt);
	}		  
	if (m_bUseM1)
	{
		TextDrawer.Text(pnt, m_strOutM1);
	}
}


// 안닫혔을경우 메시지 표시ㅣ
BOOL ApyImp::Calc(AcDbObjectId idObj)
{
	try
	{
		AcDbEntityPointer Ent(idObj, AcDb::kForRead);
		EOK(Ent.openStatus());

		double dArea, dPeri; 
		if(Ent.object()->isA()==AcDbRegion::desc())
		{
			AcDbRegion *pRgn = AcDbRegion::cast(Ent.object());
			if(pRgn==NULL)	return FALSE; 

			EOK(pRgn->getPerimeter(dPeri));
			EOK(pRgn->getArea(dArea));

		}
		else if (Ent.object()->isKindOf(AcDbCurve::desc()))
		{
			AcDbCurve *pCrv = AcDbCurve::cast(Ent.object());
			if(pCrv==NULL)	return FALSE;

			if (!pCrv->isClosed())
				acutPrintf(_T("\n<*WARNING*> 닫혀있지 않은 영역입니다!"));

			double endParam;
			pCrv->getEndParam(endParam);
			EOK(pCrv->getDistAtParam(endParam, dPeri));
			EOK(pCrv->getArea(dArea));
		}
		else
			EOK(Acad::eNotThatKindOfClass);

		CString strFmt, strBuf, strMsg;
		strMsg = _T("\n>> 출력값 - /");
		if (m_bUseM2)
		{
			strFmt.Format(_T("%%.%df"), m_nPrecM2);
			strBuf.Format(strFmt, dArea / 1000000);
			if(m_bFrontNum)
				m_strOutM2 = strBuf + _T(" ") + m_strTagM2;
			else
				m_strOutM2 = m_strTagM2 + _T(" ") + strBuf;

			strMsg = strMsg + _T("/ ") + m_strOutM2;
		}
		if (m_bUsePY)
		{
			strFmt.Format(_T("%%.%df"), m_nPrecPY);
			strBuf.Format(strFmt, dArea / 1000000 * 0.3025);
			
			if (m_bFrontNum)
				m_strOutPY = strBuf + _T(" ") + m_strTagPY;
			else
				m_strOutPY = m_strTagPY + _T(" ") + strBuf;

			strMsg = strMsg + _T("/ ") + m_strOutPY;
		}		  
		if (m_bUseF2)
		{
			strFmt.Format(_T("%%.%df"), m_nPrecF2);
			strBuf.Format(strFmt, dArea / 1000000 * 10.764);
			
			if (m_bFrontNum)
				m_strOutF2 = strBuf + _T(" ") + m_strTagF2;
			else
				m_strOutF2 = m_strTagF2 + _T(" ") + strBuf;

			strMsg = strMsg + _T("/ ") + m_strOutF2;
		}		  
		if (m_bUseM1)
		{
			strFmt.Format(_T("%%.%df"), m_nPrecM1);
			strBuf.Format(strFmt, dPeri / 1000);
			
			if (m_bFrontNum)
				m_strOutM1 = strBuf + _T(" ") + m_strTagM1;
			else
				m_strOutM1 = m_strTagM1 + _T(" ") + strBuf;

			strMsg = strMsg + _T("/ ") + m_strOutM1;
		}

		acutPrintf(strMsg);
	}
	catch (LPCTSTR lpszMsg)
	{
		acutPrintf(_T("\n<*ERROR*> %s"), lpszMsg);
		return FALSE;
	}
	return TRUE;
}



