#include "stdafx.h"
#include "SignDraw.h"

SignDraw::SignDraw()
{
	m_pPD = NULL;
	m_pDND = NULL;
	m_pRND = NULL;
	m_pWSD = NULL;
}

void SignDraw::DrawPsedMain()
{
	int osnap;
	AcGePoint3d pt1, pt2;
	
	if(!rg_HasLineType(acdbCurDwg(), _T("AZ-CUTL")))
	{
		//CString strLineTypePath = acpxLocation() + _T("\\Cadpoawer.lin");
		rg_LoadLineType(_T("PHANTOM"));
		rg_SetLineTypeName(_T("PHANTOM"), _T("AZ-CUTL"));
	}

	rg_VarGetShort(_T("OSMODE"), osnap);
	rg_VarSetShort(_T("OSMODE"), 33);

	int track = 1;
	int grcode = 0;
	bool cancel = true;
	int *type;
	resbuf* result;
	
	if(m_pPD->m_iType == 1 || m_pPD->m_iType == 2)
	{
		if(-1 != rg_getPoint(pt1, _T("\n기준점을 선택하세요 : ")))
		{
			rg_VarSetShort(_T("OSMODE"), osnap);
			return;
		}

		acutPrintf(_T("\n방향점을 선택하세요 : "));
	}
	else
	{
		acutPrintf(_T("\n위치점을 선택하세요 : "));
	}

	type = new int(1);
	result = acutNewRb(RTPOINT);
	while(3!=grcode)
	{
		if(acedGrRead(track,type,result)==RTNORM)
		{
			grcode=*type;
			if(grcode==5)
			{
				if(ads_redraw(NULL,1)==RTNORM)
				{
					rg_Ap2Agp(result->resval.rpoint, pt2);
					
					if(m_pPD->m_iType == 0 || m_pPD->m_iType == 3)
						pt1 = pt2;

					DrawTempPsed(pt1,pt2);
				}
			}
		}
		else
		{
			cancel = false;
			break;
		}
	}
			
	if(cancel==true)
		DrawPsed(pt1,pt2);
	
	acutRelRb(result);
	free(type);

	acedRedraw(NULL,2);

	rg_VarSetShort(_T("OSMODE"), osnap);
}

void SignDraw::DrawTempPsed(AcGePoint3d pt1, AcGePoint3d pt2)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3, p4, p5, p6, p7, p8;
	double angle = DTR(0);
	double rad = m_pPD->m_Diameter * acdbCurDwg()->ltscale() / 2.;
	double tailw = m_pPD->m_wTail * acdbCurDwg()->ltscale();
	double tailh = m_pPD->m_hTail * acdbCurDwg()->ltscale();

	if(m_pPD->m_iType == 1 || m_pPD->m_iType == 2)
		angle = rg_angle(pt1, pt2);

	for(in=1; in<=16; in++){
		p1 = rg_polar(pt1, DTR(22.5*in)+angle, rad);
		ptr.append(p1);
	}
	
	for(in=0; in<ptr.length()-1; in++){
		rg_line(ptr[in], ptr[in+1], -1, 0);
	}
	rg_line(ptr[0], ptr[in], -1, 0);

	if(m_pPD->m_iType == 0) //평면
	{
		if(m_pPD->m_iTypeImg == IDB_TYPE_PLN_A){
	
		}else{
			rg_line(ptr[7], ptr[15], -1, 0);
		}
	}
	else if(m_pPD->m_iType == 1) //입면
	{
		p3 = rg_polar(ptr[5], DTR(45)+angle, rad);
		p2 = rg_polar(p3, DTR(225)+angle, rad*2);
		p4 = rg_polar(p3, DTR(315)+angle, rad*2);
		p1 = ptr[7]; p5 = ptr[15];
		rg_line(p1, p2, -1, 0);
		rg_line(p2, p3, -1, 0);
		rg_line(p3, p4, -1, 0);
		rg_line(p4, p5, -1, 0);
		if(m_pPD->m_iTypeImg == IDB_TYPE_ELE_A){
		
		}else{
			rg_line(p1, p5, -1, 0);
		}
	}
	else if(m_pPD->m_iType == 2) //단면
	{
		p3 = rg_polar(ptr[5], DTR(45)+angle, rad);
		p2 = rg_polar(p3, DTR(225)+angle, rad*2);
		p4 = rg_polar(p3, DTR(315)+angle, rad*2);
		p1 = ptr[7]; p5 = ptr[15];
		rg_line(p1, p2, -1, 0);
		rg_line(p2, p3, -1, 0);
		rg_line(p3, p4, -1, 0);
		rg_line(p4, p5, -1, 0);
		if(m_pPD->m_iTypeImg == IDB_TYPE_SEC_A){
		
		}else{
			rg_line(p1, p5, -1, 0);
		}
		
		p6 = rg_polar(pt2, angle+DTR(90), tailh);
		p7 = rg_polar(pt2, angle+DTR(180), tailw);
		
		rg_line(p4, pt2, -1, 0);
		rg_line(pt2, p6, -1, 0);
		rg_line(p6, p7, -1, 0);		
	}
	else if(m_pPD->m_iType == 3) //전개
	{
		p1 = rg_polar(ptr[5], DTR(45)+angle, rad);
		p2 = rg_polar(p1, DTR(225)+angle, rad*2);
		rg_lineOffset(p1, p2, rad*2, p4, p3);
		rg_line(p1, p2, -1, 0);
		rg_line(p2, p3, -1, 0);
		rg_line(p3, p4, -1, 0);
		rg_line(p4, p1, -1, 0);
		if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_A1){
			rg_line(ptr[1], ptr[9], -1,0);
			rg_line(ptr[5], ptr[13], -1,0);
		}else if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_A2){
			rg_line(ptr[1], ptr[9], -1,0);
			rg_line(ptr[5], ptr[13], -1,0);
		}else if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_A3){
			rg_line(ptr[1], ptr[9], -1,0);
			rg_line(ptr[5], ptr[13], -1,0);
		}else if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_A4){
			rg_line(ptr[1], ptr[9], -1,0);
			rg_line(ptr[5], ptr[13], -1,0);
		}else if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_B1){
			rg_line(ptr[7], ptr[15], -1,0);
		}else if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_B2){
			rg_line(ptr[7], ptr[15], -1,0);
		}else if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_B3){
			rg_line(ptr[7], ptr[15], -1,0);
		}else if(m_pPD->m_iTypeImg == IDB_TYPE_DEV_B4){
			rg_line(ptr[7], ptr[15], -1,0);
		}
	}
}
	
