#include "stdafx.h"
//#include "RG_faceMake.h"
//#include "RG_Triface.h"
//#include "RG_Matrix3D.h"


//--- 폐영역을 삼각형 리스트로 변환한다.

BOOL rg_makePolyFace(RgPointArray& apt, PFACE& pface, int color)
{
	int CNT = apt.Length();
	if (CNT<3)
		return false;
	RgPointArray& verts = pface.verts;
	RgIntArray& faces = pface.faces;

	verts.Append(apt);
	if (apt[0]==apt[CNT-1])
		verts.RemoveAt(verts.Length()-1);

	RgTriface tri(apt);
	for (int in=0; in<tri.GetCount(); in++)
	{
		TRI_OBJECT* pObj = tri.GetFace(in);
		long ip1,ip2,ip3;
		verts.Find(pObj->m_p1,ip1);
		verts.Find(pObj->m_p2,ip2);
		verts.Find(pObj->m_p3,ip3);
		faces.Append(ip1+1);
		faces.Append(ip2+1);
		faces.Append(ip3+1);
		faces.Append(ip1+1);
		faces.Append(color);
	}
	pface.color = color;
	return true;
}

/* PFACE 사용예

	PFACE pface;
	if (rg_makePolyFace(apt, pface))
	{
		RgPointArray& verts = pface.verts;
		RgIntArray& faces = pface.faces;
		for (int in=4; in<faces.Length(); in+=5)
		{
			RgPoint& p1 = verts[faces[in-4]-1];
			RgPoint& p2 = verts[faces[in-3]-1];
			RgPoint& p3 = verts[faces[in-2]-1];
			this->DrawSolid(p1,p2,p3,p1,2);
		}
	}
*/


//--- 앞과 뒤의 두개 단면 영역을 이용해서 입체의 PolyFace를 만든다.

BOOL rg__makePolyFace(RgPointArray& aptS, RgPointArray& aptE, PFACE& face, BOOL bTopBottom, int color)
{
	int CNT = aptS.Length();
	if (CNT!=aptE.Length() || CNT<3)
		return false;

	RgPointArray& verts = face.verts;
	RgIntArray& faces = face.faces;

	// add vertex
	verts.RemoveAll();
	verts.Append(aptS);
	if (aptS[0]==aptS[CNT-1])
		verts.RemoveAt(verts.Length()-1);
	verts.Append(aptE);
	if (aptE[0]==aptE[CNT-1])
		verts.RemoveAt(verts.Length()-1);
	CNT = verts.Length()/2;

	// add face
	faces.RemoveAll();
	if (bTopBottom)
	{
		for (int nf=0; nf<2; nf++)
		{
			RgPointArray& apt = (nf==0 ? aptS : aptE);
			RgTriface tri(apt);
			for (int in=0; in<tri.GetCount(); in++)
			{
				TRI_OBJECT* pObj = tri.GetFace(in);
				long ip1,ip2,ip3;
				verts.Find(pObj->m_p1,ip1);
				verts.Find(pObj->m_p2,ip2);
				verts.Find(pObj->m_p3,ip3);
				if (nf==0)
				{
					faces.Append(ip1+1);
					faces.Append(ip2+1);
					faces.Append(ip3+1);
					faces.Append(ip1+1);
				}
				else
				{
					faces.Append(ip1+1);
					faces.Append(ip3+1);
					faces.Append(ip2+1);
					faces.Append(ip1+1);
				}
				faces.Append(color);
			}
		}
	}

	for (int in=0; in<CNT; in++)
	{
		faces.Append(in+CNT+1);
		faces.Append((in+CNT+1)%CNT+CNT+1);
		faces.Append((in+1)%CNT+1);
		faces.Append(in+1);
		faces.Append(color);
	}
	face.color = color;
	return true;
}



BOOL rg_makePolyFace(RgPointArray& aptS, RgPointArray& aptE, PFACE& face, int color)
{
	return rg__makePolyFace(aptS, aptE, face, true, color);
}


//--- 두께값으로 Extrude 시킨다.

BOOL rg_makePolyFace(RgPointArray& apt, double thick, PFACE& face, int color)
{
	RgPointArray apt2;
	RgPoint pt;
	for (int in=0; in<apt.Length(); in++)
	{
		pt = apt[in];
		pt.m_z += thick;
		apt2.Append(pt);	
	}
	if (thick<0)
		return rg_makePolyFace(apt, apt2, face, color);
	else
		return rg_makePolyFace(apt2, apt, face, color);
}


void rg_Rotate3D(RgPointArray& pts, RgPoint ps, RgPoint pe, double angle)
{
	RgMatrix3D mat;
	RgPoint vec = rg_getVector(ps,pe);
	mat.Rotate(ps, vec, angle);

	RgPoint pt;
	for (int in=0; in<pts.Length(); in++)
	{
		pt = pts[in] * mat;
		pts[in] = pt;
	}
}


void Rg_Rotate3D(PFACE& face, RgPoint ps, RgPoint pe, double angle)
{
	rg_Rotate3D(face.verts, ps, pe, angle);
}

