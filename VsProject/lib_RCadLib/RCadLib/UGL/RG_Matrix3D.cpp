#include "stdafx.h"
//#include "RG_Matrix3D.h"


RgMatrix3D::RgMatrix3D()
{
	Identify();
	m_MathTol = 0.0;
}

void RgMatrix3D::Identify()
{
	for (int i=0;i<4;i++ )
	{
		for (int j=0;j<4;j++ )
			m_mat[i][j] = 0.0;
	}
	m_mat[0][0] = m_mat[1][1] = m_mat[2][2] = m_mat[3][3] = 1.0;
}

BOOL RgMatrix3D::IsIdentity()
{
	if( __Abs(m_mat[0][0]-1.0) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[1][1]-1.0) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[2][2]-1.0) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[3][3]-1.0) > m_MathTol )	return FALSE;

	if( __Abs(m_mat[0][1]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[0][2]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[0][3]) > m_MathTol )	return FALSE;

	if( __Abs(m_mat[1][0]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[1][2]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[1][3]) > m_MathTol )	return FALSE;

	if( __Abs(m_mat[2][0]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[2][1]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[2][3]) > m_MathTol )	return FALSE;

	if( __Abs(m_mat[2][0]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[2][1]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[2][3]) > m_MathTol )	return FALSE;

	if( __Abs(m_mat[3][0]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[3][1]) > m_MathTol )	return FALSE;
	if( __Abs(m_mat[3][2]) > m_MathTol )	return FALSE;

	return TRUE;
}

BOOL RgMatrix3D::IsZeroDet()
{
	double	det, det0, det1, det2;

	det0 = m_mat[0][0]*( m_mat[1][1]*m_mat[2][2] - m_mat[2][1]*m_mat[1][2] );
	det1 = m_mat[0][1]*( m_mat[2][1]*m_mat[0][2] - m_mat[0][1]*m_mat[2][2] );
	det2 = m_mat[0][2]*( m_mat[0][1]*m_mat[1][2] - m_mat[1][1]*m_mat[0][2] );

	det = det0 + det1 + det2;
	if( __Abs(det) < m_MathTol )
		return TRUE;
	else
		return FALSE;
}

void RgMatrix3D::Set( double t00, double t01, double t02, double t03,
					double t10, double t11, double t12, double t13,
					double t20, double t21, double t22, double t23,
					double t30, double t31, double t32, double t33 )
{
	m_mat[0][0] = t00;	m_mat[0][1] = t01;	m_mat[0][2] = t02;	m_mat[0][3] = t03;
	m_mat[1][0] = t10;	m_mat[1][1] = t11;	m_mat[1][2] = t12;	m_mat[1][3] = t13;
	m_mat[2][0] = t20;	m_mat[2][1] = t21;	m_mat[2][2] = t22;	m_mat[2][3] = t23;
	m_mat[3][0] = t30;	m_mat[3][1] = t31;	m_mat[3][2] = t32;	m_mat[3][3] = t33;
}

void RgMatrix3D::ZeroMat()
{
	for (int i=0; i<4; i++)
	{
		for(int j=0;j<4;j++ )
			m_mat[i][j] = 0.0;
	}
}


const RgMatrix3D&
RgMatrix3D::operator=( const RgMatrix3D &b )
{
	for(int i=0; i<4; i++ )
	{
		for(int j=0;j<4;j++ )
			m_mat[i][j] = b.m_mat[i][j];
	}
	return (*this);
}


RgMatrix3D
RgMatrix3D::operator+( const RgMatrix3D &b )
{
	RgMatrix3D	ret;
	for(int i=0; i<4; i++)
	{
		for(int j=0; j<4; j++)
			ret.m_mat[i][j] = m_mat[i][j] + b.m_mat[i][j];
	}
	return ret;
}


RgMatrix3D
RgMatrix3D::operator-( const RgMatrix3D &b )
{
	RgMatrix3D	ret;
	for(int i=0; i<4; i++ )
	{
		for(int j=0; j<4; j++ )
			ret.m_mat[i][j] = m_mat[i][j] - b.m_mat[i][j];
	}
	return ret;
}


RgMatrix3D
RgMatrix3D::operator*( const double &factor )//	scaling
{
	RgMatrix3D	ret;
	for(int i=0; i<4; i++)
	{
		for(int j=0; j<4; j++)
			ret.m_mat[i][j] = factor*m_mat[i][j];
	}
	return ret;
}


RgMatrix3D
RgMatrix3D::operator/( const double &factor )//	scaling
{
	RgMatrix3D	ret;
	for(int i=0; i<4; i++ )
	{
		for(int j=0;j<4;j++ )
			ret.m_mat[i][j] = m_mat[i][j] / factor;
	}
	return ret;
}


RgMatrix3D
RgMatrix3D::operator*( const RgMatrix3D &b )//	Dot Product
{
	RgMatrix3D	ret;
	ret.ZeroMat();

	for(int i=0;i<4;i++ )
	{
		for(int j=0;j<4;j++ )
		{
			for(int k=0;k<4;k++ )
				ret.m_mat[i][j] += m_mat[i][k] * b.m_mat[k][j];
		}
	}
	return ret;
}