void SignDraw::DrawPsed(AcGePoint3d pt1, AcGePoint3d pt2)
{
	int in=0;
	AcGePoint3dArray ptr, apt;
	AcGePoint3d p1, p2, p3, p4, p5, p6, p7, p8, px1, px2, px3;
	double angle = DTR(0);
	double txtsize = m_pPD->m_TextHeight*acdbCurDwg()->ltscale();
	double WidthFactor = m_pPD->m_WidthFactor;
	double rad = m_pPD->m_Diameter * acdbCurDwg()->ltscale() / 2.;
	double tailw = m_pPD->m_wTail * acdbCurDwg()->ltscale();
	double tailh = m_pPD->m_hTail * acdbCurDwg()->ltscale();

	m_pPD->m_TextColor = m_pPD->m_SignColor;

	if(m_pPD->m_iType == 1 || m_pPD->m_iType == 2)
		angle = rg_angle(pt1, pt2);

	for(in=1; in<=16; in++)
	{
		p1 = rg_polar(pt1, DTR(22.5*in)+angle, rad);
		ptr.append(p1);
	}
	rg_MakePLine(ptr, true, 0.0, m_pPD->m_Layer, m_pPD->m_SignColor);

	
	if(m_pPD->m_iType == 0) //평면
	{
		if(m_pPD->m_iTypeImg == IDB_TYPE_PLN_A){
			rg_MakeText(m_pPD->m_TextI, pt1, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
		}else{
			rg_MakeLine(ptr[7], ptr[15], m_pPD->m_Layer, m_pPD->m_SignColor);
			px1 = rg_polar(pt1, angle+DTR(90), rad/2.);
			px2 = rg_polar(pt1, angle-DTR(90), rad/2.);
			rg_MakeText(m_pPD->m_TextI, px1, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
			rg_MakeText(m_pPD->m_TextN, px2, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
		}
	}
	else if(m_pPD->m_iType == 1) //입면
	{
		p3 = rg_polar(ptr[5], DTR(45)+angle, rad);
		p2 = rg_polar(p3, DTR(225)+angle, rad*2);
		p4 = rg_polar(p3, DTR(315)+angle, rad*2);
		p1 = ptr[7]; p5 = ptr[15];

		apt.removeAll();
		apt.append(p1);
		apt.append(p2);
		apt.append(p3);
		apt.append(p4);
		apt.append(p5);
		rg_MakePLine(apt, false, 0.0, m_pPD->m_Layer, m_pPD->m_SignColor);
		
		if(m_pPD->m_iTypeImg == IDB_TYPE_ELE_A){
			rg_MakeText(m_pPD->m_TextI, pt1, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
		}else{
			rg_MakeLine(p1, p5, m_pPD->m_Layer, m_pPD->m_SignColor);
			px1 = rg_polar(pt1, angle+DTR(90), rad/2.);
			px2 = rg_polar(pt1, angle-DTR(90), rad/2.);
			rg_MakeText(m_pPD->m_TextI, px1, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
			rg_MakeText(m_pPD->m_TextN, px2, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
		}
	}
	else if(m_pPD->m_iType == 2) //단면
	{
		p3 = rg_polar(ptr[5], DTR(45)+angle, rad);
		p2 = rg_polar(p3, DTR(225)+angle, rad*2);
		p4 = rg_polar(p3, DTR(315)+angle, rad*2);
		p1 = ptr[7]; p5 = ptr[15];

		apt.removeAll();
		apt.append(p1);
		apt.append(p2);
		apt.append(p3);
		apt.append(p4);
		apt.append(p5);
		rg_MakePLine(apt, false, 0.0, m_pPD->m_Layer, m_pPD->m_SignColor);
		
		if(m_pPD->m_iTypeImg == IDB_TYPE_SEC_A){
			rg_MakeText(m_pPD->m_TextI, pt1, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
		}else{
			rg_MakeLine(p1, p5, m_pPD->m_Layer, m_pPD->m_SignColor);
			px1 = rg_polar(pt1, angle+DTR(90), rad/2.);
			px2 = rg_polar(pt1, angle-DTR(90), rad/2.);
			rg_MakeText(m_pPD->m_TextI, px1, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
			rg_MakeText(m_pPD->m_TextN, px2, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
		}
		
		apt.removeAll(); apt.append(p2); apt.append(p1); apt.append(ptr[6]); apt.append(p2);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
		apt.removeAll(); apt.append(p2); apt.append(ptr[6]); apt.append(ptr[5]); apt.append(p2);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
		
		apt.removeAll(); apt.append(p3); apt.append(ptr[5]); apt.append(ptr[4]); apt.append(p3);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
		apt.removeAll(); apt.append(p3); apt.append(ptr[4]); apt.append(ptr[3]); apt.append(p3);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
		apt.removeAll(); apt.append(p3); apt.append(ptr[3]); apt.append(ptr[2]); apt.append(p3);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
		apt.removeAll(); apt.append(p3); apt.append(ptr[2]); apt.append(ptr[1]); apt.append(p3);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
		
		apt.removeAll(); apt.append(p4); apt.append(p5); apt.append(ptr[0]); apt.append(p4);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
		apt.removeAll(); apt.append(p4); apt.append(ptr[0]); apt.append(ptr[1]); apt.append(p4);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);

		p6 = rg_polar(pt2, angle+DTR(90), tailh);
		p7 = rg_polar(pt2, angle+DTR(180), tailw);

		apt.removeAll(); apt.append(p4); apt.append(pt2); apt.append(p6);
		rg_MakePLine(apt, false, 0.0, m_pPD->m_Layer, m_pPD->m_SignColor, _T("AZ-CUTL"));
		apt.removeAll(); apt.append(p7); apt.append(pt2); apt.append(p6); apt.append(p7);
		rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);

	}
	else if(m_pPD->m_iType == 3) //전개
	{
		p1 = rg_polar(ptr[5], DTR(45)+angle, rad);
		p2 = rg_polar(p1, DTR(225)+angle, rad*2);
		rg_lineOffset(p1, p2, rad*2, p4, p3);
		apt.removeAll(); apt.append(p1); apt.append(p2); apt.append(p3); apt.append(p4);
		rg_MakePLine(apt, true, 0.0, m_pPD->m_Layer, m_pPD->m_SignColor);
		if(IDB_TYPE_DEV_A1 <= m_pPD->m_iTypeImg && m_pPD->m_iTypeImg <= IDB_TYPE_DEV_A4){
			rg_MakeLine(ptr[1], ptr[9], m_pPD->m_Layer, m_pPD->m_SignColor);
			rg_MakeLine(ptr[5], ptr[13], m_pPD->m_Layer, m_pPD->m_SignColor);
			if(IDB_TYPE_DEV_A1 <= m_pPD->m_iTypeImg){
				px1 = rg_polar(pt1, angle+DTR(90), rad/2.);
				rg_MakeText(m_pPD->m_TextA, px1, txtsize, 5, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p1); apt.append(ptr[5]); apt.append(ptr[4]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p1); apt.append(ptr[4]); apt.append(ptr[3]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p1); apt.append(ptr[3]); apt.append(ptr[2]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p1); apt.append(ptr[2]); apt.append(ptr[1]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
			if(IDB_TYPE_DEV_A2 <= m_pPD->m_iTypeImg){
				px1 = rg_polar(pt1, angle, rad/2.);
				rg_MakeText(m_pPD->m_TextB, px1, txtsize, 5, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p4); apt.append(ptr[1]); apt.append(ptr[0]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p4); apt.append(ptr[0]); apt.append(ptr[15]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p4); apt.append(ptr[15]); apt.append(ptr[14]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p4); apt.append(ptr[14]); apt.append(ptr[13]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
			if(IDB_TYPE_DEV_A3 <= m_pPD->m_iTypeImg){
				px1 = rg_polar(pt1, angle-DTR(90), rad/2.);
				rg_MakeText(m_pPD->m_TextC, px1, txtsize, 5, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p3); apt.append(ptr[9]); apt.append(ptr[10]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p3); apt.append(ptr[10]); apt.append(ptr[11]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p3); apt.append(ptr[11]); apt.append(ptr[12]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p3); apt.append(ptr[12]); apt.append(ptr[13]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
			if(IDB_TYPE_DEV_A4 == m_pPD->m_iTypeImg){
				px1 = rg_polar(pt1, angle+DTR(180), rad/2.);
				rg_MakeText(m_pPD->m_TextD, px1, txtsize, 5, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p2); apt.append(ptr[5]); apt.append(ptr[6]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p2); apt.append(ptr[6]); apt.append(ptr[7]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p2); apt.append(ptr[7]); apt.append(ptr[8]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p2); apt.append(ptr[8]); apt.append(ptr[9]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
		}else if(IDB_TYPE_DEV_B1 <= m_pPD->m_iTypeImg && m_pPD->m_iTypeImg <= IDB_TYPE_DEV_B4){
			rg_MakeLine(ptr[7], ptr[15], m_pPD->m_Layer, m_pPD->m_SignColor);
			
			px1 = rg_polar(pt1, angle+DTR(90), rad/2.);
			px2 = rg_polar(pt1, angle-DTR(90), rad/2.);
			rg_MakeText(m_pPD->m_TextI, px1, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);
			rg_MakeText(m_pPD->m_TextN, px2, txtsize, 5, 
				angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

			if(IDB_TYPE_DEV_B1 <= m_pPD->m_iTypeImg){
				rg_MakeText(m_pPD->m_TextA, p1, txtsize, 2, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p1); apt.append(ptr[5]); apt.append(ptr[4]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p1); apt.append(ptr[4]); apt.append(ptr[3]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p1); apt.append(ptr[3]); apt.append(ptr[2]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p1); apt.append(ptr[2]); apt.append(ptr[1]); apt.append(p1);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
			if(IDB_TYPE_DEV_B2 <= m_pPD->m_iTypeImg){
				rg_MakeText(m_pPD->m_TextB, p4, txtsize, 4, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p4); apt.append(ptr[1]); apt.append(ptr[0]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p4); apt.append(ptr[0]); apt.append(ptr[15]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p4); apt.append(ptr[15]); apt.append(ptr[14]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p4); apt.append(ptr[14]); apt.append(ptr[13]); apt.append(p4);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
			if(IDB_TYPE_DEV_B3 <= m_pPD->m_iTypeImg){
				rg_MakeText(m_pPD->m_TextC, p3, txtsize, 8, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p3); apt.append(ptr[9]); apt.append(ptr[10]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p3); apt.append(ptr[10]); apt.append(ptr[11]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p3); apt.append(ptr[11]); apt.append(ptr[12]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p3); apt.append(ptr[12]); apt.append(ptr[13]); apt.append(p3);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
			if(IDB_TYPE_DEV_B4 == m_pPD->m_iTypeImg){
				rg_MakeText(m_pPD->m_TextD, p2, txtsize, 6, 
					angle, m_pPD->m_TextStyle, WidthFactor, m_pPD->m_Layer, m_pPD->m_TextColor);

				apt.removeAll(); apt.append(p2); apt.append(ptr[5]); apt.append(ptr[6]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p2); apt.append(ptr[6]); apt.append(ptr[7]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p2); apt.append(ptr[7]); apt.append(ptr[8]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
				apt.removeAll(); apt.append(p2); apt.append(ptr[8]); apt.append(ptr[9]); apt.append(p2);
				rg_MakeSolid(apt, m_pPD->m_Layer, m_pPD->m_SignColor);
			}
		}		
	}
}

void SignDraw::DrawDwgNameMain()
{
	int osnap;
	AcGePoint3d pt;
	
	rg_VarGetShort(_T("OSMODE"), osnap);
	rg_VarSetShort(_T("OSMODE"), 33);

	int track = 1;
	int grcode = 0;
	bool cancel = true;
	int *type;
	resbuf* result;
	
	type = new int(1);
	result = acutNewRb(RTPOINT);
	acutPrintf(_T("\n위치점을 선택하세요 : "));

	while(3!=grcode)
	{
		if(acedGrRead(track,type,result)==RTNORM)
		{
			grcode=*type;
			if(grcode==5)
			{
				if(ads_redraw(NULL,1)==RTNORM)
				{
					rg_Ap2Agp(result->resval.rpoint, pt);

					DrawTempDwgName(pt);
				}
			}
		}
		else
		{
			cancel = false;
			break;
		}
	}
		
	if(cancel==true)
		DrawDwgName(pt);

	acutRelRb(result);
	free(type);

	acedRedraw(NULL,2);

	rg_VarSetShort(_T("OSMODE"), osnap);
}

void SignDraw::DrawTempDwgName(AcGePoint3d pt)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2;
	double rad = m_pDND->m_TagDia/2.*m_pDND->m_Scale;
	double Blinelen = 0.0, Slinelen = 0.0, linelen = 0.0;

	for(in=1; in<=16; in++){
		p1 = rg_polar(pt, DTR(22.5*in), rad);
		ptr.append(p1);
	}
	
	for(in=0; in<ptr.length()-1; in++){
		rg_line(ptr[in], ptr[in+1], -1, 0);
	}
	rg_line(ptr[0], ptr[in], -1, 0);
	
	Blinelen = m_pDND->m_DwgName.GetLength()*m_pDND->m_TextHeight1*m_pDND->m_Scale*1.5;
	Slinelen = (5+rg_strFtos(m_pDND->m_Scale).GetLength())*m_pDND->m_TextHeight2*m_pDND->m_Scale;
	linelen = (Blinelen < Slinelen) ? Slinelen : Blinelen;
	if(m_pDND->m_iType == 0){
		p1 = rg_polar(pt, DTR(180), rad); 
		p2.set(p1.x+(rad*2)+linelen, p1.y, p1.z);
	}else{
		p1 = rg_polar(pt, DTR(0), rad); 
		p2.set(p1.x+linelen, p1.y, p1.z);
	}
	rg_line(p1, p2, -1, 0);
}
	
void SignDraw::DrawDwgName(AcGePoint3d pt)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3;
	double rad = m_pDND->m_TagDia/2.*m_pDND->m_Scale;
	double BTSize = m_pDND->m_TextHeight1*m_pDND->m_Scale;
	double STSize = m_pDND->m_TextHeight2*m_pDND->m_Scale;
	double WidthFactor = m_pDND->m_TagWidthFactor;
	double wOffset = m_pDND->m_wOffset*m_pDND->m_Scale;
	double hOffset = m_pDND->m_hOffset*m_pDND->m_Scale;
	double Blinelen = 0.0, Slinelen = 0.0, linelen = 0.0;
	CString str;

	rg_MakeCircle(pt, rad, m_pDND->m_Layer, m_pDND->m_Color);
	
	p1 = rg_polar(pt, DTR(90), rad/2.);
	p2 = rg_polar(pt, DTR(270), rad/2.);
	
	if(m_pDND->m_iType == 0){
		rg_MakeText(m_pDND->m_TextI, p1, STSize,
			5, 0.0, m_pDND->m_TextStyle, WidthFactor, m_pDND->m_Layer, m_pDND->m_Color);
		rg_MakeText(m_pDND->m_TextN, p2, STSize,
			5, 0.0, m_pDND->m_TextStyle, WidthFactor, m_pDND->m_Layer, m_pDND->m_Color);
	}else{
		rg_MakeText(m_pDND->m_TextI, pt, STSize,
			5, 0.0, m_pDND->m_TextStyle, WidthFactor, m_pDND->m_Layer, m_pDND->m_Color);
	}
	
	Blinelen = GetTextBoxWidth(m_pDND->m_DwgName, BTSize,1, 0.0, m_pDND->m_TextStyle, m_pDND->m_Layer);
	str.Format(_T("축척 1/%s"), rg_strFtos(m_pDND->m_Scale));
	Slinelen = GetTextBoxWidth(str, STSize, 1, 0.0, m_pDND->m_TextStyle, m_pDND->m_Layer);

	linelen = (Blinelen < Slinelen) ? Slinelen : Blinelen;

	p1 = rg_polar(pt, DTR(0), rad); 
	p2.set(p1.x+linelen+(wOffset*2), p1.y, p1.z);
	if(m_pDND->m_iType == 0)
		p1.set(p1.x-rad*2, p1.y, p1.z);
	rg_MakeLine(p1, p2, m_pDND->m_Layer, m_pDND->m_Color);
	
	p1 = rg_polar(pt, DTR(0), rad);
	p3 = rg_polar(p1, DTR(0), wOffset);
	p3 = rg_polar(p3, DTR(90), hOffset);
	rg_MakeText(m_pDND->m_DwgName, p3, BTSize,
			1, 0.0, m_pDND->m_TextStyle, 1.0, m_pDND->m_Layer, m_pDND->m_Color);

	p2 = rg_polar(p2, DTR(180), wOffset);
	p3 = rg_polar(p2, DTR(270), hOffset);
	str.Format(_T("축척 1/%s"), rg_strFtos(m_pDND->m_Scale));
	rg_MakeText(str, p3, STSize,
			9, 0.0, m_pDND->m_TextStyle,1.0, m_pDND->m_Layer, m_pDND->m_Color);
}

void SignDraw::DrawRoomNameMain()
{
	int osnap;
	AcGePoint3d pt, p1, p2;
	
	rg_VarGetShort(_T("OSMODE"), osnap);
	rg_VarSetShort(_T("OSMODE"), 33);

	int track = 1;
	int grcode = 0;
	bool cancel = true;
	int *type;
	resbuf* result;

	if(m_pRND->m_bHeadLine)
	{
		if(-1 != rg_getPoint(p1,_T("\n인출선 첫점을 선택하세요 : ")))
			return;

		double scale = acdbCurDwg()->ltscale();
		rg_MakeCircle(p1, m_pRND->m_TextHeight*scale/5., m_pRND->m_Layer, m_pRND->m_LineColor);
		
		int index=0;
		while(-1 == rg_getPointTo(p2, _T("\n인출선 다음점을 선택하세요 : "), p1))
		{
			if(index == 0)
				p1 = rg_polar(p1, rg_angle(p1, p2), m_pRND->m_TextHeight*scale/5.);
			rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
			p1 = p2;
			index++;
		}
		
		DrawRoomName(p1);
	}
	else
	{
		type = new int(1);
		result = acutNewRb(RTPOINT);
		acutPrintf(_T("\n위치점을 선택하세요 : "));

		while(3!=grcode)
		{
			if(acedGrRead(track,type,result)==RTNORM)
			{
				grcode=*type;
				if(grcode==5)
				{
					if(ads_redraw(NULL,1)==RTNORM)
					{
						rg_Ap2Agp(result->resval.rpoint, pt);
					
						DrawTempRoomName(pt);
					}
				}
			}
			else
			{
				cancel = false;
				break;
			}
		}
			
		if(cancel==true)
			DrawRoomName(pt);

		acutRelRb(result);
		free(type);

		acedRedraw(NULL,2);
	}
	
	rg_VarSetShort(_T("OSMODE"), osnap);
}
	
void SignDraw::DrawTempRoomName(AcGePoint3d pt)
{
int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3, p4;
	double width = 0.0,tempwidth1 = 0.0,tempwidth2 = 0.0,tempwidth3 = 0.0;
	double scale = acdbCurDwg()->ltscale();
	double height = m_pRND->m_LowHeight * scale;
	double TSize = m_pRND->m_TextHeight*scale;
	double TextBlank = 2*TSize;

	if(m_pRND->m_iType == 0){
		width = GetTextBoxWidth(m_pRND->m_Text_N_A, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_A, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1 ? width : tempwidth1;
		p1 = pt; p2.set(p1.x+width, p1.y+height, p1.z);
		rg_twoPointToBox(p1, p2, ptr);
	}else if(m_pRND->m_iType == 1){
		width = GetTextBoxWidth(m_pRND->m_Text_N_B, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_B, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth2 = GetTextBoxWidth(m_pRND->m_Text_H_B, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1+tempwidth2 ? width : tempwidth1+tempwidth2;
		p1 = pt; p2.set(p1.x+width, p1.y+(height*2), p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_line(p1, p2, -1, 0);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p1, DTR(90), height);
		rg_line(p1, p2, -1, 0);
	}else if(m_pRND->m_iType == 2){
		width = GetTextBoxWidth(m_pRND->m_Text_N_C, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 =GetTextBoxWidth(m_pRND->m_Text_I_C, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1*2 ? width : tempwidth1*2;
		p1 = pt; p2.set(p1.x+width, p1.y+(height*2), p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_line(p1, p2, -1, 0);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p1, DTR(90), height);
		rg_line(p1, p2, -1, 0);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p2, DTR(0), width-tempwidth1);
		rg_line(p1, p2, -1, 0);
	}else if(m_pRND->m_iType == 3){
		width = GetTextBoxWidth(m_pRND->m_Text_N_D, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_D, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1 ? width : tempwidth1;
		p1 = pt; p2.set(p1.x+width, p1.y+height*2, p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_line(p1, p2, -1, 0);
	}else if(m_pRND->m_iType == 4){
		width = GetTextBoxWidth(m_pRND->m_Text_I_E, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		p1 = pt; p2.set(p1.x+width, p1.y+height, p1.z);
		rg_twoPointToBox(p1, p2, ptr);
	}else if(m_pRND->m_iType == 5){
		width = GetTextBoxWidth(m_pRND->m_Text_N_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth2 = GetTextBoxWidth(m_pRND->m_Text_F_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth3 = GetTextBoxWidth(m_pRND->m_Text_S_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1+tempwidth2 ? width : tempwidth1+tempwidth2;
		width = width > tempwidth1+tempwidth3 ? width : tempwidth1+tempwidth3;
		p1 = pt; p2.set(p1.x+width, p1.y+(height*3), p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height*2); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_line(p1, p2, -1, 0);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p1, DTR(90), height*2);
		rg_line(p1, p2, -1, 0);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p1 = rg_polar(p1, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width-tempwidth1);
		rg_line(p1, p2, -1, 0);
	}

	for(in=0; in<ptr.length()-1; in++){
		rg_line(ptr[in], ptr[in+1], -1, 0);
	}
	rg_line(ptr[0], ptr[in], -1, 0);
}

void SignDraw::DrawRoomName(AcGePoint3d pt)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3, p4;
	double width = 0.0,tempwidth1 = 0.0,tempwidth2 = 0.0,tempwidth3 = 0.0;
	double scale = acdbCurDwg()->ltscale();
	double height = m_pRND->m_LowHeight * scale;
	double TSize = m_pRND->m_TextHeight*scale;
	double TextBlank = 2*TSize;

	m_pRND->m_TxtColor = m_pRND->m_LineColor;

	if(m_pRND->m_iType == 0){
		width = GetTextBoxWidth(m_pRND->m_Text_N_A, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_A, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;		
		width = width > tempwidth1 ? width : tempwidth1;
		p1 = pt; p2.set(p1.x+width, p1.y+height, p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p3 = rg_dividePoint(p1, p2);		
		rg_MakeText(m_pRND->m_Text_I_A, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+width/2., pt.y+height*1.5, pt.z);
		rg_MakeText(m_pRND->m_Text_N_A, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
	}else if(m_pRND->m_iType == 1){
		width = GetTextBoxWidth(m_pRND->m_Text_N_B, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_B, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth2 = GetTextBoxWidth(m_pRND->m_Text_H_B, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1+tempwidth2 ? width : tempwidth1+tempwidth2;
		p1 = pt; p2.set(p1.x+width, p1.y+(height*2), p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p1, DTR(90), height);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p3.set(pt.x+width/2., pt.y+height*1.5, pt.z);
		rg_MakeText(m_pRND->m_Text_N_B, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+tempwidth1/2., pt.y+height*0.5, pt.z);
		rg_MakeText(m_pRND->m_Text_I_B, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+tempwidth1+tempwidth2/2., pt.y+height*0.5, pt.z);
		rg_MakeText(m_pRND->m_Text_H_B, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
	}else if(m_pRND->m_iType == 2){
		width = GetTextBoxWidth(m_pRND->m_Text_N_C, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_C, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1*2 ? width : tempwidth1*2;
		p1 = pt; p2.set(p1.x+width, p1.y+(height*2), p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p1, DTR(90), height);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p2, DTR(0), width-tempwidth1);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p3.set(pt.x+width/2., pt.y+height*1.5, pt.z);
		rg_MakeText(m_pRND->m_Text_N_C, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+tempwidth1/2., pt.y+height*0.5, pt.z);
		rg_MakeText(m_pRND->m_Text_I_C, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
	}else if(m_pRND->m_iType == 3){
		width = GetTextBoxWidth(m_pRND->m_Text_N_D, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_D, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1 ? width : tempwidth1;
		p1 = pt; p2.set(p1.x+width, p1.y+height*2, p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p3.set(pt.x+width/2., pt.y+height*1.5, pt.z);
		rg_MakeText(m_pRND->m_Text_N_D, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+width/2., pt.y+height*0.5, pt.z);
		rg_MakeText(m_pRND->m_Text_I_D, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
	}else if(m_pRND->m_iType == 4){
		width = GetTextBoxWidth(m_pRND->m_Text_I_E, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		p1 = pt; p2.set(p1.x+width, p1.y+height, p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p3.set(pt.x+width/2., pt.y+height*0.5, pt.z);
		rg_MakeText(m_pRND->m_Text_I_E, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
	}else if(m_pRND->m_iType == 5){
		width = GetTextBoxWidth(m_pRND->m_Text_N_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth1 = GetTextBoxWidth(m_pRND->m_Text_I_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth2 = GetTextBoxWidth(m_pRND->m_Text_F_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		tempwidth3 = GetTextBoxWidth(m_pRND->m_Text_S_F, TSize,1, 0.0, m_pRND->m_TextStyle, m_pRND->m_Layer)+TextBlank;
		width = width > tempwidth1+tempwidth2 ? width : tempwidth1+tempwidth2;
		width = width > tempwidth1+tempwidth3 ? width : tempwidth1+tempwidth3;
		p1 = pt; p2.set(p1.x+width, p1.y+(height*3), p1.z);
		rg_twoPointToBox(p1, p2, ptr);
		p1 = rg_polar(pt, DTR(90), height*2); 
		p2 = rg_polar(p1, DTR(0), width);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p2 = rg_polar(p1, DTR(90), height*2);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p1 = rg_polar(pt, DTR(0), tempwidth1); 
		p1 = rg_polar(p1, DTR(90), height); 
		p2 = rg_polar(p1, DTR(0), width-tempwidth1);
		rg_MakeLine(p1, p2, m_pRND->m_Layer, m_pRND->m_LineColor);
		p3.set(pt.x+width/2., pt.y+height*2.5, pt.z);
		rg_MakeText(m_pRND->m_Text_N_F, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+tempwidth1/2., pt.y+height, pt.z);
		rg_MakeText(m_pRND->m_Text_I_F, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+tempwidth1+(width-tempwidth1)/2., pt.y+height*1.5, pt.z);
		rg_MakeText(m_pRND->m_Text_F_F, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
		p3.set(pt.x+tempwidth1+(width-tempwidth1)/2., pt.y+height*0.5, pt.z);
		rg_MakeText(m_pRND->m_Text_S_F, p3, TSize, 5, 0.0, m_pRND->m_TextStyle, 1.0, m_pRND->m_Layer, m_pRND->m_TxtColor);
	}
	
	rg_MakePLine(ptr, true, 0.0, m_pRND->m_Layer, m_pRND->m_LineColor);
}

void SignDraw::DrawWinSignMain()
{
	int osnap;
	AcGePoint3d pt;
	
	rg_VarGetShort(_T("OSMODE"), osnap);
	rg_VarSetShort(_T("OSMODE"), 33);

	int track = 1;
	int grcode = 0;
	bool cancel = true;
	int *type;
	resbuf* result;
	
	type = new int(1);
	result = acutNewRb(RTPOINT);
	acutPrintf(_T("\n위치점을 선택하세요 : "));

	while(3!=grcode)
	{
		if(acedGrRead(track,type,result)==RTNORM)
		{
			grcode=*type;
			if(grcode==5)
			{
				if(ads_redraw(NULL,1)==RTNORM)
				{
					rg_Ap2Agp(result->resval.rpoint, pt);
					DrawTempWinSign(pt);
				}
			}
		}
		else
		{
			cancel = false;
			break;
		}
	}
		
	if(cancel==true)
		DrawWinSign(pt);

	acutRelRb(result);
	free(type);

	acedRedraw(NULL,2);

	rg_VarSetShort(_T("OSMODE"), osnap);
}

void SignDraw::DrawTempWinSign(AcGePoint3d pt)
{
	int in=0;
	AcGePoint3dArray ptr1, ptr2;
	AcGePoint3d p1, p2, p3, p4, p5, p6, px1, px2;
	double scale = acdbCurDwg()->ltscale();
	double rad = m_pWSD->m_Diameter*scale/2.;
	double TSize = m_pWSD->m_TextHeight*scale;

	if(m_pWSD->m_iType == 0)
	{
		for(in=1; in<=16; in++){
			p1 = rg_polar(pt, DTR(22.5*in), rad);
			ptr1.append(p1);
		}
		
		for(in=0; in<ptr1.length()-1; in++){
			rg_line(ptr1[in], ptr1[in+1], -1, 0);
		}
		rg_line(ptr1[0], ptr1[in], -1, 0);
		
		rg_line(ptr1[7], ptr1[15], -1, 0);
	}
	else
	{
		p1.set(pt.x-rad, pt.y-rad, pt.z);
		p2.set(pt.x+rad, pt.y+rad, pt.z);
		rg_twoPointToBox(p1, p2, ptr1);

		for(in=0; in<ptr1.length()-1; in++){	
			rg_line(ptr1[in], ptr1[in+1], -1, 0);
		}
		rg_line(ptr1[0], ptr1[in], -1, 0);
		
		p1.set(ptr1[0].x, ptr1[0].y+rad, ptr1[0].z);
		p2.set(ptr1[1].x, ptr1[1].y+rad, ptr1[0].z);
		rg_line(p1, p2, -1, 0);
	}
}

void SignDraw::DrawWinSign(AcGePoint3d pt)
{
	int in=0;
	AcGePoint3dArray ptr1, ptr2;
	AcGePoint3d p1, p2, p3, p4, p5, p6, px1, px2;
	double scale = acdbCurDwg()->ltscale();
	double rad = m_pWSD->m_Diameter*scale/2.;
	double TSize = m_pWSD->m_TextHeight*scale;
	
	m_pWSD->m_TxtColor = m_pWSD->m_LineColor;
	
	if(m_pWSD->m_iType == 0)
	{
		rg_MakeCircle(pt, rad, m_pWSD->m_Layer, m_pWSD->m_LineColor);
		p1 = rg_polar(pt, DTR(180), rad);
		p2 = rg_polar(pt, DTR(0), rad);
		rg_MakeLine(p1, p2, m_pWSD->m_Layer, m_pWSD->m_LineColor);
		
		p1 = rg_polar(pt, DTR(90), rad/2.);
		rg_MakeText(m_pWSD->m_TextI, p1, TSize, 5, 0.0, m_pWSD->m_TextStyle, 1.0, m_pWSD->m_Layer, m_pWSD->m_TxtColor);
		p1 = rg_polar(pt, DTR(270), rad/2.);
		rg_MakeText(m_pWSD->m_TextS, p1, TSize, 5, 0.0, m_pWSD->m_TextStyle, 1.0, m_pWSD->m_Layer, m_pWSD->m_TxtColor);
	}
	else
	{
		p1.set(pt.x-rad, pt.y-rad, pt.z);
		p2.set(pt.x+rad, pt.y+rad, pt.z);
		rg_twoPointToBox(p1, p2, ptr1);
		rg_MakePLine(ptr1, true, 0.0, m_pWSD->m_Layer, m_pWSD->m_LineColor);	
		p1.set(ptr1[0].x, ptr1[0].y+rad, ptr1[0].z);
		p2.set(ptr1[1].x, ptr1[1].y+rad, ptr1[0].z);
		rg_MakeLine(p1, p2, m_pWSD->m_Layer, m_pWSD->m_LineColor);
		
		p1 = rg_polar(pt, DTR(90), rad/2.);
		rg_MakeText(m_pWSD->m_TextI, p1, TSize, 5, 0.0, m_pWSD->m_TextStyle, 1.0, m_pWSD->m_Layer, m_pWSD->m_TxtColor);
		p1 = rg_polar(pt, DTR(270), rad/2.);
		rg_MakeText(m_pWSD->m_TextS, p1, TSize, 5, 0.0, m_pWSD->m_TextStyle, 1.0, m_pWSD->m_Layer, m_pWSD->m_TxtColor);
	}
}

double SignDraw::GetTextBoxWidth(LPCTSTR lpText, double Height, int adjust, double angle, LPCTSTR lpStyle, LPCTSTR lpLayer, int color, double wFactor)
{
	ads_name stext;
	rg_MakeText(lpText, AcGePoint3d(0,0,0), Height,
			adjust, angle, lpStyle, wFactor, lpLayer, color);
	ads_entlast(stext);

	struct resbuf *rb;
	rb = ads_entget(stext);
	
	ads_point pt1, pt2;
	ads_textbox(rb, pt1, pt2);

	rg_EntDelete(stext);

	return pt2[X];
}