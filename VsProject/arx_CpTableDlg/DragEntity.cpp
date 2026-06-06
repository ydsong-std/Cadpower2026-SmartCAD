
#include "stdafx.h"
#include <math.h>
#include <adslib.h>
#include "DragEntity.h"
#include "geassign.h"

/////////////////////////DRAG//////////////////////////////
//	캐드파워테리어 용으로 rotatez를 수정함.
//	회전의 경우 매트릭스 값이 정상적으로 셋팅 안되는 경우가 많아서 원하는 결과가 잘 안나옴.
//	이유는 모름.... 최종 포인터를 받은후에 다시 rotate 명령어로 해결했음.
//
ads_point __basept;
ads_point __oldpt;
ads_point __nextpt;
ads_matrix __matrix;
ads_name __drsName;


int DragEntitiesProc(ads_name ssname,ads_point basept,int cursor,int mode);

void ident_init(ads_matrix id);
int drag_move(ads_point pt,ads_matrix mat);
int drag_scale(ads_point pt,ads_matrix mat);
int drag_rotatex(ads_point pt,ads_matrix mat);
int drag_rotatey(ads_point pt,ads_matrix mat);
int drag_rotatez(ads_point pt,ads_matrix mat);
void drag_mat_ident(ads_matrix matrix);
void drag_subvec(ads_point pt1,ads_point pt2,ads_point dp);
ads_real drag_fabsv(ads_point pt);
ads_real drag_dist(ads_point p1, ads_point p2);
void drag_mat_ixlate(ads_point vec, ads_matrix result);
void drag_mat_rot(ads_real angle, int axis, ads_matrix m);
void drag_mat_scale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m);
void drag_mat_x_pt(ads_matrix mat, ads_point pin, ads_point pout);
void drag_mat_x_vec(ads_matrix mat, ads_point pin, ads_point pout);
void drag_mat_x_mat(ads_matrix mata, ads_matrix matb, ads_matrix matout);
///////////////////////////////////////////////////////////////////////////

int DragEntitiesProc(const AcDbObjectIdArray& idArr,
					 ads_point basept, ads_point lastpt,
					 int nCursor, int nMode)
{
	int nCount = idArr.length();
	if (nCount < 1) return 0;

	ads_name ssname;
	ads_ssadd(NULL, NULL, ssname); // initiate ssname
	for (int i=0; i<nCount; i++) {
		ads_name ename;
		if (acdbGetAdsName(ename, idArr[i]) != Acad::eOk) continue;

		ads_ssadd(ename, ssname, ssname);
	}

	int ret = DragEntitiesProc(ssname, basept, lastpt, nCursor, nMode);

	ads_ssfree(ssname);
	return ret;
}// added by lado

// DRAG start ---------------------------------------------------------------------------------------
int DragEntitiesProc(ads_name ssname, ads_point basept, ads_point lastpt, int cursor, int mode)
{
	int rc;
	long len=0;

	ads_point_set(basept, __basept);

	ads_sslength(ssname, (int32_t*)&len);
	if (len == 0)
	{
		ads_printf(_T("\n>> ssname empty")); 
		return 0;
	}

	ads_initget(0, NULL);
	ident_init(__matrix);

	ads_point_set(__basept, __oldpt);
	switch (mode)
	{
	case DRAG_MOVE:
		rc=DragGen(ssname,_T("\n위치: "),cursor,drag_move,__nextpt); 
		break;
	case DRAG_SCALE:
		rc=DragGen(ssname,_T("\n위치: "),cursor,drag_scale,__nextpt); 
		break;
	case DRAG_ROTATEX:
		rc=DragGen(ssname,_T("\n회전각: "),cursor,drag_rotatex,__nextpt); 
		break;
	case DRAG_ROTATEY:
		rc=DragGen(ssname,_T("\n회전각: "),cursor,drag_rotatey,__nextpt); 
		break;
	case DRAG_ROTATEZ:
		rc=DragGen(ssname,_T("\n회전각: "),cursor,drag_rotatez,__nextpt); 
		//ads_grdraw(__basept, __oldpt, -1, 0);
		break;
	}

	if (rc==RTNORM && mode != DRAG_ROTATEZ) 
	{
		ads_xformss(ssname,__matrix);
		//drag_mat_x_pt(__matrix,__basept,__basept);
		//drag_mat_ident(__matrix);
	}
	ads_point_set(__nextpt, lastpt);
	return rc;
}
/////////////////////////////////////////////////////////////////////////////
void ident_init(ads_matrix id)
{
	int i,j;

	for(i=0;i<=3;i++)
		for(j=0;j<=3;j++)
			id[i][j] = 0.0;
	for(i=0;i<=3;i++)
		id[i][i]=1.0;
}