RgPoint	operator*( const RgMatrix3D &mat, const RgPoint &pt )
{
	RgPoint	ret(0.0,0.0,0.0);

	ret.m_x = mat.m_mat[0][0]*pt.m_x + mat.m_mat[0][1]*pt.m_y +
			mat.m_mat[0][2]*pt.m_z + mat.m_mat[0][3];
	ret.m_y = mat.m_mat[1][0]*pt.m_x + mat.m_mat[1][1]*pt.m_y +
			mat.m_mat[1][2]*pt.m_z + mat.m_mat[1][3];
	ret.m_z = mat.m_mat[2][0]*pt.m_x + mat.m_mat[2][1]*pt.m_y +
			mat.m_mat[2][2]*pt.m_z + mat.m_mat[2][3];

	return ret;
}

RgPoint	operator*( const RgPoint &pt, const RgMatrix3D &mat  )
{
	RgPoint	ret(0.0,0.0,0.0);

	ret.m_x = mat.m_mat[0][0]*pt.m_x + mat.m_mat[1][0]*pt.m_y +
			mat.m_mat[2][0]*pt.m_z + mat.m_mat[3][0];
	ret.m_y = mat.m_mat[0][1]*pt.m_x + mat.m_mat[1][1]*pt.m_y +
			mat.m_mat[2][1]*pt.m_z + mat.m_mat[3][1];
	ret.m_z = mat.m_mat[0][2]*pt.m_x + mat.m_mat[1][2]*pt.m_y +
			mat.m_mat[2][2]*pt.m_z + mat.m_mat[3][2];

	return ret;
}

// calculation of determinant of 3 X 3 matrix
static double det3X3 (double mat[3][3])
{
    double    detA;

    detA = mat[0][0]*mat[1][1]*mat[2][2]
         + mat[0][1]*mat[1][2]*mat[2][0]
         + mat[0][2]*mat[1][0]*mat[2][1]
         - mat[0][2]*mat[1][1]*mat[2][0]
         - mat[0][1]*mat[1][0]*mat[2][2]
         - mat[0][0]*mat[1][2]*mat[2][1];

	return detA;
}

// calculation of cofacter(i,j) of 4 X 4 matrix
static double cof4X4 (long ei, long ej, const double mat[4][4])
{
    double    cofij;        // cofactor
    double    co[3][3];     // minor matrix
    long       i, j, u, v;

    for (i=0, u=0;  i<4;  i++) {
        if (i == ei) continue;
	    else {
            for (j=0, v=0;  j<4;  j++){
                if (j == ej) continue;
                else co[u][v++] = mat[i][j];
	    	}
	    	u++;
	    }
	}
    cofij = det3X3 ( co );
    if ( (ei+ej) % 2  ==  1 ) cofij = -cofij;
	return cofij;
}

RgMatrix3D
RgMatrix3D::Inverse()
{
    int i,j;
    RgMatrix3D ret_mat;

	double	detA = 0;

    for (i=0; i<4; i++)
        for (j=0; j<4; j++)
		ret_mat.m_mat[j][i] = cof4X4(i,j,m_mat);

    for (i=0; i<4; i++)
		detA += m_mat[0][i]*ret_mat.m_mat[i][0];

    for (i=0; i<4; i++)
        for (j=0; j<4; j++)
            ret_mat.m_mat[i][j] /= detA;

    return ret_mat;
}

void
RgMatrix3D::Translate( double tx, double ty, double tz )
{
	Identify();
	m_mat[3][0] = tx; m_mat[3][1] = ty; m_mat[3][2] = tz;
}

void
RgMatrix3D::Scale( RgPoint& fixed, double sx, double sy, double sz )
{
	Identify();
	m_mat[0][0] = sx; m_mat[1][1] = sy; m_mat[2][2] = sz;
	m_mat[3][0] = fixed.m_x*(1.0-sx);
	m_mat[3][1] = fixed.m_y*(1.0-sy);
	m_mat[3][2] = fixed.m_z*(1.0-sz);
}


void
RgMatrix3D::Rotate( RgPoint& pivot, RgPoint& axis, double angle )
{
	double       cangle, sangle, vangle;
	RgPoint      av, as;

	cangle = cos(angle); 
	sangle = sin(angle); 
	vangle = 1.0 - cangle;

	av = axis * vangle;
	as = axis * sangle;
 
	m_mat[0][0] = av.m_x*axis.m_x + cangle;
	m_mat[1][0] = av.m_x*axis.m_y - as.m_z;
	m_mat[2][0] = av.m_x*axis.m_z + as.m_y;
	m_mat[0][1] = av.m_y*axis.m_x + as.m_z;
	m_mat[1][1] = av.m_y*axis.m_y + cangle;
	m_mat[2][1] = av.m_y*axis.m_z - as.m_x;
	m_mat[0][2] = av.m_z*axis.m_x - as.m_y;
	m_mat[1][2] = av.m_z*axis.m_y + as.m_x;
	m_mat[2][2] = av.m_z*axis.m_z + cangle;
	m_mat[3][0] = pivot.m_x*(1.0-m_mat[0][0])-pivot.m_y*m_mat[1][0]-pivot.m_z*m_mat[2][0];
	m_mat[3][1] = pivot.m_y*(1.0-m_mat[1][1])-pivot.m_z*m_mat[2][1]-pivot.m_x*m_mat[0][1];
	m_mat[3][2] = pivot.m_z*(1.0-m_mat[2][2])-pivot.m_x*m_mat[0][2]-pivot.m_y*m_mat[1][2];
	m_mat[0][3] = 0.0;
	m_mat[1][3] = 0.0;
	m_mat[2][3] = 0.0;
	m_mat[3][3] = 1.0;
}


