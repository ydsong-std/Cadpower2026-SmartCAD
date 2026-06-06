#ifndef __RG_FACEMAKE_H__
#define __RG_FACEMAKE_H__

typedef struct
{
	RgPointArray verts;
	RgIntArray faces;
	int color;
} PFACE;


BOOL rg_makePolyFace(RgPointArray& apt, PFACE& pface, int color=0);


BOOL rg__makePolyFace(RgPointArray& aptS, RgPointArray& aptE, PFACE& face, BOOL bTopBottom, int color=0);


BOOL rg_makePolyFace(RgPointArray& aptS, RgPointArray& aptE, PFACE& face, int color=0);


BOOL rg_makePolyFace(RgPointArray& apt, double thick, PFACE& face, int color=0);


void rg_Rotate3D(RgPointArray& pts, RgPoint ps, RgPoint pe, double angle);


void rg_Rotate3D(PFACE& face, RgPoint ps, RgPoint pe, double angle);

#endif