/*----------------------------------------------------------------------------*/
int drag_move(ads_point pt,ads_matrix mat)
{
   ads_point tp;

   ident_init(__matrix);
   
   drag_subvec(pt, __basept, tp);
   drag_mat_x_vec(mat, tp, tp);
   mat[X][T] = tp[X]; mat[Y][T] = tp[Y]; mat[Z][T] = tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int drag_scale(ads_point pt,ads_matrix mat)
{
   ads_real dist;
   ads_point tp;

   dist=drag_dist(pt, __basept);
   if(dist < 0.0001) dist=0.0001;
   drag_mat_scale(dist, dist, dist, mat);
   drag_mat_x_vec(mat, __basept, tp);
   drag_subvec(__basept, tp, tp);
   mat[X][T]=tp[X];
   mat[Y][T]=tp[Y];
   mat[Z][T]=tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int drag_rotatex(ads_point pt,ads_matrix mat)
{
   int axis=X;
   ads_point tp;
   ads_real ang;

   ident_init(__matrix);
   drag_subvec(pt, __basept, tp);
   ang = ads_angle(__basept, pt);
   drag_mat_rot(ang, axis, mat);
   drag_mat_x_vec(mat, __basept, tp);
   drag_subvec(__basept, tp, tp);
   mat[X][T]=tp[X];
   mat[Y][T]=tp[Y];
   mat[Z][T]=tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int drag_rotatey(ads_point pt,ads_matrix mat)
{
   int axis=Y;
   ads_point tp;
   ads_real ang;

   ident_init(__matrix);
   drag_subvec(pt, __basept, tp);
   ang = ads_angle(__basept, pt);
   drag_mat_rot(ang, axis, mat);
   drag_mat_x_vec(mat, __basept, tp);
   drag_subvec(__basept, tp, tp);
   mat[X][T]=tp[X];
   mat[Y][T]=tp[Y];
   mat[Z][T]=tp[Z];
   memcpy(__matrix, mat, sizeof(ads_matrix));
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
//pt : 현재 입력 되는 마우스의 좌표
//mat : 현재 적용되는 매트릭스의 내용. 이 내용을 수정함으로써 가상 드로잉이 구현
int drag_rotatez(ads_point pt,ads_matrix mat) 
{
   ads_point tp;
   ads_real ang;

   ident_init(__matrix);
   //가상선 드로우
   //ads_grdraw(__basept, __oldpt, -1, 0);
   //ads_grdraw(__basept, pt, -1, 0);
   ads_point_set(pt, __oldpt);

   ang = ads_angle(__basept, pt);
   if (__basept[X] == pt[X] && __basept[Y] == pt[Y] && __basept[Z] == pt[Z]) 
	   ang = 0;
   drag_mat_rot(ang, 2, mat);   //mat Z회전

   drag_mat_x_vec(mat, __basept, tp); // tp = mat * _basept  .. [T] 제외
   drag_subvec(__basept, tp, tp);  // tp = _basept - tp
   mat[X][T]=tp[X];   mat[Y][T]=tp[Y];   mat[Z][T]=tp[Z];
   
   memcpy(__matrix, mat, sizeof(ads_matrix)); // mat 보관

   return RTNORM;
}

/*----------------------------------------------------------------------------*/
void drag_mat_ident(ads_matrix matrix)
{
//    extern ads_matrix ads_identmat;
	//ads_matrix ads_identmat;
	ads_matrix ads_identmat
		= { {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1} }; // modified by lado
    memcpy(matrix, ads_identmat, sizeof(ads_matrix));
}

/*----------------------------------------------------------------------------*/
void drag_subvec(ads_point pt1,ads_point pt2,ads_point dp)
{
    dp[X] = pt1[X] - pt2[X];
    dp[Y] = pt1[Y] - pt2[Y];
    dp[Z] = pt1[Z] - pt2[Z];
}

/*----------------------------------------------------------------------------*/
ads_real drag_fabsv(ads_point pt)
{
    return sqrt(pt[X]*pt[X] + pt[Y]*pt[Y] + pt[Z]*pt[Z]);
}

/*----------------------------------------------------------------------------*/
ads_real drag_dist(ads_point p1, ads_point p2)
{
    ads_point pd;

    drag_subvec(p1, p2, pd);
    return drag_fabsv(pd);
}

/*----------------------------------------------------------------------------*/
void drag_mat_ixlate(ads_point vec, ads_matrix result)
{
    drag_mat_ident(result);
    result[X][T] = - vec[X];
    result[Y][T] = - vec[Y];
    result[Z][T] = - vec[Z];
}

/*----------------------------------------------------------------------------*/
void drag_mat_rot(ads_real angle, int axis, ads_matrix m)
{
    int axp1, axp2;

    axp1 = axis + 1;
	if (axp1 >= 3) axp1 -= 3;
    axp2 = axis + 2;
	if (axp2 >= 3) axp2 -= 3;
    drag_mat_ident(m);
    m[axp1][axp1] = m[axp2][axp2] = cos(angle);
    m[axp1][axp2] = -(m[axp2][axp1] = sin(angle));
}

/*----------------------------------------------------------------------------*/
void drag_mat_scale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m)
{
    drag_mat_ident(m);
    m[X][X] = xscale;
    m[Y][Y] = yscale;
    m[Z][Z] = zscale;
}

/*----------------------------------------------------------------------------*/
void drag_mat_x_pt(ads_matrix mat, ads_point pin, ads_point pout)
{
    int i;
    ads_point temp;

    for (i = X; i <= Z; i++)
        temp[i] = mat[i][X] * pin[X] +
                  mat[i][Y] * pin[Y] +
                  mat[i][Z] * pin[Z] +
                  mat[i][T];
    memcpy(pout, temp, sizeof(ads_point));
}

/*----------------------------------------------------------------------------*/
void drag_mat_x_vec(ads_matrix mat, ads_point pin, ads_point pout)
{
    int i;
    ads_point temp;

    for (i = X; i <= Z; i++)
        temp[i] = mat[i][X] * pin[X] +
                  mat[i][Y] * pin[Y] +
                  mat[i][Z] * pin[Z];
    memcpy(pout, temp, sizeof(ads_point));
}

/*----------------------------------------------------------------------------*/
void drag_mat_x_mat(ads_matrix mata, ads_matrix matb, ads_matrix matout)
{
    ads_matrix t;
    int i, j, k;
    ads_real sum;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            sum = 0.0;
            for (k=0; k<4; k++)
                sum += mata[i][k] * matb[k][j];
            t[i][j] = sum;
        }
    memcpy(matout, t, sizeof(ads_matrix));
}
// DRAG end ---------------------------------------------------------------------------------------