void
RgMatrix3D::Rotate( RgPoint& pivot, TCHAR axis, double angle )
{
	double	cosangle, sinangle;

	cosangle = cos(angle);
	sinangle = sin(angle);
	Identify();

	switch ( axis )
	{
	case 'X':
	  m_mat[1][1] = cosangle;   m_mat[1][2] = sinangle;
	  m_mat[2][1] = -sinangle;  m_mat[2][2] = cosangle;
	  m_mat[3][1] = pivot.m_y*(1.0-cosangle) + pivot.m_z*sinangle;
	  m_mat[3][2] = -pivot.m_y*sinangle + pivot.m_z*(1.0-cosangle);
	break;
	case 'Y':
	  m_mat[0][0] = cosangle;  m_mat[0][2] = -sinangle;
	  m_mat[2][0] = sinangle;  m_mat[2][2] = cosangle;
	  m_mat[3][0] = pivot.m_x*(1.0-cosangle) - pivot.m_z*sinangle;
	  m_mat[3][2] = pivot.m_x*sinangle + pivot.m_z*(1.0-cosangle);
	break;
	case 'Z':
	  m_mat[0][0] = cosangle;  m_mat[0][1] = sinangle;
	  m_mat[1][0] = -sinangle; m_mat[1][1] = cosangle;
	  m_mat[3][0] = pivot.m_x*(1.0-cosangle) + pivot.m_y*sinangle;
	  m_mat[3][1] = -pivot.m_x*sinangle + pivot.m_y*(1.0-cosangle);
	break;
	}
}

void 
RgMatrix3D::RotateX(RgPoint& pivot, double angle)
{
	Rotate(pivot, 'X', angle);
}

void 
RgMatrix3D::RotateY(RgPoint& pivot, double angle)
{
	Rotate(pivot, 'Y', angle);
}

void 
RgMatrix3D::RotateZ(RgPoint& pivot, double angle)
{
	Rotate(pivot, 'Z', angle);
}

void
RgMatrix3D::MirrorX()
{
	Identify();

	m_mat[0][0] = -1.0;
}

void
RgMatrix3D::MirrorY()
{
	Identify();

	m_mat[1][1] = -1.0;
}

void
RgMatrix3D::MirrorZ()
{
	Identify();

	m_mat[2][2] = -1.0;
}

/*
void
RgMatrix3D::XyzToUvw( RgPoint& origin, McGeVector& uaxis, McGeVector& vaxis, McGeVector& waxis )
{
	uaxis.Normalize();
	vaxis.Normalize();
	waxis.Normalize();
	m_mat[0][0] = uaxis.m_x;
	m_mat[1][0] = uaxis.m_y;
	m_mat[2][0] = uaxis.m_z;
	m_mat[0][1] = vaxis.m_x;
	m_mat[1][1] = vaxis.m_y;
	m_mat[2][1] = vaxis.m_z;
	m_mat[0][2] = waxis.m_x;
	m_mat[1][2] = waxis.m_y;
	m_mat[2][2] = waxis.m_z;
	m_mat[3][0] = -1.0 * (origin * uaxis);
	m_mat[3][1] = -1.0 * (origin * vaxis);
	m_mat[3][2] = -1.0 * (origin * waxis);
	m_mat[0][3] = 0.0;
	m_mat[1][3] = 0.0;
	m_mat[2][3] = 0.0;
	m_mat[3][3] = 1.0;
}


void
RgMatrix3D::UvwToXyz( RgPoint& origin, McGeVector& uaxis, McGeVector& vaxis, McGeVector& waxis )
{
	uaxis.Normalize();
	vaxis.Normalize();
	waxis.Normalize();
	m_mat[0][0] = uaxis.m_x;
	m_mat[0][1] = uaxis.m_y;
	m_mat[0][2] = uaxis.m_z;
	m_mat[1][0] = vaxis.m_x;
	m_mat[1][1] = vaxis.m_y;
	m_mat[1][2] = vaxis.m_z;
	m_mat[2][0] = waxis.m_x;
	m_mat[2][1] = waxis.m_y;
	m_mat[2][2] = waxis.m_z;
	m_mat[3][0] = origin.m_x;
	m_mat[3][1] = origin.m_y;
	m_mat[3][2] = origin.m_z;
	m_mat[0][3] = 0.0;
	m_mat[1][3] = 0.0;
	m_mat[2][3] = 0.0;
	m_mat[3][3] = 1.0;
}

*/